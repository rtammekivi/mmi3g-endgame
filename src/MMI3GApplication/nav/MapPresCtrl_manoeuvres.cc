/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CRouteStyleC1Eiii=0x08d669fe _ZN15CRouteStyleListC1Ev=0x08110bac _ZN15CRouteStyleListD1Ev=0x08111b44 __fpscr_values=0x09a61230 _ZN10SGPositionC1ERKiS1_=0x080c0750 _ZN10SGPositionD1Ev=0x0834043a _ZN13SGMapViewPortC1Ev=0x08d666bc _ZN14CZoomLevelListC1Ev=0x081231d0 _ZN14CZoomLevelListD1Ev=0x08111b1c _ZN18CManoeuvreViewListC1Ev=0x08085636 _ZN18CManoeuvreViewListD1Ev=0x0808588c _ZN16CRouteDescriptorC1ERKiRK9CHBStringS1_S1_S1_=0x08d66048 _ZN16CRouteDescriptorD1Ev=0x08d6608c _ZN20CRouteDescriptorListC1Ev=0x0816afe4 _ZN20CRouteDescriptorListD1Ev=0x0816adc8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CRouteKeyC1Ev=0x081b030c _ZN9CRouteKeyD1Ev=0x081b0388 _ZN18CAlternativeRoutesD1Ev=0x08563d10 _ZN16CRouteDescriptorC1ERKiRK9CRouteKeyS1_S1_S1_=0x08d66048 _ZN19CReceivedManoeuvresC1ERKS_=0x08d681f0 _ZN19CReceivedManoeuvresD1Ev=0x08111a3c _ZN21COfferedManoeuvreViewC1ERKS_=0x08560a5e */
#include "MapPresCtrl.h"

void requestUpdate(MapPresCtrl *controller, unsigned int id) __asm__("FUN_09062878");

extern const CHBTraceInfo traceManoeuvreViews __asm__("d_09ce0470");
extern const CHBTraceInfo traceAlternativeRoute __asm__("d_09ce056c");
extern const char s_receivedManoeuvres[] __asm__("s_0955f414");
extern const char s_combinedManoeuvre[] __asm__("s_0955f438");
extern const char s_addIntersection[] __asm__("s_0955f458");
extern const char s_addJunctionView[] __asm__("s_0955f478");
extern const char s_viewsAvailableSilently[] __asm__("s_0955f4ac");
extern const char s_viewsAvailable[] __asm__("s_0955f4f8");
extern const char s_requestAlternativeRouteSelect[] __asm__("s_0955f528");
extern const char s_alreadyHighlighted[] __asm__("s_0955f558");
extern const char s_selectIgnored[] __asm__("s_0955f59c");

void MapPresCtrl::updateManoeuvreViewsAvailable()
{
    CHBTrace trace(&traceManoeuvreViews);
    int isCombined = 0;
    int isNew = 0;
    COfferedManoeuvreView previous(offeredManoeuvreView());
    int status = m_app->m_manoeuvresStatus;
    CReceivedManoeuvres manoeuvres(m_app->m_manoeuvres);
    if (status != 2) {
        requestUpdate(this, 0xc0000010);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(s_receivedManoeuvres, manoeuvres.toString().c_str());
    if (m_offeredManoeuvre != manoeuvres.current()) {
        if (m_offeredManoeuvre > 0 && manoeuvres.next() == m_offeredManoeuvre) {
            trace.info(s_combinedManoeuvre);
            isCombined = 1;
        }
        m_offeredView = MANOEUVRE_VIEW_NONE;
        m_offeredManoeuvre = manoeuvres.current();
        isNew = 1;
    }
    for (int i = 0; i < manoeuvres.m_views.count(); i++) {
        int kind = manoeuvres.m_views[i].m_kind;
        switch (kind) {
        case MANOEUVRE_VIEW_FIRST:
            if (m_offeredView == MANOEUVRE_VIEW_NONE) {
                trace.info(s_addIntersection);
                m_offeredView = kind;
            }
            break;
        case MANOEUVRE_VIEW_SECOND:
            if (trace.isEnabled(64))
                trace.debug(s_addJunctionView, manoeuvres.m_views[i].m_instance);
            if (manoeuvres.m_views[i].m_instance == (int)m_viewIndices[2] && canOfferJunction())
                m_offeredView = kind;
            else
                m_offeredView = MANOEUVRE_VIEW_THIRD;
            break;
        }
    }
    if (!isCombined) {
        if (isNew && previous.m_view != MANOEUVRE_VIEW_NONE && m_offeredView != MANOEUVRE_VIEW_NONE) {
            trace.info(s_viewsAvailableSilently, m_offeredView);
            updateOfferedView(offeredManoeuvreView(), 1);
        } else {
            CManoeuvreViewList views;
            views.append(m_offeredView);
            trace.info(s_viewsAvailable, m_offeredView);
            updateManoeuvreViews(views);
        }
    }
}

void MapPresCtrl::requestAlternativeRouteSelect(const int &index)
{
    CHBTrace trace(&traceAlternativeRoute);
    if (m_mode == 6) {
        if (m_activeRoute != index && index >= 0) {
            if (trace.isEnabled(64))
                trace.debug(s_requestAlternativeRouteSelect, index);
            CRouteDescriptorList descriptors;
            CRouteKey key;
            CAlternativeRoutes routes = m_locations.alternativeRoutes();
            if (m_activeRoute >= 0 && m_activeRoute < routes.count()) {
                key.set(routes[m_activeRoute].m_legs[0].m_0, routes[m_activeRoute].m_legs[0].m_4,
                        routes[m_activeRoute].m_legs[0].m_8, routes[m_activeRoute].m_legs[0].m_12);
                descriptors.append(CRouteDescriptor(4, key, 4, 1, 1));
            }
            if (index < routes.count() && routes[index].m_legs.count() > 0) {
                key.set(routes[index].m_legs[0].m_0, routes[index].m_legs[0].m_4, routes[index].m_legs[0].m_8,
                        routes[index].m_legs[0].m_12);
                descriptors.append(CRouteDescriptor(4, key, 8, 1, 1));
            }
            if (descriptors.count() > 0)
                setRouteDescriptors(descriptors);
        } else {
            trace.info(s_alreadyHighlighted, index);
        }
        m_activeRoute = index;
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_selectIgnored);
    }
}
