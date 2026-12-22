/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "LiPoiAh.h"

extern const char sRequestAddCharacter[] __asm__("s_095774e0");
extern const char sRequestDeleteAllCharacters[] __asm__("s_09577528");
extern const char sRequestSelectInput[] __asm__("s_095776dc");
extern const char sRequestSelectListItem[] __asm__("s_09577704");
extern const char sRequestSetInput[] __asm__("s_09577730");
extern const char sRequestUndoCharacter[] __asm__("s_09577754");
extern const char sRequestRequestValueList[] __asm__("s_09577780");

void LiPoiAh::requestAddCharacter(const LiPoiMode &mode, const CHBString &character)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestAddCharacter, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_AddCharacter(m_ctrl->listener(), character);
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_AddCharacter(m_ctrl->listener(), character);
        break;
    }
}

void LiPoiAh::requestDeleteAllCharacters(const LiPoiMode &mode)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestDeleteAllCharacters, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_DeleteAllCharacters(m_ctrl->listener());
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_DeleteAllCharacters(m_ctrl->listener());
        break;
    }
}

void LiPoiAh::requestSelectInput(const LiPoiMode &mode)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestSelectInput, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_SelectInput(m_ctrl->listener());
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_SelectInput(m_ctrl->listener(), 0);
        break;
    }
}

void LiPoiAh::requestSelectListItem(const LiPoiMode &mode, const int &index)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestSelectListItem, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_SelectListItem(m_ctrl->listener(), index);
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_SelectListItem(m_ctrl->listener(), index, 0);
        break;
    }
}

void LiPoiAh::requestSetInput(const LiPoiMode &mode, const CHBString &input, const int &criterion)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestSetInput, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_SetInput(m_ctrl->listener(), input, criterion);
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_SetInput(m_ctrl->listener(), input, criterion, 0);
        break;
    }
}

void LiPoiAh::requestUndoCharacter(const LiPoiMode &mode)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestUndoCharacter, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_UndoCharacter(m_ctrl->listener());
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_UndoCharacter(m_ctrl->listener());
        break;
    }
}

void LiPoiAh::requestRequestValueList(const LiPoiMode &mode, const int &start, const int &count)
{
    CHBTrace trace(&traceLiPoiAh);
    if (trace.isEnabled(64))
        trace.debug(sRequestRequestValueList, (unsigned short)mode);
    switch (mode) {
    case LIPOI_MODE_LI:
        m_proxy->requestLI_RequestValueList(m_ctrl->listener(), start, count, 0);
        break;
    case LIPOI_MODE_POI:
        m_proxy->requestPOI_RequestValueList(m_ctrl->listener(), start, count, 0);
        break;
    }
}
