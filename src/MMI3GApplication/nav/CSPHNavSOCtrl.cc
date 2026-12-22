/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN13CSPHNavSOCtrl12processEventERK28CSGNavLiPoiNotificationEvent=0x08593a98 _ZN13CSPHNavSOCtrl12processEventERK26CSGNavAppNotificationEvent=0x08593694 memcpy=0x08049910 */
#include "CSPHNavSOCtrl.h"

struct SConsoleCommand;
struct SConsoleArgument;

int readArgument(const SConsoleCommand &command, const SConsoleArgument &argument, int *value) __asm__("FUN_0807c07c");
CSGNavLiPoiProxy *createLiPoiProxy(const char *name) __asm__("FUN_0817550c");

extern const CHBTraceInfo traceSOCtrl __asm__("d_09ce12d4");
extern const CHBTraceInfo traceAppListener __asm__("d_09ce12c8");
extern const CHBTraceInfo traceUpdate __asm__("d_09ce12bc");
extern const CHBTraceInfo traceCountry __asm__("d_09ce12b0");
extern const CHBTraceInfo traceCommand __asm__("d_09ce12a4");
extern const SConsoleCommand updateVicinityCommand __asm__("d_09ce1288");
extern const SConsoleArgument activeArgument __asm__("d_09ce1278");
extern const SConsoleArgument cycleArgument __asm__("d_09ce1268");
extern const char sResultOk[] __asm__("s_09574064");
extern const char sResultInvalid[] __asm__("s_09574070");
extern const char sResultDataOk[] __asm__("s_09574080");
extern const char sResultDataInvalid[] __asm__("s_09574090");
extern const char sResultRequestError[] __asm__("s_095740a4");
extern const char sResultRequestBusy[] __asm__("s_095740bc");
extern const char sUnknownResult[] __asm__("s_095740d0");
extern const char sProcessEvent[] __asm__("s_095740e0");
extern const char sNavDevFailed[] __asm__("s_09574120");
extern const char sEmpty[] __asm__("s_09574164");
extern const char sAbbreviationError[] __asm__("s_09574168");
extern const char sNewAbbreviation[] __asm__("s_095741bc");
extern const char sUnknownNavUpdate[] __asm__("s_09574218");
extern const char sPosition[] __asm__("s_0957423c");
extern const char sNavAppProxy[] __asm__("s_095742a0");
extern const char sNavAppFailed[] __asm__("s_095742ac");
extern const char sPositionError[] __asm__("s_095742f4");
extern const char sPositionDelayed[] __asm__("s_0957432c");
extern const char sVicinityUpdate[] __asm__("s_09574358");
extern const char sVicinityError[] __asm__("s_0957438c");
extern const char sSetStreet[] __asm__("s_095743b4");
extern const char sCountryEmpty[] __asm__("s_09574410");
extern const char sCountryUnchanged[] __asm__("s_09574468");
extern const char sNewCountry[] __asm__("s_095744d4");
extern const char sEtcUpdate[] __asm__("s_09574528");
extern const char sEtcError[] __asm__("s_09574554");
extern const char sEtcOperable[] __asm__("s_09574574");
extern const char sUnknownAppUpdate[] __asm__("s_095745c4");

inline int isFailed(int type)
{
    return type != NAV_RESULT_DATA_OK && type != NAV_RESULT_OK;
}

inline CSGNavAppEventListener *appListener(CSPHNavSOCtrl *ctrl)
{
    return ctrl;
}

void CSPHNavSOCtrl::onTimer(CHBTimerEvent *event)
{
    CHBTrace trace(&traceSOCtrl);
    if (*event->m_timer == m_timer) {
        if (m_positionPending == 1) {
            m_ctrl->updateSoPosPosition(m_ctrl->m_vehiclePosition);
            m_timer.start(3000, 1);
            if (trace.isEnabled(64)) {
                trace.debug(sPosition, m_ctrl->m_vehiclePosition.m_longitude, m_ctrl->m_vehiclePosition.m_latitude,
                            m_ctrl->m_vehiclePosition.m_heading, m_ctrl->m_vehiclePosition.m_speed,
                            m_ctrl->m_vehiclePosition.m_reliability);
            }
        }
        m_positionPending = 0;
    }
}

void CSPHNavSOCtrl::processEvent(const CSGNavAppNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    CHBTrace trace(&traceSOCtrl);
    if (trace.isEnabled(64))
        trace.debug(sProcessEvent, text.c_str(), event.m_id);
    if (isFailed(type)) {
        if (trace.isEnabled(2))
            trace.critical(sNavDevFailed);
        return;
    }
    if (event.m_id == 0x80000005) {
        CHBTrace trace(&traceCountry);
        m_countryAbbreviation = sEmpty;
        int state;
        m_countryAbbreviation = m_ctrl->m_navAppProxy->getETC_CountryAbbreviation(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sAbbreviationError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sNewAbbreviation, m_countryAbbreviation.c_str());
        m_ctrl->updateSoCountryAbbreviation(m_countryAbbreviation);
        m_ctrl->updateSoLocationDetails(m_locationDetails);
    } else {
        CHBTrace trace(&traceSOCtrl);
        if (trace.isEnabled(2))
            trace.critical(sUnknownNavUpdate);
    }
}

