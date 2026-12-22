#ifndef CGNAVRTNODE_H
#define CGNAVRTNODE_H

#pragma interface

#include "CGNavDevTypes.h"

class CGNavRTNode;
class CGNavRTVisitor;

class CGNavRTNodeList {
public:
    CGNavRTNodeList();
    ~CGNavRTNodeList();
    int count() const { return m_count; }
    CGNavRTNode *&at(int index) __asm__("FUN_0805f3e4");
    int indexOf(CGNavRTNode *const &node) const __asm__("FUN_0807be4c");
    void append(CGNavRTNode *const &node) __asm__("FUN_0805f580");
    void remove(int first, int last) __asm__("FUN_080772e0");
    void resize(int count, CGNavRTNode *const &node) __asm__("FUN_080774b0");
    void squeeze() __asm__("FUN_0808d7e0");

private:
    int m_count;
    int m_4[3];
};

class CGNavRTNode {
public:
    enum Level { LEVEL_NONE = -1, LEVEL_ROOT, LEVEL_ROUTE, LEVEL_2, LEVEL_STREET, LEVEL_SEGMENT };

    virtual ~CGNavRTNode();
    virtual int isContainer() const;
    virtual int accept(CGNavRTVisitor *visitor) = 0;
    virtual CHBString toString() const;
    virtual void removeChilds();
    virtual void removeChild(CGNavRTNode *node);
    virtual void addChild(CGNavRTNode *node);
    virtual int childLevel() const;
    const int &routeType() const { return m_segment.m_routeType; }
    const int &isExpandable() const { return m_segment.m_isExpandable; }
    const CGSegmentId &segmentId() const { return m_segment.m_id; }
    int childCount() const { return m_childs.count(); }
    CGNavRTNode *child(int index) { return m_childs.at(index); }

    int m_level;
    CGRouteSegment m_segment;
    CGNavRTNodeList m_childs;
    CGNavRTNode *m_parent;
};

class CGNavRTContainer : public CGNavRTNode {
public:
    CGNavRTContainer();
    explicit CGNavRTContainer(int level);
    virtual ~CGNavRTContainer();
    virtual int accept(CGNavRTVisitor *visitor) __asm__("FUN_08d87918");
};

class CGNavRTLevel3List : public CGNavRTNode {
public:
    virtual ~CGNavRTLevel3List();
    virtual int accept(CGNavRTVisitor *visitor);
    virtual CHBString toString() const;
    virtual int childLevel() const;
};

class CGNavRTLevelXList : public CGNavRTNode {
public:
    virtual ~CGNavRTLevelXList();
    virtual int accept(CGNavRTVisitor *visitor);
    virtual CHBString toString() const;
    virtual int childLevel() const;
};

#endif
