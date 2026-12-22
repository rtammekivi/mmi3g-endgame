/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CSNCNavMapImplC1Ev=0x081e4e5c _ZTV14CSNCNavMapImpl=0x09410e44 _ZN13CNavMapObjectC2Ev=0x08075388 _ZN14CSNCNavMapStubC2Ev=0x08e56784 _ZN19CNavMapRingReceiverC2Ev=0x081e4e14 _ZN20CNavMapEventReceiverC2Ev=0x081e4e38 _ZN20CNavMapTimerListenerC2Ev=0x0808581c _ZN12CNavMapTimerC1EP20CNavMapTimerListener=0x08094968 _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN14CNavDataBufferC1Ei=0x08defe44 */
#include "CSNCNavMapImpl.h"

extern const CHBTraceInfo traceSendCallBack __asm__("d_09a764d0");
extern const char textCallBackError[] __asm__("s_09410f80");
extern const char textFile[] __asm__("s_09410fac");

enum {
    MAX_ORDERS = 4,
    MANEUVER_DATA_SIZE = 512,
    TIMER_INTERVAL = 1000,
    ACR_ISIZ_CALLBACKFUNCTIONS = 3599,
    CALLBACK_MASK = 0xfffb
};

int storeIntersectionMap(int auftragsnummer, unsigned short id, int size, const void *data) __asm__("FUN_081e5754");
int storeIntersectionZoom(int auftragsnummer, unsigned short id, int size, const void *data) __asm__("FUN_081e570c");

CSNCNavMapImpl::CSNCNavMapImpl()
    : m_timer(this), m_isRegistered(0), m_maneuverId(NO_THREAD), m_auftragVector(MAX_ORDERS), m_maneuverData(MANEUVER_DATA_SIZE)
{
    registerRingReceiver(this);
    registerEventReceiver(this);
    mapThreadId = hbThreadId();
    registerNotification();
    m_timer.start(TIMER_INTERVAL, -1);
}

void CSNCNavMapImpl::onTimer(const CNavTimerEvent &event)
{
    if (*event.m_timer == m_timer)
        registerNotification();
    readRing();
}

void CSNCNavMapImpl::sendIsMapCallBackFunctions()
{
    CHBTrace trace(&traceSendCallBack);
    if (!m_isRegistered) {
        int isRegistered = 0;
        if (mapRingSpeicher.isInit() && mapRingSpeicher.isInitAndStoreIsOk(0)) {
            SMapRequest message;
            message.m_auftragsnummer = 0;
            message.m_auftragstyp = ACR_ISIZ_CALLBACKFUNCTIONS;
            message.m_callback.m_mask = CALLBACK_MASK;
            message.m_callback.m_first = 0;
            message.m_callback.m_second = 0;
            message.m_callback.m_isiz = storeIntersectionMap;
            message.m_callback.m_iz = storeIntersectionZoom;
            if (mapRingSpeicher.storeData(&message, messageSize(&message, message.m_callback))) {
                trace.info(textCallBackError);
                hbAssertFailed(260, textFile);
            } else {
                isRegistered = 1;
            }
        }
        m_isRegistered = isRegistered;
    }
}
