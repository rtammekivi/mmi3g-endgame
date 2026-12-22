#ifndef CHBEZWORKERTHREAD_H
#define CHBEZWORKERTHREAD_H

#pragma interface

#include "CBrowserScrollbar.h"
#include "CBrowserScrollbarConfig.h"
#include "CHBBrFileLogging.h"
#include "CHBEZPlusWave.h"
#include "CHBFontManager.h"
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

class CBrowserScrollMsg : public CBrowserMsg {
public:
    int m_command;
};

class CBrowserWindowSettings {
public:
    ~CBrowserWindowSettings();

    int m_hasWidth;
    int m_hasHeight;
    int m_hasFitIntoPane;
    int m_hasTableLayout;
    int m_hasWrapMode;
    int m_hasMediaType;
    int m_hasBackground;
    int m_hasImageDelete;
    int m_hasWindowLayout;
    int m_width;
    int m_height;
    int m_fitIntoPane;
    int m_tableLayout;
    int m_wrapMode;
    unsigned m_mediaType;
    int m_background;
    int m_imageDelete;
    int m_windowLayout;
};

class CBrowserCommandMsg : public CBrowserScrollMsg {
public:
    int panel() const { return m_panel; }

    int m_panel;
};

class CBrowserNewWindowMsg : public CBrowserMsg {
public:
    CBrowserWindowSettings settings() const __asm__("FUN_083ad4e8");

    int m_width;
    int m_height;
};

class CBrowserMouseMsg : public CBrowserMsg {
public:
    int m_event;
};

class CBrowserCertificateFile {
public:
    ~CBrowserCertificateFile();
    int size() const __asm__("FUN_08c7aa4c");
    int read(char *buffer, int size, int offset) const __asm__("FUN_08c7ab6c");

private:
    int m_0[2];
};

class CBrowserAddCertificateMsg : public CBrowserMsg {
public:
    CBrowserCertificateFile file() const __asm__("FUN_083ad50c");
    CHBString password() const __asm__("FUN_083ad530");

    int m_12;
    int m_16;
    int m_type;
    int m_authMode;
};

class CBrowserDnsMsg : public CBrowserMsg {
public:
    int id() const { return m_id; }
    CHBString host() const __asm__("FUN_083ad254");
    int address() const { return m_address; }

    int m_id;
    int m_16;
    int m_address;
};

class CBrowserSearchMsg : public CBrowserMsg {
public:
    CHBString text() const __asm__("FUN_083ad554");

    int m_panel;
    int m_16;
    int m_options;
};

class CBrowserModifyCookieMsg : public CBrowserMsg {
public:
    CHBString oldParameter() const __asm__("FUN_083ad308");
    CHBString oldPath() const __asm__("FUN_083ad350");
    CHBString oldDomain() const __asm__("FUN_083ad32c");
    CHBString newParameter() const __asm__("FUN_083ad374");
    CHBString newPath() const __asm__("FUN_083ad3e0");
    CHBString newDomain() const __asm__("FUN_083ad398");
    CHBString newValue() const __asm__("FUN_083ad3bc");
};

class CBrowserDeleteCookieMsg : public CBrowserMsg {
public:
    CHBString parameter() const __asm__("FUN_083ad1e8");
    CHBString path() const __asm__("FUN_083ad230");
    CHBString domain() const __asm__("FUN_083ad20c");
};

class CBrowserAddCookieMsg : public CBrowserMsg {
public:
    CHBString cookie() const __asm__("FUN_083ad1a0");
    CHBString url() const __asm__("FUN_083ad17c");
};

class CBrowserConfigureEfiMsg : public CBrowserMsg {
public:
    CHBString name() const __asm__("FUN_083ad1c4");

    int m_12;
    int m_command;
};

class CBrowserCanOpenMsg : public CBrowserMsg {
public:
    int m_open;
    int m_width;
    int m_height;
};

