/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBLIST_CTOR_OUT_OF_LINE -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZN7CHBListI17CHBDispatchTargetEC1Ev=0x08de2b46 _ZN7CHBListI17CHBDispatchTargetED1Ev=0x08de2b70 _ZN7CHBListI17CHBDispatchTargetEC1ERKS1_=0x08de2cd8 _ZNK7CHBListI17CHBDispatchTargetEixEi=0x08de2c08 _ZN7CHBListI17CHBDispatchTargetEixEi=0x08de2c40 _ZN7CHBListI17CHBDispatchTargetE6appendERKS0_=0x08de3450 _ZN7CHBListI17CHBDispatchTargetE6insertEiiPKS0_=0x08de3310 _Z10hbListCopyI17CHBDispatchTargetEvPT_PKS1_i=0x08de2c78 _ZdaPv=0x0807e79c _ZN21CHBMOSTServiceAddressC1Eiiii=0x08063ac0 _ZN21CHBMOSTServiceAddressD1Ev=0x08063ade _ZN16CHBContextIdListC1Ei=0x08dd8d30 _ZN16CHBContextIdListD1Ev=0x08dd8d54 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBMOSTDispatchDataBase.h"

int findLast(const CHBList<CHBDispatchTarget> &list, const CHBDispatchTarget &value) __asm__("FUN_08de2b04");

extern const int isSessionStart[] __asm__("d_09a5b0e0");
extern const CHBTraceInfo traceRemoveEntries __asm__("d_09d0ff38");
extern const CHBTraceInfo traceClear __asm__("d_09d0ff44");
extern const CHBTraceInfo traceRemoveNotifications __asm__("d_09d0ff50");
extern const CHBTraceInfo traceExternal __asm__("d_09d0ff5c");
extern const CHBTraceInfo traceInternal __asm__("d_09d0ff68");
extern const CHBTraceInfo traceAdd __asm__("d_09d0ff80");
extern const char s_file[] __asm__("s_09857e20");
extern const char s_removedEntries[] __asm__("s_09857e3c");
extern const char s_clearInvalid[] __asm__("s_09857e74");
extern const char s_clearExternal[] __asm__("s_09857eac");
extern const char s_removedNotifications[] __asm__("s_09857edc");
extern const char s_newNotification[] __asm__("s_09857f18");
extern const char s_newSession[] __asm__("s_09857f70");
extern const char s_newArrayWindow[] __asm__("s_09857fd0");
extern const char s_sendingReturn[] __asm__("s_09858224");

enum {
    MAX_FUNCTIONS = 0x1000,
    MAX_INSTANCES = 0xff,
    ALL_FUNCTIONS = 0xfff,
    ANY_CONTEXT = 0x7fff,
    FUNCTION_NOTIFICATION = 1,
    OP_SET = 0,
    LAST_COMMAND = 8,
    SEND_FAILED = 16,
    SEND_REJECTED = 17,
    SEND_NO_ANSWER = 18
};

static inline int isNotReceived(int status)
{
    return status == 2 || status == 3 || status == 4 || status == SEND_REJECTED;
}

static inline int isNotAnswered(int status)
{
    if (status == SEND_NO_ANSWER)
        return 1;
    if (status == SEND_NO_ANSWER + 1)
        return 1;
    return 0;
}

static inline int isSendingFailed(int status)
{
    return status == SEND_FAILED || status == 1;
}

enum NotificationCommand { SET_ALL, SET_FUNCTIONS, CLEAR_ALL, CLEAR_FUNCTIONS };

template CHBList<CHBDispatchTarget>::CHBList(const CHBList &other);
template void CHBList<CHBDispatchTarget>::insert(int index, int n, const CHBDispatchTarget *values);
template CHBList<CHBDispatchTarget>::CHBList();

template <> void CHBList<CHBDispatchTarget>::remove(int first, int last)
{
    if (hbListCheckRemove(this, first, last, 779)) {
        int from = last + 1;
        int to = first;
        while (from < m_count)
            m_data[to++] = m_data[from++];
        m_count += first - last - 1;
    }
}

int findLast(const CHBList<CHBDispatchTarget> &list, const CHBDispatchTarget &value)
{
    int i = -1;
    if (list.count() > 0) {
        i = list.count();
        while (--i != -1 && !(value == list.m_data[i]))
            ;
    }
    return i;
}

