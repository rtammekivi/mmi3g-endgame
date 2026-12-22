#ifndef CGNAVDEVEVENTBROKER_H
#define CGNAVDEVEVENTBROKER_H

#pragma interface

#include "CGNavDevStateMachines.h"

class CGNavDevFunctionIterator {
public:
    int isValid() const __asm__("FUN_08da1c50");
    unsigned short functionId() const __asm__("FUN_08da1bdc");
    void next() __asm__("FUN_08da1bfc");

private:
    int m_0[2];
};

class CGNavDevMachineRouteIterator {
public:
    int isValid() const __asm__("FUN_08da1a04");
    unsigned short functionId() const __asm__("FUN_08da1a54");
    void next() __asm__("FUN_08da1a74");

private:
    int m_0[3];
};

class CGNavDevReceiverIterator {
public:
    int isValid() const __asm__("FUN_08da19be");
    CGNavDevMachine *machine() const __asm__("FUN_08da19ec");
    void next() __asm__("FUN_08da19d6");

private:
    int m_0[22];
};

class CGNavDevRoutingTable {
public:
    CGNavDevFunctionIterator functions() const __asm__("FUN_08da1910");
    CGNavDevMachineRouteIterator routesOf(const CGNavDevMachine *machine) const __asm__("FUN_08da1ad4");
    CGNavDevReceiverIterator receivers(const CGNavDevMessage &message) __asm__("FUN_08da2080");
    int activeCount(unsigned short functionId) const __asm__("FUN_08da1f9c");
    int count(unsigned short functionId) const __asm__("FUN_08da1cb0");
    int isUnused(unsigned short functionId, const CGNavDevMachine *machine, int flags) const __asm__("FUN_08da1f2c");
    int contains(unsigned short functionId, const CGNavDevMachine *machine) const __asm__("FUN_08da1af8");
    void add(unsigned short functionId, CGNavDevMachine *machine, int flags) __asm__("FUN_08da23dc");
    int remove(unsigned short functionId, const CGNavDevMachine *machine) __asm__("FUN_08da2124");
    void removeAll(const CGNavDevMachine *machine) __asm__("FUN_08da2188");

private:
    int m_0[8];
};

class CGNavDevMachineList {
public:
    const int &count() const { return m_count; }
    CGNavDevMachine *&at(int index) __asm__("FUN_0805f3e4");
    void insert(int index, int count, const CGNavDevMachine *const &machine) __asm__("FUN_0805f480");
    void removeItem(CGNavDevMachine *const &machine) __asm__("FUN_0807bf28");
    void append(CGNavDevMachine *machine) 
    {
        int index = m_count;
        insert(index, 1, machine);
    }
    void remove(CGNavDevMachine *machine)
    {
        CGNavDevMachine *copy = machine;
        removeItem(copy);
    }

private:
    int m_count;
    int m_4[3];
};

class CGNavDevEventBroker {
public:
    CGNavDevEventBroker(CGNavDevCtrl *controller, int options);
    virtual ~CGNavDevEventBroker();
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d7b084");
    virtual void sendEvent(const CGNavDevEvent &event, CGNavDevMachine *sender) __asm__("FUN_08d7b724");
    virtual void broadcast(const CGNavDevEvent &event);
    virtual int enableNotification(unsigned short functionId) __asm__("FUN_08d7aee0");
    virtual int disableNotification(unsigned short functionId);
    void enableNotifications() __asm__("FUN_08d7ae78");
    void removeObservations(CGNavDevMachine *machine) __asm__("FUN_08d7af88");
    int observe(unsigned short functionId, CGNavDevMachine *machine, int flags) __asm__("FUN_08d7b2d0");
    int removeObservation(unsigned short functionId, CGNavDevMachine *machine) __asm__("FUN_08d7b420");
    void addMachine(CGNavDevMachine *machine) __asm__("FUN_08d7b668");
    void removeMachine(CGNavDevMachine *machine) __asm__("FUN_08d7b830");

private:
    CGNavDevRoutingTable m_routes;
    CGNavDevCtrl *m_controller;
    CGNavDevMachineList m_machines;
    int m_isKeepingNotifications;
};

#endif
