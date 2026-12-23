/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/ndr */
/* asmtree-syms: _ZN11CNdrMessageC1Ev=0x08f514c0 _ZN11CNdrMessageC1Eii=0x08f514e8 _ZN11CNdrMessageD1Ev=0x08f51538 _ZTV11CNdrMessage=0x0992e528 memcpy=0x08049910 _ZN16CSisNotificationC1Ev=0x08ea1d38 */
#include "CNdrMessage.h"
#include "CNavTraceSetup.h"
#include "CNTMTrail.h"
#include "CSISAdaptor.h"

class INdrPayload {
public:
    virtual ~INdrPayload();
    virtual int copy(int size, void *data) const = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual const void *data() const = 0;
    virtual unsigned int size() const = 0;
    virtual void vf7() = 0;
    virtual int isValid() const = 0;
};

struct SNavDevices {
    int m_0[3];
    const char *m_trails[8];
    const char *m_command;
    const char *m_notify;
};

void navTrace(const CNavTraceChannel &channel, const char *format, ...) __asm__("FUN_08e832b0");
void traceMessage(const char *format, ...) __asm__("FUN_08e830f0");
extern "C" void *memcpy(void *target, const void *source, unsigned int size);

extern int lastError __asm__("d_09a5bd84");
extern int isConnected __asm__("d_09a5bd88");
extern int isCreated __asm__("d_09a5bd8c");
extern CNdrChannel *channel __asm__("d_09a5bd90");
extern int lastCount __asm__("d_09a5bd94");
extern const char isDisabled __asm__("d_09874976");
extern CNavTraceChannel infoTrace __asm__("d_09d22228");
extern CNavTraceChannel errorTrace __asm__("d_09d22238");
extern CNavMutex mutex __asm__("d_09d22248");
extern const SNavDevices navDevices __asm__("d_09874a68");

extern const char cSISAdaptorInitializeCSISAERRGETText[] __asm__("s_0987f17c");
extern const char cSISAdaptorInitializeTryOpenText[] __asm__("s_0987f1b4");
extern const char cSISAdaptorInitializeCannotEstablishResourceText[] __asm__("s_0987f1dc");
extern const char cSISAdaptorInitializeNDRLibVersionBuiltText[] __asm__("s_0987f22c");
extern const char cSISAdaptorInitializeNDRVersionBuiltText[] __asm__("s_0987f268");
extern const char cSISAdaptorInitializeCouldNotReText[] __asm__("s_0987f2b0");
extern const char checkNotifyRequestNText[] __asm__("s_0987f338");
extern const char cSISAdaptorWriteNotInitializedText[] __asm__("s_0987f354");
extern const char cSISAdaptorWriteCSISAERRCOMMANDText[] __asm__("s_0987f378");
extern const char cSISAdaptorWrite8NotInitializedText[] __asm__("s_0987f3a8");
extern const char cSISAdaptorWriteCSISAERRGETText[] __asm__("s_0987f3d0");
extern const char cSISAdaptorReadNotInitializedText[] __asm__("s_0987f428");

#define PAYLOAD(message) ((const INdrPayload &)message.payload())

int CSISAdaptor::initialize()
{
    if (isCreated && isConnected)
        return 1;
    mutex.create();
    mutex.acquire();
    if (!isCreated) {
        infoTrace.setup(7, 0, 1, 2, 1, 0, 1, 0);
        errorTrace.setup(7, 0, 1, 1, 1, 0, 3, 0);
        clearNotifications();
        channel = createNdrChannel();
        if (!channel) {
            lastError = ERROR_INSTANCE;
            navTrace(errorTrace, cSISAdaptorInitializeCSISAERRGETText);
            mutex.release();
            return 0;
        }
        isCreated = 1;
    }
    if (!isConnected) {
        const char *command = navDevices.m_command;
        const char *notify = navDevices.m_notify;
        navTrace(errorTrace, cSISAdaptorInitializeTryOpenText, command, notify);
        if (channel->connect(command, notify) == -1) {
            lastError = ERROR_CONNECTION;
            navTrace(errorTrace, cSISAdaptorInitializeCannotEstablishResourceText);
            mutex.release();
            return 0;
        }
        int libraryMajor = -1;
        int libraryMinor = -1;
        const char *libraryDate = 0;
        int major = -1;
        int minor = -1;
        const char *date = 0;
        channel->getLibraryVersion(&libraryMajor, &libraryMinor, &libraryDate);
        channel->getVersion(&major, &minor, &date);
        {
            CNdrMessage message(getNavPortId(0), NDR_ADD_NOTIFICATION);
            CNdrMessage build = channel->request(message);
            const void *buildDate = PAYLOAD(build).data();
            message.setId(getNavPortId(1));
            CNdrMessage project = channel->request(message);
            const void *projectName = PAYLOAD(project).data();
            navTrace(infoTrace, cSISAdaptorInitializeNDRLibVersionBuiltText, libraryMajor, libraryMinor, libraryDate);
            navTrace(infoTrace, cSISAdaptorInitializeNDRVersionBuiltText, major, minor, buildDate, projectName);
        }
        isConnected = 1;
        for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
            CSisNotification *entry = notification(i);
            if (entry && entry->isActive()) {
                int id = entry->id();
                CNdrMessage reply;
                CNdrMessage message(id, NDR_REQUEST_NOTIFICATION);
                reply = channel->request(message);
                if (reply.type() != NDR_NOTIFICATION_ACCEPTED)
                    navTrace(errorTrace, cSISAdaptorInitializeCouldNotReText, id, reply.type());
            }
        }
    }
    mutex.release();
    return 1;
}

