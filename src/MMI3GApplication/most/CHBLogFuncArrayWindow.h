#ifndef CHBLOGFUNCARRAYWINDOW_H
#define CHBLOGFUNCARRAYWINDOW_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

typedef CHBParaTag CHBParaByte;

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
    void notifyMoved(unsigned short functionId, unsigned char direction, unsigned short position,
        unsigned short steps) __asm__("FUN_08c7ea08");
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

struct CHBMoveArrayWindowRequest {
    CHBLogFuncPropMotherArray *m_array;
    unsigned short m_functionId;
    unsigned short m_position;
    int m_direction;
    unsigned short m_steps;
};

struct CHBMoveArrayWindowRequestEntry {
    unsigned short m_senderHandle;
    CHBMoveArrayWindowRequest *m_request;
};

class CHBMoveRequests {
public:
    CHBMoveRequests();
    ~CHBMoveRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c7fc7c");
    CHBMoveArrayWindowRequestEntry &at(int index) __asm__("FUN_08c7f824");
    void removeAt(int index) __asm__("FUN_08c8018c");
    int insert(const unsigned short &senderHandle, CHBMoveArrayWindowRequest *const &request) __asm__("FUN_08c805a8");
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

    int start(CHBLogFuncPropMotherArray *array, unsigned short functionId, unsigned short position, int direction,
        unsigned short steps) __asm__("FUN_08c805e4");
    int setWindowId(unsigned short senderHandle, unsigned short windowId) __asm__("FUN_08c7f500");
    int setDirection(unsigned short senderHandle, int direction) __asm__("FUN_08c7f59c");
    int setPosition(unsigned short senderHandle, unsigned short position) __asm__("FUN_08c7f6d4");
    int setSteps(unsigned short senderHandle, unsigned short steps) __asm__("FUN_08c7f638");

    CHBParaTag m_windowId;
    CHBParaTag m_position;
    CHBParaTag m_steps;
    CHBParaTag m_result;
    CHBParaByte m_direction;
    CHBMoveRequests m_requests;
};

struct CHBCreateArrayWindowRequest {
    CHBLogFuncPropMotherArray *m_array;
    unsigned short m_size;
    unsigned char m_position;
};

struct CHBCreateArrayWindowRequestEntry {
    unsigned short m_senderHandle;
    CHBCreateArrayWindowRequest *m_request;
};

class CHBCreateArrayWindowRequests {
public:
    CHBCreateArrayWindowRequests();
    ~CHBCreateArrayWindowRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c82c14");
    CHBCreateArrayWindowRequestEntry &at(int index) __asm__("FUN_08c827bc");
    int insert(const unsigned short &senderHandle, CHBCreateArrayWindowRequest *const &request) __asm__("FUN_08c83610");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c82cec");
    void removeAt(int index) __asm__("FUN_08c831f4");

    int m_count;
    int m_pad4[6];
};

class CHBDestroyRequests {
public:
    CHBDestroyRequests();
    ~CHBDestroyRequests();
    int count() const { return m_count; }
    int find(const unsigned short &senderHandle) __asm__("FUN_08c81894");
    CHBArrayWindowRequestEntry &at(int index) __asm__("FUN_08c81470");
    int insert(const unsigned short &senderHandle, CHBArrayWindowRequest *const &request) __asm__("FUN_08c820e0");
    int remove(const unsigned short &senderHandle) __asm__("FUN_08c8196c");
    void removeAt(int index) __asm__("FUN_08c81d04");

    int m_count;
    int m_pad4[6];
};

class CHBLogFuncCreateArrayWindow : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncCreateArrayWindow();
    virtual ~CHBLogFuncCreateArrayWindow();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
    virtual unsigned short start(CHBLogFuncPropMotherArray *array, unsigned short size, unsigned char position);

    int setFunctionId(unsigned short senderHandle, int functionId) __asm__("FUN_08c82454");
    int setSize(unsigned short senderHandle, unsigned short size) __asm__("FUN_08c824f0");
    int setPosition(unsigned short senderHandle, unsigned char position) __asm__("FUN_08c8258c");
    int selectWindowId(unsigned short senderHandle) __asm__("FUN_08c82628");
    unsigned short windowId(unsigned short senderHandle) __asm__("FUN_08c826ac");

    CHBParaTag m_432;
    CHBParaTag m_456;
    CHBParaTag m_480;
    CHBParaTag m_504;
    CHBParaByte m_position;
    CHBCreateArrayWindowRequests m_requests;
};

class CHBLogFuncDestroyArrayWindow : public CHBLogFuncMethodUnclassified {
public:
    CHBLogFuncDestroyArrayWindow();
    virtual ~CHBLogFuncDestroyArrayWindow();
    virtual void readERRORACKMessage(CHBMessageStream *stream);
    virtual void readRESULTACKMessage(CHBMessageStream *stream);
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
    virtual int start(CHBLogFuncPropMotherArray *array, unsigned short functionId);

    int setWindowId(unsigned short senderHandle, unsigned short windowId) __asm__("FUN_08c81320");

    CHBParaTag m_windowId;
    CHBParaTag m_result;
    CHBDestroyRequests m_requests;
};

#endif
