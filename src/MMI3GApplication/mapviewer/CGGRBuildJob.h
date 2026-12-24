#ifndef CGGRBUILDJOB_H
#define CGGRBUILDJOB_H

#pragma interface

#include "CGGRJobContext.h"

class CGGRTile;

class CGGRJobBase {
public:
    CGGRJobBase(int kind);
    virtual ~CGGRJobBase();
    virtual void execute();
    virtual void cancel();

private:
    int m_base[5];
};

struct SGGRBuildTile {
    void setAge(float age) { m_age = age; }
    int isQueued() const __asm__("FUN_092cfd5c");

    int m_0[85];
    float m_age;
};

class CGGRBuildJob : public CGGRJobBase {
public:
    CGGRBuildJob(SGGRBuildTile *tile, const SGGRJobTarget *target, const SGGRJobTransform &transform, float scale, int graphics, int level, int listener);
    virtual ~CGGRBuildJob();
    virtual void execute();
    virtual void cancel();

private:
    SGGRBuildTile *m_tile;
    CGMapRenderTarget m_target;
    CGGRStopFlag m_isStopped;
    SGGRJobTransform m_transform;
    SGGRJobContext m_context;
    int m_listener;
};

void buildLists(SGGRBuildTile *tile, SGGRJobContext *context) __asm__("FUN_092d11ec");

#endif