class CBrowserHeaderList {
public:
    int count() const __asm__("FUN_08f6f30c");
    CHBString name(int index) const __asm__("FUN_08f6f3c4");
    CHBString value(int index) const __asm__("FUN_08f6f374");

private:
    int m_0[8];
};

class CBrowserPreferences {
public:
    ~CBrowserPreferences();

    int m_hasAntiAliasing;
    int m_hasAskLeaveSecure;
    int m_hasAuthDataPath;
    int m_hasAutomaticFocusing;
    int m_hasPopupBlockMode;
    int m_hasBookmarkPath;
    int m_hasCacheMode;
    int m_hasCloseConnections;
    int m_hasCookieDataPath;
    int m_hasCookieMode;
    int m_hasDefaultStyleSheet;
    int m_hasFrameSet;
    int m_hasFileAccess;
    int m_hasFocusOutlineWidth;
    int m_hasFrameBorder;
    int m_hasHttpAccess;
    int m_64;
    int m_hasConnectTimeout;
    int m_hasHeaders;
    int m_hasAccept;
    int m_hasRequestTimeout;
    int m_hasResponseTimeout;
    int m_hasL1ContentSize;
    int m_hasL1Entries;
    int m_hasL1TotalSize;
    int m_hasL2CacheDirectory;
    int m_hasL2ContentSize;
    int m_hasL2Entries;
    int m_hasL2TotalSize;
    int m_hasHistories;
    int m_hasMaximumFontSize;
    int m_hasStreams;
    int m_hasMinimumFontSize;
    int m_132;
    int m_hasProgressiveRendering;
    int m_hasProxyHttpPort;
    int m_hasProxyHttpsPort;
    int m_hasProxyHost;
    int m_hasProxyKeepAlive;
    int m_hasRunJavaScript;
    int m_hasScriptDisables;
    int m_hasScrollbarMode;
    int m_hasScrollbarSize;
    int m_hasScrollRange;
    int m_hasStartPage;
    int m_hasUseDefaultCss;
    int m_184;
    int m_hasUseIdn;
    int m_hasUseProxy;
    int m_hasUserAgent;
    int m_hasVisitDataPath;
    int m_hasWebDataPath;
    int m_hasWhitePageSuppression;
    int m_212;
    int m_antiAliasing;
    int m_askLeaveSecure;
    CHBString m_authDataPath;
    int m_automaticFocusing;
    int m_popupBlockMode;
    CHBString m_bookmarkPath;
    int m_cacheMode;
    int m_closeConnections;
    CHBString m_cookieDataPath;
    int m_cookieMode;
    CHBString m_defaultStyleSheet;
    int m_frameSet;
    int m_fileAccess;
    int m_focusOutlineWidth;
    int m_frameBorder;
    int m_httpAccess;
    int m_280;
    int m_connectTimeout;
    CHBString m_accept;
    CBrowserHeaderList m_headers;
    int m_requestTimeout;
    int m_responseTimeout;
    int m_l1ContentSize;
    int m_l1Entries;
    int m_l1TotalSize;
    CHBString m_l2CacheDirectory;
    int m_l2ContentSize;
    int m_l2Entries;
    int m_l2TotalSize;
    int m_histories;
    int m_maximumFontSize;
    int m_streams;
    int m_minimumFontSize;
    int m_376;
    int m_progressiveRendering;
    int m_proxyHttpPort;
    int m_proxyHttpsPort;
    CHBString m_proxyHost;
    int m_proxyKeepAlive;
    int m_runJavaScript;
    int m_scriptDisables;
    int m_scrollbarMode;
    int m_scrollbarSize;
    int m_scrollRange;
    CHBString m_startPage;
    int m_useDefaultCss;
    int m_428;
    int m_useIdn;
    int m_useProxy;
    CHBString m_userAgent;
    CHBString m_visitDataPath;
    CHBString m_webDataPath;
    int m_whitePageSuppression;
    int m_456[3];
};

