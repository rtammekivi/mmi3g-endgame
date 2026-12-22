/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN12CCardAddressC1Ev=0x085bf414 _ZN12CCardAddressD1Ev=0x085bf4d0 _ZN13CCardPositionC1Ev=0x085bd1a8 _ZN13CCardPositionD1Ev=0x085bd210 _ZN13CPoiValueListC1Ev=0x08574c50 _ZN13CPoiValueListD1Ev=0x08574bf8 _ZN17CSpellerValueListC1Ev=0x08141658 _ZN17CSpellerValueListD1Ev=0x08100ca8 */
#include "CSPHNavAudiNG3Impl.h"

extern const CHBTraceInfo traceLanguage __asm__("d_09ce0a14");
extern const CHBTraceInfo traceSpeller __asm__("d_09ce09fc");
extern const CHBTraceInfo tracePoiValues __asm__("d_09ce0a08");
extern const CHBTraceInfo traceRouteCosts __asm__("d_09ce0924");
extern const char noText[] __asm__("d_09564c30");
extern const char sCSPHNavAudiNG3ImplRequestLiTryBestMatch[] __asm__("s_095654c0");
extern const char sCardIDIAddressDataIdxICountrySTownSStreetHnr[] __asm__("s_095654ec");
extern const char sAddressDataIdxIsNotCorrect[] __asm__("s_09565538");
extern const char sCSPHNavAudiNG3ImplRequestLispSetInputInputSAutoSelectInputI[] __asm__("s_0956598c");
extern const char sCSPHNavAudiNG3ImplRequestLispSetInputExpandZipCodeNeeded[] __asm__("s_095659d8");
extern const char sCSPHNavAudiNG3ImplRequestLispSetInputTransformNeededStreetFirstWithTownRefinement[] __asm__("s_09565a18");
extern const char sCSPHNavAudiNG3ImplPrepRouteListDifferentRoutesFoundTheseAreIgnored[] __asm__("s_09566008");
extern const char sCSPHNavAudiNG3ImplPrepRouteListDistDEtaDMotorwayDToll[] __asm__("s_09566058");
extern const char sPoiValueListCount[] __asm__("s_09565f6c");
extern const char sPoiValue[] __asm__("s_09565fac");

void CSPHNavAudiNG3Impl::requestLiTryBestMatch(const unsigned char &cardId, const CAddressCard &card,
                                               const unsigned char &addressIndex)
{
    CSPHNavAudiNG3Impl *self = this;
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiTryBestMatch);
    CCardAddress address;
    if (addressIndex < card.addressCount() && card.address(address, addressIndex)) {
        CHBString country(address.country());
        CHBString zipCode(address.zipCode());
        CHBString town(address.town());
        CHBString street(address.street());
        if (trace.isEnabled(64))
            trace.debug(sCardIDIAddressDataIdxICountrySTownSStreetHnr, cardId,
                        addressIndex, country.c_str(), town.c_str(), street.c_str());
        CLocation location;
        location.set(20480, noText);
        if (!country.isEmpty())
            location.setCountry(country);
        if (!zipCode.isEmpty())
            location.setZipCode(zipCode);
        if (!town.isEmpty())
            location.setTown(town);
        if (!street.isEmpty())
            location.setStreet(street);
        CCardPosition position;
        if (card.position(position, 0)) {
            CHBString text(position.text());
            if (!text.isEmpty())
                location.set(8, text);
        }
        CNavVoiceListener *listener = self;
        m_voice->matchAddress(listener, location, cardId);
    } else if (trace.isEnabled(2)) {
        trace.critical(sAddressDataIdxIsNotCorrect);
    }
}

static inline int isBoth(int isFirst, int isSecond)
{
    return isFirst & isSecond;
}

void CSPHNavAudiNG3Impl::requestLispSetInput(const CHBString &input, const int &isAutoSelected)
{
    CHBTrace trace(&traceSpeller);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLispSetInputInputSAutoSelectInputI, input.c_str(),
                    isAutoSelected);
    m_isInputAutoSelected = isAutoSelected;
    m_speller->setZipCodeExpanded(0);
    int status = m_device->criterionStatus();
    int criterion = m_device->criterion();
    if (isBoth(status == 2, criterion == 3)) {
        status = m_device->locationStatus();
        CLocation location(m_device->location());
        if (status == 2 && location.contains(6) && !location.contains(2)) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplRequestLispSetInputExpandZipCodeNeeded);
            m_speller->setZipCodeExpanded(1);
        }
    }
    m_speller->setTransformNeeded(0);
    if (isBoth(status == 2, criterion == 127)) {
        status = m_device->locationStatus();
        CLocation location(m_device->location());
        if (status == 2 && location.indexOf(2) + 1 == location.count() && location.contains(3)) {
            if (trace.isEnabled(64))
                trace.debug(sCSPHNavAudiNG3ImplRequestLispSetInputTransformNeededStreetFirstWithTownRefinement);
            m_speller->setTransformNeeded(1);
        }
    }
    m_speller->m_input = input;
    m_speller->m_isInputAutoSelected = isAutoSelected;
    m_speller->startInput();
}

void CSPHNavAudiNG3Impl::responsePoiValueList()
{
    CSpellerValueList source;
    int count = 0;
    bool isValid = m_device->getPoiValues(source);
    int status = m_device->poiCountStatus();
    count = m_device->poiCount();
    int isCountValid = 0;
    if (status == 2)
        isCountValid = isValid & 1;
    if (isCountValid) {
        CPoiValueList values;
        source.read(values);
        updatePoiValues(values, count);
        CHBTrace trace(&tracePoiValues);
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sPoiValueListCount, count);
            for (unsigned short i = 0; i < values.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sPoiValue, i + 1, values.count(), values.at(i).toString().c_str());
            }
        }
    }
}

void CSPHNavAudiNG3Impl::readRouteCosts(const CRouteCostList &list, CRouteCosts &costs)
{
    CHBTrace trace(&traceRouteCosts);
    resetRouteCosts(costs);
    if (list.count()) {
        int routeId = list.at(0).m_routeId;
        for (unsigned short i = 0; i < list.count(); i++) {
            if (list.at(i).m_routeId != routeId) {
                if (trace.isEnabled(64))
                    trace.debug(sCSPHNavAudiNG3ImplPrepRouteListDifferentRoutesFoundTheseAreIgnored);
                return;
            }
            costs.m_distance += list.at(i).m_distance;
            costs.m_time += list.at(i).m_time;
            costs.m_motorway += list.at(i).m_motorway;
            costs.m_toll += list.at(i).m_toll;
            costs.m_hasFerry = (costs.m_hasFerry | list.at(i).m_hasFerry) ? 1 : 0;
            costs.m_hasTunnel = (costs.m_hasTunnel | list.at(i).m_hasTunnel) ? 1 : 0;
            costs.m_isTimeRestricted = (costs.m_isTimeRestricted | list.at(i).m_isTimeRestricted) ? 1 : 0;
        }
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplPrepRouteListDistDEtaDMotorwayDToll,
                        costs.m_distance, costs.m_time, costs.m_motorway, costs.m_toll, costs.m_hasFerry,
                        costs.m_hasTunnel, costs.m_isTimeRestricted);
    }
}
