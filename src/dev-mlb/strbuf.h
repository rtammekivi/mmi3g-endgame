#ifndef STRBUF_H
#define STRBUF_H

#include <stdlib.h>

typedef struct {
	char					*data;
	unsigned				size;
	unsigned				len;
} STRBUF;

static inline void strbufInit(STRBUF *s)
{
	s->data = NULL;
	s->size = 0;
	s->len = 0;
}

static inline void strbufDestroy(STRBUF *s)
{
	if (s->data != NULL)
		free(s->data);
}

void strbufPrintf(STRBUF *s, const char *fmt, ...);

#endif
