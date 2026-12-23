/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CFeatureRefC1EP12CFeatureNode=0x08e5ac24 _Znwj=0x0807e738 _ZN11CNormalTypeC1EPK9CHBString=0x08e75408 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CConstituentNode.h"

void *operator new(unsigned size) throw();

extern const char sourceFileQuotedType[] __asm__("s_0986eaf8");
extern const char sourceFileNormalType[] __asm__("s_0986eba4");
extern const char textQuote[] __asm__("s_0986eb08");

class CFeatureRef {
public:
    CFeatureRef(CFeatureNode *node);
    CFeatureRef(const CFeatureRef &other);
    ~CFeatureRef();
    CFeatureNode *get() const { return m_node; }

private:
    CFeatureNode *m_node;
};

class CFeatureNode {
public:
    virtual ~CFeatureNode();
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
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual int getClass() const;
    const CHBString *getName() const __asm__("FUN_08e740e8");

protected:
    int m_4;
    int m_8;
    const CHBString *m_name;
};

class CNormalType : public CFeatureNode {
public:
    CNormalType(const CHBString *name);
    int isEqual(CFeatureNode *other) __asm__("FUN_08e740f8");
    CFeatureRef getThawed() __asm__("FUN_08e74264");
    CFeatureRef meet(const CFeatureRef &other) __asm__("FUN_08e7555c");
    CFeatureRef getFrozen() __asm__("FUN_08e7592c");
};

class CQuotedType : public CFeatureNode {
public:
    CHBString describe() const __asm__("FUN_08e73e4c");
};

class CNodeState {
public:
    int isFrozen() const __asm__("FUN_08e6dd5c");
};

class CUnificationState {
public:
    static CUnificationState *instance() __asm__("FUN_08e72610");
    int isFrozen() const __asm__("FUN_08e73fb4");

    int m_0[5];
    int m_isQuoted;
};

class CTypeHierarchy {
public:
    static CTypeHierarchy *instance() __asm__("FUN_08e75d9c");
    const CHBString *meet(const CHBString *first, const CHBString *second) __asm__("FUN_08e760c4");
};

extern CNodeState *frozenNode __asm__("d_09a5b244");

CNormalType *castToNormalType(CFeatureNode *node) __asm__("FUN_08e5efdc");

inline int isFrozen()
{
    return frozenNode ? frozenNode->isFrozen() : CUnificationState::instance()->isFrozen();
}

CHBString CQuotedType::describe() const
{
    if (!m_name)
        hbAssertFailed(96, sourceFileQuotedType);
    CHBString text;
    if (m_name)
        return text.append(textQuote).append(*m_name).append(textQuote);
    return text;
}

int CNormalType::isEqual(CFeatureNode *other)
{
    if (!other)
        hbAssertFailed(76, sourceFileNormalType);
    CNormalType *type = castToNormalType(other);
    if (!type)
        hbAssertFailed(78, sourceFileNormalType);
    int hasType = type != 0;
    int hasOther = other != 0;
    if (!(hasType & hasOther))
        return 0;
    return type && m_name == type->getName() && getClass() == other->getClass();
}

CFeatureRef CNormalType::getThawed()
{
    if (!isFrozen() && CUnificationState::instance()->m_isQuoted)
        return CFeatureRef(0);
    return CFeatureRef(this);
}

CFeatureRef CNormalType::meet(const CFeatureRef &other)
{
    const CHBString *name = CTypeHierarchy::instance()->meet(m_name, ((CNormalType *)other.get())->m_name);
    if (!name)
        return CFeatureRef(0);
    return CFeatureRef(new CNormalType(name));
}

CFeatureRef CNormalType::getFrozen()
{
    if (!isFrozen() || CUnificationState::instance()->m_isQuoted)
        return CFeatureRef(0);
    return CFeatureRef(this);
}
