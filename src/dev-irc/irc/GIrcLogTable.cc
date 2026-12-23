/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08067e04 _ZN17CGIrcFileIOStreamC1Ev=0x080466b0 _ZN17CGIrcFileIOStreamD1Ev=0x080466d8 _ZN17CGIrcFileIOStream4readEPvi=0x08046cbc _ZN17CGIrcFileIOStream5writeEPKvi=0x08046d60 _ZN9E08047e74C1Ev=0x08047e74 _ZN9E08047e74D1Ev=0x08047ec4 _ZN9E08047e74aSERKS_=0x080623f8 _ZN15CGIrcRingBufferI9E08047e74E8previousEPS0_=0x08049cb8 _ZN8CGIrcLogI9E08047e74E3addERKS0_=0x0804915c */
#include <errno.h>

extern const char ircSourceFile[] __asm__("s_08070534");

#include "GIrcLogEntries.h"
#include "GIrcTypes.h"
#include "irc.h"

extern template class CGIrcRingBuffer<E08047e74>;
extern template class CGIrcLog<E08047e74>;

extern CGIrcLogBase **ircLogs __asm__("d_08074d34");
extern int ircLogsCount __asm__("d_08074d3c");
extern CHBMutex ircLogsMutex __asm__("d_080761e4");
extern unsigned long long ircTriggered __asm__("d_08074d2c");
extern unsigned char ircTriggerState __asm__("d_08074d2a");

CGIrcLogBase *ircLogByType(int type)
{
    if (ircLogs) {
        for (int i = 0; i < ircLogsCount; i++) {
            CGIrcLogBase *log = ircLogs[i];
            if (log && log->id() == type)
                return log;
        }
        return 0;
    } else if (ircTraceLevel > 3)
        ircTrace("getLogByType: gpLogs == 0");
    return 0;
}

void ircRemoveListener(CGIrcLogListener *listener) __asm__("FUN_08048a64");
void ircRemoveListener(CGIrcLogListener *listener)
{
    for (int i = 0; i < ircLogsCount; i++) {
        if (ircLogs[i])
            ircLogs[i]->removeListener(listener);
    }
}

int ircWriteLogs(int type)
{
    if (ircTraceLevel > 3)
        ircTrace("-> writeLogs %#x\n", type);
    int status = 0;
    ircLogsMutex.lock();
    for (int i = 0; i < ircLogsCount; i++) {
        CGIrcLogBase *log = ircLogs[i];
        if (log && (type == log->type() || type == 0xfff) && log->changed() && !log->store(0))
            status = EIO;
    }
    ircLogsMutex.unlock();
    if (ircTraceLevel > 3)
        ircTrace("<- writeLogs status %d\n", status);
    return status;
}

int ircCopyLogFiles(int type, int from, int to) __asm__("FUN_08048c70");
int ircCopyLogFiles(int type, int from, int to)
{
    if (ircTraceLevel > 3)
        ircTrace("copyLogFiles %#x, inst %d to %d\n", type, from, to);
    int status = 0;
    ircLogsMutex.lock();
    if (from != to) {
        for (int i = 0; status == 0 && i < ircLogsCount; i++) {
            CGIrcLogBase *log = ircLogs[i];
            if (log && (type == log->type() || type == 0xfff)) {
                CHBString sourceName = log->fileName(from);
                CHBString targetName = log->fileName(to);
                if (targetName == sourceName)
                    status = EIO;
                else {
                    CGIrcFileIOStream source;
                    CGIrcFileIOStream target;
                    if (!source.exists(sourceName.c_str())) {
                        if (ircTraceLevel > 3)
                            ircTrace("copyLogFiles: source %s does not exist\n", sourceName.c_str());
                        target.remove(targetName.c_str());
                    } else if (!source.open(sourceName.c_str(), CGIrcFileIOStream::Read, 0)) {
                        if (ircTraceLevel > 0)
                            ircError("copyLogFiles: OpenError %d on %s\n", errno, sourceName.c_str());
                    } else {
                        if (!target.open(targetName.c_str(), CGIrcFileIOStream::Write, 0)) {
                            status = EIO;
                            if (ircTraceLevel > 0)
                                ircError("copyLogFiles: OpenError %d on %s\n", errno, targetName.c_str());
                            source.close();
                        } else {
                            char *buffer = new char[2048];
                            if (buffer) {
                                int n;
                                do {
                                    n = source.read(buffer, 2048);
                                    if (n > 0) {
                                        if (n != target.write(buffer, n))
                                            status = EIO;
                                    } else if (n < 0) {
                                        if (ircTraceLevel > 0)
                                            ircError("copyLogFiles: readError %d on %s\n", errno,
                                                     sourceName.c_str());
                                        status = 1;
                                    }
                                } while ((status == 0 && n > 0) != 0);
                                delete[] buffer;
                            } else {
                                if (ircTraceLevel > 0)
                                    ircError("copyLogFiles: Out of memory\n");
                                status = EIO;
                            }
                            source.close();
                            target.close();
                        }
                    }
                }
            }
        }
    } else
        status = EIO;
    ircLogsMutex.unlock();
    return status;
}

