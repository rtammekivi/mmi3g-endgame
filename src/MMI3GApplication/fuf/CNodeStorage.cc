/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9CNodeEndsD1Ev=0x08e6f5ac _ZN10SSavedEndsC1ERKS_=0x08e6f324 _ZN10SSavedEndsD1Ev=0x08e6f24e _ZN8SNodeEndC1ERKS_=0x08e6f448 _ZN8SNodeEndD1Ev=0x08e6f34e */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileBareFD[] __asm__("s_0986e538");

class CHBString;
class CFDNode;
class CFeatureRef;

extern const CHBString *anyTypeName __asm__("d_09d115dc");

struct SNodeEnd {
    SNodeEnd(const SNodeEnd &other);
    ~SNodeEnd();

    CFDNode *m_node;
    const CHBString *m_name;
};

class CNodeEnds {
public:
    ~CNodeEnds();
    int count() const { return m_count; }
    SNodeEnd &operator[](int index) __asm__("FUN_08e5e830");
    void append(const SNodeEnd &end) __asm__("FUN_08e70508");

private:
    int m_count;
    int m_4[5];
};

struct SSavedEnds {
    SSavedEnds(const SSavedEnds &other);
    ~SSavedEnds();

    int m_level;
    CNodeEnds *m_ends;
};

class CSavedEnds {
public:
    SSavedEnds &getLast() __asm__("FUN_08e6f6dc");
    void removeLast() __asm__("FUN_08e6f2d2");

private:
    int m_0[5];
};

class CNodeStorage {
public:
    void restore() __asm__("FUN_08e70a68");
    int count() __asm__("FUN_08e5e430");
    const SNodeEnd &operator[](int index) __asm__("FUN_08e5e8ec");
    const SNodeEnd &getFirst() __asm__("FUN_08e6f460");
    void attach(CFDNode *node, const CHBString *name) __asm__("FUN_08e70524");
    void removeLast() __asm__("FUN_08e6f378");
    void remove(int amount) __asm__("FUN_08e6f390");

private:
    int m_0;
    CNodeEnds *m_ends;
    CSavedEnds m_saved;
    int m_level;
};

void CNodeStorage::restore()
{
    SSavedEnds saved(m_saved.getLast());
    m_saved.removeLast();
    if (!saved.m_ends) {
        removeLast();
    } else if (saved.m_level == -1) {
        remove(m_ends->count());
        delete m_ends;
        m_ends = saved.m_ends;
    } else {
        if (saved.m_level)
            hbAssertFailed(151, sourceFileBareFD);
        int amount = saved.m_ends->count();
        for (int i = 0; i < amount; i++) {
            SNodeEnd &end = (*saved.m_ends)[i];
            m_ends->append(end);
        }
        delete saved.m_ends;
    }
    m_level--;
}

class CNameList {
public:
    int count() const { return m_count; }
    const CHBString *const &operator[](int index) const __asm__("FUN_08e5f198");

private:
    int m_count;
    int m_4[3];
};

struct SFeaturePath {
    int getDepth(int isInner) const
    {
        if (m_depth > 0) {
            if (isInner)
                return m_depth + 1;
        }
        return m_depth;
    }

    int m_0[3];
    CNameList m_names;
    int m_depth;
};

struct SFufTypes {
    static SFufTypes *instance() __asm__("FUN_08e72610");
    const CFeatureRef &getTopType() const __asm__("FUN_08e5b976");
};

class CNodeBuilder {
public:
    virtual ~CNodeBuilder();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual int enter(const CHBString *name, const CHBString *type);
    virtual CFDNode *create(const CHBString *name, const CFeatureRef &type);
    CFDNode *createPath(const SFeaturePath *path, int isInner) __asm__("FUN_08e70568");
    void leave() __asm__("FUN_08e5e444");

private:
    CNodeStorage m_storage;
};

static inline int isLastStep(int step, int last)
{
    return step >= last;
}

CFDNode *CNodeBuilder::createPath(const SFeaturePath *path, int isInner)
{
    if (!path)
        hbAssertFailed(579, sourceFileBareFD);
    int depth = path->getDepth(isInner);
    if (!depth)
        hbAssertFailed(581, sourceFileBareFD);
    SNodeEnd start(depth == -1 || depth >= m_storage.count() ? m_storage.getFirst() : m_storage[m_storage.count() - depth]);
    if (path->m_names.count()) {
        CNodeStorage &storage = m_storage;
        storage.attach(start.m_node, start.m_name);
        int steps = 0;
        CFDNode *node = 0;
        int last = path->m_names.count() - 1;
        int isEntered = 1;
        for (int i = 0; !isLastStep(i, last) && isEntered; i++) {
            steps++;
            isEntered = enter(path->m_names[i], anyTypeName);
        }
        if (isEntered)
            node = create(path->m_names[last], SFufTypes::instance()->getTopType());
        while (steps--)
            leave();
        storage.removeLast();
        return node;
    }
    return start.m_node;
}
