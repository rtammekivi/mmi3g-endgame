/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBEventHandlerC1EjiPv=0x08092ee4 _ZN7CHBListI15CHBEventHandlerEixEi=0x08093978 _ZNK7CHBListI15CHBEventHandlerEixEi=0x08093808 _ZN7CHBListI15CHBEventHandlerE6insertEiiPKS0_=0x08093e60 _Z10hbListCopyI15CHBEventHandlerEvPT_PKS1_i=0x08093df0 _Znaj=0x0807e760 _ZdaPv=0x0807e79c __movstrSI12_i4=0x0804d180 */
#include "CHBList.h"

struct CHBEventHandler {
    CHBEventHandler(unsigned event = 0, int id = 0, void *owner = 0);

    unsigned m_event;
    int m_id;
    void *m_owner;
};

class CHBEventHandlerCompare {
public:
    int operator()(const CHBEventHandler &a, const CHBEventHandler &b) __asm__("FUN_08093490");
};

bool hbEventHandlerLess(const CHBEventHandler &a, const CHBEventHandler &b) __asm__("FUN_08092ef8");
int hbEventHandlerLowerBound(const CHBEventHandler *first, int count, const CHBEventHandler &value, const CHBEventHandlerCompare &compare) __asm__("FUN_08093790");

template CHBEventHandler &CHBList<CHBEventHandler>::operator[](int i);
template void CHBList<CHBEventHandler>::insert(int index, int n, const CHBEventHandler *values);

class CHBEventHandlerList {
public:
    int insert(const CHBEventHandler &handler) __asm__("FUN_080940bc");
    int lowerBound(const CHBEventHandler &handler) __asm__("FUN_08093840");

private:
    CHBList<CHBEventHandler> m_list;
    int m_multi;
    CHBEventHandlerCompare m_compare;
};

class CHBEventReceiver {
public:
    void attach(unsigned event, int id, void *owner) __asm__("FUN_08094130");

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
