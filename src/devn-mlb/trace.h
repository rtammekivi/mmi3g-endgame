#ifndef TRACE_H
#define TRACE_H

#include <time.h>

typedef struct {
	struct timespec			start;
	unsigned				level;
	unsigned				major;
	unsigned				minor;
	unsigned char			channel;
} TRACE;

extern TRACE *TRACE_DEFAULT;


#define TRACE_LOG(sev, fmt, ...) do { \
	if (TRACE_DEFAULT->level >= (sev)) { \
		if (!TRACE_DEFAULT->channel) { \
			if (slogf(_SLOG_SETCODE(TRACE_DEFAULT->major, TRACE_DEFAULT->minor), (sev), fmt, ##__VA_ARGS__) == -1) \
				perror("trace: could not write slog event"); \
		} else { \
			printf("%u - %08u: ", TRACE_DEFAULT->minor, traceGetTime(TRACE_DEFAULT)); \
			printf(fmt, ##__VA_ARGS__); \
			printf("\n"); \
		} \
	} \
} while (0)

TRACE *traceInit(unsigned major, unsigned minor, unsigned char channel);
void traceDestroy(TRACE *t);
void traceSetLevel(TRACE *t, unsigned level);
unsigned traceGetLevel(TRACE *t);
void traceSetChannel(TRACE *t, unsigned char channel);
unsigned traceGetTime(TRACE *t);
char *traceGetDataString(const unsigned char *data, unsigned short len, char *buf, unsigned size);
char *traceGetDataStringExt(const unsigned char *data, unsigned short len, char *buf, unsigned size,
	unsigned perline, const char *indent);

#endif
