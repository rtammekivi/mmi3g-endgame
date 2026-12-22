/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CHBFunctionProperty22canCreateSTATUSMessageEv=0x0809ed08 */
#include "CHBFunctionPropSingle.h"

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

void CHBFunctionProperty::clearChanged()
{
    for (int i = 0; i < sizeOf(m_statusMask); i++) {
        if (m_statusMask.isSet(i))
            m_statusParams.at(i)->setChanged(0);
    }
    m_228 = 0;
}

void CHBFunctionProperty::updateChanged()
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