CGIrcLogBase *ircLogAt(int index)
{
    if (index >= 0 && ircLogsCount > index)
        return ircLogs[index];
    return 0;
}

CGIrcLogBase *ircLogByFileId(int id)
{
    if (ircLogs) {
        for (int i = 0; i < ircLogsCount; i++) {
            CGIrcLogBase *log = ircLogs[i];
            if (log && log->type() == id)
                return log;
        }
        return 0;
    } else if (ircTraceLevel > 3)
        ircTrace("getLogByFunctionID: gpLogs == 0");
    return 0;
}

CGIrcLogBase *ircLogByFileName(const CHBString &name)
{
    if (ircLogs) {
        for (int i = 0; i < ircLogsCount; i++) {
            if (ircLogs[i] && ircLogs[i]->name() == name)
                return ircLogs[i];
        }
    } else if (ircTraceLevel > 3)
        ircTrace("getLogByFunctionID: gpLogs == 0");
    return 0;
}

int ircTriggerPriority(int trigger) __asm__("FUN_08049078");
int ircTriggerPriority(int trigger)
{
    int priority = 2;
    switch (trigger) {
    case 63:
        priority = 4;
        break;
    case 62:
        priority = 3;
        break;
    case 61:
        priority = 3;
        break;
    }
    return priority;
}

int ircInitLogs(int type) __asm__("FUN_08049d4c");
int ircInitLogs(int type)
{
    if (ircTraceLevel > 3)
        ircTrace("initLogs %#x\n", type);
    int status = 0;
    ircLogsMutex.lock();
    for (int i = 0; i < ircLogsCount; i++) {
        CGIrcLogBase *log = ircLogs[i];
        if (log) {
            if (log->id() == 0x200) {
                if (type == 0xfff) {
                    if (ircTraceLevel > 3)
                        ircTrace("Init Log %s\n", log->name().c_str());
                    CGIrcLog<E08047e74> *exits = (CGIrcLog<E08047e74> *)log;
                    E08047e74 entry;
                    E08047e74 *last = exits->m_buffer.previous(0);
                    if (last)
                        entry = *last;
                    log->reset();
                    if (!log->store(0))
                        status = EIO;
                    if (last)
                        exits->add(entry);
                }
            } else if (type == log->type() || type == 0xfff) {
                if (ircTraceLevel > 3)
                    ircTrace("Init Log %s\n", log->name().c_str());
                log->reset();
                if (!log->store(0))
                    status = EIO;
            }
        }
    }
    if ((type == 0xfff || type == 0x421) != 0) {
        ircTriggered = 0;
        ircTriggerState = 0;
    }
    ircLogsMutex.unlock();
    return status;
}

int CGIrcLogBase::store(int index)
{
    int ok = 0;
    CHBString file = fileName(index);
    if (!file.isEmpty()) {
        if (ircTraceLevel > 3)
            ircTrace("#file '%s':\n", file.c_str());
        CGIrcFileIOStream stream;
        if (isEmpty()) {
            if (changed())
                stream.remove(file.c_str());
            ok = 1;
        } else {
            if (stream.open(file.c_str(), CGIrcFileIOStream::Write, 0)) {
                if (ircTraceLevel > 3)
                    ircTrace("    open! writing...\n");
                int size = write((CGIrcStream &)stream);
                if (ircTraceLevel > 3)
                    ircTrace("    written %d bytes.\n", size);
                ok = 1;
                clearChanged();
            } else if (ircTraceLevel > 0)
                ircError("  failed to open file %s\n", file.c_str());
            stream.close();
            if (ircTraceLevel > 3)
                ircTrace("    closed!\n");
        }
    }
    return ok;
}
