/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CGGR2DRenderJob=0x09a0df10 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CGGRJobBaseC2Ei=0x0931f7a4 _ZN16CG3DRectangleSetC1Ev=0x08d0b770 _ZN13CG3DRectangleC1ERK11CScreenRect=0x08d0b6cc _ZN16CG3DRectangleSet3addERK13CG3DRectangle=0x08d0cb90 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN7CHBListI13CG3DRectangleEixEi=0x08d0b970 _ZN15CGGR2DRenderJobC1EP18CG2DSurfacePainter=0x0931fbb0 _ZN15CGGR2DRenderJob7executeEv=0x0931facc _ZN15CGGR2DRenderJob5onJobEiP11CGGRJobBase=0x0931fb78 _ZN17SGGRRenderOptionsC1Ev=0x0931fa94 _ZN21CGGRInstanceGroupListC2Ev=0x0805f2ec pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#include "CGGR2DRenderJob.h"

extern const CHBTraceInfo traceExecute __asm__("d_09d8a5f4");
extern const CHBTraceInfo traceConstructor __asm__("d_09d8a5dc");
extern const CScreenRect nullRect __asm__("d_09d0f298");
extern const char textCanceled[] __asm__("d_09a0df28");
extern const char fileCGGR2DRenderJob[] __asm__("s_09a0df44");

void SGGRRenderOptions::unite(const SGGRRenderOptions &other)
{
    m_flags |= other.m_flags;
    m_kind = other.m_kind;
    m_layers |= other.m_layers;
}

void CGGR2DRenderJob::execute()
{
    CHBTrace trace(&traceExecute);
    if (m_queue)
        m_queue->release();
    if (!m_isCanceled.isSet()) {
        if (m_offset.x() != nullScreenPoint.x() || m_offset.y() != nullScreenPoint.y())
            m_painter->scroll(m_offset);
        m_painter->paint(m_groups, m_area, m_isCanceled, m_options, m_areas, m_shown);
    } else {
        trace.info(textCanceled);
    }
}

void CGGR2DRenderJob::onJob(int event, CGGRJobBase *job)
{
    switch (event) {
    case Canceled:
    case Cleared:
        if (m_queue)
            m_queue->release();
        m_isCanceled.set();
    }
}

CGGR2DRenderJob::CGGR2DRenderJob(CG2DSurfacePainter *painter)
    : CGGRJobBase(2), m_painter(painter), m_area(nullRect), m_offset(0, 0)
{
    CHBTrace trace(&traceConstructor);
}

void CGGR2DRenderJob::start(CGGRInstanceGroups &groups, const CScreenRect &area, const SGGRRenderOptions &options)
{
    if (!area.size().width() || !area.size().height())
        hbAssertFailed(70, fileCGGR2DRenderJob);
    m_area = area;
    m_options.unite(options);
    m_groups.swap(groups);
    if (m_queue) {
        m_queue->remove(this);
        m_queue->insert(this);
    }
}

void moveRectangles(CG3DRectangleSet &areas, const CScreenPoint &offset)
{
    int count = areas.count();
    for (int i = 0; i < count; i++)
        moveRectangle(areas[i], offset);
}

void CGGR2DRenderJob::scroll(const CScreenPoint &offset)
{
    m_offset += offset;
    moveRectangles(m_areas, CScreenPoint(offset));
    moveRectangles(m_shown, CScreenPoint(offset));
}

void CGGR2DRenderJob::update(CGGRInstanceGroups &groups, const CScreenRect &area, const CScreenRect &shown, const SGGRRenderOptions &options)
{
    m_areas.add(CG3DRectangle(area));
    if (shown.size().width() && shown.size().height()) {
        m_shown.add(CG3DRectangle(shown));
        m_options.unite(options);
    }
    m_groups.swap(groups);
    if (m_queue) {
        m_queue->remove(this);
        m_queue->insert(this);
    }
}

void CGGRJobQueue::notify(int event, CGGRJobBase *job)
{
    for (CGGRJobBase *current = m_first; current; current = current->m_next)
        current->onJob(event, job);
}

void signalJobEvent(int event) __asm__("FUN_08083dcc");

void CGGRJobQueue::append(CGGRJobBase *job)
{
    if (job) {
        job->m_queue = this;
        pthread_mutex_lock((CHBMutex *)m_mutex);
        notify(job->m_state, job);
        insert(job);
        if (job->m_state == Exclusive)
            m_current = job;
        pthread_mutex_unlock((CHBMutex *)m_mutex);
        signalJobEvent(m_event);
    }
}
