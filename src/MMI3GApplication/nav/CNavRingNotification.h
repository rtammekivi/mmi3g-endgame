#ifndef CNAVRINGNOTIFICATION_H
#define CNAVRINGNOTIFICATION_H

#pragma interface

#include "CNavCoreRingSpeicher.h"

class CNavRingReader;

class CNavOrderTypes {
public:
    CNavOrderTypes &operator=(const CNavOrderTypes &other) __asm__("FUN_0832d5f8");
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080a0610");
    const int &at(int index) const __asm__("FUN_08073230");
    void append(const int &order) __asm__("FUN_0806dfe8");
    void remove(int first, int last) __asm__("FUN_08080b58");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CNavRingReaderList {
public:
    CNavRingReader *&operator[](int index) __asm__("FUN_0805f3e4");
    void append(CNavRingReader *const &reader) __asm__("FUN_0805f580");
    void add(CNavRingReader *reader) { append(reader); }
    void remove(int first, int last) __asm__("FUN_080772e0");
    void resize(int count, CNavRingReader *const &reader) __asm__("FUN_080774b0");

private:
    int m_0[4];
};

class CNavRingTimer {
public:
    int m_0[4];
};

struct SNavTimerEvent {
    int m_0[5];
    int m_timer;
};

int timerOwns(int timer, const CNavRingTimer *owner) __asm__("FUN_080949b0");

class CNavRingDispatcher {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void onNotification();
    void onTimer(const SNavTimerEvent &event) __asm__("FUN_08e47988");
    int addReader(const CNavOrderTypes &orders, CNavRingReader *reader) __asm__("FUN_08e47af8");
    int removeReader(const CNavOrderTypes &orders, CNavRingReader *reader) __asm__("FUN_08e479c8");

private:
    void dispatch() __asm__("FUN_08e478bc");

    int m_4[3];
    CNavCoreRingSpeicher *m_ring;
    CNavOrderTypes m_orders;
    CNavRingReaderList m_readers;
    CNavRingTimer m_timer;
};

class CNavRingDispatcherList {
public:
    CNavRingDispatcherList(int capacity);
    CNavRingDispatcher *&operator[](int index) __asm__("FUN_0805f3e4");
    void append(CNavRingDispatcher *const &dispatcher) __asm__("FUN_0805f580");
    void add(CNavRingDispatcher *dispatcher) { append(dispatcher); }
    void set(int index, CNavRingDispatcher *dispatcher) __asm__("FUN_08e46814");

private:
    int m_count;
    int m_capacity;
    CNavRingDispatcher **m_data;
    CNavRingDispatcher *m_default;
};

extern const int invalidRingId __asm__("d_0986c0ec");

class CNavRingIdList {
public:
    CNavRingIdList(int capacity);
    int indexOf(const int &ring) const __asm__("FUN_0807be4c");
    void append(const int &ring) __asm__("FUN_0805f580");
    void setDefault(int ring) { m_default = ring; }

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

int navRingId(int notification) __asm__("FUN_08e4646c");

class CNavRingNotification {
public:
    CNavRingNotification() __asm__("FUN_08e46698");
    int removeReader(const CNavOrderTypes &orders, CNavRingReader *reader, int ring) __asm__("FUN_08e46754");
    int addReader(const CNavOrderTypes &orders, CNavRingReader *reader, int ring) __asm__("FUN_08e467b4");
    void setDispatcher(CNavRingDispatcher *dispatcher, int notification) __asm__("FUN_08e4686c");

private:
    CNavRingDispatcherList m_dispatchers;
    CNavRingIdList m_rings;
    int m_isStarted;
};

#endif
