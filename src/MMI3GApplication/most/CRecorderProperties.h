#ifndef CRECORDERPROPERTIES_H
#define CRECORDERPROPERTIES_H

#pragma interface

#include "CWavePlayerMethods.h"

class CRecorderStatusNotification : public CMostPropertyBase {
public:
    CRecorderStatusNotification();
    ~CRecorderStatusNotification();
    virtual void p0();

protected:
    CMostItemList m_status;
    CMostItemList m_a0;
    CMostNotificationError m_error;
    CMostMethodState m_state;
    int m_e8[5];
};

class CRecorderProperty300 : public CRecorderStatusNotification {
public:
    CRecorderProperty300();
    ~CRecorderProperty300();
    virtual void p0();

private:
    CMostSource m_item0;
};

class CRecorderProperty501 : public CMostNotification {
public:
    CRecorderProperty501();
    ~CRecorderProperty501();
    virtual void p0();

private:
    CMostSource m_item0;
    CMostWordItem m_item1;
    CMostSource m_item2;
    CMostWordItem m_item3;
    CMostStringItem m_item4;
};

class CRecorderProperty502 : public CMostPropertyCtl {
public:
    CRecorderProperty502();
    ~CRecorderProperty502();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item0;
};

class CRecorderProperty503 : public CMostPropertyCtl {
public:
    CRecorderProperty503();
    ~CRecorderProperty503();
    virtual void p0();
    virtual void c0();

private:
    CMostWordItem m_item0;
};

class CRecorderProperty504 : public CMostPropertyCtl {
public:
    CRecorderProperty504();
    ~CRecorderProperty504();
    virtual void p0();
    virtual void c0();

private:
    CMostWordItem m_item0;
};

class CRecorderProperty5ff : public CMostNotification {
public:
    CRecorderProperty5ff();
    ~CRecorderProperty5ff();
    virtual void p0();

private:
    CMostSource m_item0;
};

class CRecorderPropertye00 : public CMostNotification {
public:
    CRecorderPropertye00();
    ~CRecorderPropertye00();
    virtual void p0();

private:
    CMostSource m_item0;
    CMostSource m_item1;
    CMostSource m_item2;
};

class CRecorderPropertyf00 : public CMostPropertyCtl {
public:
    CRecorderPropertyf00();
    ~CRecorderPropertyf00();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item0;
    CMostWordItem m_item1;
    CMostWordItem m_item2;
    CMostStringItem m_item3;
};

#endif
