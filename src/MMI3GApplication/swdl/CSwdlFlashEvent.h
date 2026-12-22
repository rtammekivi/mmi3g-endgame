#ifndef CSWDLFLASHEVENT_H
#define CSWDLFLASHEVENT_H

#pragma interface

#include "CSwdlEventMessage.h"
#include "CSwdlTypes.h"

class CSwdlMediumList {
public:
    CSwdlMediumList();
    ~CSwdlMediumList();
    int count() const { return m_count; }
    int &operator[](int i) __asm__("FUN_08113974");
    void append(const int &medium) __asm__("FUN_08116270");
    void remove(int first, int last) __asm__("FUN_0861e284");

private:
    int m_count;
    int m_4[3];
};

class CSwdlTaskList {
public:
    CSwdlTaskList(const CSwdlTaskList &list);

private:
    int m_0[4];
};

class CSwdlFlashJob {
public:
    CSwdlFlashJob(const CSwdlFlashJob &job);
    CHBString deviceText() const __asm__("FUN_08640a08");

    int m_id;
    CHBString m_name;
    CHBString m_module;
    unsigned char m_instance;
    CHBString m_device;
    int m_14;
    CHBString m_18;
    CHBString m_1c;
    CSwdlStringList m_20;
    CSwdlStringList m_30;
    CSwdlStringList m_40;
    CSwdlStringList m_50;
    CSwdlStringList m_60;
    CSwdlIntList m_70;
    CSwdlIntList m_80;
    CSwdlStringList m_90;
    CSwdlStringList m_a0;
    CSwdlStringList m_b0;
    CSwdlStringList m_c0;
    CSwdlStringList m_d0;
    CSwdlStringList m_e0;
    CSwdlStringList m_f0;
    CSwdlStringList m_100;
    CSwdlStringList m_110;
    CSwdlStringList m_120;
    int m_130;
    CHBString m_134;
    int m_138;
    int m_13c;
    int m_140;
    int m_deviceProgress;
    int m_moduleProgress;
    CHBString m_14c;
    CHBString m_150;
    long long m_size;
    int m_15c;
    int m_160;
    CSwdlStringList m_164;
    CSwdlStringList m_174;
    int m_medium;
    int m_188;
    int m_18c;
    int m_190;
    int m_194;
    CSwdlTaskList m_tasks;
    int m_1a8;
    int m_1ac;
    int m_1b0;
    int m_1b4;
    CHBString m_1b8;
};

class CSwdlFlashNotification {
public:
    CSwdlFlashNotification(int state);
    CSwdlFlashNotification(const CSwdlFlashNotification &notification);
    virtual ~CSwdlFlashNotification();
    int state() const { return m_state; }

    int m_state;
    CSwdlFlashJob m_job;
    unsigned char m_moduleState;
    int m_1c8;
    signed char m_button;
    CHBString m_text;
};

struct CSwdlFlashEvent {
    int m_0[5];
    CSwdlFlashNotification m_event;
};

struct CSwdlFlashMessage : public CSwdlMessage {
    CSwdlFlashNotification m_event;
};

CSwdlFlashMessage *createFlashMessage(const CSwdlFlashNotification &notification) __asm__("FUN_0861fde0");

#endif
