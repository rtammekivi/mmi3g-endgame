/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CManeuverInfoC1Ev=0x0821ea40 _ZN12CTextAddressC1Ev=0x08208248 _ZN8CNavTextC1Ev=0x08e9e37c _ZN13CManeuverSignC1Ev=0x0828b198 _ZN9CSignPostC1Ev=0x0828a594 _ZN9CSignPostD1Ev=0x08289ae4 */
#include "CManeuverInfo.h"

class CAddressName;

class CSignPost {
public:
    CSignPost();
    ~CSignPost();

    void setRoads(short number, int entry, int exit, const void *texts, CNavText *text) __asm__("FUN_0828adc4");
    void setPlace(int country, int position, int target, CNavText *text) __asm__("FUN_0828acf4");
    void setStreet(const char *name, CNavText *text) __asm__("FUN_08289d54");

private:
    int m_data[82];
};

class CListPlace {
public:
    int countryId() const __asm__("FUN_08227480");
    int positionId() const __asm__("FUN_08227490");
};

const CListPlace *placeOf(const CManeuverRouteList *list) __asm__("FUN_0821e95c");
const CListPlace *targetAt(const char *targets, int index) __asm__("FUN_0820f244");
int readAddressName(const CListPlace *place, char *text, int option) __asm__("FUN_08223e38");
int distanceOf(const CListManeuver *maneuver) __asm__("FUN_0822033c");
short directionOf(const CListManeuver *maneuver) __asm__("FUN_08220350");
const void *signTextsOf(const CListManeuver *maneuver) __asm__("FUN_0821e948");

CManeuverInfo::CManeuverInfo() : m_hasSign(0)
{
}

void CManeuverInfo::assign(const CListManeuver *maneuver)
{
    const SManeuverPoint *point = &maneuver->m_point;
    m_longitude = point->m_position.m_longitude;
    m_latitude = point->m_position.m_latitude;
    m_8 = point->m_position.m_8;
    m_12 = point->m_position.m_12;
    m_16 = point->m_position.m_16;
    m_distance = distanceOf(maneuver);
    m_direction = directionOf(maneuver);
    m_hasSign = 1;
    m_sign.assign(signTextsOf(maneuver));
    m_number = maneuver->m_number;
}

int CManeuverInfo::readTexts(const CManeuverRouteList *list)
{
    CSignPost sign;
    const CListManeuver *maneuver = &list->m_maneuver;
    if (maneuver->isValid()) {
        int exit = *list->m_maneuver.m_exit.road();
        int entry = *list->m_maneuver.m_entry.road();
        sign.setRoads(maneuver->m_number, entry, exit, list->m_maneuver.m_signTexts, &m_text);
    } else {
        char street[224];
        sign.setPlace(placeOf(list)->countryId(), placeOf(list)->positionId(),
                      targetAt((const char *)list + 244, 0)->positionId(), &m_text);
        if (readAddressName(placeOf(list), street, 1))
            sign.setStreet(street, &m_text);
    }
    return 1;
}
