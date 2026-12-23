#ifndef CARC_H
#define CARC_H

#pragma interface

#include "CFeatureNode.h"

class CArcList {
public:
    CArcList();
    ~CArcList();
    void append(const CFeatureRef &value) __asm__("FUN_08e5c534");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CFeatureRef *m_data;
    CFeatureNode *m_default;
};

extern const CFeatureRef defaultArcTarget __asm__("d_09d115c4");

class CArc : public CFufNode {
public:
    CArc(const CHBString *name, CFufObject *source);
    virtual ~CArc();
    CHBString getName() const __asm__("FUN_08e73104");
    void completeTargets() __asm__("FUN_08e73590");

private:
    const CHBString *m_name;
    SNodeRange m_range;
    CArcList m_targets;
    CFufObject *m_source;
    const CHBString *m_44;
    CFufObject *m_48;
};

class CCurNode : public CKeyNode {
public:
    CCurNode();
    CCurNode(const CHBString *key);
    int isFree() __asm__("FUN_08e71080");
    void mark() __asm__("FUN_08e710f4");
    void refreshMark() __asm__("FUN_08e7113c");
    void clearMark() __asm__("FUN_08e71190");
    const CHBString *getKey() const { return m_key; }

private:
    unsigned short m_mark;
    unsigned short m_freeMark;
};

#endif
