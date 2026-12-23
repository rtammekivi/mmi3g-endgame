/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _Znwj=0x0806a470 _Znaj=0x0806a498 _ZN9CHBStringC1EPKc=0x08068150 _ZN9CHBStringD1Ev=0x08067e04 _ZN17CGIrcFileIOStreamC1Ev=0x080466b0 _ZN17CGIrcFileIOStreamD1Ev=0x080466d8 _ZN15CGIrcRingBufferI9E08046e78E4nextEPS0_=0x0804df78 _ZN15CGIrcRingBufferI9E08047e74E8previousEPS0_=0x08049cb8 _ZN15CGIrcRingBufferI9E08048444E8previousEPS0_=0x0804e008 _ZN8CGIrcLogI9E080481d4EC1EtRK9CHBStringiS4_h=0x0804a044 _ZN8CGIrcLogI9E08051b08EC1EtRK9CHBStringiS4_h=0x08051c58 _ZN8CGIrcLogI9E0804814cEC1EtRK9CHBStringiS4_h=0x0804a244 _ZN8CGIrcLogI9E08048184EC1EtRK9CHBStringiS4_h=0x0804a40c _ZN8CGIrcLogI9E080482ccEC1EtRK9CHBStringiS4_h=0x0804a5d4 _ZN8CGIrcLogI9E08048364EC1EtRK9CHBStringiS4_h=0x0804a79c _ZN8CGIrcLogI9E08048274EC1EtRK9CHBStringiS4_h=0x0804a964 _ZN8CGIrcLogI9E08043d44EC1EtRK9CHBStringiS4_h=0x0804ab2c _ZN8CGIrcLogI9E0804801cEC1EtRK9CHBStringiS4_h=0x0804acf4 _ZN8CGIrcLogI9E0804823cEC1EtRK9CHBStringiS4_h=0x0804aebc _ZN8CGIrcLogI9E08047e74EC1EtRK9CHBStringiS4_h=0x0804b084 _ZN8CGIrcLogI9E08047ef4EC1EtRK9CHBStringiS4_h=0x0804b24c _ZN8CGIrcLogI9E08046e1cEC1EtRK9CHBStringiS4_h=0x0804b414 _ZN8CGIrcLogI9E080483d4EC1EtRK9CHBStringiS4_h=0x0804b5dc _ZN8CGIrcLogI9E08046eb0EC1EtRK9CHBStringiS4_h=0x0804b7a4 _ZN8CGIrcLogI9E08051cbcEC1EtRK9CHBStringiS4_h=0x08051e0c _ZN8CGIrcLogI9E0804840cEC1EtRK9CHBStringiS4_h=0x0804b9a4 _ZN8CGIrcLogI9E08048444EC1EtRK9CHBStringiS4_h=0x0804bb6c _ZN8CGIrcLogI9E080484a8EC1EtRK9CHBStringiS4_h=0x0804bd34 _ZN8CGIrcLogI9E080484e0EC1EtRK9CHBStringiS4_h=0x0804befc _ZN8CGIrcLogI9E08048530EC1EtRK9CHBStringiS4_h=0x0804c0c4 _ZN8CGIrcLogI9E08048580EC1EtRK9CHBStringiS4_h=0x0804c290 _ZN8CGIrcLogI9E08044d6cEC1EtRK9CHBStringiS4_h=0x0804c458 _ZN8CGIrcLogI9E08044da4EC1EtRK9CHBStringiS4_h=0x0804c620 _ZN8CGIrcLogI9E08048660EC1EtRK9CHBStringiS4_h=0x0804c7e8 _ZN8CGIrcLogI9E08046e78EC1EtRK9CHBStringiS4_h=0x0804c9b0 _ZN8CGIrcLogI9E080486bcEC1EtRK9CHBStringiS4_h=0x0804cb78 _ZN8CGIrcLogI9E080487a8EC1EtRK9CHBStringiS4_h=0x0804cd40 _ZN8CGIrcLogI9E080486f4EC1EtRK9CHBStringiS4_h=0x0804cf08 _ZN8CGIrcLogI9E08048744EC1EtRK9CHBStringiS4_h=0x0804d0d0 _ZN8CGIrcLogI9E0804883cEC1EtRK9CHBStringiS4_h=0x0804d298 _ZN8CGIrcLogI9E08048bb0EC1EtRK9CHBStringiS4_h=0x0804d460 _ZN8CGIrcLogI9E080488d8EC1EtRK9CHBStringiS4_h=0x0804d628 _ZN8CGIrcLogI9E08048910EC1EtRK9CHBStringiS4_h=0x0804d7f0 _ZN8CGIrcLogI9E0804896cEC1EtRK9CHBStringiS4_h=0x0804d9bc _ZN8CGIrcLogI9E080489f4EC1EtRK9CHBStringiS4_h=0x0804db84 _ZN8CGIrcLogI9E08048a2cEC1EtRK9CHBStringiS4_h=0x0804dd4c _ZN8CGIrcLogI9E080445ccEC1EtRK9CHBStringiS4_h=0x0804df14 */
#include <strings.h>

