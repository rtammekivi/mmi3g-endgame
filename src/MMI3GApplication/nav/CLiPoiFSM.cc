/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZTV9CLiPoiFSM=0x09578eb8 _ZN9CLiPoiFSMC1EP7LiPoiAh=0x085a4b00 _ZN15CNavPoiCategoryC1Ev=0x0807dd08 */
#include "CLiPoiFSM.h"

CLiPoiFSM::CLiPoiFSM(LiPoiAh *handler)
    : m_handler(handler), m_state(STATE_NONE), m_active(0), m_236(0), m_240(0), m_244(0), m_248(0), m_268(0), m_272(0), m_280(0), m_284(0), m_320(0), m_328(0), m_332(0), m_336(0), m_340(0), m_344(0), m_476(0), m_616(0), m_620(0), m_644(0), m_648(0), m_780(0), m_784(0), m_788(0), m_positionReplaced(0)
{
    m_history[0] = STATE_INIT;
    m_history[1] = STATE_IDLE;
    m_history[2] = STATE_NONE;
    m_history[3] = STATE_NONE;
    m_history[4] = STATE_NONE;
    m_history[5] = STATE_NONE;
    m_history[6] = STATE_NONE;
    m_history[7] = STATE_NONE;
    m_history[8] = STATE_NONE;
    m_history[9] = STATE_NONE;
    m_history[10] = STATE_NONE;
    m_history[11] = STATE_NONE;
    m_history[12] = STATE_NONE;
    m_history[13] = STATE_NONE;
    m_history[14] = STATE_NONE;
    m_history[15] = STATE_NONE;
    m_history[16] = STATE_NONE;
    m_history[17] = STATE_NONE;
    m_history[18] = STATE_NONE;
    m_history[19] = STATE_NONE;
    m_history[20] = STATE_NONE;
    m_history[21] = STATE_NONE;
    m_history[22] = STATE_NONE;
    m_history[23] = STATE_NONE;
    m_history[24] = STATE_NONE;
    m_history[25] = STATE_POI_IDLE;
    m_history[26] = STATE_NONE;
    m_history[27] = STATE_NONE;
    m_history[28] = STATE_NONE;
    m_history[29] = STATE_NONE;
    m_history[30] = STATE_NONE;
    m_history[31] = STATE_NONE;
    m_history[32] = STATE_NONE;
    m_history[33] = STATE_NONE;
    m_history[34] = STATE_NONE;
    m_history[35] = STATE_NONE;
    m_history[36] = STATE_NONE;
    m_history[37] = STATE_NONE;
    m_history[38] = STATE_NONE;
    m_history[39] = STATE_NONE;
    m_history[40] = STATE_NONE;
    m_history[41] = STATE_NONE;
    m_history[42] = STATE_NONE;
    m_history[43] = STATE_NONE;
    m_history[44] = STATE_NONE;
    m_history[45] = STATE_NONE;
    m_history[46] = STATE_NONE;
    m_history[47] = STATE_NONE;
    m_history[48] = STATE_NONE;
    m_history[49] = STATE_NONE;
    m_history[50] = STATE_NONE;
    m_history[51] = STATE_NONE;
    m_history[52] = STATE_NONE;
    m_history[53] = STATE_NONE;
    m_history[54] = STATE_NONE;
}
