/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _ZN19CASWDLDeviceTimeOutC1Ev=0x086cb308 _ZTV19CASWDLDeviceTimeOut=0x095c89dc __udivdi3_i4=0x0804c428 */
#include "CASWDLDeviceTimeOut.h"
#include "CASWDownloadCtrlDataContainerCore.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern const char s_common[] __asm__("s_095c89ec");
extern const char s_maxTime[] __asm__("s_095c89f8");
extern const char s_number[] __asm__("s_095c8a00");
extern const char s_sectionStart[] __asm__("s_095c8a04");
extern const char s_sectionEnd[] __asm__("s_095c8a08");
extern const char s_colon[] __asm__("s_095c8a38");
extern const char s_swdlManager[] __asm__("s_095c8a3c");

static inline int isTrue(int value)
{
    return value;
}

CASWDLDeviceTimeOut::CASWDLDeviceTimeOut()
    : m_id(-1), m_timesLeft(4, 4), m_startTime(0)
{
}

CSWString CASWDLDeviceTimeOut::key(const CSWString &name, int id)
{
    CSWString text;
    text << name << id;
    return text;
}

long long CASWDLDeviceTimeOut::maxTime(const CSWString &name)
{
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    long long time = 1200;
    CSWString value = container->iniFile()->value(CSWString(s_common), CSWString(s_maxTime));
    if (value.length())
        scanText(value.c_str(), s_number, &time);
    value = container->iniFile()->value(CSWString(s_sectionStart) + name + CSWString(s_sectionEnd),
                                        CSWString(s_maxTime));
    if (value.length())
        scanText(value.c_str(), s_number, &time);
    return time;
}

int CASWDLDeviceTimeOut::find(const CSWString &name, int id)
{
    CSWString wanted = key(name, id);
    int i;
    for (i = m_timesLeft.count() - 1; i >= 0; i--) {
        const CSWString &entry = m_timesLeft.item(i);
        if (isTrue(entry.middle(0, wanted.length()) == wanted && entry.charAt(wanted.length()) == ':'))
            break;
    }
    return i;
}

bool CASWDLDeviceTimeOut::updateTimeLeft()
{
    bool left = false;
    CSWString device = key(m_name, m_id);
    long long time = 0;
    int index = find(m_name, m_id);
    if (index == -1) {
        time = maxTime(m_name);
    } else {
        const CSWString &entry = m_timesLeft.item(index);
        scanText(entry.from(device.length() + 1).c_str(), s_number, &time);
        m_timesLeft.removeAt(index);
    }
    CSWNotifier *notifier = swdlContainer()->notifier();
    long long elapsed = m_startTime ? (unsigned long long)(notifier->time() - m_startTime) / m_ticksPerUnit : 0;
    if (time > elapsed) {
        left = true;
        time -= elapsed;
    } else {
        time = 0;
    }
    CSWString entry;
    entry << device << CSWString(s_colon) << time;
    m_timesLeft.append(entry);
    m_startTime = notifier->time();
    return left;
}

void CASWDLDeviceTimeOut::setDevice(const CSWString &name, int id)
{
    if (!isEnabled())
        return;
    if (name.empty() && !m_name.empty() && m_name != CSWString(s_swdlManager)) {
        updateTimeLeft();
        m_name = CSWString(s_swdlManager);
        m_id = 0;
    } else if (!name.empty() && (name != m_name || id != m_id)) {
        if (!m_name.empty())
            updateTimeLeft();
        else
            m_startTime = swdlContainer()->notifier()->time();
        m_name = name;
        m_id = id;
    }
}
