/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListI11TGReferenceI11IGTileLayerEE6resizeEiRKS2_=0x0925d670 _ZN7CHBListI11TGReferenceI11IGTileLayerEE7squeezeEv=0x0925bd9c _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ev=0x0925a714 _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925be50 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGCollector.h"

extern const CHBTraceInfo traceTimerElapsed __asm__("d_09d83bc8");
extern const char s_errorTimerElapsed[] __asm__("s_099fa660");

enum { Trace_Debug = 64 };

class CGLayerErrorTimer {
public:
    virtual ~CGLayerErrorTimer();
    virtual void timerElapsed() __asm__("FUN_092678f0");

private:
    int m_listener[4];
    IGCollector *m_collector;
    CGTileLayerList m_layers;
    int m_timer[4];
    int m_isRunning;
    int m_progress;
    int m_mutex[2];
    int m_layersMutex[2];
};

static inline void append(CGTileLayerList &layers, const CGTileLayerPointer &layer)
{
    layers.insert(layers.count(), 1, &layer);
}

void CGLayerErrorTimer::timerElapsed()
{
    CHBTrace trace(&traceTimerElapsed);
    if (trace.isEnabled(Trace_Debug))
        trace.debug(s_errorTimerElapsed, m_isRunning, m_layers.count(), m_progress);
    m_isRunning = 0;
    CGMutexGuard guard(m_mutex);
    CGTileLayerList failed;
    {
        CGMutexGuard layersGuard(m_layersMutex);
        int i = m_layers.count();
        if (!i || i <= m_progress)
            return;
        while (--i != -1) {
            int k = failed.count();
            while (--k != -1) {
                if (m_layers[i]->id() == failed[k]->id())
                    break;
            }
            if (k < 0)
                append(failed, m_layers[i]);
        }
        m_progress = 0;
        m_layers.resize(0, CGTileLayerPointer());
        m_layers.squeeze();
    }
    m_collector->handleErrors(failed);
}
