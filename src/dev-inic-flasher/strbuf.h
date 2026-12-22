#ifndef STRBUF_H
#define STRBUF_H

#include <stdlib.h>

typedef struct {
	char					*data;
	unsigned				size;
	unsigned				len;
} STRBUF;

#define strbufInit(s) \
	do { \
		(s)->data = NULL; \
		(s)->size = 0; \
		(s)->len = 0; \
	} while (0)

#define strbufDestroy(s) \
	do { \
		if ((s)->data != NULL) \
			free((s)->data); \
	} while (0)

void strbufPrintf(STRBUF *s, const char *fmt, ...);

#endif
