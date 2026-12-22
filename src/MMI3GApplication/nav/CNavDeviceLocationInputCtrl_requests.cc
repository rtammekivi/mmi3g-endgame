/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN18CSelectionCriteriaC1Ev=0x08e3a9fc _ZN18CSelectionCriteriaD1Ev=0x08e3aab0 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 */
#include "CNavDeviceLocationInputCtrl.h"

void CNavDeviceLocationInputCtrl::requestSDS_GetListInfo(const CMostHandle &handle)
{
    CSelectionCriteria criteria;
    CHBString name;
    CHBString language;
    if (m_device.requestListInfo(criteria, name, language))
        m_proxy->listInfo(handle, criteria, name, language);
    else
        sendMOSTParamError(handle, 0x8000000b);
}

void CNavDeviceLocationInputCtrl::requestSDS_PrepareList(const CMostHandle &handle)
{
    CSelectionCriteria criteria;
    CHBString name;
    if (m_device.requestPrepareList(criteria, name))
        m_proxy->prepareList(handle, criteria, name);
    else
        sendMOSTParamError(handle, 0x80000009);
}

void CNavDeviceLocationInputCtrl::requestTryBestMatchPlus(const CMostHandle &handle)
{
    int start = 0;
    int count = 0;
    int type = 0;
    unsigned char mode = 0;
    unsigned char sorting = 0;
    int flags = 0;
    CSelectionCriteria criteria;
    if (m_device.requestBestMatchPlus(handle, start, count, type, mode, sorting, flags, criteria))
        m_proxy->bestMatchPlus(handle, start, count, type, mode, sorting, flags, criteria);
    else
        sendMOSTParamError(handle, 0x8000000d);
}

void CNavDeviceLocationInputCtrl::requestTryBestMatch(const CMostHandle &handle)
{
    unsigned char mode = 0;
    CSelectionCriteria criteria;
    if (m_device.requestBestMatch(handle, mode, criteria))
        m_proxy->bestMatch(handle, mode, criteria);
    else
        sendMOSTParamError(handle, 0x80000007);
}

void CNavDeviceLocationInputCtrl::requestValueListGet(const CMostHandle &handle)
{
    CSelectionCriteria criteria;
    int start = 0;
    unsigned char count = 0;
    unsigned char mode = 0;
    if (m_device.requestValueList(handle, criteria, start, count, mode))
        m_proxy->valueList(handle, criteria, start, count, mode);
    else
        sendMOSTParamError(handle, 0x80000004);
}

void CNavDeviceLocationInputCtrl::requestValueCountGet(const CMostHandle &handle)
{
    CSelectionCriteria criteria;
    int type = 0;
    if (m_device.requestValueCount(handle, criteria, type))
        m_proxy->valueCount(handle, criteria, type);
    else
        sendMOSTParamError(handle, 0x80000003);
}

void CNavDeviceLocationInputCtrl::requestSelectionCriteriaDescription(const CMostHandle &handle)
{
    int language;
    if (m_device.requestSelectionCriteriaDescription(handle, language))
        m_proxy->selectionCriteriaDescription(handle, language);
    else
        sendMOSTParamError(handle, 0x80000000);
}

void CNavDeviceLocationInputCtrl::requestSDS_TranslateList(const CMostHandle &handle)
{
    CHBStringList entries;
    CHBString name;
    CHBString from;
    CHBString to;
    if (m_device.requestTranslateList(entries, name, from, to))
        m_proxy->translateList(handle, entries, name, from, to);
    else
        sendMOSTParamError(handle, 0x8000000c);
}
