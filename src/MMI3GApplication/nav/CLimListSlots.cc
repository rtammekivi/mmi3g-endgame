/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN12CLimIteratorC1EP8SLimNode=0x09389730 _ZN12CLimListSlotC1EPK8CLimList=0x093898ec */

struct SLimNode;

class CLimList;

class CLimIterator {
public:
    CLimIterator(SLimNode *node);
    CLimIterator(const CLimIterator &other);

private:
    SLimNode *m_node;
};

class CLimListSlots {
public:
    CLimIterator end() __asm__("FUN_093897ac");

private:
    int m_0[3];
    SLimNode *m_end;
};

class CLimListSlot {
public:
    CLimListSlot(const CLimList *list);

private:
    const CLimList *m_list;
    short m_4;
    short m_6;
};

CLimIterator CLimListSlots::end()
{
    return CLimIterator(m_end);
}

CLimListSlot::CLimListSlot(const CLimList *list) : m_list(list), m_4(0), m_6(0)
{
}