extern const char ircSourceFile[] __asm__("s_08070534");

#include "GIrcLogEntries.h"
#include "GIrcLogEntryFields.h"
#include "GIrcTypes.h"
#include "irc.h"

extern template class CGIrcRingBuffer<E08046e78>;
extern template class CGIrcLog<E08046e78>;
extern template class CGIrcRingBuffer<E08047e74>;
extern template class CGIrcLog<E08047e74>;
extern template class CGIrcRingBuffer<E08048444>;
extern template class CGIrcLog<E08048444>;
extern template class CGIrcLog<E080481d4>;
extern template class CGIrcLog<E08051b08>;
extern template class CGIrcLog<E0804814c>;
extern template class CGIrcLog<E08048184>;
extern template class CGIrcLog<E080482cc>;
extern template class CGIrcLog<E08048364>;
extern template class CGIrcLog<E08048274>;
extern template class CGIrcLog<E08043d44>;
extern template class CGIrcLog<E0804801c>;
extern template class CGIrcLog<E0804823c>;
extern template class CGIrcLog<E08047ef4>;
extern template class CGIrcLog<E08046e1c>;
extern template class CGIrcLog<E080483d4>;
extern template class CGIrcLog<E08046eb0>;
extern template class CGIrcLog<E08051cbc>;
extern template class CGIrcLog<E0804840c>;
extern template class CGIrcLog<E080484a8>;
extern template class CGIrcLog<E080484e0>;
extern template class CGIrcLog<E08048530>;
extern template class CGIrcLog<E08048580>;
extern template class CGIrcLog<E08044d6c>;
extern template class CGIrcLog<E08044da4>;
extern template class CGIrcLog<E08048660>;
extern template class CGIrcLog<E080486bc>;
extern template class CGIrcLog<E080487a8>;
extern template class CGIrcLog<E080486f4>;
extern template class CGIrcLog<E08048744>;
extern template class CGIrcLog<E0804883c>;
extern template class CGIrcLog<E08048bb0>;
extern template class CGIrcLog<E080488d8>;
extern template class CGIrcLog<E08048910>;
extern template class CGIrcLog<E0804896c>;
extern template class CGIrcLog<E080489f4>;
extern template class CGIrcLog<E08048a2c>;
extern template class CGIrcLog<E080445cc>;

extern CGIrcLogBase **ircLogs __asm__("d_08074d34");
extern int ircLogsCount __asm__("d_08074d3c");
extern unsigned char ircBackupCount __asm__("d_08074d38");
extern int ircTelDropCount __asm__("d_08074d24");
extern unsigned long long ircTriggered __asm__("d_08074d2c");
extern unsigned char ircTriggerState __asm__("d_08074d2a");
extern CHBMutex ircTriggerMutex __asm__("d_080761ec");

void ircExit(int code) __asm__("FUN_08067920");
unsigned int ircTriggerPriority(int trigger) __asm__("FUN_08049078");
CGIrcLogBase *ircCreateLog(const CHBString &type, const CHBString &name, int size, unsigned short id,
                           const CHBString &fileName) __asm__("FUN_08051e70");

CGIrcLogBase *ircCreateLog(const CHBString &type, const CHBString &name, int size, unsigned short id,
                           const CHBString &fileName)
{
    CGIrcLogBase *log = 0;
    const char *typeName = type.c_str();
    if (stricmp(typeName, "Audio") == 0)
        log = new CGIrcLog<E080481d4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Audio_RU") == 0)
        log = new CGIrcLog<E08051b08>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "OnOff") == 0)
        log = new CGIrcLog<E0804814c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "OnOff_RU") == 0)
        log = new CGIrcLog<E08048184>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Misc") == 0)
        log = new CGIrcLog<E080482cc>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Misc_RU") == 0)
        log = new CGIrcLog<E08048364>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Panel") == 0)
        log = new CGIrcLog<E08048274>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Memory") == 0)
        log = new CGIrcLog<E08043d44>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Memory_RU") == 0)
        log = new CGIrcLog<E0804801c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "KeyBoard") == 0)
        log = new CGIrcLog<E0804823c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Timer") == 0)
        log = new CGIrcLog<E08047e74>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Timer_RU") == 0)
        log = new CGIrcLog<E08047ef4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "WatchDog") == 0)
        log = new CGIrcLog<E08046e1c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "WatchDog_RU") == 0)
        log = new CGIrcLog<E080483d4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Exception") == 0)
        log = new CGIrcLog<E08046eb0>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Exception_RU") == 0)
        log = new CGIrcLog<E08051cbc>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TELFIX") == 0)
        log = new CGIrcLog<E0804840c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TEL") == 0)
        log = new CGIrcLog<E08048444>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "BTFIX") == 0)
        log = new CGIrcLog<E080484a8>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "GEPB") == 0)
        log = new CGIrcLog<E080484e0>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TELEXC") == 0)
        log = new CGIrcLog<E08048530>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "BTDEV") == 0)
        log = new CGIrcLog<E08048580>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "USB") == 0)
        log = new CGIrcLog<E08044d6c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "SD") == 0)
        log = new CGIrcLog<E08044da4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "MEDIA") == 0)
        log = new CGIrcLog<E08048660>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TRIGG") == 0)
        log = new CGIrcLog<E08046e78>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TU_HW") == 0)
        log = new CGIrcLog<E080486bc>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TELHFPLOG") == 0)
        log = new CGIrcLog<E080487a8>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TUNIRQ") == 0)
        log = new CGIrcLog<E080486f4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "TELEXI") == 0)
        log = new CGIrcLog<E08048744>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "Diagnosis") == 0)
        log = new CGIrcLog<E0804883c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "MOST") == 0)
        log = new CGIrcLog<E08048bb0>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "MAPINFO") == 0)
        log = new CGIrcLog<E080488d8>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "SDS") == 0)
        log = new CGIrcLog<E08048910>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "NAV") == 0)
        log = new CGIrcLog<E0804896c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "ENV") == 0)
        log = new CGIrcLog<E080489f4>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "SETTINGS") == 0)
        log = new CGIrcLog<E08048a2c>(id, name, size, fileName, ircBackupCount);
    else if (stricmp(typeName, "DRIVE") == 0)
        log = new CGIrcLog<E080445cc>(id, name, size, fileName, ircBackupCount);
    else if (ircTraceLevel > 0)
        ircError("Unknown log type '%s'\n", typeName);
    return log;
}

