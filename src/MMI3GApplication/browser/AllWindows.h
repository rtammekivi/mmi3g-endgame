#ifndef ALLWINDOWS_H
#define ALLWINDOWS_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceWindow __asm__("d_09cd9900");
extern const CHBTraceInfo traceDialog __asm__("d_09cd990c");
extern const CHBTraceInfo traceAdd __asm__("d_09cd9918");

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

class CHBMutexGuard {
public:
    CHBMutexGuard(CHBMutex *mutex) : m_mutex(mutex) { m_mutex->lock(); }
    ~CHBMutexGuard() { m_mutex->unlock(); }

private:
    CHBMutex *m_mutex;
};

template <class T> struct CWindowEvent {
    const T &data() const { return m_data; }

    char m_0[20];
    T m_data;
};

struct CLinksVisibleData {
    int m_window;
    int m_hasLinks;
};

struct CWmlButtonData {
    CHBString label() const __asm__("FUN_083a8d00");
    int event() const { return m_event; }
    int type() const { return m_type; }
    int argument() const { return m_argument; }
    int index() const { return m_index; }

    int m_window;
    int m_event;
    int m_type;
    int m_label;
    int m_argument;
    int m_index;
};

struct CUnsecurePageData {
    int kind() const { return m_kind; }
    CHBString url() const __asm__("FUN_083a8c04");
    CHBString title() const __asm__("FUN_083a8c28");
    CHBString text() const __asm__("FUN_083a8c4c");

    int m_window;
    int m_kind;
};

struct CScrollData {
    int left() const { return m_left; }
    int top() const { return m_top; }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_window;
    int m_left;
    int m_top;
    int m_width;
    int m_height;
};

struct CLinkStateData {
    CHBString url() const __asm__("FUN_083a8c70");
    int type() const { return m_type; }

    int m_window;
    int m_left;
    int m_top;
    int m_width;
    int m_url;
    int m_type;
    int m_height;
    int m_index;
};

struct CTitleData {
    CHBString title() const __asm__("FUN_083a8cb8");

    int m_title;
    int m_window;
};

struct CScriptPromptData {
    CHBString text() const __asm__("FUN_083a8bbc");
    CHBString input() const __asm__("FUN_083a8be0");
    int maxLength() const { return m_maxLength; }

    int m_text;
    int m_input;
    int m_window;
    int m_maxLength;
};

struct CScriptConfirmData {
    CHBString text() const __asm__("FUN_083a8b50");
    CHBString accept() const __asm__("FUN_083a8b74");
    CHBString decline() const __asm__("FUN_083a8b98");

    int m_window;
};

struct CHttpLoginData {
    CHBString url() const __asm__("FUN_083a8ac0");
    CHBString realm() const __asm__("FUN_083a8ae4");
    CHBString user() const __asm__("FUN_083a8b08");

    int m_window;
};

struct CHtmlSpellerData {
    CHBString name() const __asm__("FUN_083a8a54");
    CHBString text() const __asm__("FUN_083a8a78");
    CHBString format() const __asm__("FUN_083a8a9c");
    int maxLength() const { return m_maxLength; }
    int type() const { return m_type; }

    int m_window;
    int m_strings[3];
    int m_maxLength;
    int m_type;
};

struct CCanOpenWindowData {
    CHBString url() const __asm__("FUN_083a8a0c");

    int m_window;
    int m_url;
    int m_width;
    int m_height;
};

struct CAcceptCookieData {
    CHBString url() const __asm__("FUN_083a89a0");
    CHBString text() const __asm__("FUN_083a89c4");

    int m_window;
};

class CWndSessionCallback {
public:
    CWndSessionCallback(const CWndSessionCallback &other);
    ~CWndSessionCallback();

private:
    int m_0;
};

