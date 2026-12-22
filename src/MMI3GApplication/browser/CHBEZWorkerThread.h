#ifndef CHBEZWORKERTHREAD_H
#define CHBEZWORKERTHREAD_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *operator new(unsigned size) __asm__("FUN_0807e738");

extern const CHBTraceInfo traceWorker __asm__("d_09cd98f4");
extern const CHBTraceInfo traceMemory __asm__("d_09cd9948");
extern const CHBTraceInfo traceHistory __asm__("d_09cd9954");
extern const CHBTraceInfo traceSpeller __asm__("d_09cd9960");
extern const CHBTraceInfo traceKey __asm__("d_09cd996c");
extern const CHBTraceInfo traceMessage __asm__("d_09cd9984");
extern const CHBTraceInfo tracePanel __asm__("d_09cd9990");

class CBrowserMsg {
public:
    virtual ~CBrowserMsg();

    int m_4;
    int m_kind;
};

class CBrowserConfirmMsg : public CBrowserMsg {
public:
    int m_confirm;
};

class CBrowserStateMsg : public CBrowserMsg {
public:
    int m_event;
};

class CBrowserKeyMsg : public CBrowserMsg {
public:
    int m_panel;
    int m_16;
    int m_key;
};

class CBrowserHtmlSpellerMsg : public CBrowserMsg {
public:
    CHBString text() const __asm__("FUN_083ad278");

    int m_12;
    int m_hasText;
};

class CBrowserHttpLoginMsg : public CBrowserMsg {
public:
    CHBString user() const __asm__("FUN_083ad29c");
    CHBString password() const __asm__("FUN_083ad2c0");

    int m_12;
    int m_16;
    int m_confirm;
    int m_24;
    int m_28;
};

class CBrowserScriptPromptMsg : public CBrowserMsg {
public:
    CHBString text() const __asm__("FUN_083ad2e4");

    int m_12;
    int m_confirm;
};

class CBrowserHistoryMsg : public CBrowserMsg {
public:
    int m_panel;
    int m_steps;
};

class CBrowserHighlightMsg : public CBrowserMsg {
public:
    int m_horizontal;
    int m_vertical;
};

class CBrowserQueue {
public:
    int waitEmpty(int timeout) __asm__("FUN_083a8838");
    void take(CBrowserMsg **msg) __asm__("FUN_083a88f0");
};

class CBrowserQueuePtr {
public:
    CBrowserQueuePtr(const CBrowserQueuePtr &other);
    ~CBrowserQueuePtr();
    CBrowserQueue *operator->() const __asm__("FUN_0839b3e4");

private:
    int m_0;
};

class CBrowserPanels {
public:
    int hasPanel(int panel) __asm__("FUN_083aa308");
};

class CBrowserPanelsPtr {
public:
    CBrowserPanelsPtr(const CBrowserPanelsPtr &other);
    ~CBrowserPanelsPtr();
    CBrowserPanels *operator->() const __asm__("FUN_0839c0b0");

private:
    int m_0;
};

class CBrowserHomePage {
public:
    CBrowserHomePage();
    ~CBrowserHomePage();

private:
    int m_0[12];
};

class CBrowserMsgHistory {
public:
    CBrowserMsgHistory(int capacity);
    ~CBrowserMsgHistory();
    void add(int kind, int detail) __asm__("FUN_083acf30");
    void dump() __asm__("FUN_083acf88");

private:
    struct Entry {
        Entry() {}
        Entry(int kind, int detail) : m_kind(kind), m_detail(detail) {}

        int m_kind;
        int m_detail;
    };

    int m_0;
    Entry *m_entries;
    int m_capacity;
    int m_next;
    int m_count;
};

class CBrowserMemory {
public:
    enum { None, Keep, Release };

    CBrowserMemory();
    ~CBrowserMemory();
    void *allocate(int size) __asm__("FUN_083ac7cc");
    void release(void *address) __asm__("FUN_083ac978");
    int configure(int size, int handling) __asm__("FUN_083aca50");

    int getSize() const { return m_size; }

private:
    int m_size;
    void *m_address;
    int m_allocated;
    int m_handling;
};

class CBrowserFront {
public:
    void close() __asm__("FUN_083ac0cc");
    void tick() __asm__("FUN_083ac09c");
    void selectPanel(int panel) __asm__("FUN_083abfd0");
    void goHistory(int steps) __asm__("FUN_083abfe8");
    void *pane(int panel) __asm__("FUN_083ac034");
    void *browser() __asm__("FUN_083ac07c");
    void setInput(int panel, const char *text, int size) __asm__("FUN_083ac114");
    void commitInput() __asm__("FUN_083ac12c");
    void keyDown(int key, int character) __asm__("FUN_083ac1a4");
    void keyUp(int key, int character) __asm__("FUN_083ac1bc");

    int m_0;
    int m_panel;
};

class CBrowserEngine {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void redraw();

    int m_4[25];
    int m_ready;
};

class CBrowserScrollbar {
public:
    virtual void v0();
    virtual void v1();
    virtual void update(int position, int size, int range, int highlight, int hidden);
};

struct CBrowserReply {
    int m_confirm;
    const char *m_text;
    const char *m_password;
    int m_12;
    int m_16;
};

struct CBrowserFocusInfo {
    int m_0[2];
    int m_direction;
    int m_pending;
    int m_element;
    int m_set;
};

struct CBrowserScrollState {
    int m_position;
    int m_4;
    int m_size;
};

class CBrowserObserver {
public:
    void postReply() __asm__("FUN_083b3a04");

