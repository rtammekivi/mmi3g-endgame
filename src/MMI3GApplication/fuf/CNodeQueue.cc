/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN10CNodeQueueI12SBranchStateLi190EE6appendEPS0_=0x08e6eb58 _ZN10CNodeQueueI12SBranchStateLi190EE4takeEv=0x08e6eab4 _ZN10CNodeQueueI12SBranchPointLi190EE6appendEPS0_=0x08e6ef48 _ZN10CNodeQueueI12SBranchPointLi190EE4takeEv=0x08e6ee10 */
int hbCheckFailed(int level, int line) __asm__("FUN_08c7b6ec");

template <class T, int LINE> struct CNodeQueue {
    int m_amount;
    T *m_first;
    T *m_last;

    void append(T *node);
    T *take();
};

struct SBranchState {
    int m_0[9];
    SBranchState *m_next;
};

struct SBranchPoint {
    int m_0[2];
    SBranchPoint *m_next;
};

class CConstituentLink;
CConstituentLink *getNextLink(CConstituentLink *link) __asm__("FUN_08e656a8");
void setNextLink(CConstituentLink *link, CConstituentLink *next) __asm__("FUN_08e65698");

struct CLinkQueue {
    int m_amount;
    CConstituentLink *m_first;
    CConstituentLink *m_last;

    void append(CConstituentLink *link) __asm__("FUN_08e659a8");
    CConstituentLink *take() __asm__("FUN_08e656dc");
};

template <class T, int LINE> void CNodeQueue<T, LINE>::append(T *node)
{
    if (!node && !hbCheckFailed(1, LINE))
        return;
    if (m_amount == 0) {
        m_first = node;
        m_last = node;
    } else {
        m_last->m_next = node;
        m_last = node;
    }
    m_amount++;
    if (m_last->m_next)
        hbCheckFailed(1, LINE + 17);
    m_last->m_next = (T *)-1;
}

template <class T, int LINE> T *CNodeQueue<T, LINE>::take()
{
    T *node = 0;
    if (m_amount > 0) {
        node = m_first;
        m_first = node->m_next;
        if (!m_first)
            m_last = 0;
        m_amount--;
        node->m_next = 0;
    }
    return node;
}

CConstituentLink *CLinkQueue::take()
{
    CConstituentLink *link = 0;
    int amount = m_amount;
    if (amount > 0) {
        link = m_first;
        m_first = getNextLink(link);
        if (!m_first)
            m_last = 0;
        m_amount = amount - 1;
        setNextLink(link, 0);
    }
    return link;
}

template struct CNodeQueue<SBranchState, 190>;
template struct CNodeQueue<SBranchPoint, 190>;

void CLinkQueue::append(CConstituentLink *link)
{
    if (!link && !hbCheckFailed(1, 190))
        return;
    if (m_amount == 0) {
        m_first = link;
        m_last = link;
    } else {
        setNextLink(m_last, link);
        m_last = link;
    }
    m_amount++;
    if (getNextLink(m_last))
        hbCheckFailed(1, 207);
    setNextLink(m_last, (CConstituentLink *)-1);
}
