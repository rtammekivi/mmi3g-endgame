#ifndef ADJINFO_H
#define ADJINFO_H

typedef struct adj_info {
    unsigned start;
    unsigned length;
    unsigned accessMode;
    int error;
} adj_info_t;

extern adj_info_t cachedInfo __asm__("d_0804b730");
extern char cacheEnabled __asm__("d_0804b744");
extern unsigned *cache __asm__("d_0804b748");

int devAdjGetInfo(adj_info_t *info, int useCache) __asm__("FUN_08044ca0");
int adjustCacheRead(int reread) __asm__("FUN_08044e80");

#endif
