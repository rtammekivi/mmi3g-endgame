/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN12SBranchPointD1Ev=0x08e6edda */
void operator delete(void *p);

struct SBranchPoint {
    ~SBranchPoint();

    int m_0[2];
    SBranchPoint *m_next;
};

class CBranchQueue {
public:
    int count() const { return m_amount; }
    SBranchPoint *take() __asm__("FUN_08e6ee10");
    SBranchPoint *first() const { return m_first; }

private:
    int m_amount;
    SBranchPoint *m_first;
    SBranchPoint *m_last;
};

class CBranchPosition {
public:
    void set(SBranchPoint *point) __asm__("FUN_08e6ef18");
};

class CNumberTable {
public:
    int next(int position) const __asm__("FUN_08c7c3a0");
};

class CBranchIterator {
public:
    void next() __asm__("FUN_08e6f114");
    void skip() __asm__("FUN_08e6efa8");

private:
    int m_0;
    int m_isTable;
    CNumberTable *m_table;
    int m_position;
    CBranchQueue m_points;
    CBranchPosition m_current;
};

void CBranchIterator::next()
{
    if (m_isTable) {
        m_position = m_table->next(m_position);
        skip();
    } else if (m_points.count()) {
        delete m_points.take();
        if (m_points.count())
            m_current.set(m_points.first());
    }
}
