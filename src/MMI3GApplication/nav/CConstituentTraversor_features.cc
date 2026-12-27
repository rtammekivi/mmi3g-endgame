/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _ZdlPv=0x0807e414 _ZN17CConstituentQueueD1Ev=0x08e5f200 _ZN17CConstituentNamesD1Ev=0x08e72778 _ZN21CConstituentTraversorD1Ev=0x08e5f544 _ZN17CConstituentStackD1Ev=0x08e5f464 _ZN18CConstituentStatesD1Ev=0x08e5f4fc */
#include "grammarFeatures.h"

extern const char traversorFile[] __asm__("s_0986d7e4");
extern CGrammarSymbol *const constituentFeature __asm__("d_09d115c4");

int isOpenConstituent(CFeature *feature) __asm__("FUN_08e5eca0");
int isTypedConstituent(CFeature *feature) __asm__("FUN_08e5ed00");
int isComplete(CFeatureNode *node) __asm__("FUN_08e5efdc");

int isOpenConstituent(CFeature *feature)
{
    if (!feature)
        return 0;
    int isOpen = 0;
    CFeatureNodeRef value = feature->value();
    if (value->isComplex() && !value->isEmpty())
        isOpen = 1;
    return isOpen;
}

int isTypedConstituent(CFeature *feature)
{
    if (!feature)
        hbAssertFailed(63, traversorFile);
    CFeatureNodeRef value = feature->value();
    if (!value->isTyped())
        return 0;
    CFeatureNodeRef type = feature->type();
    if (!type.get())
        return 0;
    return 1;
}

class CConstituentQueue {
public:
    ~CConstituentQueue();

private:
    int m_0[3];
};

class CConstituentNames {
public:
    ~CConstituentNames();

private:
    int m_0[4];
};

class CConstituentAgenda {
public:
    ~CConstituentAgenda() {}
    void restart() __asm__("FUN_08e609ae");
    int isPending() const __asm__("FUN_08e5ebc0");

private:
    int m_0[2];
    CConstituentQueue m_queue;
};

class CConstituentState {
public:
    void release() __asm__("FUN_08e5f2dc");

    CFeature *m_feature;
    CConstituentNames *m_names;
    int m_depth;
    CConstituentAgenda *m_agenda;
};

class CConstituentStates {
public:
    ~CConstituentStates();

private:
    int m_0[7];
};

class CConstituentStack {
public:
    ~CConstituentStack();

private:
    int m_0[6];
};

class CFeatureOwner {
public:
    void setNames(CConstituentNames *names) __asm__("FUN_08e5e81c");
};

void enterUnification() __asm__("FUN_08e76b20");
void leaveUnification() __asm__("FUN_08e76c98");

class CConstituentTraversor {
public:
    ~CConstituentTraversor();

private:
    int compare(const CConstituentState &first, const CConstituentState &second) __asm__("FUN_08e5ed94");
    int check(CFeature *feature) __asm__("FUN_08e5f000");
    void restore(const CConstituentState &state) __asm__("FUN_08e5f228");

    CFeatureOwner *m_owner;
    int m_4;
    CConstituentStates m_states;
    CConstituentStack m_stack;
    CFeature *m_feature;
    CConstituentNames *m_names;
    CConstituentAgenda *m_agenda;
};

static inline char isUnset(int value)
{
    if (value)
        return 0;
    return 1;
}

int CConstituentTraversor::compare(const CConstituentState &first, const CConstituentState &second)
{
    CFeature *firstConstituent = first.m_feature->find(constituentFeature, 0);
    CFeature *secondConstituent = second.m_feature->find(constituentFeature, 0);
    int isFirstOpen = isOpenConstituent(firstConstituent);
    int isSecondOpen = isOpenConstituent(secondConstituent);
    if ((isFirstOpen == isSecondOpen && first.m_feature->rank() < second.m_feature->rank())
        || (!isUnset(isFirstOpen) && isUnset(isSecondOpen)))
        return 1;
    return -1;
}

int CConstituentTraversor::check(CFeature *feature)
{
    if (!feature)
        hbAssertFailed(611, traversorFile);
    CFeature *part = feature->find(constituentFeature, 0);
    if (part) {
        CFeatureNode *node = part->value().get();
        if (node->isComplex() && !isComplete(node))
            hbAssertFailed(623, traversorFile);
    }
    return 1;
}

void CConstituentTraversor::restore(const CConstituentState &state)
{
    m_feature = state.m_feature;
    m_names = state.m_names;
    delete m_agenda;
    m_agenda = state.m_agenda;
    if (m_feature->cell()->m_references == 0)
        hbAssertFailed(576, traversorFile);
    m_owner->setNames(m_names);
    if (m_agenda) {
        m_agenda->restart();
        if (m_agenda->isPending())
            enterUnification();
    }
}

void CConstituentState::release()
{
    if (!m_names)
        hbAssertFailed(149, traversorFile);
    if (m_feature->cell()->m_references == 0)
        hbAssertFailed(150, traversorFile);
    m_feature->cell()->m_references--;
    delete m_names;
    delete m_agenda;
    m_names = 0;
    m_agenda = 0;
}

CConstituentTraversor::~CConstituentTraversor()
{
    m_feature->cell()->m_references--;
    delete m_names;
    delete m_agenda;
    leaveUnification();
}
