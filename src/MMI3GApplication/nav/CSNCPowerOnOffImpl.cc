/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSNCPowerOnOffImplC1Ev=0x081e905c _ZTV18CSNCPowerOnOffImpl=0x09412400 _ZN17CPowerOnOffObjectC2Ev=0x08075388 _ZN18CSNCPowerOnOffStubC2Ev=0x08e4cf48 _ZN21CPowerOnOffRingReaderC2Ev=0x08e45ecc _ZN10CNavLoggerC1ERK9CHBStringi=0x08df1834 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSNCPowerOnOffImpl.h"

extern const CHBTraceInfo traceSendOrder __asm__("d_09a76634");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76640");
extern const char textName[] __asm__("s_09412638");
extern const char textFile[] __asm__("s_0941247c");
extern const char textAssertion[] __asm__("s_09412494");
extern const char textLogicalError[] __asm__("s_094124d0");
extern const char textIsPoweredDown[] __asm__("s_0941254c");
extern const char textRequestPowerDown[] __asm__("s_09412584");
extern const char textIsUpdateIdleMode[] __asm__("s_094125b4");
extern const char textUnknown[] __asm__("s_094125e8");

enum {
    ACR_NAVONOFF_IS_NAVCORE_POWERED_DOWN_RESULT = 3030,
    ACR_NAVONOFF_NAVI_REQUEST_POWER_DOWN = 3032,
    ACR_NAVONOFF_ENTER_UPDATE_IDLE_MODE = 3035,
    ACR_NAVONOFF_LEAVE_UPDATE_IDLE_MODE = 3036,
    ACR_NAVONOFF_IS_UPDATE_IDLE_MODE_RESULT = 3038
};

enum {
    LOG_ERROR = 2,
    LOG_MODULE = 'y'
};

CSNCPowerOnOffImpl::CSNCPowerOnOffImpl()
    : m_channel(powerRingSpeicher.openOutputChannel()), m_logger(CHBString(textName), LOG_MODULE)
{
    setNotification(0);
}

void CSNCPowerOnOffImpl::sendOrder(int order)
{
    CHBTrace trace(&traceSendOrder);
    SPowerRequest message;
    message.m_auftragsnummer = 0;
    message.m_auftragstyp = order;
    unsigned size = dataOffset(&message, message.m_raw);
    bool isFailed = true;
    if (powerRingSpeicher.isInitAndStoreIsOk(0)) {
        if (powerRingSpeicher.storeData(&message, size)) {
            trace.info(textAssertion, order);
            m_logger.log(LOG_ERROR, textAssertion, order);
            hbAssertFailed(158, textFile);
        } else {
            isFailed = false;
        }
    }
    if (isFailed) {
        trace.info(textLogicalError, order);
        m_logger.log(LOG_ERROR, textLogicalError, order);
    }
}

void CSNCPowerOnOffImpl::requestUpdateIdleMode(const int &isIdle)
{
    int order = ACR_NAVONOFF_ENTER_UPDATE_IDLE_MODE;
    if (!isIdle)
        order = ACR_NAVONOFF_LEAVE_UPDATE_IDLE_MODE;
    sendOrder(order);
}

void CSNCPowerOnOffImpl::readIsUpdateIdleMode(const SNavCoreMessage *message)
{
    const SPowerResult *result = (const SPowerResult *)message;
    int isIdle = result->m_state != 0;
    setUpdateIdleMode(isIdle);
}

void CSNCPowerOnOffImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = powerRingSpeicher.peekData(&size, 0);
    if (powerRingSpeicher.isReadOk() && message) {
        int auftragstyp = message->m_auftragstyp;
        switch (auftragstyp) {
        case ACR_NAVONOFF_IS_NAVCORE_POWERED_DOWN_RESULT:
            trace.info(textIsPoweredDown);
            readIsPoweredDown(message);
            break;
        case ACR_NAVONOFF_NAVI_REQUEST_POWER_DOWN:
            trace.info(textRequestPowerDown);
            readRequestPowerDown(message);
            break;
        case ACR_NAVONOFF_IS_UPDATE_IDLE_MODE_RESULT:
            trace.info(textIsUpdateIdleMode);
            readIsUpdateIdleMode(message);
            break;
        default:
            trace.info(textUnknown, auftragstyp, message->m_auftragsnummer);
            break;
        }
    }
}
