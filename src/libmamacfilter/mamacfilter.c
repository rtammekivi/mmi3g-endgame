#include "trace.h"

const char _QNX_info_mamacfilter[256] =
    "NAME=libmamacfilter.so\0"
    "DESCRIPTION=MAMAC filter library\0"
    "DATE=2006/10/31-10:47:37-WEST\0"
    "STATE=Experimental\0"
    "HOST=oekap84h\0"
    "USER=TLink\0"
    "GCC_VERSION=3.4.4\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP10_AGTDK2_06413B";

Trace *TRACE_DEFAULT;

int filterInit(Trace *trace)
{
    TRACE_DEFAULT = trace;
    if (TRACE_DEFAULT->level > 4) {
        if (TRACE_DEFAULT->channel == 0) {
            if (slogf(TRACE_DEFAULT->major | (TRACE_DEFAULT->minor << 20), _SLOG_INFO, "MAMAC filter: loaded") == -1)
                perror("trace: could not write slog event");
        } else {
            printf("%u - %08u: ", TRACE_DEFAULT->minor, traceGetTime(TRACE_DEFAULT));
            printf("MAMAC filter: loaded");
            printf("\n");
        }
    }
    return 1;
}

int filterRcvData(unsigned int size, const unsigned char *data)
{
    int ret = 0;
    unsigned int len;

    if (data != NULL && size > 1) {
        len = (data[0] << 8) | data[1];
        if (len > 12) {
            if ((data[14] & 0xf0) == 0xa0 || (data[14] & 0xf0) == 0xb0 || (data[14] & 0xf0) == 0xe0
                || (data[14] & 0xf0) == 0)
                ret = 1;
        }
    }
    return ret;
}

int filterTraData(unsigned int size, const unsigned char *data)
{
    return 1;
}
