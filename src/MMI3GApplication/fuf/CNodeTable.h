#ifndef CNODETABLE_H
#define CNODETABLE_H

#pragma interface

#include "CPatternType.h"

class CPatternKey {
public:
    ~CPatternKey();

private:
    int m_0;
};

class CPatternTableBase {
public:
    virtual ~CPatternTableBase();
    int first() const __asm__("FUN_08c7bdbc");
    int next(int position) const __asm__("FUN_08c7bd84");
};

class CPatternKeyTable : public CPatternTableBase {
public:
    virtual ~CPatternKeyTable();
    CPatternKey *&operator[](int position) __asm__("FUN_08e66fe0");
};

class CHBTraceInfo;
extern const CHBTraceInfo patternPathTrace __asm__("d_09d11558");

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();

private:
    int m_0;
};

class CFeatureTable {
public:
    int first() const __asm__("FUN_08c7c3fc");

private:
    int m_0[7];
};

class CBranchState {
public:
    ~CBranchState();
};

class CPathState {
public:
    ~CPathState();
};

struct SPatternPath {
    int m_0;
    CPathState *m_state;
};

class CPatternPathList {
public:
    ~CPatternPathList();
    int count() const { return m_count; }
    SPatternPath &getLast() __asm__("FUN_08e6f6dc");
    void removeLast() __asm__("FUN_08e6f2d2");

private:
    int m_count;
    int m_4[5];
};

class CPatternPaths {
public:
    CPatternPaths(void *node);
    ~CPatternPaths();

private:
    int m_0;
    CPathState *m_state;
    CPatternPathList m_list;
};

class CPatternCursor {
public:
    CPatternCursor(void *node);
    ~CPatternCursor();

private:
    int m_0[6];
};

class CFeatureNodeBase {
public:
    CFeatureNodeBase();
    virtual ~CFeatureNodeBase();
};

class CGraphNode : public CFeatureNodeBase {
public:
    CGraphNode();
    virtual ~CGraphNode();

private:
    CPatternPaths m_paths;
    CBranchState *m_state;
    int m_40;
    CPatternCursor m_cursor;
    int m_68;
    CFeatureRef m_value;
};

#endif