int CSPHNavSOCtrl::updateVicinityDescriptionCommand()
{
    CHBTrace trace(&traceCommand);
    int active = 0;
    int cycle = 0;
    CSGNavLiPoiProxy *proxy = createLiPoiProxy(sNavAppProxy);
    readArgument(updateVicinityCommand, activeArgument, &active);
    readArgument(updateVicinityCommand, cycleArgument, &cycle);
    int flags = 24576;
    if (active)
        proxy->requestSO_UpdateVicinityDescription(1, cycle, 0, flags);
    else
        proxy->requestSO_UpdateVicinityDescription(0, cycle, 0, flags);
    return 0;
}

void CSPHNavSOCtrl::processEvent(const CSGNavLiPoiNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    CHBTrace trace(&traceAppListener);
    if (trace.isEnabled(64))
        trace.debug(sProcessEvent, text.c_str(), event.m_id);
    if (isFailed(type)) {
        if (trace.isEnabled(2))
            trace.critical(sNavAppFailed);
        return;
    }
    switch (event.m_id) {
    case 0xc000001c: {
        CHBTrace trace(&traceUpdate);
        int state;
        const CNavPosition &position = m_ctrl->m_liPoiProxy->getSO_Position(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sPositionError);
            return;
        }
        CNavVehiclePosition vehiclePosition;
        position.getVehiclePosition(vehiclePosition);
        m_ctrl->m_vehiclePosition = vehiclePosition;
        if (m_timer.isRunning()) {
            if (trace.isEnabled(64))
                trace.debug(sPositionDelayed);
            m_positionPending = 1;
            break;
        }
        m_timer.start(3000, 1);
        m_ctrl->updateSoPosPosition(vehiclePosition);
        if (trace.isEnabled(64))
            trace.debug(sPosition, vehiclePosition.m_longitude, vehiclePosition.m_latitude, vehiclePosition.m_heading,
                        vehiclePosition.m_speed, vehiclePosition.m_reliability);
        break;
    }
    case 0xc0000029: {
        CHBTrace trace(&traceUpdate);
        if (trace.isEnabled(64))
            trace.debug(sVicinityUpdate);
        int state;
        const CNavLocationDetails &details = m_ctrl->m_liPoiProxy->getSO_VicinityDescription(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sVicinityError);
            return;
        }
        const CNavLocation &location = details.m_location;
        if (m_ctrl->getCurrentStreet().isEmpty()) {
            CHBString street;
            if (location.getStreet(street)) {
                if (trace.isEnabled(64))
                    trace.debug(sSetStreet);
                m_ctrl->updateCurrentStreet(street);
            }
        }
        m_locationDetails = CNavLocationDetails(location, CHBString(sEmpty));
        CHBString country;
        location.getCountry(country);
        if (country.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(sCountryEmpty, location.toString().c_str());
            m_country = sEmpty;
            m_countryAbbreviation = sEmpty;
            m_ctrl->updateSoCountryAbbreviation(CHBString(sEmpty));
            m_ctrl->updateSoLocationDetails(m_locationDetails);
        } else if (m_country == country) {
            if (trace.isEnabled(64))
                trace.debug(sCountryUnchanged, m_countryAbbreviation.c_str(), location.toString().c_str());
            m_ctrl->updateSoCountryAbbreviation(m_countryAbbreviation);
            m_ctrl->updateSoLocationDetails(m_locationDetails);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sNewCountry);
            m_country = country;
            m_ctrl->m_navAppProxy->requestETC_CountryAbbreviation(appListener(this), m_country);
        }
        break;
    }
    case 0xc0000000: {
        if (trace.isEnabled(64))
            trace.debug(sEtcUpdate);
        int state;
        int operable = m_ctrl->m_liPoiProxy->getETC_IsOperable(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sEtcError);
            return;
        }
        if (operable) {
            int flags = 24576;
            m_ctrl->m_liPoiProxy->requestSO_UpdateVicinityDescription(1, 5000, 0, flags);
            CHBTrace trace(&traceCountry);
            if (trace.isEnabled(64))
                trace.debug(sEtcOperable);
        }
        break;
    }
    default: {
        CHBTrace trace(&traceAppListener);
        if (trace.isEnabled(2))
            trace.critical(sUnknownAppUpdate);
        break;
    }
    }
}
