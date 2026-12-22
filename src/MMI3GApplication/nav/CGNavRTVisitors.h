#ifndef CGNAVRTVISITORS_H
#define CGNAVRTVISITORS_H

#pragma interface

#include "CGNavRTNode.h"

class CGNavRTVisitor {
public:
    virtual ~CGNavRTVisitor();
    virtual int visit(CGNavRTNode *node);
    virtual void enter(CGNavRTNode *node);
    virtual void leave(CGNavRTNode *node);
    virtual int visitLevel3(CGNavRTNode *list);
    virtual void enterLevel3(CGNavRTNode *list);
    virtual void leaveLevel3(CGNavRTNode *list);
    virtual int visitLevelX(CGNavRTNode *list);
    virtual void enterLevelX(CGNavRTNode *list);
    virtual void leaveLevelX(CGNavRTNode *list);
};

class CGNavRTPrintTree : public CGNavRTVisitor {
public:
    virtual ~CGNavRTPrintTree();
    virtual int visit(CGNavRTNode *node);
    virtual void enter(CGNavRTNode *node);
    virtual void leave(CGNavRTNode *node);
    virtual int visitLevel3(CGNavRTNode *list);
    virtual void enterLevel3(CGNavRTNode *list);
    virtual void leaveLevel3(CGNavRTNode *list);

private:
    int m_depth;
};

class CGNavRTFindSegment : public CGNavRTVisitor {
public:
    explicit CGNavRTFindSegment(const CGSegmentId &segmentId);
    const int &isFound() const { return m_isFound; }
    CGNavRTNode *node() const { return m_node; }
    virtual ~CGNavRTFindSegment();
    virtual int visit(CGNavRTNode *node);

private:
    int m_depth;
    CGSegmentId m_segmentId;
    int m_isFound;
    int m_foundDepth;
    CGNavRTNode *m_node;
};

class CGNavRTFindExpandableCurrent : public CGNavRTVisitor {
public:
    virtual ~CGNavRTFindExpandableCurrent();
    virtual int visit(CGNavRTNode *node);

private:
    int m_level;
    int m_isFound;
    CGNavRTNode *m_node;
};

class CGNavRTFindExpandableTrails : public CGNavRTVisitor {
public:
    virtual ~CGNavRTFindExpandableTrails();
    virtual int visit(CGNavRTNode *node);

private:
    int m_level;
    int m_isFound;
    CGNavRTNode *m_node;
};

class CGNavRTFindCurrent : public CGNavRTVisitor {
public:
    virtual ~CGNavRTFindCurrent();
    virtual int visit(CGNavRTNode *node);

private:
    int m_level;
    int m_isFound;
    CGNavRTNode *m_node;
    int m_index;
};

class CGNavRTFindLevelXList : public CGNavRTVisitor {
public:
    virtual ~CGNavRTFindLevelXList();
    virtual int visitLevelX(CGNavRTNode *list);

private:
    int m_isFound;
    CGNavRTNode *m_node;
    int m_level;
};

class CGNavRTFindDistance : public CGNavRTVisitor {
public:
    virtual ~CGNavRTFindDistance();
    virtual int visitLevel3(CGNavRTNode *list);
    virtual int visitLevelX(CGNavRTNode *list);

private:
    int m_isFound;
    int m_distance;
    int m_level3Index;
    int m_level4Index;
    CGNavRTNode *m_level3Node;
    CGNavRTNode *m_level4Node;
};

class CGNavRTCollector : public CGNavRTVisitor {
protected:
    int m_isFound;
    CGNavDevSegments m_segments;
};

class CGNavRTCollectRoutes : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectRoutes();
    virtual int visit(CGNavRTNode *node);
};

class CGNavRTCollectWays : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectWays();
    virtual int visit(CGNavRTNode *node);
};

class CGNavRTCollectTrails : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectTrails();
    virtual int visit(CGNavRTNode *node);

private:
    int m_hasParent;
    int m_isExpandable;
};

class CGNavRTCollectBlocks : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectBlocks();
    virtual int visit(CGNavRTNode *node);
};

class CGNavRTCollectAlternatives : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectAlternatives();
    virtual int visit(CGNavRTNode *node);
};

class CGNavRTCollectPrevious : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectPrevious();
    virtual int visit(CGNavRTNode *node);
};

class CGNavRTCollectGuidedTours : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectGuidedTours();
    virtual int visit(CGNavRTNode *node);

private:
    int m_hasParent;
    int m_isExpandable;
};

class CGNavRTCollectLevel3List : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectLevel3List();
    virtual int visitLevel3(CGNavRTNode *list);
};

class CGNavRTCollectLevelXList : public CGNavRTCollector {
public:
    virtual ~CGNavRTCollectLevelXList();
    virtual int visitLevelX(CGNavRTNode *list);

private:
    int m_level;
};

#endif