class CBrowserFontList {
public:
    ~CBrowserFontList();
    int count() const __asm__("FUN_08f6f574");
    CHBString family(int index) const __asm__("FUN_08f6f6ac");
    CHBString fileName(int index) const __asm__("FUN_08f6f65c");
    int style(int index) const __asm__("FUN_08f6f634");

private:
    int m_0[12];
};

class CBrowserInitMsg : public CBrowserMsg {
public:
    CBrowserPreferences preferences() const __asm__("FUN_083ad428");
    CBrowserFontList fonts() const __asm__("FUN_083ad474");
    CBrowserScrollbarConfig scrollbars() const __asm__("FUN_083ad44c");

    int m_preferences[117];
    int m_width;
    int m_height;
    int m_context;
    int m_fonts[12];
    int m_scrollbars[67];
    int m_memorySize;
    int m_showScrollbars;
    int m_skinIndex;
    int m_memoryHandling;
    int m_screenWidth;
    int m_screenHeight;
};

class CBrowserPreferencesMsg : public CBrowserMsg {
public:
    CBrowserPreferences preferences() const __asm__("FUN_083ad49c");
    CBrowserWindowSettings settings() const __asm__("FUN_083ad4c0");
};

class CBrowserTimerMsg : public CBrowserMsg {
public:
    CBrowserTimerMsg(int kind, int a, int b);

private:
    int m_12[2];
};

class CBrowserQueue {
public:
    int hasTimerMsg() __asm__("FUN_083a8774");
    void post(int priority, CBrowserMsg *msg) __asm__("FUN_083a8860");
    int waitEmpty(int timeout) __asm__("FUN_083a8838");
    void take(CBrowserMsg **msg) __asm__("FUN_083a88f0");
};

class CBrowserQueuePtr {
public:
    CBrowserQueuePtr(const CBrowserQueuePtr &other);
    ~CBrowserQueuePtr();
    CBrowserQueue *operator->() const __asm__("FUN_0839b3e4");
    CBrowserQueue *get() const __asm__("FUN_0839b3e4");

private:
    int m_0;
};

class CBrowserPanels {
public:
    int hasPanel(int panel) __asm__("FUN_083aa308");
    int height(const int &panel) __asm__("FUN_083aa268");
    int width(const int &panel) __asm__("FUN_083aa218");
};

class CBrowserPanelsPtr {
public:
    CBrowserPanelsPtr(const CBrowserPanelsPtr &other);
    ~CBrowserPanelsPtr();
    CBrowserPanels *operator->() const __asm__("FUN_0839c0b0");
    CBrowserPanels *get() const __asm__("FUN_0839c0b0");

private:
    int m_0;
};

class CBrowserProgress {
public:
    void takeScrollBy(int *panel, int *x, int *y) __asm__("FUN_083a7960");
    void takeKeys(int *panel, int *count) __asm__("FUN_083a7b00");
    void takeScrollTo(int *panel, int *x, int *y) __asm__("FUN_083a79e0");
};

class CBrowserMouse {
public:
    void takeMove(int *panel, int *x, int *y) __asm__("FUN_083a7d3c");
    void takeUp(int *panel, int *x, int *y) __asm__("FUN_083a7d64");
    void takeDown(int *panel, int *x, int *y) __asm__("FUN_083a7d8c");
    void takeClick(int *panel, int *x, int *y) __asm__("FUN_083a7db4");
};

class CBrowserMousePtr {
public:
    CBrowserMouse *operator->() const __asm__("FUN_0839d734");

private:
    int m_0;
};

class CBrowserProgressPtr {
public:
    CBrowserProgress *operator->() const __asm__("FUN_0839db7c");

private:
    int m_0;
};

class CBrowserHomePage {
public:
    CBrowserHomePage();
    ~CBrowserHomePage();
    void setAgent(const CHBString &agent) __asm__("FUN_083acd7c");
    void addHeader(const CHBString &name, const CHBString &value) __asm__("FUN_083accf0");
    CHBString text() __asm__("FUN_083bbdb4");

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
    void releaseAll() __asm__("FUN_083aca28");

