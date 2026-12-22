/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 _ZN13CSWDeviceListC1Eii=0x0860f394 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWLock.h"

bool sameDevice(CSWDevice &device, const CSWString &name, int mode) __asm__("FUN_086e35b0");
bool sameName(const CSWString &device, const CSWString &name) __asm__("FUN_086e3630");

extern const CHBTraceInfo s_trace __asm__("d_09ce3c80");
extern const char s_format[] __asm__("s_095b8bb0");
extern const char s_class[] __asm__("s_095b7af0");
extern const char s_added[] __asm__("d_095b7830");
int findText(const CSWString &text, const CSWString &part, int start) __asm__("FUN_086e37c4");
CSWString tail(const CSWString &text, int start) __asm__("FUN_08609c34");
CSWString middle(const CSWString &text, int start, int end) __asm__("FUN_08609bb0");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo s_traceLame __asm__("d_09ce3c98");
extern const char s_decimal[] __asm__("s_095b798c");
extern const char s_lameFormat[] __asm__("s_095b8bd4");
extern const char s_file[] __asm__("s_095b7760");
extern const CHBTraceInfo s_traceTransport __asm__("d_09ce41d8");
extern const char s_cdRom[] __asm__("s_095b8c04");
extern const char s_tcpIp[] __asm__("s_095b83ac");
extern const char s_separator[] __asm__("d_095b7880");

bool CASWDownloadCtrlDataContainer::isDeviceNeededForUpdate(const CSWString &device)
{
    CHBTrace trace(&s_trace);
    CSWLock lock(g_swdlSection);
    bool needed = false;
    for (int i = 0; i < m_neededDevices.count(); i++) {
        if (sameDevice(m_neededDevices.at(i), device, 0)) {
            needed = true;
            break;
        }
    }
    trace.info(s_format, s_class, device.c_str(), needed);
    return needed;
}

bool CASWDownloadCtrlDataContainer::isModuleKnown(const CSWString &device, int number)
{
    CSWLock lock(g_swdlSection);
    CSWString name;
    ((name += CSWString(s_separator)) += device) << number;
    for (int i = 0; i < m_modules.count(); i++) {
        if (sameName(m_modules.item(i), name))
            return true;
    }
    return false;
}

void CASWDownloadCtrlDataContainer::removeModule(const CSWString &name)
{
    CSWLock lock(g_swdlSection);
    int index = m_modules.find(name);
    if (index != -1) {
        m_modules.removeAt(index);
        notifier()->notify(28, 0xffff, CSWString(s_added), 0);
    }
}

CSWDeviceList CASWDownloadCtrlDataContainer::transports()
{
    CSWLock lock(g_swdlSection);
    CSWDeviceList list(1, 1);
    if (isMediaPresent()) {
        list.append(mediaName());
    } else if (!isNetworkPresent()) {
        list.append(mediaName());
        list.append(networkName());
    }
    return list;
}

void CASWDownloadCtrlDataContainer::ignoreDevice(const CSWString &device, int number)
{
    CSWLock lock(g_swdlSection);
    CSWString name;
    ((name += device) += CSWString(s_separator)) << number;
    if (m_ignored.find(name) == -1)
        m_ignored.append(name);
}

void CASWDownloadCtrlDataContainer::addModule(const CSWString &name)
{
    CSWLock lock(g_swdlSection);
    if (m_modules.find(name) == -1) {
        m_modules.append(name);
        notifier()->notify(28, 0xffff, CSWString(s_added), 0);
    }
}

bool CASWDownloadCtrlDataContainer::updateTransports(bool network)
{
    CHBTrace trace(&s_traceTransport);
    CSWLock lock(g_swdlSection);
    unsigned char before = m_transports.count();
    clearTransports();
    CSWString name(s_cdRom);
    m_transports.append(name);
    if (network) {
        name = CSWString(s_tcpIp);
        m_transports.append(name);
    }
    return before != m_transports.count();
}

void CASWDownloadCtrlDataContainer::setLameClientsAsIgnoredDevices()
{
    CHBTrace trace(&s_traceLame);
    CSWLock lock(g_swdlSection);
    m_ignored.removeAll();
    m_ignored.shrink();
    for (int i = 0; i < m_modules.count(); i++) {
        int position = findText(m_modules.item(i), CSWString(s_separator), 0);
        if (position == -1)
            hbAssertFailed(7703, s_file);
        CSWString name = tail(m_modules.item(i), position + 1);
        int length = name.length();
        int last = length - 1;
        int number = 0;
        scanText(middle(name, last, length).c_str(), s_decimal, &number);
        name = middle(name, 0, last);
        trace.info(s_lameFormat, s_class, name.c_str(), number, m_modules.item(i).c_str());
        ignoreDevice(name, number);
    }
}
