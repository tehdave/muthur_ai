#ifndef NETWORK_H
#define NETWORK_H

// Network response structure
struct CurlBuf { 
    char *data; 
    size_t len; 
};

// Async job structure
typedef struct {
    char *payload;     // in
    char *reply;       // out
    char *err;         // out
    int   rc;          // out (0 = OK)
    volatile int finished;
} WebJob;

// Function declarations
size_t curl_write_cb(void *ptr, size_t size, size_t nmemb, void *userdata);
const char* endpoint_from_env(void);
int is_ssl_verification_disabled(void);
int post_to_n8n(const char *payload, char **out_reply, char **out_err);
char* maybe_extract_text_field(char *body);
void* webjob_run(void *arg);

#endif // NETWORK_H
