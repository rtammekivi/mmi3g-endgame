/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHddAccessThreadC1EPKci=0x08c77d14 */
#include "CHddMgrJob.h"

class CHddJobId {
public:
    CHddJobId(const CHddJobId &other) : m_id(other.m_id), m_serial(other.m_serial) {}
    bool operator==(const CHddJobId &other) const
    {
        bool equal = false;
        if (m_id == other.m_id && m_serial == other.m_serial)
            equal = true;
        return equal;
    }

    int m_id;
    int m_serial;
};

class CHddAccessThread {
public:
    CHddAccessThread(const char *name, int priority);
    CHddJobId add(CHddMgrJob *job) __asm__("FUN_08305dac");

private:
    int m_data[10];
};

extern CHddAccessThread *accessThread __asm__("d_09a379fc");
extern const CHddJobId noJob __asm__("d_09d0ad54");
extern const char s_access[] __asm__("s_09551e44");
extern const char s_file[] __asm__("s_09551e4c");
extern const char s_cantCreateJob[] __asm__("s_09551e64");
void hbAssert(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

void CHddMgrInt_Access::addJob(CHddMgrJob *job)
{
    if (accessThread == 0)
        accessThread = new CHddAccessThread(s_access, 0);
    CHddJobId id = accessThread->add(job);
    if ((noJob == id) > 0)
        hbAssert(170, s_file, s_cantCreateJob);
}
