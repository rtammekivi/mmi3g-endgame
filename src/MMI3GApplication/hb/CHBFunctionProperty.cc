/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN19CHBFunctionProperty4vf30Ev=0x080a0cf4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CHBFunctionProperty22canCreateSTATUSMessageEv=0x0809ed08 */
#include "CHBFunctionPropSingle.h"

extern const CHBTraceInfo traceSend __asm__("d_09a6bae8");
extern const char fileFunctionProperty[] __asm__("s_093d92d4");
extern const char msgStatusCanBeSent[] __asm__("s_093d9348");
extern const char msgNothingToSend[] __asm__("s_093d935c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned short hbFunctionId(const CHBFunctionBase *function) __asm__("FUN_0808e864");

static inline int sizeOf(const CHBParameterMask &mask)
{
    return mask.m_size;
}

extern const CHBTraceInfo traceCanCreateStatus __asm__("d_09a6baac");
extern const CHBTraceInfo traceAddNotificationListener __asm__("d_09a6badc");
extern const char msgAllParametersSet[] __asm__("s_093d8e0c");
extern const char msgListenerAdded[] __asm__("s_093d92ec");
extern const char msgAutoStatusFailed[] __asm__("s_093d932c");

int areValidParameters(void *, CHBParameterList *parameters) __asm__("FUN_0809eb30");
int areValidParameters(void *, CHBParameterList *parameters)
{
    int result = 1;
    for (int i = 0; i < parameters->count(); i++) {
        if (!parameters->at(i)->isValidValue())
            result = 0;
    }
    return result;
}

int CHBFunctionProperty::canCreateSTATUSMessage()
{
    int result = 0;
    CHBTrace trace(&traceCanCreateStatus);
    int set = 0;
    if (supports(SUPPORTS_STATUS) && m_statusParams.count() > 0) {
        for (int i = 0; i < m_statusParams.count(); i++) {
            CHBParameterList *parameters = &m_statusParams;
            if (m_statusMask.contains(parameters->at(i), parameters))
                set++;
        }
        if (set == m_statusParams.count()) {
            trace.info(msgAllParametersSet);
            m_196 = 1;
            result = 1;
        }
    }
    return result;
}

int CHBFunctionProperty::checkStatusValid()
{
    int result = 1;
    for (int i = 0; i < m_statusParams.count(); i++) {
        if (!m_statusParams.at(i)->isValid()) {
            result = 0;
            goto done;
        }
    }
    m_196 = 1;
done:
    return result;
}

void CHBFunctionProperty::statusSent()
{
    for (int i = 0; i < sizeOf(m_statusMask); i++) {
        if (m_statusMask.isSet(i))
            m_statusParams.at(i)->setChanged(0);
    }
    m_228 = 0;
}

void CHBFunctionProperty::beforeStatus()
{
    for (int i = 0; i < sizeOf(m_statusMask); i++) {
        if (m_statusMask.isSet(i) && m_statusParams.at(i)->isChanged()) {
            m_228 = 1;
            break;
        }
    }
}

int CHBFunctionProperty::hasNotificationListener(unsigned short address)
{
    int result = 0;
    for (int i = 0; i < m_listeners.count(); i++) {
        if (address == static_cast<unsigned short>(m_listeners.first(i))) {
            result = 1;
            break;
        }
    }
    return result;
}

void CHBFunctionProperty::removeNotificationListeners()
{
    for (int i = m_listeners.count() - 1; i >= 0; i--) {
        int listener = m_listeners.at(i);
        if (static_cast<unsigned short>(listener))
            m_listeners.remove(listener);
    }
}

void CHBFunctionProperty::addNotificationListener(int listener)
{
    CHBTrace trace(&traceAddNotificationListener);
    if (m_listeners.indexOf(listener) == -1)
        m_listeners.append(listener);
    trace.info(msgListenerAdded);
    if (!sendAutoStatus(listener, 0))
        trace.info(msgAutoStatusFailed);
}

void CHBFunctionProperty::notifyReceivers(CHBMessageStream *stream, int opType)
{
    if (!m_block) {
        hbAssertFailed(511, fileFunctionProperty);
        return;
    }
    int fblock = m_block->m_fblockId;
    int instance = m_block->m_instanceId;
    if (static_cast<unsigned>(stream->m_size) <= 0x7fff || m_priority) {
        unsigned short length = stream->m_size;
        for (int i = 0; i < m_listeners.count(); i++) {
            MOSTHeader header(static_cast<unsigned short>(m_listeners.at(i)), fblock, instance, m_functionId, opType, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, *stream, m_priority, m_retries));
            event->post(currentThread(), CHBQueueAddress(static_cast<unsigned>(m_listeners.at(i)) >> 16, 0));
        }
    }
}

int CHBFunctionProperty::vf30()
{
    int result = 0;
    CHBTrace trace(&traceSend);
    if (canCreateSTATUSMessage()) {
        trace.info(msgStatusCanBeSent);
        beforeStatus();
        CHBMessageStream stream;
        writeParams(&stream, &m_statusParams);
        int replyOnly = m_132;
        if (isReplyPending() || replyOnly) {
            sendMessage(&stream, OPTYPE_STATUS);
            m_replyPending = 0;
        }
        if (m_notifiable && (m_228 || !m_224) && !replyOnly)
            notifyReceivers(&stream, OPTYPE_STATUS);
        result = 1;
        statusSent();
        m_statusMask.clear();
    } else if (m_errorPending) {
        if (m_replyPending) {
            sendError(m_pendingErrorCode, m_pendingErrorInfo, m_receiver);
            m_replyPending = 0;
        }
        result = 1;
    } else {
        trace.warning(msgNothingToSend, hbFunctionId(this));
    }
    return result;
}