class WndSession {
public:
    WndSession(const CHBString &role, int width, int height, int cid, CWndSessionCallback callback);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    virtual void v0();
    virtual void destroy();
    void updateVisibleAreaHasLinks(int hasLinks) __asm__("FUN_083aae44");
    void updateWmlButtons(int event, int type, const CHBString &label, int argument, int index)
        __asm__("FUN_083aad40");
    void loadUnsecurePage(const int &kind, const CHBString &url, const CHBString &title, const CHBString &text)
        __asm__("FUN_083aac24");
    void updateScrollInfo(const int &left, const int &top, const int &width, const int &height) __asm__("FUN_083aa9a8");
    void updateLinkState(int left, int top, int width, int height, int index, const CHBString &url, const int &type)
        __asm__("FUN_083aa93c");
    void setTitle(const CHBString &title) __asm__("FUN_083aa7b4");
    void scriptPrompt(const CHBString &text, const CHBString &input, const int &maxLength) __asm__("FUN_083aaad0");
    void scriptConfirm(const CHBString &text, const CHBString &accept, const CHBString &decline)
        __asm__("FUN_083aaa8c");
    void httpLogin(const CHBString &url, const CHBString &realm, const CHBString &user) __asm__("FUN_083aab14");
    void htmlSpeller(const CHBString &name, const CHBString &text, const CHBString &format, int maxLength,
                     const int &type) __asm__("FUN_083aa9d4");
    void canOpenWindow(const CHBString &url, int width, int height) __asm__("FUN_083aab58");
    void acceptCookie(const CHBString &url, const CHBString &text) __asm__("FUN_083aaca4");
    void redraw() __asm__("FUN_083aaeac");
    int id() const { return m_id; }

private:
    char m_4[16];
    int m_id;
    char m_24[60];
};

class CWndSessionList {
public:
    int count() const { return m_count; }
    WndSession *&at(int i) __asm__("FUN_0805f3e4");
    WndSession *&first() __asm__("FUN_0805f418");
    void removeFirst() __asm__("FUN_0805f304");
    void add(WndSession *window) { append(window); }
    void append(WndSession *const &window) __asm__("FUN_0805f580");

private:
    int m_count;
    int m_4[3];
};

class AllWindows {
public:
    void processEvent(const CWindowEvent<CLinksVisibleData> &event) __asm__("FUN_083a8ee4");
    void processEvent(const CWindowEvent<CWmlButtonData> &event) __asm__("FUN_083a8fac");
    void processEvent(const CWindowEvent<CUnsecurePageData> &event) __asm__("FUN_083a9190");
    void processEvent(const CWindowEvent<CScrollData> &event) __asm__("FUN_083a9294");
    void processEvent(const CWindowEvent<CLinkStateData> &event) __asm__("FUN_083a94a0");
    void processEvent(const CWindowEvent<CTitleData> &event) __asm__("FUN_083a9658");
    void processEvent(const CWindowEvent<CScriptPromptData> &event) __asm__("FUN_083a9a8c");
    void processEvent(const CWindowEvent<CScriptConfirmData> &event) __asm__("FUN_083a9b7c");
    void processEvent(const CWindowEvent<CHttpLoginData> &event) __asm__("FUN_083a9d4c");
    void processEvent(const CWindowEvent<CHtmlSpellerData> &event) __asm__("FUN_083a9e50");
    void processEvent(const CWindowEvent<CCanOpenWindowData> &event) __asm__("FUN_083a9f64");
    void processEvent(const CWindowEvent<CAcceptCookieData> &event) __asm__("FUN_083aa104");
    void redraw(const int &id) __asm__("FUN_083aa2b8");
    int hasWindow(int id) __asm__("FUN_083aa308");
    void deleteAll() __asm__("FUN_083aa37c");
    void addWindow(const CHBString &role, int width, int height, int cid, const CWndSessionCallback &callback)
        __asm__("FUN_083aa5e8");

private:
    WndSession *find(int id) __asm__("FUN_083a8d6c");

    CWndSessionList m_windows;
    CHBMutex m_mutex;
};

#endif
