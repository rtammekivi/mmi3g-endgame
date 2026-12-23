#ifndef IRC_H
#define IRC_H

#include "CGIrcConfig.h"
#include "CGIrcControlJob.h"
#include "GIrcLogs.h"

extern CGIrcControlJob *ircJob __asm__("d_08074b9c");
extern unsigned short ircSource __asm__("d_08074d28");

CGIrcLogBase *ircLogByType(int type) __asm__("FUN_080480dc");
CGIrcLogBase *ircLogByFileId(int id) __asm__("FUN_08048f78");
CGIrcLogBase *ircLogByFileName(const CHBString &name) __asm__("FUN_08048fe0");
CGIrcLogBase *ircLogAt(int index) __asm__("FUN_08048f48");
void ircRemoveListener(CGIrcLogListener *listener) __asm__("FUN_08048a64");
void notifyBlockedClients(CGIrcClient *client) __asm__("FUN_08043c08");
int ircLogCount() __asm__("FUN_08048f30");
int ircWriteLogs(int type) __asm__("FUN_08048ab4");
unsigned int ircSlogTime() __asm__("FUN_08067978");
int ircRunning() __asm__("FUN_08067948");
int ircExitCode() __asm__("FUN_08067960");
void ircStartThread(int (*run)(void *), void *arg, CGIrcConfig *config) __asm__("FUN_08067c50");
void ircWatchShutdown() __asm__("FUN_08067bc4");
CGIrcConfig *ircReadConfig(int argc, char **argv) __asm__("FUN_08067a34");
void ircSetupLogs(CGIrcConfig *config) __asm__("FUN_08052820");
int ircStartSlogReader(CGIrcConfig *config, int thread) __asm__("FUN_08045e00");
int ircStartUsbSdReader(CGIrcConfig *config, int thread) __asm__("FUN_08045a88");
int ircStartDriveReader(CGIrcConfig *config, int thread) __asm__("FUN_08044bdc");
int ircStart(CGIrcConfig *config, int thread) __asm__("FUN_08044224");

#endif
