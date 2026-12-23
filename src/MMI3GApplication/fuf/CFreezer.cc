/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileFreezer[] __asm__("s_0986efc0");

class CConstituentNode;
class CFDNode;

class CNodeValues {
public:
    void addRank() { m_rank++; }

private:
    int m_0[6];
    int m_rank;
};

struct SNodeEntry {
    int m_0[27];
    CNodeValues m_values;
};

SNodeEntry *getEntry(CFDNode *node) __asm__("FUN_08e6dde4");

struct SFrozenNode {
    CConstituentNode *m_node;
    CFDNode *m_value;
    CConstituentNode *m_root;
    int m_state;
};

class CFrozenNodes {
public:
    int count() const { return m_count; }
    SFrozenNode *&operator[](int index) __asm__("FUN_08e76ad4");
    void append(SFrozenNode *const &node) __asm__("FUN_08e76e68");

private:
    int m_count;
    int m_4[3];
};

extern CFrozenNodes frozenNodes __asm__("d_09d117bc");
extern CFrozenNodes thawedNodes __asm__("d_09d117ac");

class CConstituentTraversor {
public:
    virtual ~CConstituentTraversor();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void start(int level);
    virtual void stop();
    void enterRoot(CConstituentNode *node) __asm__("FUN_08e5e81c");
    int enter(CConstituentNode *node) __asm__("FUN_08e5e89c");
    int isReady(CConstituentNode *node, int level) __asm__("FUN_08e5e93c");
    void leave(CConstituentNode *node) __asm__("FUN_08e5e6e8");
    void leaveRoot(CConstituentNode *node) __asm__("FUN_08e5e740");
};

SFrozenNode *thaw(CConstituentTraversor *traversor, int isForced) __asm__("FUN_08e76e84");
SFrozenNode *thaw(CConstituentTraversor *traversor, int isForced)
{
    if (!traversor || !frozenNodes.count())
        return 0;
    SFrozenNode *found = 0;
    traversor->start(-1);
    for (int i = 0; i < frozenNodes.count() && !found; i++) {
        if (frozenNodes[i]->m_state == 2)
            continue;
        if (frozenNodes[i]->m_state)
            hbAssertFailed(91, sourceFileFreezer);
        traversor->enterRoot(frozenNodes[i]->m_root);
        int level = traversor->enter(frozenNodes[i]->m_node);
        if (isForced || traversor->isReady(frozenNodes[i]->m_node, level)) {
            found = frozenNodes[i];
            found->m_state = 1;
            thawedNodes.append(found);
            getEntry(found->m_value)->m_values.addRank();
        }
        traversor->leave(frozenNodes[i]->m_node);
        traversor->leaveRoot(frozenNodes[i]->m_root);
    }
    traversor->stop();
    return found;
}
