#ifndef STRBUF_H
#define STRBUF_H

typedef struct {
	char					*data;
	unsigned				size;
	unsigned				len;
} STRBUF;

void strbufPrintf(STRBUF *s, const char *fmt, ...);

#endif
