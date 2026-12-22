#ifndef MC_LOG_H
#define MC_LOG_H

#include <sys/types.h>

extern unsigned char mc_verbosity __asm__("d_0806004c");
extern unsigned int mc_scope __asm__("d_08060050");
extern int mc_console_fd __asm__("d_08060048");

int mc_timestamp(char *buf, int *len) __asm__("FUN_08045220");
char *mc_feature_text(void) __asm__("FUN_08045280");
void mc_print(unsigned int scope, const char *fmt, ...) __asm__("FUN_08045320");
int mc_console_open(int quiet) __asm__("FUN_08045460");
int mc_log_init(unsigned char verbosity, unsigned int scope) __asm__("FUN_08045580");
unsigned int mc_time_ms(void) __asm__("FUN_08046660");

#define MC_PRINT(...) \
    do { \
        mc_print(__VA_ARGS__); \
    } while (0)

#define MC_DEBUG(level, bit, ...) \
    do { \
        if (mc_verbosity > (level) && (mc_scope & (bit))) \
            mc_print(bit, __VA_ARGS__); \
    } while (0)

#endif
