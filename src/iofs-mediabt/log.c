#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/slog.h>
#include "mediabt.h"

void wms_log(void *handle, int level, const char *func, int line, const char *fmt, ...)
{
	struct mediabt_dev *dev = handle;
	va_list ap;
	char buf[0x1000];
	int err;
	const char *type;
	int n;

	type = 0;
	err = errno;
	if (dev == 0) {
		va_start(ap, fmt);
		vsnprintf(buf, sizeof buf, fmt, ap);
		va_end(ap);
		slogf(0x32000003, level, "AVRCP:%s(%d): %s", func, line, buf);
	} else {
		if ((unsigned short)dev->bt->verbose >= level) {
			va_start(ap, fmt);
			vsnprintf(buf, sizeof buf, fmt, ap);
			va_end(ap);
			slogf(0x32000003, level, "AVRCP:%s(%d): %s", func, line, buf);
		}
		if (level <= 2)
			type = "ERRO";
		else if (level <= 5 || (unsigned short)dev->bt->verbose >= level)
			type = "INFO";
		if (type != 0) {
			n = snprintf(buf, sizeof buf, "CTRL %s %s MSG='%s(%d) ", type, "IOFSMediaBT", func, line);
			if (n >= 0) {
				va_start(ap, fmt);
				vsnprintf(buf + n, sizeof buf - n, fmt, ap);
				va_end(ap);
				n = strlen(buf);
				if (n + 3 <= sizeof buf) {
					buf[n] = '\'';
					buf[n + 1] = ';';
					buf[n + 2] = 0;
					send_Msg(buf);
				}
			}
		}
	}
	errno = err;
}