unsigned short CHBMOSTDispatchDataBase::messageHandle(const CHBMostChipMessage &message)
{
    unsigned short handle = 0;
    const unsigned char *data = streamBytes(&message.data);
    int opType = message.opType;
    if (isSenderHandle(message.senderHandle) == 0) {
        switch (opType) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 13:
            if (message.dataLength() > 1 && data)
                handle = data[1] | data[0] << 8;
            break;
        }
    }
    return handle;
}

void CHBMOSTDispatchDataBase::readFunctionIds(const CHBMessageStream &data, CHBContextIdList &functionIds)
{
    unsigned size = data.m_size;
    if (size <= 4 || ((size - 3) & 1) != 0) {
        hbAssertFailed(814, s_file);
        return;
    }
    unsigned char length = size - 3;
    const unsigned char *bytes = streamBytes(&data);
    for (int i = 0; i < length; i += 2)
        functionIds.insert(bytes[i + 3] << 8 | bytes[i + 4]);
}

void CHBMOSTDispatchDataBase::removeEntries(int fblockKey)
{
    CHBTrace trace(&traceRemoveEntries);
    CHBDispatchKey key(0, 0);
    for (int functionId = 0; functionId < MAX_FUNCTIONS; functionId++) {
        key = CHBDispatchKey(fblockKey, functionId);
        int index = m_entries.find(key);
        if (index != -1) {
            int count = m_entries.count();
            while (index < count) {
                if (fblockKey != m_entries.at(index).key.fblockKey())
                    break;
                m_entries.removeAt(index);
                count--;
                trace.info(s_removedEntries, fblockKey);
            }
            break;
        }
    }
}

void CHBMOSTDispatchDataBase::removeServices(const CHBMOSTServiceAddressList &services)
{
    CHBTrace trace(&traceClear);
    trace.info(s_clearInvalid);
    for (int i = 0; i < services.count(); i++) {
        const CHBMOSTServiceAddress &address = services.at(i);
        if (address.deviceId() != 0)
            removeEntries(address.fblockKey());
    }
}

void CHBMOSTDispatchDataBase::removeExternalServices()
{
    CHBTrace trace(&traceClear);
    trace.info(s_clearExternal);
    for (int i = 0; i < m_services->count(); i++) {
        const CHBMOSTServiceAddress &address = static_cast<const CHBMOSTServiceAddressList *>(m_services)->at(i);
        if (address.deviceId() != 0)
            removeEntries(address.fblockKey());
    }
}

int CHBMOSTDispatchDataBase::removeNotification(CHBDispatchKey key, int contextId)
{
    int isLast = 1;
    int index = m_entries.find(key);
    if (index != -1) {
        CHBList<CHBDispatchTarget> &targets = m_entries.at(index).targets;
        int count = targets.count();
        int i = 0;
        while (i < count) {
            const CHBDispatchTarget &target = static_cast<const CHBList<CHBDispatchTarget> &>(targets)[i];
            if (target.m_kind == CHBDispatchTarget::NOTIFICATION) {
                if (target.m_contextId == contextId) {
                    count--;
                    targets.remove(i, i);
                    if (targets.count() == 0) {
                        m_entries.removeAt(index);
                        if (!isLast)
                            break;
                    }
                } else {
                    i++;
                    isLast = 0;
                }
            } else {
                i++;
            }
        }
    }
    return isLast;
}

int CHBMOSTDispatchDataBase::removeNotifications(int fblockKey, int contextId)
{
    int isLast = 1;
    CHBTrace trace(&traceRemoveNotifications);
    for (unsigned short functionId = 0; functionId < MAX_FUNCTIONS; functionId++) {
        if (removeNotification(CHBDispatchKey(fblockKey, functionId), contextId) == 0)
            isLast = 0;
    }
    trace.info(s_removedNotifications, fblockKey);
    return isLast;
}

