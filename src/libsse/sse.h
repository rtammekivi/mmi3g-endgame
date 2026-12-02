#ifndef SSE_H
#define SSE_H

void *StarRec_PAL_memset(void *dst, int c, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

typedef struct SSE SSE;

int sseGetErrorMessage(SSE *h, char *buf);
int sseCreate(SSE **ph, char *errbuf);

typedef struct {
    char *buf;
    unsigned len;
    unsigned pos;
    unsigned version;
    int err;
    int f14;
    int swap;
} MStream;

typedef struct {
    int magic;
    int f4;
    unsigned version;
    int fc;
    int f10;
    char name[64];
} MStreamHdr;

#endif
