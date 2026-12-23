/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 memset=0x0804b7cc _ZN11CGGRJobBaseC2Ei=0x0931f7a4 _ZN11CGGRJobBaseD2Ev=0x0931f7ec _ZN17CGMapRenderTargetC1Ev=0x08d0678c _ZN14SGGRJobContextC1EP17CGMapRenderTargetPK12CGGRStopFlagPKiffPK16SGGRJobTransformS9_S9_iiiiiPK13SGGRJobTargeti=0x092efdf8 _ZTV12CGGRBuildJob=0x09a07e78 _ZN12CGGRBuildJobC1EP13SGGRTileStatePK13SGGRJobTargetRK16SGGRJobTransformfiii=0x092d9c48 _ZN12CGGRBuildJobD1Ev=0x092d9b10 _ZN12CGGRBuildJobD0Ev=0x092d9ba4 _ZN12CGGRBuildJob7executeEv=0x092d9e2c */
#pragma interface

#include "CGGRJobContext.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceExecute __asm__("d_09d8997c");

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

struct SGGRTileState {
    void setAge(float age) { m_age = age; }

    int m_0[85];
    float m_age;
};

class CGGRBuildJob : public CGGRJobBase {
public:
    CGGRBuildJob(SGGRTileState *tile, const SGGRJobTarget *target, const SGGRJobTransform &transform, float scale, int graphics, int level, int listener);
    virtual ~CGGRBuildJob();
    virtual void execute();
    virtual void cancel();

private:
    SGGRTileState *m_tile;
    CGMapRenderTarget m_target;
    CGGRStopFlag m_isStopped;
    SGGRJobTransform m_transform;
    SGGRJobContext m_context;
    int m_listener;
};

void buildLists(SGGRTileState *tile, SGGRJobContext *context) __asm__("FUN_092d11ec");

class CGGRBuildNotification {
public:
    void create(int listener) __asm__("FUN_092d9afe");
    void send() __asm__("FUN_092d9df0");

private:
    int m_listener;
};

CGGRBuildJob::CGGRBuildJob(SGGRTileState *tile, const SGGRJobTarget *target, const SGGRJobTransform &transform, float scale, int graphics, int level, int listener)
    : CGGRJobBase(18), m_tile(tile), m_transform(transform),
      m_context(&m_target, &m_isStopped, target->m_164, scale, 0.0f, &m_transform, target->view(), target->screen(), graphics, 0, 0, level, 0, target, 0),
      m_listener(listener)
{
    m_tile->setAge(-1.0f);
}

CGGRBuildJob::~CGGRBuildJob()
{
    m_listener = 0;
}

void CGGRBuildJob::execute()
{
    CHBTrace trace(&traceExecute);
    buildLists(m_tile, &m_context);
    if (m_listener) {
        CGGRBuildNotification notification;
        notification.create(m_listener);
        notification.send();
    }
}
