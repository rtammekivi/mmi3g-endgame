/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN12CSortedStepsC1EPFiRK14STraversalStepS2_Ei=0x08e5f6cc _ZN12CSortedStepsD1Ev=0x08e5f5dc _ZN21CConstituentTraversorC1EP16CConstituentNodePK16STraversalSource=0x08e60620 _Znwj=0x0807e738 __movstrSI12_i4=0x0804d180 _ZN14STraversalStepC1Ev=0x08e5ebd0 _ZN14STraversalStepC1EP16CConstituentNodeS1_S1_=0x08e5ebe6 _ZN15STraversalStateC1EiP8CUnifierP16CConstituentNodeS3_=0x08e5ec12 _ZN14CTraversalListC1Ev=0x08e5f39c _ZN10CStepQueueC1Ev=0x08e5f3d8 _ZN13CStateHistoryC1ERP16CConstituentNodeR10STraversalR10CStepQueue=0x08e5ec2a _ZN16CConstituentNodeC1Ev=0x08e727a8 _ZN8CUnifierC1EP16CConstituentNodeS1_=0x08e61218 */
void *operator new(unsigned size) throw();

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileConstituentTraversor[] __asm__("s_0986d7e4");

class CTypeInfo;
extern const CTypeInfo constituentNodeType __asm__("d_09d11414");

class CConstituentNode {
public:
    CConstituentNode();
    virtual ~CConstituentNode();
    virtual CConstituentNode *castTo(const CTypeInfo *type);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual CConstituentNode *getFirst();

private:
    int m_4[3];
};

class CUnifier {
public:
    CUnifier(CConstituentNode *root, CConstituentNode *node);
    int proceed() __asm__("FUN_08e61178");
    int resume() __asm__("FUN_08e61118");

private:
    int m_0[9];
};

void visitRoot(CConstituentNode *root, CConstituentNode *node) __asm__("FUN_08e5e81c");
CConstituentNode *getCastable(CConstituentNode *node) __asm__("FUN_08e5ec64");
int isFinished(CUnifier *unifier) __asm__("FUN_08e5ebc0");
void releaseFrozenNodes() __asm__("FUN_08e76b70");
void undoVisit(CConstituentNode *path, CConstituentNode *node) __asm__("FUN_08e76fcc");

struct STraversal {
    CConstituentNode *m_node;
    CUnifier *m_unifier;
};

struct STraversalStep {
    STraversalStep();
    STraversalStep(CConstituentNode *path, CConstituentNode *node, CConstituentNode *first);

    CConstituentNode *m_path;
    CConstituentNode *m_node;
    CConstituentNode *m_first;
};

struct SPendingStep {
    CConstituentNode *m_first;
    CConstituentNode *m_path;
    CConstituentNode *m_node;
};

SPendingStep *findPendingStep(CConstituentNode *root, int isForced) __asm__("FUN_08e76e84");

struct STraversalState {
    STraversalState(int amount, CUnifier *unifier, CConstituentNode *path, CConstituentNode *node);

    int m_0[4];
};

class CTraversalList {
public:
    CTraversalList();
    void append(const STraversalState &state) __asm__("FUN_08e60490");

private:
    int m_0[7];
};

class CStepQueue {
public:
    CStepQueue();
    int count() const { return m_count; }
    STraversalStep &operator[](int index) __asm__("FUN_08e5f414");
    void remove(int first, int last) __asm__("FUN_08e60268");
    void insert(int index, int amount, const STraversalStep *steps) __asm__("FUN_08e5f944");
    void prepend(const STraversalStep &step) { insert(0, 1, &step); }

private:
    int m_count;
    int m_4[5];
};

class CSortedSteps {
public:
    CSortedSteps(int (*compare)(const STraversalStep &first, const STraversalStep &second), int capacity);
    ~CSortedSteps();
    int insert(const STraversalStep &step) __asm__("FUN_08e60144");
    STraversalStep &operator[](int index) __asm__("FUN_08e5f814");

private:
    int m_0[8];
};

class CStateHistory {
public:
    CStateHistory(CConstituentNode *&path, STraversal &current, CStepQueue &steps);
    int sortNewSteps() __asm__("FUN_08e601b8");

private:
    int collectSteps() __asm__("FUN_08e5fe10");

    CConstituentNode *&m_path;
    STraversal &m_current;
    CStepQueue &m_steps;
    int m_12;
};

