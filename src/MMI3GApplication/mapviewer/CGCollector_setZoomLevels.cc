/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN7CHBListIiE6insertEiiPKi=0x0806bdc8 _ZN7CHBListIdEixEi=0x08d35678 _ZNK7CHBListIdEixEi=0x08d35678 _ZNK7CHBListIfEixEi=0x08124e74 */
#include "CGCollector.h"

extern const char s_099f8818[] __asm__("s_099f8818");
extern const char s_099f882c[] __asm__("s_099f882c");
extern const char s_099f884c[] __asm__("s_099f884c");
extern const char s_099f8860[] __asm__("s_099f8860");

extern const CHBTraceInfo traceSetZoomLevels __asm__("d_09d83788");

static inline void append(CHBList<int> &list, unsigned value)
{
    list.insert(list.count(), 1, reinterpret_cast<const int *>(&value));
}

void CGCollector::setZoomLevels(const CHBList<double> &levels, const CHBList<double> &optimizedLevels, const CHBList<float> &pitchAngles)
{
    CHBTrace trace(&traceSetZoomLevels);
    int i;
    for (i = 0; i < levels.count(); i++) {
        append(m_zoomLevels, static_cast<unsigned>(levels[i]));
        trace.info(s_099f8818, i, static_cast<unsigned>(levels[i]));
    }
    for (i = 0; i < optimizedLevels.count(); i++) {
        append(m_optimizedZoomLevels, static_cast<unsigned>(optimizedLevels[i]));
        trace.info(s_099f882c, i, static_cast<unsigned>(optimizedLevels[i]));
    }
    for (i = 0; i < pitchAngles.count(); i++) {
        append(m_pitchAngles, static_cast<unsigned>(pitchAngles[i]));
        trace.info(s_099f884c, i, static_cast<unsigned>(pitchAngles[i]));
    }
    if (optimizedLevels.count() < levels.count())
        trace.error(s_099f8860);
    if (m_layers[0].count())
        updateZoomLevels();
}
