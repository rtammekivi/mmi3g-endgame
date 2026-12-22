#ifndef CSWDLEVENTCLIENTS_H
#define CSWDLEVENTCLIENTS_H

#pragma interface

#include "CSwdlTypes.h"

class CSwdlDownloadState {
public:
    int state() const { return m_state; }
    int value() const { return m_value; }

private:
    int m_0;
    int m_state;
    int m_value;
};

struct CSwdlVersionEvent {
    int m_0[5];
    CSwdlDownloadState m_event;
};

class CSwdlHint {
public:
    int id() const { return m_id; }
    int value() const { return m_value; }
    CHBString text() const __asm__("FUN_08609ed0");

    int m_0;
    int m_id;
    int m_value;
    CHBString m_text;
    unsigned char m_instance;
};

struct CSwdlHintEvent {
    int m_0[5];
    CSwdlHint m_event;
};

class CSwdlPopup {
public:
    int state() const { return m_state; }
    int id() const { return m_id; }
    CHBString text() const __asm__("FUN_0861c92c");
    CHBString buttons() const __asm__("FUN_0861c950");
    int timeout() const { return m_timeout; }
    int defaultButton() const { return m_defaultButton; }
    const CSwdlStringList &devices() const { return m_devices; }

private:
    int m_0;
    int m_state;
    int m_id;
    CHBString m_text;
    CHBString m_buttons;
    int m_timeout;
    int m_defaultButton;
    CSwdlStringList m_devices;
};

struct CSwdlPopupEvent {
    int m_0[5];
    CSwdlPopup m_event;
};

struct CSwdlFlashEvent;

class CSwdlVersionEventClient {
public:
    CSwdlVersionEventClient();
    virtual ~CSwdlVersionEventClient();
    virtual void onVersionEvent(const CSwdlVersionEvent &event);
    void subscribeVersionEvents() __asm__("FUN_0860a218");
    void unsubscribeVersionEvents() __asm__("FUN_0860a250");

private:
    int m_4[3];
};

class CSwdlPopupEventClient {
public:
    CSwdlPopupEventClient();
    virtual ~CSwdlPopupEventClient();
    virtual void onPopupEvent(const CSwdlPopupEvent &event);
    void subscribePopupEvents() __asm__("FUN_0861ca7c");
    void unsubscribePopupEvents() __asm__("FUN_0861cab4");

private:
    int m_4[3];
};

class CSwdlFlashEventClient {
public:
    CSwdlFlashEventClient();
    virtual ~CSwdlFlashEventClient();
    virtual void onFlashEvent(const CSwdlFlashEvent &event);
    void subscribeFlashEvents() __asm__("FUN_0861ca98");
    void unsubscribeFlashEvents() __asm__("FUN_0861cad0");

private:
    int m_4[3];
};

#endif