struct SEntryValues {
    void addReference() { m_references++; }
    int isReferenced() const { return m_references; }

    int m_0[6];
    int m_references;
};

struct SFeatureEntry {
    int m_0[27];
    SEntryValues m_values;
};

SFeatureEntry *getFeatureEntry(const CConstituentNode *node) __asm__("FUN_08e6dde4");

struct STraversalSource {
    int m_0[14];
    CConstituentNode *m_first;
};

class CConstituentTraversor {
public:
    CConstituentTraversor(CConstituentNode *node, const STraversalSource *source);
    int start(CConstituentNode *path, CConstituentNode *node, CConstituentNode *first) __asm__("FUN_08e60598");
    int isVisited(CConstituentNode *path) __asm__("FUN_08e5f000");
    int resume() __asm__("FUN_08e604ac");
    int run() __asm__("FUN_08e606f4");
    void saved() __asm__("FUN_08e5f098");
    int accept() __asm__("FUN_08e5fa80");
    int fail() __asm__("FUN_08e5fbe8");

private:
    CConstituentNode *m_root;
    CConstituentNode *m_first;
    CTraversalList m_states;
    CStepQueue m_steps;
    CConstituentNode *m_path;
    STraversal m_current;
    CStateHistory m_history;
};

int CConstituentTraversor::start(CConstituentNode *path, CConstituentNode *node, CConstituentNode *first)
{
    m_path = path;
    m_current.m_node = node;
    visitRoot(m_root, node);
    if (!isVisited(m_path)) {
        m_current.m_unifier = 0;
        return resume();
    }
    m_current.m_unifier = new CUnifier(m_root, first ? first : m_first);
    return 0;
}

static inline CConstituentNode *castToConstituent(CConstituentNode *node)
{
    CConstituentNode *castable = node ? getCastable(node) : 0;
    return castable ? castable->castTo(&constituentNodeType) : 0;
}

CConstituentTraversor::CConstituentTraversor(CConstituentNode *node, const STraversalSource *source)
    : m_root(castToConstituent(node)), m_first(source->m_first), m_history(m_path, m_current, m_steps)
{
    if (!node)
        hbAssertFailed(374, sourceFileConstituentTraversor);
    getFeatureEntry(node)->m_values.addReference();
    if (start(node, new CConstituentNode, 0))
        return;
}

int CConstituentTraversor::resume()
{
    if (!getFeatureEntry(m_path)->m_values.isReferenced())
        hbAssertFailed(482, sourceFileConstituentTraversor);
    int amount = 0;
    if (m_current.m_unifier)
        amount = m_history.sortNewSteps();
    STraversalStep step;
    if (!m_steps.count())
        return 4;
    step = m_steps[0];
    m_steps.remove(0, 0);
    m_states.append(STraversalState(amount, m_current.m_unifier, m_path, m_current.m_node));
    saved();
    return start(step.m_path, step.m_node, step.m_first);
}

int CConstituentTraversor::run()
{
    int state = m_current.m_unifier->proceed();
    SPendingStep *pending;
    for (;;) {
        switch (state) {
        case 0:
            return 0;
        case 1: {
            if (isFinished(m_current.m_unifier))
                releaseFrozenNodes();
            pending = findPendingStep(m_root, 0);
            if (pending)
                m_steps.prepend(STraversalStep(pending->m_path, pending->m_node, pending->m_first->getFirst()));
            state = resume();
            if (state != 4)
                return state;
            break;
        }
        case 2:
            return accept();
        case 3:
            undoVisit(m_path, m_current.m_node);
            state = m_current.m_unifier->resume();
            break;
        case 4: {
            pending = findPendingStep(m_root, 1);
            if (pending) {
                m_states.append(STraversalState(0, m_current.m_unifier, m_path, m_current.m_node));
                saved();
                return start(pending->m_path, pending->m_node, pending->m_first->getFirst());
            }
            return fail();
        }
        default:
            hbAssertFailed(468, sourceFileConstituentTraversor);
            return 5;
        }
    }
}

int CStateHistory::sortNewSteps()
{
    int amount = collectSteps();
    if (amount > 1) {
        CSortedSteps sorted(0, amount);
        int end = m_steps.count();
        int i;
        for (i = amount; i > 0; i--)
            sorted.insert(m_steps[end - i]);
        for (i = amount; i > 0; i--)
            m_steps[end - i] = sorted[amount - i];
    }
    return amount;
}
