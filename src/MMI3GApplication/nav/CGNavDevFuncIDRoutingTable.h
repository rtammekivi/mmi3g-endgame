#ifndef CGNAVDEVFUNCIDROUTINGTABLE_H
#define CGNAVDEVFUNCIDROUTINGTABLE_H

#pragma interface
#include "CHBString.h"

class CGNavDevStateMachine {
public:
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual CHBString name() const;
};

struct CGNavDevRoute {
    CGNavDevRoute(unsigned short functionId, CGNavDevStateMachine *stateMachine, unsigned short flags)
        : m_functionId(functionId), m_stateMachine(stateMachine), m_flags(flags)
    {
    }

    unsigned short m_functionId;
    CGNavDevStateMachine *m_stateMachine;
    unsigned short m_flags;
};

class CGNavDevRouteList {
public:
    const CGNavDevRoute &operator[](int index) const __asm__("FUN_08da1a1c");
    CGNavDevRoute &operator[](int index) __asm__("FUN_08da1a1c");
    void remove(int first, int last) __asm__("FUN_08da2010");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CGNavDevRoute *m_data;
    CGNavDevRoute m_default;
};

class CGNavDevFuncIDRoutingTable;

class CGNavDevFunctionIterator {
public:
    CGNavDevFunctionIterator(const CGNavDevFuncIDRoutingTable *table);
    bool hasNext() const __asm__("FUN_08da1c50");
    unsigned short functionId() const __asm__("FUN_08da1bdc");
    void next() __asm__("FUN_08da1bfc");

private:
    int m_index;
    const CGNavDevFuncIDRoutingTable *m_table;
};

class CGNavDevStateMachineIterator {
public:
    CGNavDevStateMachineIterator(CGNavDevStateMachine *stateMachine, const CGNavDevFuncIDRoutingTable *table);
    bool hasNext() const __asm__("FUN_08da1a04");
    unsigned short functionId() const __asm__("FUN_08da1a54");
    void next() __asm__("FUN_08da1a74");

private:
    int m_index;
    const CGNavDevFuncIDRoutingTable *m_table;
    CGNavDevStateMachine *m_stateMachine;
};

class CGNavDevStateMachines {
public:
    CGNavDevStateMachines();
    void append(CGNavDevStateMachine *stateMachine) __asm__("FUN_08da1958");

private:
    CGNavDevStateMachine *m_stateMachines[20];
    int m_count;
    int m_position;
};

class CGNavDevFuncIDRoutingTable {
public:
    enum Flags { ONE_SHOT = 1 };

    CGNavDevFunctionIterator functions() const __asm__("FUN_08da1910");
    CGNavDevStateMachineIterator functionsOf(CGNavDevStateMachine *stateMachine) const __asm__("FUN_08da1ad4");
    bool isRouted(unsigned short functionId, CGNavDevStateMachine *stateMachine) const __asm__("FUN_08da1af8");
    bool isRouted(unsigned short functionId) const __asm__("FUN_08da1cb0");
    bool isNew(unsigned short functionId, CGNavDevStateMachine *stateMachine) const __asm__("FUN_08da1f2c");
    short count(unsigned short functionId) const __asm__("FUN_08da1f9c");
    CGNavDevStateMachines take(const class CGNavDevEvent &event) __asm__("FUN_08da2080");
    bool remove(unsigned short functionId, CGNavDevStateMachine *stateMachine) __asm__("FUN_08da2124");
    void removeAll(CGNavDevStateMachine *stateMachine) __asm__("FUN_08da2188");
    void add(unsigned short functionId, CGNavDevStateMachine *stateMachine, unsigned short flags) __asm__("FUN_08da23dc");

private:
    friend class CGNavDevFunctionIterator;

    int find(unsigned short functionId) const __asm__("FUN_08da1f0c");
    int insert(const CGNavDevRoute &route) __asm__("FUN_08da2368");

    CGNavDevRouteList m_routes;
};

#endif