    int getSize() const { return m_size; }

private:
    int m_size;
    void *m_address;
    int m_allocated;
    int m_handling;
};

struct CBrowserPane {
    int m_0[38];
    int m_document;
    int m_156;
    int m_window;
    int m_164[20];
    int m_focused;
};

struct CBrowserRequest;
struct CBrowserReply;

struct CBrowserStartup {
    int m_0;
    int m_4[2];
    int m_12;
    void *(*m_allocate)(unsigned size);
    void (*m_free)(void *address);
    int m_24;
    int m_memorySize;
};

class CHBEZUIObserver;

class CBrowserFront {
public:
    CBrowserFront();
    ~CBrowserFront();
    int currentPanel() const { return m_panel; }
    void *start(CHBEZUIObserver *observer, CBrowserStartup startup) __asm__("FUN_083abe50");
    void close() __asm__("FUN_083ac0cc");
    void tick() __asm__("FUN_083ac09c");
    void selectPanel(int panel) __asm__("FUN_083abfd0");
    void goHistory(int steps) __asm__("FUN_083abfe8");
    CBrowserPane *pane(int panel) __asm__("FUN_083ac034");
    void scrollTo(int x, int y) __asm__("FUN_083ac064");
    void setSize(int width, int height) __asm__("FUN_083ac264");
    int createPanel() __asm__("FUN_083ac144");
    void setVisible(int visible) __asm__("FUN_083ac04c");
    void setLayout(int layout) __asm__("FUN_083ac01c");
    int search(const char *text, int size, int options) __asm__("FUN_083ac24c");
    int deleteCookies(const char *parameter, const char *value, const char *domain, const char *path)
        __asm__("FUN_083ac2dc");
    int addEfi(CBrowserFront *owner, void (*handler)(), const char *name) __asm__("FUN_083ac294");
    void removeEfi(const char *name) __asm__("FUN_083ac2ac");
    void shutdown() __asm__("FUN_083abf38");
    void clearHistory() __asm__("FUN_083ac000");
    void closePanel(int panel) __asm__("FUN_083ac15c");
    void reload(int force) __asm__("FUN_083abf7c");
    void stopLoading() __asm__("FUN_083abfb8");
    void suspend() __asm__("FUN_083ac0b4");
    void deleteAllCookies() __asm__("FUN_083ac2f4");
    void saveCookies(int force) __asm__("FUN_083ac2c4");
    void *window() __asm__("FUN_083abf6a");
    void mouse(int event, int x, int y, int button, int modifiers) __asm__("FUN_083ac18c");
    void reply(CBrowserRequest *request, CBrowserReply *reply) __asm__("FUN_083ac0e4");
    void *browser() __asm__("FUN_083ac07c");
    void getInput(int element, char *text, int *size) __asm__("FUN_083ac0fc");
    void setInput(int panel, const char *text, int size) __asm__("FUN_083ac114");
    void commitInput() __asm__("FUN_083ac12c");
    void keyDown(int key, int character) __asm__("FUN_083ac1a4");
    void keyUp(int key, int character) __asm__("FUN_083ac1bc");

    int m_0;
    int m_panel;
    int m_8[2];
};

struct CBrowserHandler {
    virtual ~CBrowserHandler();
    void clear(int window) __asm__("FUN_083bbaf8");
    void update(int window) __asm__("FUN_083bbb18");
    void activate() __asm__("FUN_083bba98");
    void close() __asm__("FUN_083bbab0");
    void changeDocument() __asm__("FUN_083bbac8");
    void finish() __asm__("FUN_083bbae0");

    int m_4[10];
    int m_active;
    int m_48[3];
};

class CBrowserEventHandlers {
public:
    CBrowserEventHandlers(CBrowserHandler *const &none);
    ~CBrowserEventHandlers();
    void *first() const __asm__("FUN_08c7c3fc");
    void *next(void *node) const __asm__("FUN_08c7c3a0");
    const int &key(void *node) const __asm__("FUN_083ae08c");
    CBrowserHandler *&operator[](const int &key) __asm__("FUN_083aec10");
    int remove(const int &key) __asm__("FUN_083aebd8");

private:
    int m_0[12];
};