    int m_0[3];
    int m_inputPanel;
    int m_16[57];
    CBrowserReply m_reply;
    int m_replyKind;
    int m_268[4];
    int m_historySize;
    int m_288[7];
    CBrowserFocusInfo m_focus;
    CBrowserScrollState m_horizontal;
    CBrowserScrollState m_vertical;
    CBrowserScrollbar *m_verticalBar;
    CBrowserScrollbar *m_horizontalBar;
    int m_scrollbars;
    int m_scrollRange;
    int m_horizontalHidden;
    int m_verticalHidden;
    int m_388[6];
    int m_horizontalHighlight;
    int m_verticalHighlight;
    int m_420[2];
    int m_left;
    int m_top;
    int m_width;
    int m_height;
    int m_resizePanel;
    int m_focusPanel;
    CHBString m_inputDefault;
};

class CBrowserMessagePool {
public:
    CBrowserMessagePool(int count);
    virtual ~CBrowserMessagePool();

private:
    int m_4[2];
};

struct CBrowserTimes {
    CBrowserTimes(const int &start);
    ~CBrowserTimes();

    int m_0[12];
};

class CBrowserThreadSettings {
public:
    CBrowserThreadSettings(const CBrowserThreadSettings &other);
    ~CBrowserThreadSettings();

    CBrowserQueuePtr m_queue;
    CBrowserPanelsPtr m_panels;
    int m_8[6];
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();

private:
    int m_4[10];
};

struct CBrowserCallbacks {
    CBrowserCallbacks() { clear(this, 0, sizeof(CBrowserCallbacks)); }
    static void *clear(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");

    int m_0[13];
};

struct CBrowserStartup {
    CBrowserStartup();
    ~CBrowserStartup();

    int m_0;
    int m_4;
    CHBString m_url;
};

class CHBEZWorkerThread : public CHBWorkerThread {
public:
    CHBEZWorkerThread(const CBrowserThreadSettings &settings);
    ~CHBEZWorkerThread();
    virtual int execute() __asm__("FUN_083a7ea4");
    void selectPanel(int panel) __asm__("FUN_083ae0a4");

private:
    void processMessage1(const CBrowserMsg *msg) __asm__("FUN_083b0540");
    void processMessage2(const CBrowserMsg *msg) __asm__("FUN_083b0ce8");
    void processMessage5(const CBrowserMsg *msg) __asm__("FUN_083b155c");
    void processMessage7(const CBrowserMsg *msg) __asm__("FUN_083ad8c0");
    void processMessage10(const CBrowserMsg *msg) __asm__("FUN_083ae7b0");
    void processMessage11(const CBrowserMsg *msg) __asm__("FUN_083b1f9c");
    void processMessage12(const CBrowserMsg *msg) __asm__("FUN_083b0700");
    void processMessage14(const CBrowserMsg *msg) __asm__("FUN_083b1388");
    void processMessage16(const CBrowserMsg *msg) __asm__("FUN_083b0354");
    void processMessage17(const CBrowserMsg *msg) __asm__("FUN_083ae478");
    void processMessage18(const CBrowserMsg *msg) __asm__("FUN_083b00ec");
    void processMessage19(const CBrowserMsg *msg) __asm__("FUN_083afec8");
    void processMessage20(const CBrowserMsg *msg) __asm__("FUN_083afbfc");
    void processMessage21(const CBrowserMsg *msg) __asm__("FUN_083adc84");
    void processMessage23(const CBrowserMsg *msg) __asm__("FUN_083af708");
    void processMessage24(const CBrowserMsg *msg) __asm__("FUN_083af490");
    void processMessage25(const CBrowserMsg *msg) __asm__("FUN_083aea9c");
    void processMessage26(const CBrowserMsg *msg) __asm__("FUN_083ae360");
    void processMessage28(const CBrowserMsg *msg) __asm__("FUN_083ae14c");
    void processMessage30(const CBrowserMsg *msg) __asm__("FUN_083af28c");
    void processHtmlSpeller(const CBrowserHtmlSpellerMsg *msg) __asm__("FUN_083ad690");
    void processHttpLogin(const CBrowserHttpLoginMsg *msg) __asm__("FUN_083ad78c");
    void processScriptPrompt(const CBrowserScriptPromptMsg *msg) __asm__("FUN_083ad980");
    void processKey(const CBrowserKeyMsg *msg) __asm__("FUN_083ae570");
    void processIdle(const CBrowserMsg *msg) __asm__("FUN_083adad0");
    void processAcceptCookie(const CBrowserConfirmMsg *msg) __asm__("FUN_083add30");
    void processLeaveSecure(const CBrowserConfirmMsg *msg) __asm__("FUN_083ade00");
    void processHighlight(const CBrowserHighlightMsg *msg) __asm__("FUN_083adecc");
    void processHistory(const CBrowserHistoryMsg *msg) __asm__("FUN_083ae22c");

    CHBString m_scriptText;
    CBrowserQueuePtr m_queue;
    CBrowserPanelsPtr m_panels;
    CBrowserHomePage m_homePage;
    CBrowserFront *m_front;
    int m_108;
    int m_112;
    int m_116;
    CBrowserEngine *m_engine;
    CBrowserObserver *m_observer;
    CBrowserMessagePool *m_pool;
    int m_132;
    CBrowserTimes m_times;
    int m_redraw;
    int m_waitReady;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    int m_208;
    int m_212;
    int m_pendingTicks;
    CBrowserMsgHistory m_history;
    int m_240;
    int m_244;
    int m_248;
    CBrowserCallbacks m_callbacks;
    int m_304;
    CBrowserThreadSettings m_settings;
    CBrowserStartup m_startup;
    CBrowserMemory m_memory;
};

#endif
