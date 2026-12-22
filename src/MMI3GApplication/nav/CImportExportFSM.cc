/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZTV16CImportExportFSM=0x09578414 _ZN16CImportExportFSMC1EP14ImportExportAh=0x085a2f18 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN24CImportExportFSMListenerC2Ev=0x085a1f00 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN19CNavDestinationListC1Ev=0x08131134 _ZN17CNavRouteDataListC1Ev=0x08156f44 _ZN16CImportExportFSM12processEventERK13CHBTimerEvent=0x085a2cb4 */
#include "CImportExportFSM.h"

extern const char sImportExportFSMFile[] __asm__("s_095785f4");
extern const char sInvalidTimer[] __asm__("s_095787fc");

void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

void CImportExportFSM::processEvent(const CHBTimerEvent &event)
{
    if (event.m_timerId == m_timer)
        timeout();
    else
        hbFatalError(675, sImportExportFSMFile, sInvalidTimer);
}

CImportExportFSM::CImportExportFSM(ImportExportAh *handler)
    : m_handler(handler), m_state(STATE_NONE), m_active(0), m_timer(this), m_timeout(5000), m_128(0), m_132(0)
{
    m_history[0] = STATE_INIT;
    m_history[1] = STATE_NONE;
    m_history[2] = STATE_IDLE;
    m_history[3] = STATE_NONE;
    m_history[4] = STATE_NONE;
    m_history[5] = STATE_NONE;
    m_history[6] = STATE_NONE;
    m_history[7] = STATE_NONE;
    m_history[8] = STATE_IMPORT;
    m_history[9] = STATE_NONE;
    m_history[10] = STATE_NONE;
    m_history[11] = STATE_NONE;
    m_history[12] = STATE_NONE;
    m_history[13] = STATE_NONE;
    m_history[14] = STATE_NONE;
    open();
}
