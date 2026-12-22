/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CSWLockC1EPv=0x086eb0e4 _ZN7CSWLockD1Ev=0x086eb108 */
#include "CASWDLProcessFileAccessEvent.h"
#include "CSWLock.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_file[] __asm__("s_095c902c");

int CASWDLFileAccessHandler::callId(int file)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_files.count(); i++) {
        if (m_files.key(i) == file)
            return m_files.at(i);
    }
    return 0;
}

void CASWDLFileAccessHandler::removeFile(int file)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_files.count(); i++) {
        if (m_files.key(i) == file) {
            m_files.removeAt(i);
            return;
        }
    }
    hbAssertFailed(111, s_file);
}

void CASWDLFileAccessHandler::removeRequest(int request)
{
    CSWLock lock(m_section);
    for (int i = 0; i < m_requests.count(); i++) {
        if (m_requests.key(i) == request) {
            m_requests.removeAt(i);
            return;
        }
    }
    hbAssertFailed(57, s_file);
}
