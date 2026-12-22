/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZTV21CGDSPSinkDTCPExchange=0x09971538 _ZN21CGDSPSinkDTCPExchangeD1Ev=0x08fe82b0 _ZN21CGDSPSinkDTCPExchangeD0Ev=0x08fe8168 _ZN18CDSPMessageHandlerD2Ev=0x08fe80f8 _ZN22CDSPWorkerStateHandlerD2Ev=0x08fe8118 _ZN22CDTCPDeviceInfoHandlerD2Ev=0x08182f1c _ZN16CHBLogDevHandlerD2Ev=0x080b43a4 _ZN18CDTCPTimerListenerD2Ev=0x080857fc _ZN10CDTCPTimerD1Ev=0x08094ab4 _ZN24CGMmeDSPCommunicationIPCD1Ev=0x08fe92a0 _ZThn16_N21CGDSPSinkDTCPExchangeD1Ev=0x08fe82a4 _ZThn32_N21CGDSPSinkDTCPExchangeD1Ev=0x08fe8298 _ZThn48_N21CGDSPSinkDTCPExchangeD1Ev=0x08fe828c _ZThn64_N21CGDSPSinkDTCPExchangeD1Ev=0x08fe8280 _ZThn16_N21CGDSPSinkDTCPExchangeD0Ev=0x08fe815c _ZThn32_N21CGDSPSinkDTCPExchangeD0Ev=0x08fe8150 _ZThn48_N21CGDSPSinkDTCPExchangeD0Ev=0x08fe8144 _ZThn64_N21CGDSPSinkDTCPExchangeD0Ev=0x08fe8138 */
#include "CGDSPSinkDTCPExchange.h"

int hbCancelThread(unsigned short thread) __asm__("FUN_080836a4");

extern const char sCGDSPSinkDTCPExchangeCpp[] __asm__("s_09971718");

CGDSPSinkDTCPExchange::~CGDSPSinkDTCPExchange()
{
    CDTCPDeviceInfoHandler *handler = this;
    m_source->unregisterNotification(handler);
    m_source->unregisterClient(handler);
    if (!m_ipc.close())
        hbAssertFailed(107, sCGDSPSinkDTCPExchangeCpp);
    if (!hbCancelThread(m_thread))
        hbAssertFailed(110, sCGDSPSinkDTCPExchangeCpp);
    unsubscribe(this);
}
