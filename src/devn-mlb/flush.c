#include <stdio.h>
#include <sys/slog.h>
#include "trace.h"

static __attribute__((used)) int mlb_flush(int reg_hdl, void *hdl)
{
	TRACE_LOG(_SLOG_DEBUG1, "devn-mlb: Flush");
	return 1;
}