void CHBMOSTDispatchDataBase::addTarget(int kind, CHBDispatchKey key, int contextId, unsigned short handle)
{
    CHBTrace trace(&traceAdd);
    CHBDispatchTarget target(kind, contextId, handle);
    int index = m_entries.find(key);
    if (index != -1) {
        CHBList<CHBDispatchTarget> &targets = m_entries.at(index).targets;
        if (findLast(targets, target) == -1)
            targets.append(target);
    } else {
        CHBList<CHBDispatchTarget> targets;
        targets.append(target);
        m_entries.insert(key, targets);
    }
    if (kind == CHBDispatchTarget::NOTIFICATION)
        trace.info(s_newNotification, key.fblockKey(), key.functionId(), contextId);
    else if (kind == CHBDispatchTarget::SESSION)
        trace.info(s_newSession, key.fblockKey(), key.functionId(), contextId, handle);
    else if (kind == CHBDispatchTarget::ARRAY_WINDOW)
        trace.info(s_newArrayWindow, key.fblockKey(), key.functionId(), contextId);
}

int CHBMOSTDispatchDataBase::processNotificationCommand(const CHBMostChipMessage &message, int contextId)
{
    int isLast = 1;
    const unsigned char *data = streamBytes(&message.data);
    CHBContextIdList functionIds(0);
    if (message.data.m_size == 0) {
        hbAssertFailed(765, s_file);
    } else {
    switch (*data) {
    case SET_ALL:
        removeNotifications(message.fblockKey(), contextId);
        addTarget(CHBDispatchTarget::NOTIFICATION, CHBDispatchKey(message.fblockKey(), ALL_FUNCTIONS), contextId, 0);
        break;
    case SET_FUNCTIONS:
        readFunctionIds(message.data, functionIds);
        for (int i = 0; i < functionIds.count(); i++)
            addTarget(CHBDispatchTarget::NOTIFICATION, CHBDispatchKey(message.fblockKey(), functionIds.idAt(i)),
                      contextId, 0);
        break;
    case CLEAR_ALL:
        if (removeNotifications(message.fblockKey(), contextId) == 0)
            isLast = 0;
        break;
    case CLEAR_FUNCTIONS:
        readFunctionIds(message.data, functionIds);
        for (int i = 0; i < functionIds.count(); i++) {
            if (removeNotification(CHBDispatchKey(message.fblockKey(), functionIds.idAt(i)), contextId) == 0) {
                if (isLast == 1)
                    isLast = 0;
            }
        }
        break;
    }
    }
    return isLast;
}

void CHBMOSTDispatchDataBase::addBroadcastSession(CHBDispatchKey key, int isExternal, int contextId,
                                                  unsigned short handle)
{
    CHBMOSTServiceAddress address(ANY_CONTEXT, key.fblockKey(), 0, 1);
    for (int instanceId = 1; instanceId < MAX_INSTANCES; instanceId++) {
        address.setInstance(instanceId);
        if (m_services->find(address) != -1 && isExternal == 0)
            addTarget(CHBDispatchTarget::SESSION, CHBDispatchKey(address.fblockKey(), key.functionId()), contextId,
                      handle);
    }
}

void CHBMOSTDispatchDataBase::addWildcardSession(CHBDispatchKey key, int isExternal, int contextId,
                                                 unsigned short handle)
{
    CHBMOSTServiceAddress address(ANY_CONTEXT, key.fblockKey(), 0, 1);
    for (int instanceId = 1; instanceId < MAX_INSTANCES; instanceId++) {
        address.setInstance(instanceId);
        if (m_services->find(address) != -1 && isExternal == 0)
            addTarget(CHBDispatchTarget::SESSION, CHBDispatchKey(address.fblockKey(), key.functionId()), contextId,
                      handle);
    }
}

int CHBMOSTDispatchDataBase::processInternalMessage(const CHBMostChipMessage &message, int contextId)
{
    CHBTrace trace(&traceInternal);
    int isForwarded = 1;
    int functionId = message.functionId();
    if (contextId == ANY_CONTEXT)
        hbAssertFailed(130, s_file);
    if (functionId == FUNCTION_NOTIFICATION && message.opType == OP_SET)
        isForwarded = processNotificationCommand(message, contextId);
    else if (isSessionStart[message.opType])
        addSession(CHBDispatchKey(message.fblockKey(), message.functionId()).m_value, 0, contextId,
                   messageHandle(message));
    return isForwarded;
}

