/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN12CBranchStateD1Ev=0x08e6ee88 _ZN17CBranchStateQueueD1Ev=0x08e6eaa6 _ZN10CLevelListD1Ev=0x08111b6c _ZN11CBranchHeapD1Ev=0x08e6eaf4 _ZN14CTraversorLinkD1Ev=0x08e6565a _ZN10CLinkQueueD1Ev=0x08e656ce _ZN12CLinkVisitorD1Ev=0x08e65794 _ZN16CBranchTraversorD1Ev=0x08e657bc */
void operator delete(void *p) __asm__("FUN_0807e414");

class CBranchState {
public:
    ~CBranchState();
};

class CBranchStateQueue {
public:
    ~CBranchStateQueue();
    CBranchState *take() __asm__("FUN_08e6eab4");

    int m_amount;
    CBranchState *m_first;
    CBranchState *m_last;
};

class CLevelList {
public:
    ~CLevelList();

private:
    int m_0[4];
};

class CBranchHeap {
public:
    ~CBranchHeap();

private:
    int m_0;
    CBranchStateQueue m_states;
    CLevelList m_levels;
};

class CTraversorLink {
public:
    ~CTraversorLink();
};

class CLinkQueue {
public:
    ~CLinkQueue();
    CTraversorLink *take() __asm__("FUN_08e656dc");

    int m_amount;
    CTraversorLink *m_first;
    CTraversorLink *m_last;
};

class CLinkVisitor {
public:
    ~CLinkVisitor();

private:
    int m_0[4];
};

class CBranchTraversor {
public:
    ~CBranchTraversor();

private:
    int m_0;
    CLinkVisitor m_visitor;
    CLinkQueue m_links;
};

CBranchHeap::~CBranchHeap()
{
    while (m_states.m_amount > 0)
        delete m_states.take();
}

CBranchTraversor::~CBranchTraversor()
{
    while (m_links.m_amount > 0)
        delete m_links.take();
}
