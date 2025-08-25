/**
 * MUTHUR Terminal Interface - Network Module
 * 
 * HTTP networking and JSON processing for AI service communication.
 * Handles secure connections, SSL configuration, JSON response parsing,
 * and asynchronous request processing.
 * 
 * Features:
 * - HTTP POST requests with JSON payloads
 * - SSL verification control (compile-time and runtime)
 * - JSON response field extraction with escape sequence processing
 * - Thread-safe asynchronous request handling
 * - Error handling and timeout management
 * 
 * The module communicates with n8n webhooks or similar AI services,
 * sending user messages and receiving AI responses in JSON format.
 */

#include <curl/curl.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include "network.h"
#include "config.h"

/**
 * Curl write callback function for accumulating HTTP response data
 * 
 * Called by libcurl for each chunk of data received from the server.
 * Accumulates all chunks into a single buffer for processing.
 * 
 * @param ptr Pointer to received data chunk
 * @param size Size of each data element (usually 1)
 * @param nmemb Number of data elements
 * @param userdata Pointer to CurlBuf structure for accumulation
 * @return Number of bytes processed (size * nmemb) or 0 on error
 */
size_t curl_write_cb(void *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t n = size * nmemb; 
    struct CurlBuf *b = (struct CurlBuf*)userdata;
    char *p = (char*)realloc(b->data, b->len + n + 1); 
    if(!p) return 0;
    b->data = p; 
    memcpy(b->data + b->len, ptr, n); 
    b->len += n; 
    b->data[b->len] = '\0';
    return n;
}

const char* endpoint_from_env(void) {
    const char *ov = getenv(ENV_ENDPOINT);
    if(ov && ov[0]) return ov;
    return DEFAULT_ENDPOINT_URL;
}

int is_ssl_verification_disabled(void) {
    // Check SSL verification settings - compile-time default or environment override
    int disable_ssl = SSL_VERIFY_DISABLED;  // Default from config.h
    const char *insec = getenv(ENV_INSECURE);
    if(insec) {
        // Environment variable overrides compile-time setting
        disable_ssl = (*insec == '1' || *insec == 'y' || *insec == 'Y' || 
                       !strcasecmp(insec, "true") || !strcasecmp(insec, "yes"));
    }
    return disable_ssl;
}

int post_to_n8n(const char *payload, char **out_reply, char **out_err) {
    *out_reply = NULL; 
    if(out_err) *out_err = NULL;
    
    CURL *curl = curl_easy_init(); 
    if(!curl) { 
        if(out_err) *out_err = strdup("curl init failed"); 
        return -1; 
    }
    
    struct CurlBuf buf = {0}; 
    struct curl_slist *hdrs = NULL;
    hdrs = curl_slist_append(hdrs, CONTENT_TYPE_JSON);
    
    const char *auth = getenv(ENV_AUTH); 
    char auth_hdr[AUTH_HEADER_MAX];
    if(auth && *auth) { 
        snprintf(auth_hdr, sizeof(auth_hdr), AUTH_HEADER_PREFIX "%s", auth); 
        hdrs = curl_slist_append(hdrs, auth_hdr); 
    }
    
    curl_easy_setopt(curl, CURLOPT_URL, endpoint_from_env());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)strlen(payload));
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hdrs);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buf);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, HTTP_TIMEOUT_SECONDS);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    
    // Use the centralized SSL verification check
    int disable_ssl = is_ssl_verification_disabled();
    
    if(disable_ssl) {
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYSTATUS, 0L);
    }
    
    CURLcode rc = curl_easy_perform(curl);
    long code = 0; 
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
    curl_slist_free_all(hdrs); 
    curl_easy_cleanup(curl);
    
    if(rc != CURLE_OK) { 
        if(out_err) {
            const char *m = curl_easy_strerror(rc); 
            size_t n = strlen(m) + 64; 
            char *e = (char*)malloc(n); 
            if(e) snprintf(e, n, "curl error: %s", m); 
            *out_err = e;
        } 
        free(buf.data); 
        return -3; 
    }
    
    if(code < CURL_RESPONSE_MIN_OK || code > CURL_RESPONSE_MAX_OK) { 
        if(out_err) {
            char tmp[64]; 
            snprintf(tmp, sizeof(tmp), "HTTP %ld", code); 
            *out_err = strdup(tmp);
        } 
        free(buf.data); 
        return -4; 
    }
    
    if(buf.data && buf.len > 0) { 
        *out_reply = buf.data; 
        return 0; 
    }
    
    if(out_err) *out_err = strdup("empty response"); 
    return -5;
}

char* maybe_extract_text_field(char *body) {
    if(!body || body[0] != '{') return body;
    
    const char *keys[] = {JSON_FIELD_OUTPUT, JSON_FIELD_REPLY, JSON_FIELD_MESSAGE};
    for(size_t ki = 0; ki < 3; ++ki) {
        char *p = strstr(body, keys[ki]); 
        if(!p) continue;
        char *q = strchr(p, ':'); 
        if(!q) continue; 
        q++;
        while(*q == ' ' || *q == '\t') q++;
        if(*q == '"') { 
            q++; 
            char *start = q, *r = q;
            while(*r) { 
                if(*r == '\\') {
                    r++; 
                    if(*r) r++; 
                    continue;
                } 
                if(*r == '"') break; 
                r++; 
            }
            size_t n = (size_t)(r - start); 
            char *resp = (char*)malloc(n + 1);
            memcpy(resp, start, n); 
            resp[n] = '\0'; 
            
            // Unescape JSON sequences like \n, \t, \r, \\, \"
            char *write_pos = resp;
            char *read_pos = resp;
            while (*read_pos) {
                if (*read_pos == '\\' && *(read_pos + 1)) {
                    read_pos++; // skip the backslash
                    switch (*read_pos) {
                        case 'n': *write_pos++ = '\n'; break;
                        case 't': *write_pos++ = '\t'; break;
                        case 'r': *write_pos++ = '\r'; break;
                        case '\\': *write_pos++ = '\\'; break;
                        case '"': *write_pos++ = '"'; break;
                        default: 
                            // Unknown escape, keep both characters
                            *write_pos++ = '\\';
                            *write_pos++ = *read_pos;
                            break;
                    }
                    read_pos++;
                } else {
                    *write_pos++ = *read_pos++;
                }
            }
            *write_pos = '\0';
            
            free(body); 
            return resp;
        }
    }
    return body;
}

void* webjob_run(void *arg) {
    WebJob *j = (WebJob*)arg;
    j->rc = post_to_n8n(j->payload, &j->reply, &j->err);
    j->finished = 1;
    return NULL;
}
