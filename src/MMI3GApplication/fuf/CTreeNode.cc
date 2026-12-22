/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBStringD1Ev=0x08077774 _ZN9CTreeNodeC1EPS_RK9CHBString=0x08e5a354 */
#include "CHBString.h"

void *operator new(unsigned size) throw();

struct SAttribute {
    CHBString m_name;
    CHBString m_value;
};

class CAttributeList {
public:
    CAttributeList &operator=(const CAttributeList &other) __asm__("FUN_08e76744");
    SAttribute &operator[](int index) __asm__("FUN_0868accc");
    void clear() __asm__("FUN_08824410");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

class CTreeNode;

class CTreeNodes {
public:
    CTreeNode *&operator[](unsigned index) __asm__("FUN_0805f3e4");
    unsigned count() const { return m_count; }

private:
    unsigned m_count;
    int m_4[3];
};

class CTreeNode {
public:
    CTreeNode(CTreeNode *parent, const CHBString &name);
    virtual ~CTreeNode();
    CTreeNode &operator=(const CTreeNode &other) __asm__("FUN_08e76784");
    const CTreeNode *getChild(unsigned index) const __asm__("FUN_08e76638");
    void clear() __asm__("FUN_08e76838");

private:
    int m_4;
    CTreeNodes m_children;
    CHBString m_name;
    CHBString m_value;
    CAttributeList m_attributes;
    CAttributeList m_parameters;
};

CTreeNode &CTreeNode::operator=(const CTreeNode &other)
{
    if (this != &other) {
        if (other.m_name.length())
            m_name = other.m_name;
        m_value = other.m_value;
        m_attributes = other.m_attributes;
        m_parameters = other.m_parameters;
        for (unsigned i = 0; i < other.m_children.count(); i++) {
            const CTreeNode *child = other.getChild(i);
            CTreeNode *copy = new CTreeNode(this, child->m_name);
            *copy = *child;
        }
    }
    return *this;
}

void CTreeNode::clear()
{
    m_name = CHBString();
    m_value = CHBString();
    CAttributeList &attributes = m_attributes;
    int i;
    for (i = 0; i < m_attributes.count();) {
        SAttribute &attribute = attributes[i++];
        attribute.m_name = CHBString();
        attribute.m_value = CHBString();
    }
    attributes.clear();
    CAttributeList &parameters = m_parameters;
    for (i = 0; i < m_parameters.count();) {
        SAttribute &parameter = parameters[i++];
        parameter.m_name = CHBString();
        parameter.m_value = CHBString();
    }
    parameters.clear();
    for (unsigned i = 0; i < m_children.count(); i++)
        delete m_children[i];
}
