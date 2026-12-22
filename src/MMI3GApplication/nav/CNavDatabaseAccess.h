#ifndef CNAVDATABASEACCESS_H
#define CNAVDATABASEACCESS_H

#pragma interface

class CNavDatabaseLock {
public:
    void request() __asm__("FUN_08ebbc2c");
    int isGranted() __asm__("FUN_08ebbc9c");

private:
    int m_data[6];
};

class CNavDatabaseAccess {
public:
    int acquire()
    {
        m_lock.request();
        return m_lock.isGranted();
    }

    void useFullLoad() __asm__("FUN_08ebba40");
    void useReducedLoad() __asm__("FUN_08ebba60");

    int m_0[2];
    CNavDatabaseLock m_lock;
};

void raiseCalculationPriority() __asm__("FUN_08eac40c");
void lowerCalculationPriority() __asm__("FUN_08eac424");
void setScoutPriority() __asm__("FUN_08eac43c");
void setRouteListPriority() __asm__("FUN_08eac454");
void setBackgroundPriority() __asm__("FUN_08eac46c");

#endif
