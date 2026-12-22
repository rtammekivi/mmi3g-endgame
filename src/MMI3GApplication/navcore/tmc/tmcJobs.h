#ifndef TMCJOBS_H
#define TMCJOBS_H

struct TmcTraceChannel;

extern TmcTraceChannel tmcTraceDebug __asm__("d_09c90930");
extern TmcTraceChannel tmcTraceInfo __asm__("d_09c90940");
extern TmcTraceChannel tmcTraceCommand __asm__("d_09c90950");
extern TmcTraceChannel tmcTraceWarning __asm__("d_09c90970");
extern TmcTraceChannel tmcTraceError __asm__("d_09c90980");

void tmcTrace(TmcTraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int tmcTraceEnabled(TmcTraceChannel *channel) __asm__("FUN_08e8319c");
int tmcFormat(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int tmcFormatArguments(char *text, int size, const char *format, __builtin_va_list arguments) __asm__("FUN_08e857c8");
long tmcTime() __asm__("FUN_08e882c4");

extern "C" {
void *memset(void *data, int value, unsigned size) throw();
void *memcpy(void *data, const void *source, unsigned size) throw();
unsigned strlen(const char *text) throw();
char *strcpy(char *text, const char *source) throw();
char *strchr(const char *text, int character) throw();
int strncmp(const char *text, const char *other, unsigned size) throw();
}

struct TmcPort {
    int m_state[2];
    int (*m_send)(int result, int code);
};

struct TmcJobQueue {
    int m_send;
    TmcPort *m_receive;
    unsigned m_overhead;
};

struct TmcJob {
    int m_request;
    int m_type;
};

struct TmcErrorJob : TmcJob {
    int m_error;
    int m_failedType;
    char m_text[256];
    int m_data[3];
};

struct TmcValueJob : TmcJob {
    int m_value;
    int m_data[68];
};

struct TmcTextJob : TmcJob {
    char m_text[256];
    int m_data[5];
};

struct TmcLocationJob : TmcJob {
    int m_remaining;
    int m_messageId;
    int m_kind;
    int m_index;
    int m_part;
    char m_text[256];
};

struct TmcPosition {
    int m_x;
    int m_y;
};

struct TmcPositionJob : TmcJob {
    int m_messageId;
    int m_reserved;
    int m_count;
    TmcPosition m_positions[33];
};

struct TmcAffectedLocation {
    short m_location;
    short m_flags;
};

struct TmcAffectedLocations {
    int m_messageId;
    int m_reserved;
    int m_count;
    TmcAffectedLocation m_entries[32];
};

struct TmcAffectedLocationsJob : TmcJob {
    TmcAffectedLocations m_affected;
    int m_data[34];
};

enum { TMC_JOB_ERROR = -1 };

int sendJob(TmcJobQueue *queue, const TmcJob *job, unsigned size, int verbose) __asm__("FUN_0825f024");
void sendError(TmcJobQueue *queue, int request, int type, int error, const char *format, ...) __asm__("FUN_0825f1dc");
const char *jobName(int type) __asm__("FUN_0825ecb4");

#endif
