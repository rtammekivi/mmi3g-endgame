#ifndef CHBMOSTDISPATCHDATABASE_H
#define CHBMOSTDISPATCHDATABASE_H

#pragma interface

#include "CHBNetworkMasterShadow.h"

struct CHBDispatchTarget {
    enum Kind { NOTIFICATION, SESSION, ARRAY_WINDOW, NONE };

    CHBDispatchTarget() : m_kind(NONE), m_contextId(0x7fff), m_handle(0) {}
    CHBDispatchTarget(int kind, unsigned short contextId, unsigned short handle)
        : m_kind(kind), m_contextId(contextId), m_handle(handle)
    {
    }
    int operator==(const CHBDispatchTarget &other) const
    {
        return m_kind == other.m_kind && m_contextId == other.m_contextId && m_handle == other.m_handle;
    }

    int m_kind;
    unsigned short m_contextId;
    unsigned short m_handle;
};

template <> void CHBList<CHBDispatchTarget>::remove(int first, int last) __asm__("FUN_08de2dc8");

struct CHBDispatchKey {
    CHBDispatchKey() : m_value(0) {}
    CHBDispatchKey(unsigned fblockKey, unsigned functionId) : m_value(fblockKey << 12 | (functionId & 0xfff)) {}

    unsigned short fblockKey() const { return (m_value & 0xffff000) >> 12; }
    unsigned functionId() const { return m_value & 0xfff; }
    static unsigned short instanceOf(unsigned value) { return (value & 0xff000) >> 12; }
    unsigned short instanceId() const { return (m_value & 0xff000) >> 12; }

    unsigned m_value;
};

struct CHBDispatchEntry {
    CHBDispatchKey key;
    CHBList<CHBDispatchTarget> targets;
};

class CHBDispatchMap {
public:
    int count() const { return m_count; }
    int find(const CHBDispatchKey &key) const __asm__("FUN_08de35bc");
    CHBDispatchEntry &at(int index) __asm__("FUN_08de2db4");
    int insert(const CHBDispatchKey &key, const CHBList<CHBDispatchTarget> &targets) __asm__("FUN_08de3cb8");
    void removeAt(int index) __asm__("FUN_08de372c");

private:
    int m_count;
    int m_capacity;
    CHBDispatchEntry *m_data;
};

class CHBMOSTDispatchDataBase {
public:
    void initialize(const CHBMOSTServiceAddressList &services, const CHBLogDeviceRegistry &logDevices,
                    const unsigned short &deviceId) __asm__("FUN_08de2f9c");
    int processExternalMessage(const CHBMostChipMessage &message, CHBList<unsigned short> &targets)
        __asm__("FUN_08de46fc");
    int processInternalMessage(const CHBMostChipMessage &message, int contextId) __asm__("FUN_08de4258");
    void removeServices(const CHBMOSTServiceAddressList &services) __asm__("FUN_08de3810");
    void removeExternalServices() __asm__("FUN_08de3894");

private:
    enum { NO_CONTEXT = 0x7fff, LAST_INSTANCE = 0xff };
    enum { TARGET_FOUND, TARGET_UNKNOWN, INSTANCE_UNKNOWN };

    const CHBMOSTServiceAddressList &services() const { return *m_services; }
    unsigned short messageHandle(const CHBMostChipMessage &message) __asm__("FUN_08de2a74");
    int isSenderHandle(int senderHandle) __asm__("FUN_08de2a34");
    void readFunctionIds(const CHBMessageStream &data, CHBContextIdList &functionIds) __asm__("FUN_08de2fbc");
    int findContexts(unsigned fblockKey, CHBList<unsigned short> &targets) __asm__("FUN_08de3048");
    void removeEntries(int fblockKey) __asm__("FUN_08de3744");
    int removeNotification(CHBDispatchKey key, int contextId) __asm__("FUN_08de3914");
    int removeNotifications(int fblockKey, int contextId) __asm__("FUN_08de39cc");
    void addTarget(int kind, CHBDispatchKey key, int contextId, unsigned short handle) __asm__("FUN_08de3cf4");
    void addTarget(int kind, unsigned key, int contextId, unsigned short handle) __asm__("FUN_08de3cf4");
    int processNotificationCommand(const CHBMostChipMessage &message, int contextId) __asm__("FUN_08de3e50");
    void addBroadcastSession(CHBDispatchKey key, int isExternal, int contextId, unsigned short handle)
        __asm__("FUN_08de4014");
    void addWildcardSession(CHBDispatchKey key, int isExternal, int contextId, unsigned short handle)
        __asm__("FUN_08de40d8");
    void addSession(unsigned key, int isExternal, int contextId, unsigned short handle)
        __asm__("FUN_08de419c");
    void processReport(const CHBMostChipMessage &message, CHBList<unsigned short> &targets) __asm__("FUN_08de4360");

    CHBMOSTServiceAddressList *m_services;
    const CHBLogDeviceRegistry *m_logDevices;
    int m_8;
    CHBDispatchMap m_entries;
};

#endif
