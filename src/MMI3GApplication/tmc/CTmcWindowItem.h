#ifndef CTMCWINDOWITEM_H
#define CTMCWINDOWITEM_H

#pragma interface

#include "tmcEvents.h"
#include "CTmcStorage.h"

class CTmcWindowItem {
public:
    CTmcWindowItem();
    CTmcWindowItem(const CTmcIdList &storageIds, const CTmcMessageIds &ids, const CTmcEvent &event);
    virtual ~CTmcWindowItem();

private:
    CTmcIdList m_storageIds;
    int m_details;
    unsigned short m_countryCode;
    CHBString m_areaName;
    CHBString m_roadNumber;
    CHBString m_roadName;
    unsigned m_roadClass;
    CHBString m_locationText;
    int m_hasLocationText;
    int m_position;
};

#endif
