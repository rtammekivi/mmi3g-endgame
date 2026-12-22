/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 */
/* asmtree-syms: */
#include "CASWDownloadCtrlDataContainer.h"
#include "CSWLock.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_095c902c");

int CSWFileClient::readRequestOf(int device)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_reads.count(); ++i) {
        if (m_reads.device(i) == device)
            return m_reads.request(i);
    }
    return 0;
}

void CSWFileClient::removeRead(int device)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_reads.count(); ++i) {
        if (m_reads.device(i) == device) {
            m_reads.removeAt(i);
            return;
        }
    }
    hbAssertFailed(111, s_file);
}

void CSWFileClient::removeOpen(int device)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_opens.count(); ++i) {
        if (m_opens.device(i) == device) {
            m_opens.removeAt(i);
            return;
        }
    }
    hbAssertFailed(57, s_file);
}
