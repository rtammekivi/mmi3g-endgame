#include "jni.h"

#define _NTO_TRACE_INSERTUSRSTREVENT ((0x00000003 << 28) | 32)
#define _SLOG_SETCODE(ma, mi) (((ma) << 20) | (mi))
#define _SLOG_ERROR 2
#define JPROF_SLOG_CODE _SLOG_SETCODE(2, 10011)
#define JPROF_TRACE_EVENT 500
#define errno (*__get_errno_ptr())

int TraceEvent(int code, ...);
int slogf(int code, int severity, const char *fmt, ...);
int *__get_errno_ptr(void) __attribute__((__const__));

void Java_de_audi_tghu_tools_profiling_NativeProfAdapter_createKernelUserEvent(JNIEnv *env, jclass cls, jstring event)
{
	const char *str;

	str = (*env)->GetStringUTFChars(env, event, 0);
	if (TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, JPROF_TRACE_EVENT, str) < 0)
		slogf(JPROF_SLOG_CODE, _SLOG_ERROR, "jprof: can't trace, errno = %d", errno);
	(*env)->ReleaseStringUTFChars(env, event, str);
}
