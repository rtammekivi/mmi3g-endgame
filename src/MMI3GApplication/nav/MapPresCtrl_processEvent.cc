/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7SGPointC1Eii=0x08d66366 _ZN19CConfiguredViewListC1ERKS_=0x08166d9c _ZN19CConfiguredViewListD1Ev=0x08111c00 _ZN18CManoeuvreViewListC1Ev=0x08085636 _ZN18CManoeuvreViewListD1Ev=0x0808588c _ZN12LocationListC1ERKS_=0x081168cc _ZN12LocationListD1Ev=0x08111784 _ZN18ScreenViewPortListD1Ev=0x0855e1ec _ZN8BoolListC1ERKS_=0x08113928 _ZN8BoolListD1Ev=0x08111b6c _ZN11ScreenPointC1Ev=0x0856025c _ZN10CPOIFilterC1ERKS_=0x08565320 _ZN10CPOIFilterD1Ev=0x08111b94 _ZN14VisiblePOIListC1Ev=0x08560c58 _ZN14VisiblePOIListD1Ev=0x08562a64 _ZN8CMapInfoC1ERKS_=0x08d68034 _ZN8CMapInfoD1Ev=0x0811233c _ZN9InfoEntryD1Ev=0x0855e2d8 __fpscr_values=0x09a61230 */
#include "MapPresCtrl.h"

class ScreenViewPortList {
public:
    ~ScreenViewPortList();

private:
    int m_0[7];
};

struct VisiblePOI {
    int m_type;
    int m_visible;
};

class VisiblePOIList {
public:
    VisiblePOIList();
    ~VisiblePOIList();
    void append(const VisiblePOI &poi) __asm__("FUN_085667e8");

private:
    int m_0[5];
};

void requestUpdate(MapPresCtrl *controller, unsigned int id) __asm__("FUN_09062878");
ScreenViewPortList convertScreenViewPorts(const LocationList &viewPorts) __asm__("FUN_0855ee04");
InfoEntry convertInfo(const CMapInfo &info) __asm__("FUN_0855e384");
int convertZoomEngineState(const int &state) __asm__("FUN_0855e0b4");

enum {
    EventResultOk = 0x200,
    EventResultInvalid,
    EventResultDataOk,
    EventResultDataInvalid,
    EventResultRequestError,
    EventResultRequestBusy
};

inline int isFailed(int result)
{
    int isNotDataOk = result != EventResultDataOk;
    int isNotOk = result != EventResultOk;
    return isNotDataOk & isNotOk;
}

extern const CHBTraceInfo traceEvent __asm__("d_09ce0728");
extern const CHBTraceInfo traceUpdate __asm__("d_09ce0494");
extern const char s_event[] __asm__("s_0955fe48");
extern const char s_ok[] __asm__("s_0955fe74");
extern const char s_invalid[] __asm__("s_0955fe80");
extern const char s_dataOk[] __asm__("s_0955fe90");
extern const char s_dataInvalid[] __asm__("s_0955fea0");
extern const char s_requestError[] __asm__("s_0955feb4");
extern const char s_requestBusy[] __asm__("s_0955fecc");
extern const char s_unknown[] __asm__("s_0955fee0");
extern const char s_end[] __asm__("s_0955fef0");
extern const char s_initMap[] __asm__("s_0955fef4");
extern const char s_ready[] __asm__("s_0955ff38");
extern const char s_currentView[] __asm__("s_0955ff58");
extern const char s_currentViewType[] __asm__("s_0955ff7c");
extern const char s_invalidViewType[] __asm__("s_0955ffa4");
extern const char s_dayNightView[] __asm__("s_0955ffdc");
extern const char s_junctionCity[] __asm__("s_09560000");
extern const char s_configuredViews[] __asm__("s_0956000c");
extern const char s_screenViewPorts[] __asm__("s_09560038");
extern const char s_visibleViews[] __asm__("s_09560064");
extern const char s_activeManoeuvreView[] __asm__("s_09560084");
extern const char s_invalidManoeuvreView[] __asm__("s_095600b0");
extern const char s_freezeRequest[] __asm__("s_095600e0");
extern const char s_needlessUpdates[] __asm__("s_0956010c");
extern const char s_frozenViews[] __asm__("s_09560144");
extern const char s_frozenWithoutRequest[] __asm__("s_09560164");
extern const char s_mapMode[] __asm__("s_0955de38");
extern const char s_mapModePostponed[] __asm__("s_09560194");
extern const char s_zoomListIgnored[] __asm__("s_095601bc");
extern const char s_headingUp[] __asm__("s_095601e0");
extern const char s_northUp[] __asm__("s_09560210");
extern const char s_pointUp[] __asm__("s_0956023c");
extern const char s_targetUp[] __asm__("s_09560268");
extern const char s_invalidOrientation[] __asm__("s_09560294");
extern const char s_carPosition[] __asm__("s_095602cc");
extern const char s_tmcVisible[] __asm__("s_095602fc");
extern const char s_visiblePOIs[] __asm__("s_09560320");
extern const char s_selectedPOI[] __asm__("s_0956034c");
extern const char s_autoZoomEnabled[] __asm__("s_09560380");
extern const char s_manoeuvreZoomEnabled[] __asm__("s_095603a8");
extern const char s_manoeuvreViews[] __asm__("s_095603d4");
extern const char s_zoomEngineState[] __asm__("s_09560414");
extern const char s_recommendedZoom[] __asm__("s_0956043c");
extern const char s_scrollParameter[] __asm__("s_09560464");

