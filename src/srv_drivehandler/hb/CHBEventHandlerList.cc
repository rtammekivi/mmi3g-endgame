/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN15CHBEventHandlerC1EjiPv=0x08071a54 _ZN7CHBListI15CHBEventHandlerEixEi=0x080724a4 _ZNK7CHBListI15CHBEventHandlerEixEi=0x08072334 _ZN7CHBListI15CHBEventHandlerE6insertEiiPKS0_=0x0807293c _Z10hbListCopyI15CHBEventHandlerEvPT_PKS1_i=0x080728cc _Znaj=0x080550c8 _ZdaPv=0x08055104 __movstrSI12_i4=0x08074460 */
#include "CHBList.h"

struct CHBEventHandler {
    CHBEventHandler(unsigned event = 0, int id = 0, void *owner = 0);

    unsigned m_event;
    int m_id;
    void *m_owner;
};

class CHBEventHandlerCompare {
public:
    int operator()(const CHBEventHandler &a, const CHBEventHandler &b) __asm__("FUN_08071fbc");
};

bool hbEventHandlerLess(const CHBEventHandler &a, const CHBEventHandler &b) __asm__("FUN_08071a68");
int hbEventHandlerLowerBound(const CHBEventHandler *first, int count, const CHBEventHandler &value, const CHBEventHandlerCompare &compare) __asm__("FUN_080722bc");

template CHBEventHandler &CHBList<CHBEventHandler>::operator[](int i);
template void CHBList<CHBEventHandler>::insert(int index, int n, const CHBEventHandler *values);

class CHBEventHandlerList {
public:
    int insert(const CHBEventHandler &handler) __asm__("FUN_08072b98");
    int lowerBound(const CHBEventHandler &handler) __asm__("FUN_0807236c");

private:
    CHBList<CHBEventHandler> m_list;
    int m_multi;
    CHBEventHandlerCompare m_compare;
};

class CHBEventReceiver {
public:
    void attach(unsigned event, int id, void *owner) __asm__("FUN_08072c0c");

private:
    char m_0[48];
    CHBEventHandlerList m_handlers;
};

int CHBEventHandlerList::insert(const CHBEventHandler &handler)
{
    int inserted = 0;
    int index = lowerBound(handler);
    if (m_multi || index >= m_list.m_count || m_compare(m_list[index], handler)) {
        m_list.insert(index, 1, &handler);
        inserted = 1;
    }
    return inserted;
}

void CHBEventReceiver::attach(unsigned event, int id, void *owner)
{
    m_handlers.insert(CHBEventHandler(event, id, owner));
}

int CHBEventHandlerCompare::operator()(const CHBEventHandler &a, const CHBEventHandler &b)
{
    if (hbEventHandlerLess(a, b))
        return -1;
    if (hbEventHandlerLess(b, a))
        return 1;
    return 0;
}

int CHBEventHandlerList::lowerBound(const CHBEventHandler &handler)
{
    int count = m_list.m_count;
    const CHBList<CHBEventHandler> &list = m_list;
    return hbEventHandlerLowerBound(count > 0 ? &list[0] : 0, count, handler, CHBEventHandlerCompare());
}
