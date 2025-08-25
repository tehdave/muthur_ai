#ifndef SESSION_H
#define SESSION_H

#include "config.h"

// Function declarations
void gen_session_id(char out[SESSION_ID_LENGTH]);
void jappend_escaped(char **buf, size_t *cap, size_t *len, const char *s);
char* build_payload(const char *session, const char *chat, const char *ctx);

#endif // SESSION_H