int CHBMOSTDispatchDataBase::processExternalMessage(const CHBMostChipMessage &message,
                                                    CHBList<unsigned short> &targets)
{
    int error = 0;
    CHBTrace trace(&traceExternal);
    targets.resize(0, 0);
    int status = message.status;
    if (isNotReceived(status) || isSendingFailed(status)) {
        if (message.opType > LAST_COMMAND)
            error = findContexts(message.fblockKey(), targets);
        else
            processReport(message, targets);
        trace.info(s_sendingReturn);
    } else if (status == SEND_NO_ANSWER || status == SEND_NO_ANSWER + 1) {
        if (findContexts(message.fblockKey(), targets) != 0)
            processReport(message, targets);
    } else if (message.fblockId > 1) {
        if (message.opType > LAST_COMMAND)
            processReport(message, targets);
        else
            error = findContexts(message.fblockKey(), targets);
    }
    return error;
}

int hbKeepsFixedInstance() __asm__("FUN_08556770");

enum {
    FBLOCK_NETWORK_MASTER = 0x200,
    FBLOCK_ALL = 0xffff
};

int CHBMOSTDispatchDataBase::findContexts(unsigned fblockKey, CHBList<unsigned short> &targets)
{
    int result = TARGET_FOUND;
    int start = 1;
    int index;
    targets.resize(0, 0);
    if (hbKeepsFixedInstance() == 1 || fblockKey == FBLOCK_NETWORK_MASTER)
        start = 0;
    switch (fblockKey & 0xff) {
    case 0: {
        CHBMOSTServiceAddress address(NO_CONTEXT, fblockKey, 0, 1);
        for (int instance = start; instance < LAST_INSTANCE; instance++) {
            address.setInstance(instance);
            int index = services().find(address);
            if (index != -1) {
                const CHBMOSTServiceAddress &service = services().at(index);
                if (service.deviceId() == 0) {
                    targets.append(service.contextId());
                    break;
                }
            }
        }
        if (targets.count() == 0)
            result = TARGET_UNKNOWN;
        break;
    }
    case LAST_INSTANCE:
        if (fblockKey == FBLOCK_ALL) {
            for (int i = 0; i < services().count(); i++) {
                const CHBMOSTServiceAddress &service = services().at(i);
                if (service.deviceId() == 0) {
                    unsigned short contextId = service.contextId();
                    if (indexOf(targets, contextId) == -1)
                        targets.append(contextId);
                }
            }
        } else {
            CHBMOSTServiceAddress address(NO_CONTEXT, fblockKey, 0, 1);
            for (int instance = start; instance < LAST_INSTANCE; instance++) {
                address.setInstance(instance);
                index = services().find(address);
                if (index != -1) {
                    const CHBMOSTServiceAddress &first = services().at(index);
                    if (first.deviceId() == 0)
                        targets.append(first.contextId());
                    int count = services().count();
                    unsigned fblock = fblockKey >> 8;
                    while (++index < count && fblock == services().at(index).fblock()) {
                        const CHBMOSTServiceAddress &service = services().at(index);
                        if (service.deviceId() == 0) {
                            unsigned short contextId = service.contextId();
                            if (indexOf(targets, contextId) == -1)
                                targets.append(contextId);
                        }
                    }
                    break;
                }
            }
        }
        if (targets.count() == 0)
            result = TARGET_UNKNOWN;
        break;
    default: {
        {
            CHBMOSTServiceAddress address(NO_CONTEXT, fblockKey, 0, 1);
            index = services().find(address);
        }
        if (index != -1) {
            const CHBMOSTServiceAddress &service = services().at(index);
            if (service.deviceId() == 0)
                targets.append(service.contextId());
        }
        if (targets.count() == 0) {
            int instance;
            for (instance = 0; instance < services().count(); instance++) {
                if (services().at(instance).fblock() == fblockKey >> 8)
                    break;
            }
            result = instance < services().count() ? INSTANCE_UNKNOWN : TARGET_UNKNOWN;
        }
    }
    }
    return result;
}

extern const int isResult[] __asm__("d_09a5b0a0");
extern const CHBTraceInfo traceReport __asm__("d_09d0ff74");
extern const char s_erasedSession[] __asm__("s_09858024");
extern const char s_entryExists[] __asm__("s_0985808c");
extern const char s_twoSessions[] __asm__("s_098580fc");
extern const char s_invalidLength[] __asm__("s_0985819c");

