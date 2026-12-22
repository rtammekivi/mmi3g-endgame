/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN10CTmcIdListC1Ev=0x08073e7c _ZTV14CTmcWindowItem=0x093e6db4 _ZN14CTmcWindowItemC1Ev=0x080f41e4 _ZN14CTmcWindowItemC1ERK10CTmcIdListRK14CTmcMessageIdsRK9CTmcEvent=0x080f42bc */
#include "CTmcWindowItem.h"

CTmcWindowItem::CTmcWindowItem()
    : m_details(0), m_countryCode(0), m_roadClass(6), m_hasLocationText(0), m_position(0)
{
}

CTmcWindowItem::CTmcWindowItem(const CTmcIdList &storageIds, const CTmcMessageIds &ids, const CTmcEvent &event)
{
    m_storageIds = storageIds;
    m_details = ids.details();
    m_position = ids.position();
    m_countryCode = event.countryCode();
    m_areaName = event.areaName();
    m_roadNumber = event.roadNumber();
    m_roadName = event.roadName();
    m_roadClass = event.roadClass();
    m_locationText = event.locationText();
    m_hasLocationText = event.hasLocationText();
}
