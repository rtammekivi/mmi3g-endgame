#ifndef CNAVTRACESETUP_H
#define CNAVTRACESETUP_H

class CNavTraceChannel {
public:
    void setup(int module, const char *name, int output, int level, int isEnabled, int hasTime, int colour, int flags)
        __asm__("FUN_08e833b0");
    void open() __asm__("FUN_08e8332c");
};

int setNavTraceTarget(int target) __asm__("FUN_08e83ad4");

static inline void setupErrorChannel(CNavTraceChannel &channel, const char *name)
{
    channel.setup(19, name, 1, 2, 1, 0, 0, 0);
    channel.open();
}

static inline void setupWarningChannel(CNavTraceChannel &channel, const char *name)
{
    channel.setup(19, name, 1, 2, 1, 0, 2, 0);
    channel.open();
}

static inline void setupInfoChannel(CNavTraceChannel &channel, const char *name)
{
    channel.setup(19, name, 1, 1, 1, 0, 3, 0);
    channel.open();
}

#endif