enum {
    FUNCTION_CREATE_ARRAY_WINDOW = 0x90,
    OP_RESULT = 13,
    MESSAGE_RECEIVED = 6,
    CREATE_RESULT_LENGTH = 4
};

void CHBMOSTDispatchDataBase::processReport(const CHBMostChipMessage &message, CHBList<unsigned short> &targets)
{
    CHBTrace trace(&traceReport);
    CHBDispatchTarget *arrayWindow = 0;
    unsigned short windowFunctionId = 0;
    CHBDispatchKey key(message.fblockKey(), message.functionId());
    int index = m_entries.find(key);
    if (index != -1) {
        CHBList<CHBDispatchTarget> &sessions = m_entries.at(index).targets;
        int count = sessions.count();
        for (int i = 0; i < count; i++) {
            int isActive = 1;
            unsigned short contextId = sessions[i].m_contextId;
            if (sessions[i].m_kind == CHBDispatchTarget::SESSION) {
                int status = message.status;
                if (sessions[i].m_handle == messageHandle(message)) {
                    if ((isResult[message.opType] && message.senderHandle == MESSAGE_RECEIVED) ||
                        isNotAnswered(status)) {
                        unsigned short fblockKey = message.fblockKey();
                        unsigned short functionId = message.functionId();
                        unsigned short sessionContext = sessions[i].m_contextId;
                        unsigned short handle = sessions[i].m_handle;
                        trace.info(s_erasedSession, fblockKey, functionId, sessionContext, handle);
                        sessions.remove(i, i);
                        i--;
                        count--;
                        if (sessions.count() == 0) {
                            m_entries.removeAt(index);
                            count = 0;
                        }
                        if (message.functionId() == FUNCTION_CREATE_ARRAY_WINDOW && message.opType == OP_RESULT) {
                            if (message.data.m_size == CREATE_RESULT_LENGTH) {
                                if (!arrayWindow) {
                                    const unsigned char *data = streamBytes(&message.data);
                                    windowFunctionId = data[2] << 8 | data[3];
                                    if (m_entries.find(CHBDispatchKey(message.fblockKey(), windowFunctionId)) == -1)
                                        arrayWindow = new CHBDispatchTarget(CHBDispatchTarget::ARRAY_WINDOW,
                                                                            contextId, 0);
                                    else
                                        trace.warning(s_entryExists);
                                } else {
                                    trace.warning(s_twoSessions);
                                }
                            } else {
                                trace.warning(s_invalidLength);
                            }
                        }
                    }
                } else {
                    isActive = 0;
                }
            }
            if (indexOf(targets, contextId) == -1 && isActive)
                targets.append(contextId);
        }
    }
    if (targets.count() == 0) {
        unsigned short fblockKey = message.fblockKey();
        for (int i = 0; i < m_logDevices->count(); i++) {
            if (fblockKey == m_logDevices->at(i).fblockKey()) {
                unsigned short contextId = m_logDevices->at(i).contextId();
                if (indexOf(targets, contextId) == -1)
                    targets.append(contextId);
            }
        }
    }
    if (arrayWindow) {
        addTarget(arrayWindow->m_kind, CHBDispatchKey(message.fblockKey(), windowFunctionId),
                  arrayWindow->m_contextId, arrayWindow->m_handle);
        delete arrayWindow;
    }
}

void CHBMOSTDispatchDataBase::addSession(unsigned key, int isExternal, int contextId, unsigned short handle)
{
    int isNeeded = 0;
    unsigned value = key;
    switch (CHBDispatchKey::instanceOf(value)) {
    case 0:
        if (!hbKeepsFixedInstance())
            addWildcardSession(reinterpret_cast<const CHBDispatchKey &>(key), isExternal, contextId, handle);
        else
            isNeeded = 1;
        break;
    case LAST_INSTANCE:
        addBroadcastSession(reinterpret_cast<const CHBDispatchKey &>(key), isExternal, contextId, handle);
        break;
    default:
        isNeeded = 1;
        break;
    }
    if (isNeeded && isExternal == 0)
        addTarget(CHBDispatchTarget::SESSION, value, contextId, handle);
}
