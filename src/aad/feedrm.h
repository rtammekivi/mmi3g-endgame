#ifndef AAD_FEEDRM_H
#define AAD_FEEDRM_H

#include <stddef.h>
#include <stdint.h>

#define FEED_PATH "/dev/aad/video.264"
#define FEED_SIZE 2000000000LL
#define FEED_RING (4 * 1024 * 1024)

int feedrm_start(const char *path, long long size, unsigned pad_ms);
void feedrm_put(const uint8_t *p, size_t n);
void feedrm_reset(void);
void feedrm_stop(void);
void feedrm_release(void);
void feedrm_close(void);
void feedrm_detach(void);
int feedrm_ready(void);
int feedrm_want_idr(void);
int feedrm_take_lost(void);
unsigned feedrm_lag(void);
unsigned feedrm_undecoded(unsigned behind, unsigned *unread, unsigned *age_ms);
void feedrm_set_jump(unsigned ms);
void feedrm_set_wake(void (*fn)(void));

#endif
