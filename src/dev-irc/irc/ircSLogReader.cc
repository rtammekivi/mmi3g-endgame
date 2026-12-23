/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringC1ERKS_=0x08068430 _ZN9CHBStringD1Ev=0x08067e04 _ZN17CGIrcFileIOStream4readEPvi=0x08046cbc */
#include <sched.h>

extern const char ircSourceFile[] __asm__("d_0806f548");

#include "GIrcTypes.h"
#include "irc.h"

extern int slogPriority __asm__("d_08074bf4");
extern int slogEventCount __asm__("d_08074bf8");
extern int slogByteCount __asm__("d_08074bfc");
extern CGIrcFileIOStream slogStream __asm__("d_080761c0");

struct CGIrcSlogFilter {
    virtual ~CGIrcSlogFilter();
    virtual int accepts(int minor, int major, int severity);
    virtual int handle(const int *event, int length);
};
CGIrcSlogFilter *ircFindSlogFilter(int minor, int major, int severity) __asm__("FUN_08046f50");
int ircSetupSlogFilters(CHBConfig *config) __asm__("FUN_0804723c");
void ircExit(int code) __asm__("FUN_08067920");

int readSlog(int timeout) __asm__("FUN_08045b9c");
int readSlog(int)
{
    int buffer[1024];
    int received = slogStream.read(buffer, sizeof(buffer));
    if (received > 0) {
        slogByteCount += received;
        int *event = buffer;
        int count = received >> 2;
        while (event < buffer + count) {
            int *data;
            int severity;
            int minor;
            int major;
            int length;
            minor = event[1] & 0xfffff;
            major = event[1] >> 20 & 0xfff;
            severity = event[0] & 7;
            length = (event[0] >> 16 & 0xff) + 3;
            data = event + 3;
            CGIrcSlogFilter *filter = ircFindSlogFilter(minor, major, severity);
            if (!filter) {
                if (ircTraceLevel > 9)
                    ircTrace("slogrdr - ignored %d,%d,%d\n", severity, minor, major);
            } else {
                slogEventCount++;
                filter->handle(data, length);
            }
            event += length;
        }
        if (ircTraceLevel > 9)
            ircTrace("slogrdr - Received %d Bytes\n", received);
    } else if (received < 0)
        ircError("error during read on slog device\n");
    return received;
}

int initSlogReader(CHBConfig *config) __asm__("FUN_08045cd0");
int initSlogReader(CHBConfig *config)
{
    if (config) {
        slogPriority = config->priority();
        if (!ircSetupSlogFilters(config))
            return 0;
        CHBString device = config->value("SLogDevice", CHBString("/dev/slog"));
        if (slogStream.open(device.c_str(), 0, 0))
            return 1;
        ircError("Open on device '%s' failed.\n", device.c_str());
        ircExit(-1);
    }
    return 0;
}

int runSlogReader(void *) __asm__("FUN_08045d94");
int runSlogReader(void *)
{
    int timeout = 0;
    if (slogPriority > 0) {
        struct sched_param param;
        if (sched_getparam(0, &param) == 0) {
            param.sched_priority = slogPriority;
            sched_setparam(0, &param);
        }
    }
    do {
        int received = readSlog(timeout);
        if (received >= 0)
            timeout = 2000;
        else {
            timeout = 0;
            while (0) {
            }
        }
    } while (ircRunning());
}

int ircStartSlogReader(CHBConfig *config, int thread)
{
    if (config && initSlogReader(config)) {
        if (thread)
            ircStartThread(runSlogReader, 0, config);
        else
            runSlogReader(0);
        return 1;
    }
    return 0;
}
