/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CNavPositionD1Ev=0x0834043a _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 */
#include "LiPoiAh.h"

extern const char sResponseLIResultsAfterSetInput[] __asm__("s_09577858");
extern const char sResponsePOIResultsAfterSelectInput[] __asm__("s_09577920");
extern const char sResponseRequestValueList[] __asm__("s_09577950");


void LiPoiAh::responseLIResultsAfterSetInput(const int &available)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseLIResultsAfterSetInput);
    if (available)
        onLiResultsAfterSetInput(0, 1, 0, 1);
    else
        onLiResultsAfterSetInput(1, 0, 1, 0);
}

void LiPoiAh::responsePOIResultsAfterSelectInput()
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponsePOIResultsAfterSelectInput);
    int state;
    int available = m_proxy->getPOI_Available(state);
    if (state == NAV_STATE_VALID) {
        if (available)
            onPoiResultsAfterSelectInput(0, 1, 0, 1);
        else
            onPoiResultsAfterSelectInput(0, 0, 0, 1);
    }
}

void LiPoiAh::responseRequestValueList(const LiPoiMode &mode)
{
    CHBTrace trace(&traceLiPoiAhResponse);
    if (trace.isEnabled(64))
        trace.debug(sResponseRequestValueList, (unsigned short)mode);
    if (mode == LIPOI_MODE_POI) {
        m_ctrl->updateLiValueList(m_proxy->getLiValueList());
        m_ctrl->setPoiListActive(1);
    }
}
