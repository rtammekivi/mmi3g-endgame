/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN12CLwtSlotLinkD1Ev=0x08efc76c _ZN8CLwtSlotD1Ev=0x08efe234 _ZN13CLwtSlotTableD1Ev=0x08f05014 _ZN10CLwtQueuesD1Ev=0x08efa1b8 */

class CLwtSlotTable {
public:
    ~CLwtSlotTable();

private:
    char m_slots[30412];
};

class CLwtSlot {
public:
    ~CLwtSlot();

private:
    char m_slot[3212];
};

class CLwtSlotLink {
public:
    ~CLwtSlotLink();

private:
    char m_link[4196];
};

class CLwtQueues {
public:
    ~CLwtQueues();

private:
    char m_queues[56];
    CLwtSlotTable m_table;
    CLwtSlot m_current;
    CLwtSlotLink m_links;
    int m_first;
    int m_last;
    int m_firstFree;
    int m_lastFree;
};

CLwtQueues::~CLwtQueues()
{
    m_first = 0;
    m_last = 0;
    m_firstFree = 0;
    m_lastFree = 0;
}