void MapPresCtrl::processEvent(const CNavEvent &event)
{
    int result = event.m_status;
    {
        CHBTrace trace(&traceEvent);
        if (trace.isEnabled(8)) {
            CHBString name;
            CHBString text;
            text.format(s_event, event.m_id);
            switch (result) {
            case EventResultOk:
                name = CHBString(s_ok);
                break;
            case EventResultInvalid:
                name = CHBString(s_invalid);
                break;
            case EventResultDataOk:
                name = CHBString(s_dataOk);
                break;
            case EventResultDataInvalid:
                name = CHBString(s_dataInvalid);
                break;
            case EventResultRequestError:
                name = CHBString(s_requestError);
                break;
            case EventResultRequestBusy:
                name = CHBString(s_requestBusy);
                break;
            default:
                name.format(s_unknown, result);
                break;
            }
            text.append(name);
            text.append(CHBString(s_end));
            if (trace.isEnabled(64))
                trace.debug(text.c_str());
        }
    }
    switch (event.m_id) {
    case 0xc0000000:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000002);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            int isReady = getReady(status);
            if (status != 2) {
                requestUpdate(this, 0xc0000002);
                break;
            }
            if (isReady) {
                m_hasDestinationFlags = 1;
                trace.info(s_initMap);
                updateRouteStyles();
                if (m_locations.targetPois().m_keys.count() > 0)
                    setTargetPois(m_locations.targetPois());
                updateDestinationFlags();
                setCenter(SGPoint(m_screenWidth / 2, m_screenHeight / 2));
                updateMetricSystem(m_locations.metricSystem());
            }
            updateReady(isReady);
            trace.info(s_ready, isReady);
            updateStatus();
        }
        break;
    case 0xc0000003:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000006);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            unsigned char view = getCurrentView(status);
            if (status != 2) {
                requestUpdate(this, 0xc0000006);
            } else {
                updateCurrentView(view);
                trace.info(s_currentView, view);
            }
        }
        break;
    case 0xc0000013:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000012);
        } else {
            CHBTrace trace(&traceUpdate);
            if (trace.isEnabled(64))
                trace.debug(s_currentViewType, viewType());
            int type;
            switch (viewType()) {
            case 1:
                type = 1;
                break;
            case 0:
                type = 0;
                break;
            case 2:
                type = 2;
                break;
            default:
                trace.warning(s_invalidViewType);
                type = 0;
                break;
            }
            updateCurrentViewType(type);
        }
        break;
    case 0xc0000004:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000014);
        } else {
            CHBTrace trace(&traceUpdate);
            if (trace.isEnabled(64))
                trace.debug(s_dayNightView, dayNightView());
            int status;
            const int &view = getDayNightView(status);
            if (status != 2) {
                requestUpdate(this, 0xc0000014);
                break;
            }
            updateDayNightView(view);
            updateStatus();
        }
        break;
    case 0xc000001b:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000017);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            CConfiguredViewList configuredViews(getConfiguredViews(status));
            CManoeuvreViewList views;
            if (status != 2) {
                requestUpdate(this, 0xc0000017);
                break;
            }
            for (int i = 0; i < configuredViews.count(); i++) {
                views.append(configuredViews[i].m_type);
                switch (configuredViews[i].m_type) {
                case 0:
                    m_viewIndices[0] = i;
                    break;
                case 6:
                    m_viewIndices[1] = i;
                    break;
                case 7:
                    m_viewIndices[2] = i;
                    break;
                case 4:
                    if (configuredViews[i].m_name == CHBString(s_junctionCity))
                        m_viewIndices[2] = i;
                    else
                        m_viewIndices[3] = i;
                    break;
                case 5:
                    m_viewIndices[4] = i;
                    break;
                case 9:
                    m_viewIndices[5] = i;
                    break;
                }
            }
            if (trace.isEnabled(64))
                trace.debug(s_configuredViews, configuredViews.count());
            updateConfiguredViews(views);
        }
        break;
    case 0xc0000006:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000008);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            LocationList viewPorts(getScreenViewPorts(status));
            if (status != 2) {
                requestUpdate(this, 0xc0000008);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_screenViewPorts, toString(viewPorts).c_str());
                updateScreenViewPorts(convertScreenViewPorts(viewPorts));
            }
        }
        break;
    case 0xc0000017:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000007);
        } else {
            CHBTrace trace(&traceUpdate);
            const BoolList &views = visibleViews();
            if (trace.isEnabled(64))
                trace.debug(s_visibleViews, toString(views).c_str());
            if (m_manoeuvreView != MANOEUVRE_VIEW_NONE) {
                int isVisible = 0;
                switch (m_manoeuvreView) {
                case MANOEUVRE_VIEW_FIRST:
                    if (m_viewIndices[1] != -1)
                        isVisible = views[m_viewIndices[1]];
                    else if (m_viewIndices[2] != -1)
                        isVisible = views[m_viewIndices[2]];
                    break;
                case MANOEUVRE_VIEW_THIRD:
                    if (m_viewIndices[3] != -1)
                        isVisible = views[m_viewIndices[3]];
                    else if (m_viewIndices[4] != -1)
                        isVisible = views[m_viewIndices[4]];
                    break;
                }
                if (isVisible) {
                    trace.info(s_activeManoeuvreView, m_manoeuvreView);
                    updateActiveManoeuvreView(m_manoeuvreView);
                }
            } else if ((m_viewIndices[1] == -1 || !views[m_viewIndices[1]])
                       && (m_viewIndices[2] == -1 || !views[m_viewIndices[2]])
                       && (m_viewIndices[3] == -1 || !views[m_viewIndices[3]])
                       && (m_viewIndices[4] == -1 || !views[m_viewIndices[4]])) {
                trace.info(s_invalidManoeuvreView);
                updateActiveManoeuvreView(MANOEUVRE_VIEW_NONE);
            }
            updateVisibleViews(views);
        }
        break;
    case 0xc0000002:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000005);
        } else {
            CHBTrace trace(&traceUpdate);
            BoolList views(frozenViews());
            if (m_viewFreezes.count() > 0) {
                for (int i = 0; i < m_viewFreezes.count(); i++) {
                    if (!m_viewFreezes[i].m_isRequested && m_viewFreezes[i].m_isFrozen == views[m_viewIndices[0]]) {
                        trace.info(s_freezeRequest, i);
                        m_viewFreezes[i].m_isRequested = 1;
                        break;
                    }
                }
                if (m_viewFreezes.count() > 1 && !m_viewFreezes[0].m_isFrozen && m_viewFreezes[0].m_isRequested
                    && m_viewFreezes[1].m_isFrozen && m_viewFreezes[1].m_isRequested) {
                    trace.info(s_needlessUpdates);
                    m_viewFreezes.remove(0, 0);
                    m_viewFreezes.remove(0, 0);
                }
                while (m_viewFreezes.count() > 0 && m_viewFreezes[0].m_isRequested) {
                    views[m_viewIndices[0]] = m_viewFreezes[0].m_isFrozen;
                    m_viewFreezes.remove(0, 0);
                    if (trace.isEnabled(64))
                        trace.debug(s_frozenViews, toString(views).c_str());
                    updateFrozenViews(views);
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_frozenWithoutRequest, toString(views).c_str());
                updateFrozenViews(views);
            }
        }
        break;
    case 0xc000001a:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000019);
        } else {
            CHBTrace trace(&traceUpdate);
            switch (m_mode) {
            case 8:
                trace.info(s_mapModePostponed, m_mode);
                break;
            case 6:
                trace.info(s_mapModePostponed, m_mode);
                break;
            default:
                trace.info(s_mapMode, m_mode);
                updateMapMode(m_mode);
                break;
            }
        }
        break;
    case 0xc0000009:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000009);
        } else {
            CHBTrace trace(&traceUpdate);
            trace.info(s_zoomListIgnored);
        }
        break;
    case 0xc0000001:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000003);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            unsigned int mode = getOrientation(status);
            int orientation;
            switch (mode) {
            case 0:
                trace.info(s_headingUp);
                orientation = 0;
                break;
            case 2:
                trace.info(s_northUp);
                orientation = 2;
                break;
            case 3:
                trace.info(s_pointUp);
                orientation = 3;
                break;
            case 1:
                trace.info(s_targetUp);
                orientation = 1;
                break;
            default:
                orientation = 1;
                trace.warning(s_invalidOrientation);
                break;
            }
            if (status != 2) {
                requestUpdate(this, 0xc0000003);
                break;
            }
            updateOrientation(orientation);
            updateStatus();
        }
        break;
    case 0xc000000c:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000000b);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            ScreenPoint percent = getCarPosition(status);
            if (status != 2) {
                requestUpdate(this, 0xc000000b);
                break;
            }
            ScreenPoint position;
            position.m_x = percent.x() * m_screenWidth / 100;
            position.m_y = percent.y() * m_screenHeight / 100;
            trace.info(s_carPosition, position.m_x, position.m_y);
            updateCarPosition(position);
        }
        break;
    case 0xc000000a:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000000c);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            int isVisible = getTmcVisible(status);
            if (status != 2) {
                requestUpdate(this, 0xc000000c);
                break;
            }
            trace.info(s_tmcVisible, isVisible);
            updateTmcVisible(isVisible);
        }
        break;
    case 0xc000000b:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000000d);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            CPOIFilter filter(getVisiblePOIs(status));
            if (status != 2) {
                requestUpdate(this, 0xc000000d);
                break;
            }
            VisiblePOIList pois;
            for (int i = 0; i < filter.count(); i++) {
                VisiblePOI poi;
                poi.m_type = filter[i].m_type;
                poi.m_visible = filter[i].m_visible;
                pois.append(poi);
            }
            if (trace.isEnabled(64))
                trace.debug(s_visiblePOIs, filter.count());
            updateVisiblePOIs(pois);
        }
        break;
    case 0xc0000018:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000001a);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            CMapInfo info(getSelectedPOI(status));
            if (status != 2) {
                requestUpdate(this, 0xc000001a);
                break;
            }
            updateSelectedPOI(convertInfo(info));
            trace.info(s_selectedPOI, info.m_type, (int)info.m_id);
        }
        break;
    case 0xc0000010:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000000e);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            int isEnabled = getAutoZoomEnabled(status);
            if (status != 2) {
                requestUpdate(this, 0xc000000e);
                break;
            }
            trace.info(s_autoZoomEnabled, isEnabled);
            updateAutoZoomEnabled(isEnabled);
        }
        break;
    case 0xc000000f:
        if (isFailed(result)) {
            requestUpdate(this, 0xc000000f);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            int isEnabled = getManoeuvreZoomEnabled(status);
            if (status != 2) {
                requestUpdate(this, 0xc000000f);
                break;
            }
            trace.info(s_manoeuvreZoomEnabled, isEnabled);
            updateManoeuvreZoomEnabled(isEnabled);
        }
        break;
    case 0xc000000e:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000010);
        } else {
            CHBTrace trace(&traceEvent);
            trace.info(s_manoeuvreViews);
            updateManoeuvreViewsAvailable();
        }
        break;
    case 0xc0000016:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000016);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            int state = getZoomEngineState(status);
            if (status != 2) {
                requestUpdate(this, 0xc0000016);
                break;
            }
            trace.info(s_zoomEngineState, state);
            updateZoomEngineState(convertZoomEngineState(state));
        }
        break;
    case 0xc0000015:
        if (isFailed(result)) {
            requestUpdate(this, 0xc0000015);
        } else {
            CHBTrace trace(&traceUpdate);
            int status;
            float zoom = getRecommendedZoom(status);
            if (status != 2) {
                requestUpdate(this, 0xc0000015);
                break;
            }
            zoom *= 1.64666395f;
            trace.info(s_recommendedZoom, zoom);
            updateRecommendedZoom(zoom);
        }
        break;
    case 0xc0000019:
        if (isFailed(result)) {
            requestUpdate(this, 0xffffffff);
        } else {
            CHBTrace trace(&traceUpdate);
            trace.warning(s_scrollParameter);
        }
        break;
    default:
        CSPHMapViewerAudiNG3Impl::processEvent(event);
        break;
    }
}
