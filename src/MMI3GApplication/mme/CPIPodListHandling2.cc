/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI11CPIPodRef12EixEi=0x08788850 _ZN7CHBListI11CPIPodRef12E6removeEii=0x08788a10 _ZN7CHBListI11CPIPodRef12E6appendERKS0_=0x08788edc */
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const char strPathStart[] __asm__("s_095f33b0");
extern const char strPathSep[] __asm__("s_095f33b8");

void formatPath(const CPFolderPath &path, CHBString &out) __asm__("FUN_087882e4");

void formatPath(const CPFolderPath &path, CHBString &out)
{
    out = strPathStart;
    for (int i = 1; i < path.m_count;) {
        out.append(strPathSep);
        out.append(((CPFolderPath &)path)[i++].m_title);
    }
}

#include "CPIPodListRaw.h"

int CPIPodListRaw::samePath()
{
    if (m_b.count() > 0 && m_a.count() > 0 && m_b.last().m_id == m_a.last().m_id)
        return 1;
    return 0;
}

void CPIPodListRaw::setOrder(int order)
{
    m_order = order;
    if (samePath() && m_state == 2 && m_order != m_lastOrder)
        changeOrder(order);
}

struct CPIPodRef12 {
    long long m_id;
    int m_8;
};

template <> CPIPodRef12 &CHBList<CPIPodRef12>::operator[](int i);
template <> void CHBList<CPIPodRef12>::remove(int first, int last);
template <> void CHBList<CPIPodRef12>::append(const CPIPodRef12 &value);

struct CPIPodRefHolder {
    void removeAll(const long long &id) __asm__("FUN_08788a80");
    int lookup(const long long &id) __asm__("FUN_08788ef8");
    void next() __asm__("FUN_08787e18");

    int m_0;
    CHBList<CPIPodRef12> m_list;
};

void CPIPodRefHolder::removeAll(const long long &id)
{
    CHBList<CPIPodRef12> &list = m_list;
    for (int i = 0; i < m_list.m_count;) {
        if (list[i].m_id == id)
            list.remove(i, i);
        else
            i++;
    }
}

int CPIPodRefHolder::lookup(const long long &id)
{
    for (int i = 0; i < m_list.m_count; i++) {
        if (m_list[i].m_id == id)
            return m_list[i].m_8;
    }
    CPIPodRef12 e;
    e.m_id = id;
    e.m_8 = m_0;
    m_list.append(e);
    next();
    return e.m_8;
}

void CPIPodListRaw::onUpdateA(const CMmePlaybackUpdate &u)
{
    switch (u.id()) {
    case 0x80000001:
        handleFirst(u);
        break;
    case 0x80000002:
        handleSecond(u);
        break;
    }
}
