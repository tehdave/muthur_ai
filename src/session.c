#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "session.h"
#include "config.h"

void gen_session_id(char out[SESSION_ID_LENGTH]) {
    const char *env = getenv(ENV_SESSIONID);
    if(env && env[0]) { 
        strncpy(out, env, SESSION_ID_LENGTH - 1); 
        out[SESSION_ID_LENGTH - 1] = '\0'; 
        return; 
    }
    
    FILE *f = fopen(UUID_PROC_PATH, "r");
    if(f) { 
        if(fgets(out, SESSION_ID_LENGTH, f) == NULL) 
            out[0] = '\0'; 
        fclose(f); 
        if(out[0]) return; 
    }
    
    snprintf(out, SESSION_ID_LENGTH, "%08x-%04x-%04x-%04x-%012lx",
             (unsigned)time(NULL), rand() & 0xFFFF, rand() & 0xFFFF, 
             rand() & 0xFFFF, (unsigned long)rand());
}

void jappend_escaped(char **buf, size_t *cap, size_t *len, const char *s) {
    const char *hex = "0123456789abcdef";
    for(const unsigned char *p = (const unsigned char*)s; *p; ++p) {
        char ch[8]; 
        size_t m = 0;
        if(*p == '"' || *p == '\\') { 
            ch[m++] = '\\'; 
            ch[m++] = (char)*p; 
        }
        else if(*p == '\n') { 
            ch[m++] = '\\'; 
            ch[m++] = 'n'; 
        }
        else if(*p == '\r') { 
            ch[m++] = ' '; 
        }
        else if(*p == '\t') { 
            ch[m++] = ' '; 
        }
        else if(*p < 0x20) { 
            ch[m++] = '\\'; ch[m++] = 'u'; ch[m++] = '0'; ch[m++] = '0'; 
            ch[m++] = hex[(*p >> 4) & 0xF]; 
            ch[m++] = hex[*p & 0xF]; 
        }
        else ch[m++] = (char)*p;
        
        if(*len + m + 1 >= *cap) { 
            *cap = (*cap ? *cap * 2 : JSON_INITIAL_CAPACITY); 
            *buf = (char*)realloc(*buf, *cap); 
        }
        memcpy(*buf + *len, ch, m); 
        *len += m; 
        (*buf)[*len] = '\0';
    }
}

char* build_payload(const char *session, const char *chat, const char *ctx) {
    size_t cap = JSON_INITIAL_CAPACITY, len = 0; 
    char *buf = (char*)malloc(cap); 
    if(!buf) return NULL; 
    buf[0] = '\0';
    
    #define APP(s) do { \
        size_t _n = strlen(s); \
        if(len + _n + 1 >= cap) { \
            cap = (cap * 2) + _n + 64; \
            buf = (char*)realloc(buf, cap); \
        } \
        memcpy(buf + len, s, _n); \
        len += _n; \
        buf[len] = '\0'; \
    } while(0)
    
    APP("{\"sessionId\":\""); 
    jappend_escaped(&buf, &cap, &len, session); 
    APP("\",");
    APP("\"chatInput\":\""); 
    jappend_escaped(&buf, &cap, &len, chat); 
    APP("\",");
    APP("\"chat_ctx\":\""); 
    jappend_escaped(&buf, &cap, &len, ctx); 
    APP("\"}");
    
    #undef APP
    return buf;
}
