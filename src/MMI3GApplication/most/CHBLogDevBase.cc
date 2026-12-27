/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Eitti=0x0808e760 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _ZN10MOSTHeaderC1Eiiiiit=0x0808d18c _ZN10MOSTHeaderD1Ev=0x0808d21c _ZN11MOSTMessageC1ERK10MOSTHeaderRK16CHBMessageStreamii=0x0808cd48 _ZN11MOSTMessageD1Ev=0x0808cdc0 _ZN16CHBThreadAddressC1Eii=0x08072668 _ZN15CHBQueueAddressC1Eti=0x08073d1c _ZN13CHBLogDevBaseC1EhhP15CHBEventHandler=0x08c6ed74 _ZN13CHBLogDevBaseD0Ev=0x08c6edf4 _ZN13CHBLogDevBaseD1Ev=0x08c6ee98 _ZN13CHBLogDevBaseD2Ev=0x08c6ef34 _ZN13CHBLogDevBase7connectEtt=0x08c6ec38 _ZTV13CHBLogDevBase=0x09804cc0 _ZN17CHBLogDevHandlersC1Eii=0x08c6e770 _ZN17CHBLogDevHandlersD1Ev=0x08c6e6f4 _ZN18CHBLogDevFunctionsC1Ev=0x08c6e9a0 _ZN18CHBLogDevFunctionsD1Ev=0x08c6e948 _ZN13CHBLogDevInfoC1Ev=0x0806244c _ZN13CHBLogDevInfoD1Ev=0x080624a4 _ZN27CHBLogFuncNotificationCheckC1Ev=0x08c80d34 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBLogDevBase14processMessageEP16CHBLogDevMessage=0x08c6f7a4 */
#include "CHBLogFuncBase.h"
#include "CHBTrace.h"

extern const char fileName[] __asm__("s_09804d00");

enum {
    EVENT_CONNECTED = 11,
    INVALID_QUEUE = 0x7fff,
    INVALID_NODE = 0xffff,
    INVALID_FUNCTION = 0xfff,
    NOTIFICATION_SET = 1,
    NOTIFICATION_CLEAR = 3
};

class CHBLogFuncNotificationCheck : public CHBLogFuncProperty {
public:
    CHBLogFuncNotificationCheck();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    int m_424[17];
};

void CHBLogDevBase::forwardToHandlers(CHBLogFuncEvent *event)
{
    int i = m_handlers.m_count;
    while (--i != -1) {
        CHBLogFuncIndication *indication = CHBLogFuncIndication::create(*event);
        indication->m_receiver = m_handlers.at(i);
        indication->send();
    }
}

void CHBLogDevBase::setInfo(const CHBLogDevInfo &info)
{
    m_info = info;
    if (m_checkNotifications) {
        CHBLogFuncEvent event(EVENT_CONNECTED, eventAddress(), 0, INVALID_NODE);
        forwardToHandlers(&event);
    }
}

void CHBLogDevBase::connect(unsigned short queueId, unsigned short nodeId)
{
    if (!m_checkNotifications) {
        CHBLogFuncEvent event(EVENT_CONNECTED, eventAddress(), 0, INVALID_NODE);
        forwardToHandlers(&event);
    }
    m_queueId = queueId;
    m_nodeId = nodeId;
    if (m_checkNotifications && m_notificationCheck->isNotificationCheckNeeded())
        m_notificationCheck->startNotificationCheck();
}

void CHBLogDevBase::addHandler(CHBEventHandler *handler)
{
    CHBEventHandler *added = handler;
    if (!m_handlers.insert(added)) {
        hbAssertFailed(95, fileName);
    } else if (isConnected()) {
        CHBLogFuncEvent event(EVENT_CONNECTED, eventAddress(), 0, INVALID_NODE);
        CHBLogFuncIndication *indication = CHBLogFuncIndication::create(event);
        indication->m_receiver = handler;
        indication->send();
    }
}

CHBLogDevBase::CHBLogDevBase(unsigned char fblockId, unsigned char instanceId, CHBEventHandler *handler)
    : m_fblockId(fblockId), m_queueId(INVALID_QUEUE), m_handlers(0, 2), m_checkNotifications(0),
      m_instanceId(instanceId), m_nodeId(INVALID_NODE), m_68(0), m_notificationCheck(0)
{
    addHandler(handler);
}

CHBLogDevBase::~CHBLogDevBase()
{
    if (m_notificationCheck) {
        unsigned short functionId = m_notificationCheck->functionId();
        if (m_functions.find(functionId) != -1) {
            m_functions.remove(m_notificationCheck->functionId());
            delete m_notificationCheck;
        }
    }
}

CHBLogFuncBase *CHBLogDevBase::function(unsigned short functionId)
{
    CHBLogFuncBase *function = 0;
    int index = m_functions.find(functionId);
    if (index != -1)
        function = m_functions.at(index).m_function;
    if (!function) {
        function = createFunction(functionId);
        if (function)
            m_functions.add(functionId, function);
    }
    return function;
}

void CHBLogDevBase::removeFunctionHandler(CHBEventHandler *handler)
{
    for (int i = 0; i < m_functions.count(); i++)
        function(m_functions.at(i).m_functionId)->removeHandler(handler);
}

