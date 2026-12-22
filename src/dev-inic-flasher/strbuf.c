#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "trace.h"
#include "strbuf.h"

void strbufPrintf(STRBUF *s, const char *fmt, ...)
{
	va_list ap;
	unsigned size, len, avail, n;

	if (s != NULL) {
		size = s->size;
		len = s->len;
		va_start(ap, fmt);
		for (;;) {
			avail = size - len;
			n = vsnprintf(s->data + len, avail, fmt, ap);
			if (n < avail)
				break;
			do {
				size = size ? size * 2 : 64;
				avail = size - len;
			} while (n >= avail);
			s->size = size;
			s->data = realloc(s->data, size);
			if (s->data == NULL)
				TRACE_ERROR("Unable to allocate string buffer");
		}
		s->len = len + n;
		va_end(ap);
	}
}