class CBrowserFileAccess {
public:
    CBrowserFileAccess(int a, int b, int c, int d);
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
    virtual ~CBrowserFileAccess();

    int m_4[5];
    int m_timeout;
};

class CBrowserSystemAccess {
public:
    CBrowserSystemAccess();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual ~CBrowserSystemAccess();
};

class CBrowserNetAccess {
public:
    CBrowserNetAccess();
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
    virtual ~CBrowserNetAccess();
};

void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");

struct CBrowserLocation {
    int m_0;
    union {
        int m_contentState;
        void *m_label;
    };
    union {
        unsigned m_flags;
        void *m_secondLabel;
    };
    void *m_url;
};

struct CBrowserRequest {
    CBrowserRequest() { clearMemory(this, 0, sizeof(CBrowserRequest)); }

    int m_type;
    int m_kind;
    int m_8[2];
    union {
        int m_error;
        CBrowserPane *m_pane;
        void *m_prompt;
    };
    union {
        int m_status;
        unsigned m_certificateErrors;
        void *m_url;
    };
    union {
        void *m_text;
        int m_state;
        void *m_certificates;
        CBrowserLocation m_location;
    };
    void *m_password;
    void *m_page;
    void *m_proxy;
    int m_proxyPort;
    int m_56[35];
};

struct CBrowserReply {
    CBrowserReply() { clearMemory(this, 0, sizeof(CBrowserReply)); }

    int m_confirm;
    const char *m_text;
    const char *m_password;
    int m_12;
    int m_16;
};

struct CBrowserFocusInfo {
    int m_direction;
    int m_pending;
    int m_element;
};

class CBrowserHeaders {
public:
    CBrowserHeaders();
    ~CBrowserHeaders();
    int count() const __asm__("FUN_08f6f30c");
    CHBString name(int index) const __asm__("FUN_08f6f3c4");
    CHBString value(int index) const __asm__("FUN_08f6f374");

private:
    int m_0[8];
};

struct CBrowserTextInput {
    int m_element;
};

struct CBrowserTextEditEvent {
    int m_0[2];
    int m_maximumLength;
    int m_12;
    unsigned m_flags;
    int m_20[5];
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_56[2];
    CBrowserTextInput m_input;
};

struct CBrowserButtonEvent {
    int m_action;
    int m_argument;
    const char *m_label;
    int m_labelSize;
    int m_type;
    int m_optional;
};

struct CBrowserControlEvent {
    unsigned m_type;
    int m_4;
    int m_panel;
    int m_value;
};

class CHBEZUIObserver {
public:
    CHBEZUIObserver(CBrowserFront *front, CBrowserQueuePtr queue, CBrowserEventHandlers &handlers,
                    CHBEZPlusWave *engine);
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
    virtual ~CHBEZUIObserver();
    const char *contentStateName(int state) __asm__("FUN_083b36b8");
    const char *frameStateName(int state) __asm__("FUN_083b37ac");
    const char *paneStateName(int state) __asm__("FUN_083b373c");
    const char *windowStateName(int state) __asm__("FUN_083b3774");
    int preCallback(CBrowserRequest *request, CBrowserReply *reply) __asm__("FUN_083b7948");
    int errorCode(int error) __asm__("FUN_083b38d4");
    void postReply() __asm__("FUN_083b3a04");
    void processTimeout(unsigned duration) __asm__("FUN_083b3ee4");
    void checkFocus(int panel, int send) __asm__("FUN_083b4100");
    void updateLayout(void *window, unsigned panel) __asm__("FUN_083b4260");
    int openTextEditor(int window, const CBrowserTextEditEvent *event) __asm__("FUN_083b703c");
    int postCallback(CBrowserRequest *request, CBrowserReply *reply) __asm__("FUN_083b670c");
    void handleControl(const CBrowserControlEvent *event) __asm__("FUN_083b4c44");
    void sendError(int window, int error) __asm__("FUN_083b7434");
    void recoverMemory(unsigned flags) __asm__("FUN_083b983c");
    void handleWmlButtons(const CBrowserButtonEvent *event) __asm__("FUN_083b9bac");
    void handleFocusInfo(unsigned panel) __asm__("FUN_083ba024");
    int panelHeight() const { return m_panelHeight; }