void CHBLogDevBase::addFunctionHandler(CHBEventHandler *handler)
{
    for (int i = 0; i < m_functions.count(); i++)
        function(m_functions.at(i).m_functionId)->addHandler(handler);
}

int CHBLogDevBase::sendNotification(unsigned char control, unsigned short first, unsigned short second, unsigned short third,
    unsigned short fourth)
{
    int result = 1;
    CHBLogFuncBase *function = 0;
    CHBMessageStream stream;
    unsigned char value = 0;
    stream.write(&control, 1);
    value = 0;
    stream.write(&value, 1);
    value = 0;
    stream.write(&value, 1);
    function = this->function(first);
    if (function) {
        if (function->notificationsEnabled()) {
            value = first >> 8;
            stream.write(&value, 1);
            value = first;
            stream.write(&value, 1);
            if (control == NOTIFICATION_SET) {
                function->startNotificationTimer();
            } else {
                function->m_confirmed = 0;
                function->stopNotificationTimer();
            }
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    if (second != INVALID_FUNCTION) {
        function = this->function(second);
        if (function) {
            if (function->notificationsEnabled()) {
                value = second >> 8;
                stream.write(&value, 1);
                value = second;
                stream.write(&value, 1);
                if (control == NOTIFICATION_SET) {
                    function->startNotificationTimer();
                } else {
                    function->m_confirmed = 0;
                    function->stopNotificationTimer();
                }
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
        if (third != INVALID_FUNCTION) {
            function = this->function(third);
            if (function) {
                if (function->notificationsEnabled()) {
                    value = third >> 8;
                    stream.write(&value, 1);
                    value = third;
                    stream.write(&value, 1);
                    if (control == NOTIFICATION_SET) {
                        function->startNotificationTimer();
                    } else {
                        function->m_confirmed = 0;
                        function->stopNotificationTimer();
                    }
                } else {
                    result = 0;
                }
            } else {
                result = 0;
            }
            if (fourth != INVALID_FUNCTION) {
                function = this->function(fourth);
                if (function) {
                    if (function->notificationsEnabled()) {
                        value = fourth >> 8;
                        stream.write(&value, 1);
                        value = fourth;
                        stream.write(&value, 1);
                        if (control == NOTIFICATION_SET) {
                            function->startNotificationTimer();
                        } else {
                            function->m_confirmed = 0;
                            function->stopNotificationTimer();
                        }
                    } else {
                        result = 0;
                    }
                } else {
                    result = 0;
                }
            }
        }
    }
    if (result) {
        unsigned char fblock = m_fblockId;
        unsigned char instance = m_instanceId;
        unsigned short length = stream.m_size;
        if (stream.m_size <= 0x7fffu) {
            MOSTHeader header(0, fblock, instance, 1, 0, length);
            CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
            event->post(currentThread(), queueAddress(m_queueId));
        }
    }
    return result;
}

int CHBLogDevBase::clearNotifications(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth)
{
    return sendNotification(NOTIFICATION_CLEAR, first, second, third, fourth);
}

int CHBLogDevBase::setNotifications(unsigned short first, unsigned short second, unsigned short third, unsigned short fourth)
{
    return sendNotification(NOTIFICATION_SET, first, second, third, fourth);
}

int CHBLogDevBase::sendNotificationToAll(unsigned char control)
{
    CHBMessageStream stream;
    unsigned char value = 0;
    stream.write(&control, 1);
    value = 0;
    stream.write(&value, 1);
    value = 0;
    stream.write(&value, 1);
    unsigned char fblock = m_fblockId;
    unsigned char instance = m_instanceId;
    unsigned short length = stream.m_size;
    if (stream.m_size <= 0x7fffu) {
        MOSTHeader header(0, fblock, instance, 1, 0, length);
        CHBMessageEvent *event = CHBMessageEvent::create(MOSTMessage(header, stream, 0, 255));
        event->post(currentThread(), queueAddress(m_queueId));
    }
    for (int i = 0; i < m_functions.count(); i++) {
        CHBLogFuncBase *function = this->function(m_functions.at(i).m_functionId);
        if (function) {
            if (control == 0) {
                function->startNotificationTimer();
            } else {
                function->m_confirmed = 0;
                function->stopNotificationTimer();
            }
        }
    }
    return 1;
}

void CHBLogDevBase::setNotificationCheck(int enabled)
{
    m_checkNotifications = enabled;
    if (enabled && !m_notificationCheck) {
        m_notificationCheck = new CHBLogFuncNotificationCheck;
        m_notificationCheck->setDevice(this);
        m_functions.insert(m_notificationCheck->functionId(), m_notificationCheck);
    }
}

extern const CHBTraceInfo traceProcess __asm__("d_09d0ab7c");
extern const char noHandler[] __asm__("s_09804d14");

void CHBLogDevBase::processMessage(CHBLogDevMessage *const message)
{
    CHBTrace trace(&traceProcess);
    CHBLogFuncMessage &inner = message->m_message;
    CHBLogFuncBase *target = function(message->m_message.m_functionIdLow | message->m_message.m_functionIdHigh << 8);
    if (target && !target->processEvent(&inner)) {
        trace.error(noHandler);
        return;
    }
}
