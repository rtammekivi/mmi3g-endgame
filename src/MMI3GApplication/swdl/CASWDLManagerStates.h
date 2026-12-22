#ifndef CASWDLMANAGERSTATES_H
#define CASWDLMANAGERSTATES_H

#pragma interface

class CSWNumberList {
public:
    CSWNumberList();
    CSWNumberList(const CSWNumberList &other);
    ~CSWNumberList();
    void append(const int &value) __asm__("FUN_0806dfe8");

private:
    int m_0[4];
};

class CSWStateMap {
public:
    int count() const { return m_count; }
    const int &key(int index) const __asm__("FUN_0866cc5c");
    int &value(int index) __asm__("FUN_086cc7f8");
    int find(const int &key) const __asm__("FUN_086ccca8");
    void set(const int &key, const int &value) __asm__("FUN_086ccfe0");

private:
    int m_count;
    int m_4[4];
};

class CASWDLManagerStates {
public:
    enum {
        Initial = 0,
        Unknown = 1,
        NoGeneralState = 11
    };

    virtual ~CASWDLManagerStates();
    bool isActive(int state) __asm__("FUN_086cc5e0");
    int getGeneralState() __asm__("FUN_086cc810");
    bool hasNoDeviceState(int state) __asm__("FUN_086cc970");
    CSWNumberList devicesInState(int state) __asm__("FUN_086ccb78");
    void setStateForNotActiveDevices(int state) __asm__("FUN_086cd0c4");
    void setState(int state, int device) __asm__("FUN_086cd1fc");
    int getState(int device) __asm__("FUN_086cd294");

private:
    CSWStateMap m_states;
};

#endif
