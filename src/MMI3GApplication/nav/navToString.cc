/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_IMPL
#include "CHBString.h"

struct CNavRouteDescriptor {
    CHBString toString() const __asm__("FUN_085cee7c");
    int m_0[2];
};

struct CNavLocationName {
    CHBString toString() const __asm__("FUN_085d0584");
};

class CNavLocationNameList {
public:
    CHBString toString() const __asm__("FUN_085cd394");
    int count() const { return m_count; }
    const CNavLocationName &operator[](int index) const __asm__("FUN_0856a218");

private:
    int m_count;
    int m_4[7];
};

struct CNavLocationDescriptor {
    CHBString toString() const __asm__("FUN_085cfb5c");

    unsigned short m_version;
    int m_valid;
    CNavLocationNameList m_location;
    CNavLocationNameList m_detail;
    CNavLocationNameList m_guidable;
};

struct CNavRouteDestination : public CNavLocationDescriptor {
    CHBString toString() const __asm__("FUN_085cf844");

    CNavRouteDescriptor m_route;
    int m_destinationType;
};

class CNavRouteDestinationList {
public:
    int count() const { return m_count; }
    const CNavRouteDestination &operator[](int index) const __asm__("FUN_08574eec");

private:
    int m_count;
    int m_4[31];
};

struct CNavRouteInfo {
    CHBString toString() const __asm__("FUN_085ceeec");

    CNavRouteDestinationList m_destinations;
    CHBString m_name;
    int m_routeID;
    int m_indexOfCurrentDestination;
};

struct CNavManeuverElement {
    CHBString toString() const __asm__("FUN_085ceb54");
};

class CNavManeuverElementList {
public:
    int count() const { return m_count; }
    const CNavManeuverElement &operator[](int index) const __asm__("FUN_085cd428");

private:
    int m_count;
    int m_4[4];
};

struct CNavManeuverInfo {
    CHBString toString() const __asm__("FUN_085ce5d8");

    int m_distance;
    int m_eta;
    CNavManeuverElementList m_maneuver;
    CHBString m_turnToStreet;
    CHBString m_streetIconText;
    int m_streetIconId;
    int m_exitNumber;
};

struct CNavValueListElement {
    CHBString toString() const __asm__("FUN_085cebc4");

    CHBString m_data;
    int m_isValidDestination;
    int m_toReference;
    int m_realDistance;
    int m_criterionNumber;
    int m_subIconIndex;
    int m_longitude;
    int m_latitude;
    CHBString m_countryAbbreviation;
    int m_36;
    int m_40;
    int m_additionalFlags;
    int m_iconIndex;
    CHBString m_town;
    CHBString m_street;
};

extern const char sRouteID[] __asm__("s_0958b484");
extern const char sRouteName[] __asm__("s_0958b494");
extern const char sRouteNameEnd[] __asm__("s_0958b4b0");
extern const char sDestinationList[] __asm__("s_0958b4b4");
extern const char sSeparator[] __asm__("s_0958b4cc");
extern const char sCurrentDestination[] __asm__("s_0958b4d0");
extern const char sDestinationType[] __asm__("s_0958b504");
extern const char sDestination[] __asm__("s_0958b514");
extern const char sDestinationEnd[] __asm__("s_0958b52c");
extern const char sNameSeparator[] __asm__("s_0958b170");
extern const char sManeuver[] __asm__("s_0958b1a8");
extern const char sManeuverElement[] __asm__("s_0958b1d0");
extern const char sManeuverSeparator[] __asm__("s_0958b1dc");
extern const char sTurnToStreet[] __asm__("s_0958b1e0");
extern const char sStreetIconText[] __asm__("s_0958b1f8");
extern const char sStreetIconId[] __asm__("s_0958b210");
extern const char sExitNumber[] __asm__("s_0958b228");
extern const char sValueListElementData[] __asm__("s_0958b3a0");
extern const char sValueListElement[] __asm__("s_0958b45c");
extern const char sValueListElementEnd[] __asm__("s_0958b480");
extern const char sLocation[] __asm__("s_0958b54c");
extern const char sVersion[] __asm__("s_0958b55c");
extern const char sFieldEnd[] __asm__("s_0958b564");
extern const char sValid[] __asm__("s_0958b568");
extern const char sNames[] __asm__("s_0958b574");
extern const char sDetail[] __asm__("s_0958b584");
extern const char sGuidable[] __asm__("s_0958b590");
extern const char sLocationEnd[] __asm__("s_0958b5a0");

CHBString CNavLocationNameList::toString() const
{
    CHBString text;
    short count = m_count;
    for (short i = 0; i < count; i++) {
        if (i > 0)
            text.append(CHBString(sNameSeparator));
        text.append((*this)[i].toString());
    }
    return text;
}

CHBString CNavManeuverInfo::toString() const
{
    CHBString text;
    text.format(sManeuver, m_distance, m_eta);
    for (unsigned short i = 0; i < m_maneuver.count(); i++) {
        CHBString element;
        element.format(sManeuverElement, i + 1, m_maneuver.count(), m_maneuver[i].toString().c_str());
        if (i != 0)
            text.append(sManeuverSeparator);
        text.append(element);
    }
    CHBString turnToStreet;
    turnToStreet.format(sTurnToStreet, m_turnToStreet.c_str());
    CHBString streetIconText;
    streetIconText.format(sStreetIconText, m_streetIconText.c_str());
    CHBString streetIconId;
    streetIconId.format(sStreetIconId, m_streetIconId);
    CHBString exitNumber;
    exitNumber.format(sExitNumber, m_exitNumber);
    return text + turnToStreet + streetIconText + streetIconId + exitNumber;
}

CHBString CNavValueListElement::toString() const
{
    CHBString text;
    text.format(sValueListElementData, m_isValidDestination, m_toReference, m_realDistance, m_criterionNumber, m_data.c_str(),
                m_longitude, m_latitude, m_countryAbbreviation.c_str(), m_additionalFlags, m_iconIndex, m_subIconIndex,
                m_town.c_str(), m_street.c_str());
    return CHBString(sValueListElement) + text + CHBString(sValueListElementEnd);
}

CHBString CNavRouteInfo::toString() const
{
    CHBString result;
    CHBString text;
    text.format(sRouteID, m_routeID);
    result = CHBString(sRouteName) + m_name + CHBString(sRouteNameEnd) + text + CHBString(sDestinationList);
    short count = m_destinations.count();
    for (short i = 0; i < count; i++) {
        if (i != 0)
            result.append(CHBString(sSeparator));
        result.append(m_destinations[i].toString());
    }
    CHBString current;
    current.format(sCurrentDestination, m_indexOfCurrentDestination);
    result = result + current;
    return result;
}

CHBString CNavRouteDestination::toString() const
{
    CHBString result;
    CHBString text;
    text.format(sDestinationType, m_destinationType);
    result = CHBString(sDestination) + text + CNavLocationDescriptor::toString() + m_route.toString() + CHBString(sDestinationEnd);
    return result;
}

CHBString CNavLocationDescriptor::toString() const
{
    return CHBString(sLocation) + CHBString(sVersion) + CHBString(m_version) + CHBString(sFieldEnd)
        + CHBString(sValid) + CHBString(m_valid) + CHBString(sFieldEnd)
        + CHBString(sNames) + m_location.toString() + CHBString(sFieldEnd)
        + CHBString(sDetail) + m_detail.toString() + CHBString(sFieldEnd)
        + CHBString(sGuidable) + m_guidable.toString() + CHBString(sFieldEnd)
        + CHBString(sLocationEnd);
}
