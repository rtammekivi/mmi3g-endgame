/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Z13directionMaskh=0x08d05054 _ZN12CGLanePresetC1Ehhhh=0x08d05594 _Z10hbListCopyI12CGLaneVertexEvPT_PKS1_i=0x08d05600 _ZN7CHBListI12CGLaneVertexE6insertEiiPKS0_=0x08d05744 _ZNK14CGLaneImageSet9hasImagesEv=0x08d05704 _ZN23CGMapLaneRecommendation8setLanesERK7CHBListI10CGLaneDataE=0x08d064f8 _ZN7CHBListI10CGLaneDataEixEi=0x08d056cc _ZNK7CHBListI10CGLaneDataEixEi=0x080c1678 _ZN7CHBListI10CGLaneDataEaSERKS1_=0x08101824 */
#include "CGMapLaneRecommendation.h"
#include "CHBTrace.h"

extern const char s_0982e930[] __asm__("s_0982e930");
extern const char s_0982e99c[] __asm__("s_0982e99c");
extern const char s_0982e9f0[] __asm__("s_0982e9f0");
extern const char s_0982ea14[] __asm__("s_0982ea14");
extern const char s_0982ea38[] __asm__("s_0982ea38");
extern const unsigned char laneDirections[9] __asm__("d_0982eb30");
extern const CHBTraceInfo traceSetLanes __asm__("d_09d0c870");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
bool operator==(const CHBList<CGLaneData> &a, const CHBList<CGLaneData> &b) __asm__("FUN_081016f0");

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, s_0982e930);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void hbListCopy(CGLaneVertex *to, const CGLaneVertex *from, int count);
template void CHBList<CGLaneVertex>::insert(int index, int count, const CGLaneVertex *values);
template <> CGLaneData &CHBList<CGLaneData>::operator[](int i);
template <> const CGLaneData &CHBList<CGLaneData>::operator[](int i) const;
template <> CHBList<CGLaneData> &CHBList<CGLaneData>::operator=(const CHBList<CGLaneData> &other);

unsigned directionMask(unsigned char direction)
{
    unsigned index = 0;
    while (direction != laneDirections[index]) {
        index++;
        if (index > 8)
            break;
    }
    return 1 << index;
}

CGLanePreset::CGLanePreset(unsigned char type, unsigned char direction, unsigned char highlight, unsigned char shape)
    : m_type(type), m_direction(direction), m_highlight(highlight), m_shape(shape)
{
}

int CGLaneImageSet::hasImages() const
{
    int isLoaded = 0;
    if ((m_day && m_day->m_size.isValid()) || (m_night && m_night->m_size.isValid()))
        isLoaded = 1;
    return isLoaded;
}

int CGMapLaneRecommendation::setLanes(const CHBList<CGLaneData> &lanes)
{
    CHBTrace trace(&traceSetLanes);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < lanes.count(); i++) {
            const CGLaneData &lane = lanes[i];
            trace.info(s_0982e99c, i, lane.m_type, lane.m_direction1, lane.m_multiDirection1, lane.m_highlight);
            trace.info(s_0982e9f0, lane.m_direction2, lane.m_multiDirection2);
            trace.info(s_0982ea14, lane.m_direction3, lane.m_multiDirection3);
            trace.info(s_0982ea38, lane.m_direction4, lane.m_multiDirection4);
        }
    }
    int isChanged = lanes == m_lanes;
    isChanged ^= 1;
    if (isChanged) {
        m_lanes = lanes;
        for (int i = m_lanes.count() - 1; i >= 0; i--) {
            if (m_lanes[i].m_multiDirection2 && !m_lanes[i].m_direction1)
                m_lanes[i].m_direction1 = m_lanes[i].m_direction2;
        }
    }
    return isChanged;
}
