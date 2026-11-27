#ifndef PDI_H
#define PDI_H

#include <stddef.h>

typedef struct PalFile PalFile;

void *StarRec_PAL_memset(void *ptr, int value, unsigned int size);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
void *StarRec_PAL_memmove(void *dst, const void *src, unsigned int size);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
char *StarRec_PAL_strncat(char *dst, const char *src, unsigned int size);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *text);
int StarRec_PAL_sscanf(const char *str, const char *fmt, ...);
PalFile *StarRec_PAL_fopen(const char *name, const char *mode);
int StarRec_PAL_fclose(PalFile *f);
size_t StarRec_PAL_fwrite(const void *buf, size_t size, size_t n, PalFile *f);
void *internStarRec_PAL_malloc(unsigned int size);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
void internStarRec_PAL_free(void *ptr);
void *memcpy(void *dst, const void *src, size_t size);

#endif
