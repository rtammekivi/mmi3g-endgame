/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN22CGGdbRawRouteReferenceC1Ev=0x08c90248 _ZN28CGGdbConvertedRouteReferenceC1Ev=0x08c901b4 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 _ZN20SGGdbRouteConversionC1Ev=0x08c907cc _ZN7CHBListI15SGGdbRouteLayerEC1Ev=0x08c90564 _ZN7CHBListI15SGGdbRouteLayerED1Ev=0x08c90990 _ZN7CHBListI20SGGdbRouteConversionED1Ev=0x08c909e4 _Z10hbListCopyI15SGGdbRouteLayerEvPT_PKS1_i=0x08c90f70 _Z10hbListCopyI20SGGdbRouteConversionEvPT_PKS1_i=0x08c90c44 _ZN7CHBListI15SGGdbRouteLayerE7reserveEi=0x08c9101c _ZN7CHBListI20SGGdbRouteConversionE7reserveEi=0x08c90d50 _ZN7CHBListI15SGGdbRouteLayerE6resizeEiRKS0_=0x08c910f4 _ZN7CHBListI15SGGdbRouteLayerE6insertEiiPKS0_=0x08c9320c _ZN7CHBListI20SGGdbRouteConversionE6insertEiiPKS0_=0x08c92c68 _ZN9CGGdbListI15SGGdbRouteLayerE10removeLastEv=0x08c905ae _ZN9CGGdbListI20SGGdbRouteConversionE10removeLastEv=0x08c905bc */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteController.h"

extern const char sourceFileGdbRoute[] __asm__("s_0980d3b0");

template <class T> void hbListCopy(T *to, const T *from, int n)
{
    if ((to == 0 || from == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileGdbRoute);
        return;
    }
    while (n-- > 0)
        to[n] = from[n];
}

SGGdbRouteConversion::SGGdbRouteConversion()
{
    m_0 = 0;
    m_4 = 0;
    m_8 = 0;
    m_rawRouteId = 0;
    m_startTime = 0;
    m_level = -1;
    m_64 = -1;
    m_firstRawPoint = 0;
    m_lastRawPoint = 0;
    m_firstPoint = 0;
    m_lastPoint = 0;
    m_rawOffset = 0;
}

void SGGdbRouteConversion::resetReusedRoute()
{
    m_reusedRoute = CGGdbConvertedRouteReference();
    m_firstRawPoint = 0;
    m_lastRawPoint = 0;
    m_firstPoint = 0;
    m_lastPoint = 0;
    m_rawOffset = 0;
}

void SGGdbRouteConversion::reset()
{
    m_route = CGGdbConvertedRouteReference();
    resetReusedRoute();
}

template void hbListCopy(SGGdbRouteLayer *to, const SGGdbRouteLayer *from, int n);
template void hbListCopy(SGGdbRouteConversion *to, const SGGdbRouteConversion *from, int n);
template CHBList<SGGdbRouteLayer>::CHBList();
template CHBList<SGGdbRouteLayer>::~CHBList();
template void CHBList<SGGdbRouteLayer>::reserve(int n);
template void CHBList<SGGdbRouteLayer>::resize(int n, const SGGdbRouteLayer &fill);
template void CHBList<SGGdbRouteLayer>::insert(int index, int n, const SGGdbRouteLayer *values);
template CHBList<SGGdbRouteConversion>::~CHBList();
template void CHBList<SGGdbRouteConversion>::reserve(int n);
template void CHBList<SGGdbRouteConversion>::insert(int index, int n, const SGGdbRouteConversion *values);
template void CGGdbList<SGGdbRouteLayer>::removeLast();
template void CGGdbList<SGGdbRouteConversion>::removeLast();
