#ifndef CHBMOSTSERVICEENTRY_H
#define CHBMOSTSERVICEENTRY_H

#pragma interface

#include "CHBMOSTServiceAddress.h"

class CHBTimer {
public:
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
    void start(int interval, int count) __asm__("FUN_08094afc");
    int isActive() const { return m_12 != 0; }

private:
    char m_0[12];
    int m_12;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(int id);

private:
    char m_4[12];
};

class CHBMOSTServiceEntry {
public:
    enum State { Registered, Removed, Verified, Reassigning, Unverified, Invalid, Suspended };

    CHBMOSTServiceEntry();
    virtual ~CHBMOSTServiceEntry();

    CHBTimer *timer() const __asm__("FUN_080967dc");
    void createTimer(CHBTimerListener *listener) __asm__("FUN_08096a58");
    unsigned short requestedKey() const __asm__("FUN_080855e0");
    void setRequestedKey(unsigned short key) __asm__("FUN_08096a26");
    int state() const __asm__("FUN_080855f4");
    void setState(int state) __asm__("FUN_08096a38");
    int retryCount() const __asm__("FUN_08085604");
    void setRetryCount(int count) __asm__("FUN_08096a48");
    void setPower(const int &power) __asm__("FUN_08085614");
    CHBMOSTServiceEntry &operator=(const CHBMOSTServiceEntry &other) __asm__("FUN_080968b4");
    int operator==(const CHBMOSTServiceEntry &other) const __asm__("FUN_080969e4");
    void releaseTimer() const __asm__("FUN_080967ec");
    CHBMOSTServiceEntry &assign(const CHBMOSTServiceAddress &address) __asm__("FUN_08096974");

    CHBTimer *m_timer;
    unsigned short m_requestedKey;
    int m_12;
    int m_retryCount;
    int m_state;
    unsigned short m_24;
    int m_power;
    CHBMOSTServiceAddress m_address;
};

class CHBMOSTServiceEntryList {
public:
    CHBMOSTServiceEntryList();
    ~CHBMOSTServiceEntryList();

    int count() const { return m_count; }
    CHBMOSTServiceEntry &at(int index) __asm__("FUN_08085e24");
    const CHBMOSTServiceEntry &at(int index) const __asm__("FUN_08085f28");
    void insert(int index, int count, const CHBMOSTServiceEntry *entries) __asm__("FUN_080862e0");
    void append(const CHBMOSTServiceEntry &entry) __asm__("FUN_0808644c");
    void reserve(int count) __asm__("FUN_08085b64");
    int find(const CHBMOSTServiceEntry &entry) const __asm__("FUN_08085998");
    void remove(const CHBMOSTServiceEntry &entry) __asm__("FUN_080869c0");

private:
    int m_count;
    int m_capacity;
    CHBMOSTServiceEntry *m_data;
    CHBMOSTServiceEntry m_default;
};

class CHBMOSTServiceEntryRefList {
public:
    CHBMOSTServiceEntryRefList();
    ~CHBMOSTServiceEntryRefList();

    int count() const { return m_count; }
    CHBMOSTServiceEntry *&at(int index) __asm__("FUN_0805f3e4");
    void append(CHBMOSTServiceEntry *const &entry) __asm__("FUN_0805f580");
    void resize(int count, CHBMOSTServiceEntry *const &entry) __asm__("FUN_080774b0");

private:
    int m_count;
    int m_capacity;
    CHBMOSTServiceEntry **m_data;
    CHBMOSTServiceEntry *m_default;
};

#endif
