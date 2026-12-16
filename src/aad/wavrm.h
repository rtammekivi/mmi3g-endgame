#ifndef AAD_WAVRM_H
#define AAD_WAVRM_H

#include <stddef.h>
#include <stdint.h>

#define WAVRM_PATH "/dev/aad/media.wav"
#define WAVRM_SIZE 2000000000u

int wavrm_start(const char *path, int rate, int voices, unsigned hold_ms, unsigned lead_ms);
void wavrm_put(const uint8_t *p, size_t n);
void wavrm_end(void);
void wavrm_close(void);
void wavrm_detach(void);
void wavrm_clock(int running);
void wavrm_skip(unsigned drop_ms);
void wavrm_flush(int done);
void wavrm_reader(void (*cb)(void));

#endif
