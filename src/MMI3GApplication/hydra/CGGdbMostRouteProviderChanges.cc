/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN7CHBListI13SGRouteChangeEixEi=0x08c99300 _ZN7CHBListI13SGRouteChangeE6removeEii=0x08c99700 */
#include "CGGdbMostRouteProvider.h"

extern const CGnTraceContext traceRequest __asm__("d_09811aac");
extern const char textFalse[] __asm__("s_0981088c");
extern const char textAdministrationNotNull[] __asm__("s_09810ea0");
extern const char textNoAdministration[] __asm__("s_09810ec0");
extern const char textUnmatchedChange[] __asm__("s_09810ef4");
extern const char textDelete[] __asm__("s_09810f38");
extern const char textUnknownChange[] __asm__("s_09810f6c");
extern const char textUnsupportedType[] __asm__("s_09810fa4");

template <> SGRouteChange &CHBList<SGRouteChange>::operator[](int i);
template <> void CHBList<SGRouteChange>::remove(int first, int last);

enum { GnChange = 64 };

void CGGdbMostRouteProvider::request()
{
    CGnTraceScope trace(&traceRequest);
    if (!m_isOperable)
        return;
    CGGdbRouteAdministrationReference administration = getRouteAdministration(0);
    if (!administration.get()) {
        GN_ASSERT(&traceRequest, GnError, 885, textAdministrationNotNull, (textNoAdministration, m_navId));
        return;
    }
    if (m_mrd.m_isProcessing)
        return;
    for (;;) {
        CGGdbRouteElementReference element;
        for (;;) {
            if (m_mrd.m_changes.count() > 0) {
                SGRouteChange change = m_mrd.m_changes[0];
                if (administration->setChanged(change.m_key, change.m_state) >= 0) {
                    m_mrd.m_changes.remove(0, 0);
                    continue;
                }
            }
            administration->getChanged(element);
            if (element.isValid())
                break;
            if (m_mrd.m_changes.count() <= 0)
                return;
            {
                char text[48];
                GN_TRACE(&traceRequest, GnChange, (textUnmatchedChange, m_navId, m_mrd.m_changes[0].format(text)));
            }
            m_mrd.m_changes.remove(0, 0);
        }
        m_mrd.m_key = element->m_key;
        SGRouteChangeState state = element->m_change;
        if (state.isDeleted()) {
            {
                char text[48];
                GN_TRACE(&traceRequest, GnInfo, (textDelete, m_navId, m_mrd.m_key.format(text)));
            }
            administration->remove(m_mrd.m_key);
            administration->notify();
            continue;
        }
        if (state.isChanged()) {
            m_mrd.m_76 = 0;
        } else if (state.hasChangedElements()) {
            m_mrd.m_76 = 1;
        } else {
            GN_ASSERT(&traceRequest, GnError, 993, textFalse, (textUnknownChange, m_navId, state.m_change));
            continue;
        }
        administration->start(m_mrd.m_key, m_mrd.m_76, state.m_offset);
        m_mrd.m_isProcessing = 1;
        switch (element->getType()) {
        case CGGdbRouteElement::Trips:
            if (!m_mrd.m_76)
                requestRoot();
            else
                requestTrips(state.m_offset);
            return;
        case CGGdbRouteElement::Ways:
            if (!m_mrd.m_76)
                requestTrip(m_mrd.m_key);
            else
                requestWays(m_mrd.m_key, state.m_offset);
            return;
        case CGGdbRouteElement::Vectors:
            if (!m_mrd.m_76)
                requestWay(m_mrd.m_key);
            else
                requestVectors(m_mrd.m_key, state.m_offset);
            return;
        default:
            m_mrd.m_isProcessing = 0;
            GN_ASSERT(&traceRequest, GnWarning, 1052, textFalse, (textUnsupportedType, m_navId));
            break;
        }
    }
}
