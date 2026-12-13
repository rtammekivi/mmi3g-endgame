#ifndef AAD_FEEDRM_H
#define AAD_FEEDRM_H

#include <stddef.h>
#include <stdint.h>

#define FEED_PATH "/dev/aad/video.264"
#define FEED_SIZE (1LL << 40)
#define FEED_RING (4 * 1024 * 1024)

int feedrm_start(const char *path, long long size, unsigned pad_ms);
void feedrm_put(const uint8_t *p, size_t n);
void feedrm_reset(void);
void feedrm_stop(void);
int feedrm_ready(void);
int feedrm_want_idr(void);

#endif
