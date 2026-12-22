/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10SGPositionC1Ev=0x08340410 _ZN10SGPositionD1Ev=0x0834043a _ZN7SGPointC1Eii=0x08d66366 _ZN13SGMapViewPortC1Ev=0x08d666bc _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c _ZN9CFlagListC1Ev=0x08110bf0 _ZN9CFlagListD1Ev=0x08111c58 _ZN17CSelectedSegmentsD1Ev=0x09061bbc */
#include "MapPresCtrl.h"

struct MapPOI {
    int m_type;
    int m_visible;
};

struct MapPOIList {
    MapPOI &operator[](int index) const __asm__("FUN_08563c2c");

    int m_count;
};

struct BoolList {
    int &operator[](int index) const __asm__("FUN_081c8ddc");

    int m_count;
};

class CMapViewerApp {
public:
    void scroll(int left, int top, int width, int height, short speed) __asm__("FUN_08dcacf0");
};

class CSPHMapViewerAudiNG3Impl {
public:
    void scroll(int left, int top, int width, int height, short speed) __asm__("FUN_08560620");

private:
    int m_0[5];
    CMapViewerApp *m_app;
};

CHBString toString(const FlagCommand &command) __asm__("FUN_0855e144");
CFlagList toFlagList(const FlagDescriptions &descriptions) __asm__("FUN_0855ebc4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceMapMode __asm__("d_09ce0494");
extern const CHBTraceInfo traceSetMapViewPort __asm__("d_09ce06a4");
extern const CHBTraceInfo traceSetLocation __asm__("d_09ce0644");
extern const CHBTraceInfo traceSetMapViewportByLD __asm__("d_09ce065c");
extern const CHBTraceInfo traceConfigureFlags __asm__("d_09ce04f4");
extern const CHBTraceInfo traceDestinationFlags __asm__("d_09ce0440");
extern const CHBTraceInfo traceSetZoomArea __asm__("d_09ce04e8");
extern const char sCSPHMapViewerAudiNG3ImplCpp[] __asm__("s_0955dd90");
extern const char sMapPresCtrlUpdateMapModeD[] __asm__("s_0955de38");
extern const char sMapPresCtrlUpdateRBInfoOfSelectedSegmentsNameSLengthD[] __asm__("s_0955de58");
extern const char sMapPresCtrlRequestSetMapViewPortPositionSWGS84DDUsingViewport[] __asm__("s_0955ef10");
extern const char sTrue[] __asm__("s_0955f088");
extern const char sFalse[] __asm__("s_0955f090");
extern const char sMapPresCtrlRequestSetLocationByLDAndViewLocationDescrS[] __asm__("s_0955f098");
extern const char sMapPresCtrlRequestSetLocationByLDLocationDescrS[] __asm__("s_0955f0d8");
extern const char sMapPresCtrlRequestSetMapViewportByLDFirstLocationSSecondLocationS[] __asm__("s_0955f110");
extern const char sTypeDVisibleD[] __asm__("s_0955f160");
extern const char sMapPresCtrlRequestConfigureFlagsCommandSFlagListSizeD[] __asm__("s_0955f178");
extern const char sMapPresCtrlUpdateDestinationFlags[] __asm__("s_0955f1bc");
extern const char sMapPresCtrlClearDestinationFlags[] __asm__("s_0955f1e4");
extern const char sMapPresCtrlRequestSetZoomAreaS[] __asm__("s_0955f208");

void CSPHMapViewerAudiNG3Impl::scroll(int left, int top, int width, int height, short speed)
{
    if (!m_app)
        hbAssertFailed(2200, sCSPHMapViewerAudiNG3ImplCpp);
    else
        m_app->scroll(left, top, width, height, speed);
}

void MapPresCtrl::onRouteBrowserUpdate(int kind)
{
    switch (kind) {
    case 0: {
        unsigned int mode = m_mode;
        if (mode == 8) {
            CHBTrace trace(&traceMapMode);
            trace.info(sMapPresCtrlUpdateMapModeD, m_mode);
            updateMapMode(mode);
        }
        break;
    }
    case 1:
        if (m_mode == 8) {
            CHBTrace trace(&traceMapMode);
            CSelectedSegments segments = m_browser.selectedSegments();
            if (trace.isEnabled(64))
                trace.debug(sMapPresCtrlUpdateRBInfoOfSelectedSegmentsNameSLengthD,
                            segments.m_name.c_str(), segments.m_length);
            updateSelectedSegments(segments);
        }
        break;
    }
}

void MapPresCtrl::requestSetMapViewPort(const MapPosition &position, const unsigned short &index, const int &zoomLevel)
{
    CHBTrace trace(&traceSetMapViewPort);
    SGMapViewPort viewPort;
    SGPosition target;
    target.setLongitude(position.m_longitude);
    target.setLatitude(position.m_latitude);
    viewPort.m_position = target;
    viewPort.m_index = index;
    const CMapViewerState *state = m_state;
    const CScaleList &scales = state->m_scales;
    if (state->m_status == 2 && scales.m_count > zoomLevel)
        viewPort.m_scale = scales[zoomLevel];
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetMapViewPortPositionSWGS84DDUsingViewport,
                    target.toString().c_str(), target.longitude(), target.latitude(), viewPort.toString().c_str());
    setViewPort(viewPort);
}