int CSISAdaptor::checkNotifyRequest()
{
    CNdrMessage message;
    int count = 0;
    if (!initialize())
        return 0;
    for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
        CSisNotification *entry = notification(i);
        if (entry && entry->isActive()) {
            count = 1;
            break;
        }
    }
    if (count != lastCount) {
        lastCount = count;
        traceMessage(checkNotifyRequestNText, count);
    }
    if (!count)
        return 0;
    int result = channel->wait(0);
    switch (result) {
    case -1:
        closeOnError(ERROR_COMMAND);
        return 0;
    case 0:
        return 0;
    }
    result = channel->receive(message);
    if (result > 0) {
        if (message.type() == NDR_STATUS) {
            for (int i = 0; i < MAX_NOTIFICATIONS; i++) {
                CSisNotification *entry = notification(i);
                if (entry && entry->isActive() && entry->id() == message.id()) {
                    if (entry->buffer() && entry->size() == PAYLOAD(message).size())
                        memcpy(entry->buffer(), PAYLOAD(message).data(), PAYLOAD(message).size());
                    entry->notify(PAYLOAD(message).data(), PAYLOAD(message).size());
                    if (entry->isSingle()) {
                        CNdrMessage request(entry->id(), NDR_REMOVE_NOTIFICATION);
                        message = channel->request(request);
                        if (message.type() == 16)
                            *entry = CSisNotification();
                        else
                            lastError = ERROR_COMMAND;
                    }
                    return 1;
                }
            }
        }
    } else if (result < 0) {
        lastError = ERROR_RECEIVE;
    }
    return 1;
}

int CSISAdaptor::write(int id, float value)
{
    if (isDisabled)
        return 1;
    if (!initialize()) {
        navTrace(infoTrace, cSISAdaptorWriteNotInitializedText);
        return 0;
    }
    CNdrMessage message(id, 1);
    message.setFloat(value);
    if (!channel) {
        closeOnError(ERROR_INSTANCE);
        return 0;
    }
    CNdrMessage reply = channel->request(message);
    if (reply.type() == 2)
        return 1;
    navTrace(errorTrace, cSISAdaptorWriteCSISAERRCOMMANDText);
    closeOnError(ERROR_COMMAND);
    return 0;
}

int CSISAdaptor::write(int id, int value)
{
    if (isDisabled)
        return 1;
    if (!initialize()) {
        navTrace(infoTrace, cSISAdaptorWriteNotInitializedText);
        return 0;
    }
    CNdrMessage message(id, 1);
    message.setInteger(value);
    if (!channel) {
        closeOnError(ERROR_INSTANCE);
        return 0;
    }
    CNdrMessage reply = channel->request(message);
    if (reply.type() == 2)
        return 1;
    navTrace(errorTrace, cSISAdaptorWriteCSISAERRCOMMANDText);
    closeOnError(ERROR_COMMAND);
    return 0;
}

int CSISAdaptor::write8(int id, unsigned char value)
{
    if (isDisabled)
        return 1;
    if (!initialize()) {
        navTrace(infoTrace, cSISAdaptorWrite8NotInitializedText);
        return 0;
    }
    CNdrMessage message(id, 1);
    message.setByte(value);
    if (!channel) {
        navTrace(errorTrace, cSISAdaptorWriteCSISAERRGETText);
        closeOnError(ERROR_INSTANCE);
        return 0;
    }
    CNdrMessage reply = channel->request(message);
    if (reply.type() == 2)
        return 1;
    navTrace(errorTrace, cSISAdaptorWriteCSISAERRCOMMANDText);
    closeOnError(ERROR_COMMAND);
    return 0;
}

int CSISAdaptor::write(int id, const void *data, int size)
{
    if (isDisabled)
        return 1;
    if (!initialize()) {
        navTrace(infoTrace, cSISAdaptorWriteNotInitializedText);
        return 0;
    }
    CNdrMessage message(id, 1);
    message.setData(data, size);
    if (!channel) {
        navTrace(errorTrace, cSISAdaptorWriteCSISAERRGETText);
        closeOnError(ERROR_INSTANCE);
        return 0;
    }
    CNdrMessage reply = channel->request(message);
    if (reply.type() == 2)
        return 1;
    navTrace(errorTrace, cSISAdaptorWriteCSISAERRCOMMANDText);
    closeOnError(ERROR_COMMAND);
    return 0;
}

int CSISAdaptor::read(int id, void *data, unsigned int *size)
{
    if (!initialize()) {
        navTrace(infoTrace, cSISAdaptorReadNotInitializedText);
        return 0;
    }
    CNdrMessage message(id, NDR_ADD_NOTIFICATION);
    if (!channel) {
        closeOnError(ERROR_INSTANCE);
        return 0;
    }
    CNdrMessage reply = channel->request(message);
    if (reply.type() == NDR_ACKNOWLEDGE) {
        const INdrPayload &payload = PAYLOAD(reply);
        if (!payload.isValid()) {
            closeOnError(ERROR_COMMAND);
            return 0;
        }
        unsigned int length = payload.size();
        if (length > *size) {
            lastError = ERROR_LENGTH;
            return 0;
        }
        payload.copy(length, data);
        *size = length;
        return 1;
    }
    closeOnError(ERROR_COMMAND);
    return 0;
}

void CSISAdaptor::writeAll(int value)
{
    if (initialize()) {
        write(getNavPortId(3), value);
        write(getNavPortId(4), value);
        write(getNavPortId(9), value);
        write(getNavPortId(16), value);
    }
}