    CBrowserFront *m_front;
    CHBEZPlusWave *m_engine;
    int m_inputPanel;
    CBrowserHeaders m_headers;
    CBrowserRequest m_request;
    CBrowserReply m_reply;
    int m_replyKind;
    CHBString m_url;
    CBrowserQueuePtr m_queue;
    CBrowserEventHandlers *m_handlers;
    int m_loaded;
    int m_buttonCount;
    int m_httpStatus;
    int m_titlePending;
    int m_askLeaveSecure;
    int m_isSecure;
    int m_locationRequested;
    int m_focusPending;
    int m_locationSent;
    CHBBrFileLogging *m_sourceLog;
    int m_focusSent;
    CBrowserFocusInfo m_focus;
    int m_focusEnabled;
    int m_horizontalPosition;
    int m_344;
    int m_horizontalExtent;
    int m_verticalPosition;
    int m_356;
    int m_verticalExtent;
    CBrowserScrollbar *m_verticalBar;
    CBrowserScrollbar *m_horizontalBar;
    int m_scrollbars;
    int m_scrollRange;
    int m_verticalHidden;
    int m_horizontalHidden;
    int m_hideVertical;
    int m_hideHorizontal;
    int m_horizontalSize;
    int m_verticalSize;
    int m_horizontalLocation;
    int m_verticalLocation;
    int m_horizontalHighlight;
    int m_verticalHighlight;
    int m_panelHeight;
    int m_panelWidth;
    int m_left;
    int m_top;
    int m_width;
    int m_height;
    int m_resizePanel;
    int m_focusPanel;
    CHBString m_inputDefault;
    unsigned m_minimumTimer;
};

class CBrowserMessagePool {
public:
    CBrowserMessagePool(int count);
    virtual ~CBrowserMessagePool();
    void initialize() __asm__("FUN_083c409c");
    void clear() __asm__("FUN_083c4100");
    void resolved(int id, const CHBString &host, int address) __asm__("FUN_083c42d4");

private:
    int m_4[2];
};

class CBrowserThreadSettings {
public:
    CBrowserThreadSettings(const CBrowserThreadSettings &other);
    ~CBrowserThreadSettings();

    CBrowserQueuePtr m_queue;
    CBrowserPanelsPtr m_panels;
    int m_files[4];
    CBrowserMousePtr m_mouse;
    CBrowserProgressPtr m_progress;
};

class CHBWorkerThread {
public:
    CHBWorkerThread();
    virtual ~CHBWorkerThread();

private:
    int m_4[10];
};

struct CBrowserCallbacks {
    CBrowserCallbacks() { clearMemory(this, 0, sizeof(CBrowserCallbacks)); }

    int m_0[13];
};

struct CBrowserLastElement {
    CBrowserLastElement();
    ~CBrowserLastElement();

    int m_type;
    int m_flags;
    CHBString m_url;
};

