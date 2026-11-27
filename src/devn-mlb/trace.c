#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "trace.h"


TRACE *traceInit(unsigned major, unsigned minor, unsigned char channel)
{
	TRACE *t;

	t = malloc(sizeof(*t));
	if (t != NULL) {
		clock_gettime(CLOCK_REALTIME, &t->start);
		t->level = 0;
		t->major = major;
		t->minor = minor;
		t->channel = channel;
	}
	return t;
}

void traceDestroy(TRACE *t)
{
	if (t != NULL)
		free(t);
}

void traceSetLevel(TRACE *t, unsigned level)
{
	if (t != NULL)
		t->level = level;
}

unsigned traceGetLevel(TRACE *t)
{
	if (t == NULL)
		return 0;
	return t->level;
}

void traceSetChannel(TRACE *t, unsigned char channel)
{
	if (t != NULL)
		t->channel = channel;
}

unsigned traceGetTime(TRACE *t)
{
	struct timespec now;

	if (t == NULL)
		return 0;
	clock_gettime(CLOCK_REALTIME, &now);
	return (now.tv_sec - t->start.tv_sec) * 1000 + (unsigned)(now.tv_nsec - t->start.tv_nsec) / 1000000;
}

char *traceGetDataString(const unsigned char *data, unsigned short len, char *buf, unsigned size)
{
	unsigned i, pos;
	char *p;

	if (data == NULL)
		return "";
	if (buf == NULL)
		return "NO STRING";
	p = buf;
	*buf = 0;
	pos = 4;
	for (i = 0; i < len && pos + 3 <= size; i++) {
		pos += 3;
		sprintf(buf, "%02X ", data[i]);
		buf += 3;
	}
	if (i < len)
		memcpy(buf, "...", 4);
	else
		*buf = 0;
	return p;
}

char *traceGetDataStringExt(const unsigned char *data, unsigned short len, char *buf, unsigned size,
	unsigned perline, const char *indent)
{
	char *p;
	unsigned i, pos, col, n;

	if (data == NULL) {
		if (buf != NULL)
			*buf = 0;
		return buf;
	}
	if (buf == NULL)
		return NULL;
	p = buf;
	col = 0;
	n = 0;
	pos = 4;
	*buf = 0;
	if (indent != NULL)
		n = strlen(indent);
	for (i = 0; i < len && pos + 3 <= size; i++) {
		if (col >= perline) {
			if (indent != NULL)
				sprintf(buf, "\n%s", indent);
			else
				*buf = '\n';
			col = 0;
			buf += n + 1;
			pos += n + 1;
		}
		sprintf(buf, "%02X ", data[i]);
		buf += 3;
		pos += 3;
		col++;
	}
	if (i < len)
		memcpy(buf, "...", 4);
	else
		*buf = 0;
	return p;
}
