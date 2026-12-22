#ifndef CHBLOGFUNCARRAYWINDOW_H
#define CHBLOGFUNCARRAYWINDOW_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

class CHBParaByte : public CHBParameter {
public:
    CHBParaByte(int value, const void *range);

    int m_12[3];
};

struct CHBArrayWindow {
    unsigned short m_windowId;
    CHBLogFuncBase *m_function;
    unsigned short m_functionId;
    unsigned short m_size;
    unsigned char m_position;
    int m_16;
};

struct CHBArrayWindowEntry {
    unsigned short m_windowId;
    CHBArrayWindow *m_window;
};

class CHBArrayWindows {
public:
    int count() const { return m_count; }
    CHBArrayWindowEntry &at(int index) __asm__("FUN_08c7e90c");
    int remove(const unsigned short &windowId) __asm__("FUN_08c7ed04");
    int insert(const unsigned short &windowId, CHBArrayWindow *const &window) __asm__("FUN_08c7f0b4");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncPropMotherArray : public CHBLogFuncProperty {
public:
    CHBLogFuncPropMotherArray(CHBLogFuncConfig *config);
    virtual ~CHBLogFuncPropMotherArray();
    virtual CHBLogFuncProperty *createView(unsigned short functionId);

    void sendViewError(int opType, unsigned short functionId, unsigned char code, CHBMessageStream info)
        __asm__("FUN_08c7e7d8");
    CHBArrayWindow *window(unsigned short functionId) __asm__("FUN_08c7e920");
    void notifySearched(unsigned short functionId) __asm__("FUN_08c7e984");
    void notifyMoved(unsigned short functionId) __asm__("FUN_08c7ea08");
    void removeWindow(unsigned short functionId) __asm__("FUN_08c7ed40");
    void addWindow(unsigned short windowId, unsigned short functionId, unsigned short size, unsigned short position)
        __asm__("FUN_08c7f0f0");

    CHBArrayWindows m_windows;
};

struct CHBArrayWindowRequest {
    CHBLogFuncPropMotherArray *m_array;
    unsigned short m_functionId;
};

struct CHBArrayWindowRequestEntry {
    unsigned short m_senderHandle;
    CHBArrayWindowRequest *m_request;
};

class CHBSearchRequests {
public:
    CHBSearchRequests();
    ~CHBSearchRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c7e2a4");
    CHBArrayWindowRequestEntry &at(int index) __asm__("FUN_08c7dd4c");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c7e37c");

    int m_count;
    int m_pad4[6];
};

class CHBMoveRequests {
public:
    CHBMoveRequests();
    ~CHBMoveRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c7fc7c");
    CHBArrayWindowRequestEntry &at(int index) __asm__("FUN_08c7f824");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c7fd54");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncSearchArrayWindow : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncSearchArrayWindow();
    virtual ~CHBLogFuncSearchArrayWindow();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

    CHBParaByte m_position;
    CHBParaTag m_windowId;
    CHBParaTag m_result;
    CHBParaString m_text;
    CHBSearchRequests m_requests;
};

class CHBLogFuncMoveArrayWindow : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncMoveArrayWindow();
    virtual ~CHBLogFuncMoveArrayWindow();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);

    int setDirection(unsigned short senderHandle, int direction) __asm__("FUN_08c7f59c");

    CHBParaTag m_windowId;
    CHBParaTag m_position;
    CHBParaTag m_steps;
    CHBParaTag m_result;
    CHBParaByte m_direction;
    CHBMoveRequests m_requests;
};

#endif