class CHBEZWorkerThread : public CHBWorkerThread {
public:
    CHBEZWorkerThread(const CBrowserThreadSettings &settings);
    ~CHBEZWorkerThread();
    virtual int execute() __asm__("FUN_083a7ea4");
    int currentPanel() const { return m_front->m_panel; }
    int isInitialized() const { return m_initialized; }
    void selectPanel(int panel) __asm__("FUN_083ae0a4");
    void *allocate(int size) __asm__("FUN_083ad578");
    void release(void *address) __asm__("FUN_083ad594");

private:
    void processInit(const CBrowserInitMsg *msg) __asm__("FUN_083b155c");
    void processMessage7(const CBrowserMsg *msg) __asm__("FUN_083ad8c0");
    void processMessage10(const CBrowserMsg *msg) __asm__("FUN_083ae7b0");
    void processMessage17(const CBrowserMsg *msg) __asm__("FUN_083ae478");
    void processMessage21(const CBrowserMsg *msg) __asm__("FUN_083adc84");
    void processMessage26(const CBrowserMsg *msg) __asm__("FUN_083ae360");
    void processMessage28(const CBrowserMsg *msg) __asm__("FUN_083ae14c");
    void processHtmlSpeller(const CBrowserHtmlSpellerMsg *msg) __asm__("FUN_083ad690");
    void processHttpLogin(const CBrowserHttpLoginMsg *msg) __asm__("FUN_083ad78c");
    void processScriptPrompt(const CBrowserScriptPromptMsg *msg) __asm__("FUN_083ad980");
    void processKey(const CBrowserKeyMsg *msg) __asm__("FUN_083ae570");
    int restartBrowser() __asm__("FUN_083af00c");
    void createBrowser() __asm__("FUN_083aee30");
    void deleteBrowser(bool status) __asm__("FUN_083aec7c");
    int applyPreferences(const CBrowserPreferences &preferences) __asm__("FUN_083bbde8");
    void applySettings(const CBrowserWindowSettings &settings) __asm__("FUN_083bd090");
    void processCanOpen(const CBrowserCanOpenMsg *msg) __asm__("FUN_083b0540");
    void processPreferences(const CBrowserPreferencesMsg *msg) __asm__("FUN_083b1388");
    void processConfigureEfi(const CBrowserConfigureEfiMsg *msg) __asm__("FUN_083b0354");
    void processAddCookie(const CBrowserAddCookieMsg *msg) __asm__("FUN_083b00ec");
    void processDeleteCookie(const CBrowserDeleteCookieMsg *msg) __asm__("FUN_083afec8");
    void processModifyCookie(const CBrowserModifyCookieMsg *msg) __asm__("FUN_083afbfc");
    void processRemoveCertificates(const CBrowserMsg *msg) __asm__("FUN_083af490");
    void processDns(const CBrowserDnsMsg *msg) __asm__("FUN_083aea9c");
    void processSearch(const CBrowserSearchMsg *msg) __asm__("FUN_083af28c");
    void processScroll(const CBrowserScrollMsg *msg) __asm__("FUN_083ae868");
    static int usesPanel(int command) { return command == 7 || command == 9 || command == 4 || command == 1; }
    void processCommand(const CBrowserCommandMsg *msg) __asm__("FUN_083b0ce8");
    void processMouse(const CBrowserMouseMsg *msg) __asm__("FUN_083b1f9c");
    void processNewWindow(const CBrowserNewWindowMsg *msg) __asm__("FUN_083b0700");
    void processAddCertificate(const CBrowserAddCertificateMsg *msg) __asm__("FUN_083af708");
    void restart() __asm__("FUN_083b09e8");
    void setDefaultPreferences() __asm__("FUN_083bd4c8");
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
    CBrowserFileAccess *m_files;
    CBrowserSystemAccess *m_system;
    CBrowserNetAccess *m_net;
    CHBEZPlusWave *m_engine;
    CHBEZUIObserver *m_observer;
    CBrowserMessagePool *m_pool;
    CHBFontManager *m_fonts;
    CBrowserEventHandlers m_handlers;
    int m_redraw;
    int m_waitReady;
    int m_width;
    int m_height;
    int m_depth;
    int m_initialized;
    int m_horizontalBar;
    int m_verticalBar;
    int m_panelCount;
    CBrowserMsgHistory m_history;
    int m_firstWindow;
    int m_skinIndex;
    int m_certificateCount;
    CBrowserCallbacks m_callbacks;
    int m_closeConnections;
    CBrowserThreadSettings m_settings;
    CBrowserLastElement m_lastElement;
    CBrowserMemory m_memory;
};

#endif
