/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CNodeQueueC1Ev=0x08e6ea90 _ZN10CIndexListC1Ev=0x0810f770 _ZN10CNodeStateC1EP7CFDNode=0x08e5b420 _ZN10CNodeStateD1Ev=0x08e6ee88 _ZN16CFDGraphIteratorC1EP7CFDNode=0x08e6ece8 */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFail(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
void *operator new(unsigned size) throw();

extern const char sourceFileFDGraphIterator[] __asm__("s_0986e4ac");
extern const char textInterruptedIteration[] __asm__("s_0986e4c4");

class CFDNode;

struct SFufState {
    static SFufState *instance() __asm__("FUN_08e72610");

    int m_0[15];
    int m_isInterrupted;
};

void *getCastable(CFDNode *node) __asm__("FUN_08e5ec64");
int getNodeAmount(void *owner) __asm__("FUN_08e5d9a8");
int getNodeIndex(CFDNode *node) __asm__("FUN_08e65510");

class CNodeState {
public:
    CNodeState(CFDNode *node);
    ~CNodeState();
    int isEnd() const __asm__("FUN_08e5b20a");
    void next() __asm__("FUN_08e6f114");
    CFDNode *getNode() const { return m_node; }

private:
    int m_0[8];
    CFDNode *m_node;

    CNodeState *m_next;
};

class CNodeQueue {
public:
    CNodeQueue();
    int count() const { return m_amount; }
    CNodeState *getFirst() const { return m_first; }
    CNodeState *take() __asm__("FUN_08e6eab4");
    void append(CNodeState *state) __asm__("FUN_08e6eb58");

private:
    int m_amount;
    CNodeState *m_first;
    CNodeState *m_last;
};

class CIndexList {
public:
    CIndexList();
    void resize(int count, const int &fill) __asm__("FUN_083487d4");
    int &operator[](int index) __asm__("FUN_08113974");

private:
    int m_0[4];
};

class CFDGraphIterator {
public:
    CFDGraphIterator(CFDNode *node);
    void next() __asm__("FUN_08e6ebb8");

private:
    CFDNode *m_node;
    CNodeQueue m_queue;
    CIndexList m_marks;
};

CFDGraphIterator::CFDGraphIterator(CFDNode *node) : m_node(node)
{
    if (!node)
        hbAssertFailed(36, sourceFileFDGraphIterator);
    if (!m_node)
        hbAssertFailed(37, sourceFileFDGraphIterator);
    if (node && m_node) {
        m_marks.resize(getNodeAmount(getCastable(node)), 0);
        m_marks[getNodeIndex(m_node)] = 1;
        m_queue.append(new CNodeState(node));
    }
}

void CFDGraphIterator::next()
{
    if (SFufState::instance()->m_isInterrupted)
        hbFail(63, sourceFileFDGraphIterator, textInterruptedIteration);
    while (m_queue.count() > 0) {
        for (CNodeState *state = m_queue.getFirst(); !state->isEnd(); state->next()) {
            m_node = state->getNode();
            int index = getNodeIndex(m_node);
            if (!m_marks[index]) {
                m_marks[index] = 1;
                m_queue.append(new CNodeState(m_node));
                return;
            }
        }
        delete m_queue.take();
    }
    m_node = 0;
}
