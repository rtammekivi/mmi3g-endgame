/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CTmcSelectionFilterC1Ev=0x08e4a318 _ZN19CTmcSelectionFilterD1Ev=0x08e4a39c */
#include "CTMCTunerDevController.h"

void CTMCTunerDevController::requestSelectionFilter(const CTmcFilterRequest *const request)
{
    CTmcSelectionFilter filter;
    unsigned char index = request->m_index;
    filter.m_mode = request->m_mode;
    filter.m_identification = request->m_identification;
    filter.m_24 = 0;
    CTmcFilterData &data = filter.m_data;
    data.m_service = request->m_service;
    data.m_messageGeographicalScope = request->m_messageGeographicalScope;
    data.m_country = request->m_country;
    data.m_locationTable = request->m_locationTable;
    data.m_serviceTable = request->m_serviceTable;
    for (int i = 0; i < 7; i++)
        data.m_name[i] = '1' + i;
    data.m_name[7] = 0;
    m_proxy->setSelectionFilter(index, filter);
}
