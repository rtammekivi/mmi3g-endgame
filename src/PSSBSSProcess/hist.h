#include "btos.h"

struct hist_entry {
    char addr[18];
    char service[32];
};

extern struct hist_entry hist_entries[320] __asm__("d_083bcc74");
extern unsigned hist_entryCount __asm__("d_083b6e84");

void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