CHBString MapPresCtrl::toString(const BoolList &list)
{
    CHBString text;
    for (int i = 0; i < list.m_count; i++) {
        if (list[i])
            text.append(sTrue);
        else
            text.append(sFalse);
    }
    return text;
}

void MapPresCtrl::requestSetLocationByLDAndView(const CLocationDescription &description, const unsigned short &index,
                                                const int &view)
{
    CHBTrace trace(&traceSetLocation);
    CLocation location;
    description.m_data.read(location);
    m_locationIndex = index;
    m_locationView = view;
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetLocationByLDAndViewLocationDescrS, location.toString().c_str());
    m_locations.show(location);
}

void MapPresCtrl::requestSetLocationByLD(const CLocationDescription &description)
{
    CHBTrace trace(&traceSetLocation);
    CLocation location;
    description.m_data.read(location);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetLocationByLDLocationDescrS, location.toString().c_str());
    setLocation(location, -1, -1);
}

void MapPresCtrl::requestSetMapViewportByLD(const CLocationDescription &first, const CLocationDescription &second)
{
    CHBTrace trace(&traceSetMapViewportByLD);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetMapViewportByLDFirstLocationSSecondLocationS,
                    first.toString().c_str(), second.toString().c_str());
    CLocation firstLocation;
    CLocation secondLocation;
    first.m_data.read(firstLocation);
    second.m_data.read(secondLocation);
    setLocations(firstLocation, secondLocation, -1);
}

CHBString MapPresCtrl::toString(const MapPOIList &list)
{
    CHBString item;
    CHBString text;
    for (int i = 0; i < list.m_count; i++) {
        item.format(sTypeDVisibleD, list[i].m_type, list[i].m_visible);
        text.append(item);
    }
    return text;
}

void MapPresCtrl::requestConfigureFlags(const FlagCommand &command, const FlagDescriptions &descriptions)
{
    CHBTrace trace(&traceConfigureFlags);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestConfigureFlagsCommandSFlagListSizeD, ::toString(command).c_str(),
                    descriptions.m_count);
    CFlagList flags = toFlagList(descriptions);
    int action;
    switch (command) {
    case FLAG_COMMAND_SHOW:
        action = 0;
        break;
    case FLAG_COMMAND_REPLACE:
        action = 3;
        break;
    case FLAG_COMMAND_REMOVE:
        action = 2;
        break;
    case FLAG_COMMAND_ADD:
        action = 1;
        break;
    default:
        action = 0;
        break;
    }
    MapPresCtrl *self = this;
    CMapInfoListener *listener = self;
    CMapInfoService *service = m_infoService;
    service->configureFlags(listener, action, flags, 0);
}

void MapPresCtrl::updateDestinationFlags()
{
    CHBTrace trace(&traceDestinationFlags);
    if (m_hasDestinationFlags) {
        if (m_mode != 6 && m_locations.hasDestinations()) {
            trace.info(sMapPresCtrlUpdateDestinationFlags);
            MapPresCtrl *self = this;
            CMapInfoListener *listener = self;
            CMapInfoService *service = m_infoService;
            service->configureFlags(listener, 1, m_locations.destinationFlags(), 1);
        } else {
            trace.info(sMapPresCtrlClearDestinationFlags);
            MapPresCtrl *self = this;
            CMapInfoListener *listener = self;
            CMapInfoService *service = m_infoService;
            service->configureFlags(listener, 3, CFlagList(), 1);
        }
    }
}

void MapPresCtrl::requestSetZoomArea(const ScreenViewPort &area)
{
    CHBTrace trace(&traceSetZoomArea);
    if (trace.isEnabled(64))
        trace.debug(sMapPresCtrlRequestSetZoomAreaS, toString(area).c_str());
    m_viewPort.m_width = area.m_width;
    m_viewPort.m_height = area.m_height;
    m_viewPort.m_x = area.m_x;
    m_viewPort.m_y = area.m_y;
    int isNotSplit = m_mode != 6;
    int isActive = m_mode != 0;
    if ((isNotSplit & isActive) && m_mode != 8)
        setCenter(SGPoint(m_viewPort.m_width / 2 + m_viewPort.m_x, m_viewPort.m_height / 2 + m_viewPort.m_y));
    int enabled = m_features.isEnabled(0);
    updateZoomArea(false, enabled);
}

void MapPresCtrl::updateStatus()
{
    int zoomLevel = -1;
    if (m_zoomIndexState == 2 && m_zoomLevelsState == 2)
        zoomLevel = roundToInt(m_zoomLevels[m_zoomIndex]);
    CNavMapStatus *const &target = m_status;
    int orientationValue = m_orientationState == 2 ? orientation() : -1;
    int mapType = m_mapTypeState == 2 ? m_mapType : -1;
    target->update(zoomLevel, orientationValue, mapType, m_mode, 0, 0);
}
