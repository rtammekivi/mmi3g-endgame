/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN17CHBInterfaceWatchC1Ev=0x08049df0 _ZN7CHBListI17CHBInterfaceWatchEC1Ev=0x08049e78 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

class CHBThreadAddress {
public:
    bool operator<(const CHBThreadAddress &other) const __asm__("FUN_0804c9fc");
    CHBThreadAddress &operator=(const CHBThreadAddress &other) __asm__("FUN_0804c9e0");

private:
    int m_process;
    unsigned short m_thread;
};

class CHBInterfaceWatch : public CHBThreadAddress {
public:
    CHBInterfaceWatch();
    bool operator<(const CHBInterfaceWatch &other) const __asm__("FUN_08049e18");
    CHBInterfaceWatch &operator=(const CHBInterfaceWatch &other) __asm__("FUN_08049e48");

private:
    int m_id;
};

bool CHBInterfaceWatch::operator<(const CHBInterfaceWatch &other) const
{
    if (CHBThreadAddress::operator<(other))
        return true;
    return m_id > other.m_id;
}

CHBInterfaceWatch &CHBInterfaceWatch::operator=(const CHBInterfaceWatch &other)
{
    if (this != &other) {
        CHBThreadAddress::operator=(other);
        m_id = other.m_id;
    }
    return *this;
}

struct CHBInterfaceWatchCompare {
    int compare(const CHBInterfaceWatch &a, const CHBInterfaceWatch &b) const __asm__("FUN_08049e98");
};

int CHBInterfaceWatchCompare::compare(const CHBInterfaceWatch &a, const CHBInterfaceWatch &b) const
{
    if (a < b)
        return -1;
    return b < a ? 1 : 0;
}

template CHBList<CHBInterfaceWatch>::CHBList();