void ircSetupLogs(CGIrcConfig *config)
{
    if (config) {
        CHBString typeKey;
        CHBString nameKey;
        CHBString sizeKey;
        CHBString pathKey;
        CHBString unusedKey;
        CHBString functionKey;
        CHBString type;
        CHBString name;
        CHBString path;
        CHBString unused;
        CGIrcFileIOStream file;
        ircLogsCount = config->value("LogCount", 0);
        ircBackupCount = config->value("LogBackupCount", 1);
        if (!ircBackupCount)
            config->missing("LogBackupCount");
        if (ircLogsCount <= 0) {
            config->missing("LogCount");
            ircExit(-1);
        } else {
            ircLogs = new CGIrcLogBase *[ircLogsCount];
            if (ircTraceLevel > 9)
                ircTrace("setupLogs gplogs %p giLogCount %d\n", ircLogs, ircLogsCount);
            int size;
            for (int i = 0; i < ircLogsCount; i++) {
                ircLogs[i] = 0;
                typeKey.format("Log%d.Type", i);
                nameKey.format("Log%d.Name", i);
                sizeKey.format("Log%d.Size", i);
                pathKey.format("Log%d.Path", i);
                functionKey.format("Log%d.FunctionID", i);
                type = config->value(typeKey, CHBString(""));
                name = config->value(nameKey, CHBString(""));
                size = config->value(sizeKey, 128);
                path = config->value(pathKey, CHBString(""));
                unsigned short id = config->value(functionKey, 0);
                if (name.length() == 0)
                    config->missing(nameKey.c_str());
                if (type.length() == 0)
                    config->missing(typeKey.c_str());
                if (size <= 0)
                    config->missing(sizeKey.c_str());
                else if (type.length() != 0 && name.length() != 0) {
                    ircLogs[i] = ircCreateLog(type, name, size, id, path);
                    if (ircLogs[i]) {
                        path = ircLogs[i]->fileName(0);
                        if (path.length() != 0 && file.open(path.c_str(), CGIrcFileIOStream::Read, 1)) {
                            ircLogs[i]->read(*(CGIrcStream *)(CGIrcInputStream *)&file);
                            file.close();
                            ircLogs[i]->clearChanged();
                            CGIrcLogBase *log = ircLogs[i];
                            switch (log->type()) {
                            case 0x200: {
                                E08047e74Fields *last = (E08047e74Fields *)((CGIrcLog<E08047e74> *)log)->m_buffer.previous(0);
                                if (last)
                                    ircSource = last->m_source + 1;
                                break;
                            }
                            case 0x421: {
                                CGIrcRingBuffer<E08046e78> &triggers = ((CGIrcLog<E08046e78> *)log)->m_buffer;
                                E08046e78 *e = triggers.next(0);
                                ircTriggered = 0;
                                ircTriggerMutex.lock();
                                ircTriggerState = 0;
                                while (e) {
                                    E08046e78Fields *trigger = (E08046e78Fields *)e;
                                    ircTriggered |= 1 << trigger->m_10;
                                    unsigned int priority = ircTriggerPriority(trigger->m_10);
                                    if (priority > ircTriggerState)
                                        ircTriggerState = priority;
                                    e = triggers.next(e);
                                }
                                ircTriggerMutex.unlock();
                                break;
                            }
                            case 0x410: {
                                E08048444Fields *last = (E08048444Fields *)((CGIrcLog<E08048444> *)log)->m_buffer.previous(0);
                                if (last)
                                    ircTelDropCount = last->m_12;
                                break;
                            }
                            }
                        }
                    }
                }
            }
        }
    }
}
