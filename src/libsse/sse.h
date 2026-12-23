#ifndef SSE_H
#define SSE_H

void *StarRec_PAL_memset(void *dst, int c, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);

typedef struct SSE SSE;

typedef struct {
    float re;
    float im;
} Complex;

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

typedef struct {
    char *cur;
    char *end;
    char *base;
    void *f0c;
    char *f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int used;
    int total;
} SseMem;

int mem_alloc(SseMem *m, int size, int count, void **out);
int mem_bytes(SseMem *m, int n, void **out);

#endif
