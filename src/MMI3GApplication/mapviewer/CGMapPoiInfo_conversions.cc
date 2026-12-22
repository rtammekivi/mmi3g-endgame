/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN16CGMapGeoPositionC1Ev=0x08d66538 _ZN16CGMapGeoPositionC1ERK13CGMapPosition=0x08d6654c _ZN15CNavGeoPositionD1Ev=0x0834043a _ZN9CHBStringD1Ev=0x08077774 */
#include "CGMapPosInfoCollector.h"
#include "CGZoomCtrl.h"

extern const char s_poi[] __asm__("s_0983cfe0");
extern const char s_poiInContainer[] __asm__("s_0983d03c");
extern const char s_street[] __asm__("s_0983d0a4");
extern const char s_city[] __asm__("s_0983d0c4");
extern const char s_tmc[] __asm__("s_0983d0e4");
extern const char s_topTarget[] __asm__("s_0983d124");
extern const char s_area[] __asm__("s_0983d158");
extern const char s_poiContainer[] __asm__("s_0983d17c");
extern const char s_categoryId[] __asm__("s_0983d1e4");

enum CGMapPoiType {
    POI_SINGLE,
    POI_STREET,
    POI_CITY,
    POI_TRAFFIC_MESSAGE,
    POI_TOP_TARGET,
    POI_AREA,
    POI_CONTAINER,
    POI_IN_CONTAINER,
    POI_FLAG
};

enum CGMapObjectType {
    OBJECT_LOCATION = 0,
    OBJECT_POI = 1,
    OBJECT_POI_IN_CONTAINER = 2,
    OBJECT_TRAFFIC_MESSAGE = 4,
    OBJECT_TOP_TARGET = 5,
    OBJECT_CONTAINER = 6,
    OBJECT_AREA = 7,
    OBJECT_DESTINATION_FLAG = 9,
    OBJECT_PERSONAL_FLAG = 10
};

enum CNavCriterion {
    CRITERION_TOWN = 2,
    CRITERION_STREET = 3,
    CRITERION_HOUSE_NUMBER = 5,
    CRITERION_COUNTRY = 6,
    CRITERION_PHONE = 8,
    CRITERION_POSITION = 124,
    CRITERION_POI_NAME = 0x4101,
    CRITERION_POI_CATEGORY = 0x4102
};

enum { FIRST_CATEGORY = 0x501, LAST_DESTINATION_FLAG = 4 };

CHBString CGMapPoiInfo::toString() const
{
    CHBString text;
    switch (m_type) {
    case POI_SINGLE:
        text.format(s_poi, m_longitude, m_latitude, m_name.c_str(), m_street.c_str(), m_town.c_str(), m_country.c_str(),
                    m_brand.c_str(), m_description.c_str(), m_category, m_56, m_60);
        break;
    case POI_IN_CONTAINER:
        text.format(s_poiInContainer, m_longitude, m_latitude, m_name.c_str(), m_street.c_str(), m_town.c_str(),
                    m_country.c_str(), m_brand.c_str(), m_description.c_str(), m_category, m_56, m_60);
        break;
    case POI_STREET:
        text.format(s_street, m_longitude, m_latitude, m_name.c_str());
        break;
    case POI_CITY:
        text.format(s_city, m_longitude, m_latitude, m_name.c_str());
        break;
    case POI_TRAFFIC_MESSAGE:
        text.format(s_tmc, m_longitude, m_latitude, m_name.c_str(), m_category, (unsigned short)m_iconId);
        break;
    case POI_TOP_TARGET:
        text.format(s_topTarget, m_longitude, m_latitude, m_category, m_60);
        break;
    case POI_AREA:
        text.format(s_area, m_longitude, m_latitude, m_name.c_str(), m_category);
        break;
    case POI_CONTAINER:
        text.format(s_poiContainer, m_longitude, m_latitude, m_56, m_60);
        break;
    }
    return text;
}

CGMapTransformedObject &CGMapTransformedObject::operator=(const CGMapPoiInfo &info)
{
    CNavLocation location;
    CGMapGeoPosition position;
    position.assign(CGMapPosition(info.m_longitude, info.m_latitude));
    location.setPosition(CRITERION_POSITION, position.toNavPosition());
    m_details.setLocation(location);
    switch (info.m_type) {
    case POI_SINGLE: {
        CHBString category;
        location.setText(CRITERION_TOWN, info.m_town);
        location.setText(CRITERION_STREET, info.m_country);
        location.setText(CRITERION_HOUSE_NUMBER, info.m_brand);
        location.setText(CRITERION_COUNTRY, info.m_street);
        m_details.setLocation(location);
        category.format(s_categoryId, info.m_category + FIRST_CATEGORY);
        location.setText(CRITERION_POI_CATEGORY, category);
        location.setText(CRITERION_POI_NAME, info.m_name);
        location.setText(CRITERION_PHONE, info.m_description);
        m_type = OBJECT_POI;
        id() = (unsigned)info.m_56;
        id() <<= 32;
        id() |= (unsigned)info.m_60;
        m_area = info.m_area;
        m_isSelected = info.m_isSelected;
        break;
    }
    case POI_IN_CONTAINER: {
        CHBString category;
        location.setText(CRITERION_TOWN, info.m_town);
        location.setText(CRITERION_STREET, info.m_country);
        location.setText(CRITERION_HOUSE_NUMBER, info.m_brand);
        location.setText(CRITERION_COUNTRY, info.m_street);
        m_details.setLocation(location);
        category.format(s_categoryId, info.m_category + FIRST_CATEGORY);
        location.setText(CRITERION_POI_CATEGORY, category);
        location.setText(CRITERION_POI_NAME, info.m_name);
        location.setText(CRITERION_PHONE, info.m_description);
        m_type = OBJECT_POI_IN_CONTAINER;
        id() = (unsigned)info.m_56;
        id() <<= 32;
        id() |= (unsigned)info.m_60;
        m_area = info.m_area;
        m_isSelected = info.m_isSelected;
        break;
    }
    case POI_STREET:
        location.setText(CRITERION_STREET, info.m_name);
        m_details.setLocation(location);
        m_type = OBJECT_LOCATION;
        break;
    case POI_CITY:
        location.setText(CRITERION_TOWN, info.m_name);
        m_details.setLocation(location);
        m_type = OBJECT_LOCATION;
        break;
    case POI_TRAFFIC_MESSAGE:
        m_type = OBJECT_TRAFFIC_MESSAGE;
        id() = (unsigned)info.m_category;
        m_name = info.m_name;
        break;
    case POI_TOP_TARGET:
        m_type = OBJECT_TOP_TARGET;
        m_4 = info.m_category;
        id() = (unsigned)info.m_60;
        break;
    case POI_CONTAINER:
        m_type = OBJECT_CONTAINER;
        m_area = info.m_area;
        id() = info.m_objectId;
        m_isSelected = info.m_isSelected;
        break;
    case POI_AREA:
        m_type = OBJECT_AREA;
        m_name = info.m_name;
        id() = (unsigned)info.m_category;
        break;
    case POI_FLAG:
        if ((unsigned)info.m_category <= LAST_DESTINATION_FLAG)
            m_type = OBJECT_DESTINATION_FLAG;
        else
            m_type = OBJECT_PERSONAL_FLAG;
        id() = (unsigned)info.m_56;
        id() <<= 32;
        id() |= (unsigned)info.m_60;
        break;
    }
    m_details.setDetails(location);
    return *this;
}
