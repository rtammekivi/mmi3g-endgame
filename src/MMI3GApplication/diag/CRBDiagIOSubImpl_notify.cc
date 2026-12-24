/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 _ZN16CDiagNotifyEntryC1ERKiRKh=0x093b411c */
#include "CRBDiagIOSub.h"

extern "C" int printf(const char *format, ...);

extern const char textCannotClearNotify[] __asm__("s_09a266d4");

enum { EventNotification = 2 };

CDiagNotifyEntry::CDiagNotifyEntry(const int &id, const unsigned char &count) : m_id(id), m_count(count)
{
}

int CRBDiagIOSub::Impl::clearNotify(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (identifier == -1)
        return ResultOutput;
    int index = AnyIndex;
    if (!m_indexed)
        index = subIndex(values);
    if (!CDiagWrapper::instance()->unregisterClient(target, identifier, index, parameters, this, m_isLocal, m_hasStatus))
        printf(textCannotClearNotify);
    m_notifications.remove(identifier);
    for (unsigned char i = 0; i < SectionCount; i++) {
        if (m_events[i] == EventNotification)
            resume(i);
    }
    delete parameters;
    return waitForStatus(execInfo);
}
