#ifndef CGGR2DRENDERJOB_H
#define CGGR2DRENDERJOB_H

#pragma interface

#include "CGGRImageInstance.h"
#include "CG3DRectangleSet.h"

class CGGRJobQueue;

class CGGRJobBase {
public:
    enum { Canceled = 1, Finished, Cleared };

    CGGRJobBase(int kind);
    virtual ~CGGRJobBase();
    virtual void execute();
    virtual void onJob(int event, CGGRJobBase *job);

    int m_kind;
    CGGRJobQueue *m_queue;
    CGGRJobBase *m_next;
    CGGRJobBase *m_previous;
    int m_state;
};

class CGGRJobQueue {
public:
    enum { Exclusive = 2 };

    void notify(int event, CGGRJobBase *job) __asm__("FUN_0931dd50");
    void insert(CGGRJobBase *job) __asm__("FUN_0931dd86");
    void append(CGGRJobBase *job) __asm__("FUN_0931ddb4");
    void remove(CGGRJobBase *job) __asm__("FUN_0931df14");
    void release() __asm__("FUN_0931dfcc");

private:
    CGGRJobBase *m_first;
    CGGRJobBase *m_last;
    int m_mutex[3];
    CGGRJobBase *m_current;
    unsigned short m_event;
};

struct SGGRRenderOptions {
    SGGRRenderOptions();
    void unite(const SGGRRenderOptions &other) __asm__("FUN_0931faaa");

    unsigned m_flags;
    int m_kind;
    unsigned m_layers;
};

class CGGRInstanceGroupList : public CHBList<CGGRImageInstanceGroup *> {
public:
    CGGRInstanceGroupList();
    CGGRInstanceGroupList(int capacity);
    ~CGGRInstanceGroupList() __asm__("FUN_0805f374");
};

class CGGRInstanceGroups : public CGGRInstanceGroupList {
public:
    CGGRInstanceGroups() { m_default = 0; }
    CGGRInstanceGroups(int capacity) : CGGRInstanceGroupList(capacity) { m_default = 0; }
    void swap(CGGRInstanceGroups &other) __asm__("FUN_0842be74");
};

void moveRectangle(CG3DRectangle &area, const CScreenPoint &offset) __asm__("FUN_0931fcec");
void moveRectangles(CG3DRectangleSet &areas, const CScreenPoint &offset) __asm__("FUN_0931fd1c");

class CGGRCancelFlag {
public:
    CGGRCancelFlag() : m_isSet(0) {}
    int isSet() const { return m_isSet; }
    void set() { m_isSet = 1; }

private:
    int m_isSet;
};

class CG2DSurfacePainter {
public:
    void scroll(const CScreenPoint &offset) __asm__("FUN_0931598c");
    void paint(CGGRInstanceGroups &groups, const CScreenRect &area, const CGGRCancelFlag &isCanceled, const SGGRRenderOptions &options, const CG3DRectangleSet &areas, const CG3DRectangleSet &shown) __asm__("FUN_0931aa40");
};

class CGGR2DRenderJob : public CGGRJobBase {
public:
    CGGR2DRenderJob(CG2DSurfacePainter *painter);
    virtual ~CGGR2DRenderJob();
    virtual void execute();
    virtual void onJob(int event, CGGRJobBase *job);
    void start(CGGRInstanceGroups &groups, const CScreenRect &area, const SGGRRenderOptions &options) __asm__("FUN_0931fc50");
    void scroll(const CScreenPoint &offset) __asm__("FUN_0931fd64");
    void update(CGGRInstanceGroups &groups, const CScreenRect &area, const CScreenRect &shown, const SGGRRenderOptions &options) __asm__("FUN_0931fdc0");

private:
    CG2DSurfacePainter *m_painter;
    CGGRInstanceGroups m_groups;
    CScreenRect m_area;
    CScreenPoint m_offset;
    SGGRRenderOptions m_options;
    CGGRCancelFlag m_isCanceled;
    CG3DRectangleSet m_areas;
    CG3DRectangleSet m_shown;
};

#endif
