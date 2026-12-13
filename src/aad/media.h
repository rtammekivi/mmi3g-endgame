#ifndef AAD_MEDIA_H
#define AAD_MEDIA_H

#include <stddef.h>
#include <stdint.h>

typedef void (*media_line_fn)(void *ctx, const char *line);

void media_decode(int channel, int id, const uint8_t *p, size_t n, media_line_fn out, void *ctx);
int media_parse_request(const char *line, int *action, int *start, char *path, size_t cap);

#endif
