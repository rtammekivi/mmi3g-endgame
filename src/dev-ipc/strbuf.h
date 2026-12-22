#ifndef STRBUF_H
#define STRBUF_H

typedef struct strbuf {
    char *data;
    unsigned size;
    unsigned len;
} strbuf_t;

void strbufPrintf(strbuf_t *sb, const char *fmt, ...) __asm__("FUN_080422c0");

#endif
