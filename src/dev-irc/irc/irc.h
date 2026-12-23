#ifndef IRC_H
#define IRC_H

#include "GIrcLogs.h"

class CHBConfig {
public:
    int value(const char *name, int fallback) __asm__("FUN_08067348");
    void section(const char *name) __asm__("FUN_08066d80");
    void missing(const char *name) __asm__("FUN_080672c4");
    int priority() __asm__("FUN_080674ec");
    const CHBString &value(const char *name, const CHBString &fallback) __asm__("FUN_08067520");
    const CHBString &value(const CHBString &name, const CHBString &fallback) __asm__("FUN_0806754c");
};

struct CGIrcClient {
    int m_readSize;
    int m_readOffset;
    unsigned int m_available;
    char *m_readBuffer;
    int m_error;
    unsigned int m_commandSize;
    unsigned int m_commandOffset;
    char *m_commandBuffer;
};

class CGIrcJob {
public:
    CGIrcJob() __asm__("FUN_08065d3c");
    virtual void unused();
    virtual ~CGIrcJob();
    int execute(CGIrcClient *client) __asm__("FUN_08066a3c");
    void trigger() __asm__("FUN_08066068");

    char m_4[36];
    int m_active;
    int m_44;
    int m_pending;

    int idle() const { return !m_active && !m_pending; }
};

extern CGIrcJob *ircJob __asm__("d_08074b9c");
extern unsigned short ircSource __asm__("d_08074d28");

CGIrcLogBase *ircLogByType(int type) __asm__("FUN_080480dc");
CGIrcLogBase *ircLogByFileId(int id) __asm__("FUN_08048f78");
CGIrcLogBase *ircLogByFileName(const CHBString &name) __asm__("FUN_08048fe0");
CGIrcLogBase *ircLogAt(int index) __asm__("FUN_08048f48");
int ircLogCount() __asm__("FUN_08048f30");
int ircWriteLogs(int type) __asm__("FUN_08048ab4");
unsigned int ircSlogTime() __asm__("FUN_08067978");
int ircRunning() __asm__("FUN_08067948");
int ircExitCode() __asm__("FUN_08067960");
void ircStartThread(int (*run)(void *), void *arg, CHBConfig *config) __asm__("FUN_08067c50");
void ircWatchShutdown() __asm__("FUN_08067bc4");
CHBConfig *ircReadConfig(int argc, char **argv) __asm__("FUN_08067a34");
void ircSetupLogs(CHBConfig *config) __asm__("FUN_08052820");
int ircStartSlogReader(CHBConfig *config, int thread) __asm__("FUN_08045e00");
int ircStartUsbSdReader(CHBConfig *config, int thread) __asm__("FUN_08045a88");
int ircStartDriveReader(CHBConfig *config, int thread) __asm__("FUN_08044bdc");
int ircStart(CHBConfig *config, int thread) __asm__("FUN_08044224");

#endif
