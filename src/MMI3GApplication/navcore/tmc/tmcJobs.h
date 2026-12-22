#ifndef TMCJOBS_H
#define TMCJOBS_H

typedef struct TmcTraceChannel TmcTraceChannel;

extern TmcTraceChannel tmcTraceDebug __asm__("d_09c90930");
extern TmcTraceChannel tmcTraceInfo __asm__("d_09c90940");
extern TmcTraceChannel tmcTraceCommand __asm__("d_09c90950");
extern TmcTraceChannel tmcTraceEvent __asm__("d_09c90960");
extern TmcTraceChannel tmcTraceWarning __asm__("d_09c90970");
extern TmcTraceChannel tmcTraceError __asm__("d_09c90980");
extern TmcTraceChannel tmcTraceRoute __asm__("d_09c90990");

void tmcTrace(TmcTraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int tmcTraceEnabled(TmcTraceChannel *channel) __asm__("FUN_08e8319c");
int tmcFormat(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int tmcFormatArguments(char *text, int size, const char *format, __builtin_va_list arguments) __asm__("FUN_08e857c8");
long tmcTime() __asm__("FUN_08e882c4");

#ifdef __cplusplus
extern "C" {
#endif
void *memset(void *data, int value, unsigned size);
void *memcpy(void *data, const void *source, unsigned size);
unsigned strlen(const char *text);
char *strcpy(char *text, const char *source);
char *strchr(const char *text, int character);
int strncmp(const char *text, const char *other, unsigned size);
#ifdef __cplusplus
}
#endif

typedef struct TmcPort {
    int m_state[2];
    int (*m_send)(int result, int code);
} TmcPort;

typedef struct TmcJobQueue {
    int m_send;
    TmcPort *m_receive;
    unsigned m_overhead;
} TmcJobQueue;

typedef struct TmcJob {
    int m_request;
    int m_type;
} TmcJob;

typedef struct TmcErrorJob {
    int m_request;
    int m_type;
    int m_error;
    int m_failedType;
    char m_text[256];
    int m_data[3];
} TmcErrorJob;

typedef struct TmcValueJob {
    int m_request;
    int m_type;
    int m_value;
    int m_data[68];
} TmcValueJob;

enum { TMC_JOB_ERROR = -1 };

int sendJob(TmcJobQueue *queue, const void *job, unsigned size, int verbose) __asm__("FUN_0825f024");
void sendError(TmcJobQueue *queue, int request, int type, int error, const char *format, ...) __asm__("FUN_0825f1dc");
const char *jobName(int type) __asm__("FUN_0825ecb4");

#endif
