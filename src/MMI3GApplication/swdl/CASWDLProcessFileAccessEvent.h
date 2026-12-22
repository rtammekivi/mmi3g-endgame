#ifndef CASWDLPROCESSFILEACCESSEVENT_H
#define CASWDLPROCESSFILEACCESSEVENT_H

#pragma interface

#include "CHBString.h"
#include "CSWString.h"
#include "CSWThreadId.h"
#include "CSWTimer.h"

class CSWFileAccessQueue;

class CSWCallIdMap {
public:
    int count() const { return m_count; }
    const int &key(int index) const __asm__("FUN_0865c7c8");
    int &at(int index) __asm__("FUN_0865c6f8");
    void insert(const int &key, const int &value) __asm__("FUN_08663be4");
    void removeAt(int index) __asm__("FUN_086620f0");

private:
    int m_count;
    int m_4[6];
};

class CASWDLFileAccessHandler {
public:
    virtual ~CASWDLFileAccessHandler();
    virtual void onOpened(int file, int callId);
    virtual void onInfo(int kind, int file, int callId);
    virtual void onResult(int result, int callId, int size, const CSWString &name);
    int callId(int file) __asm__("FUN_086cd588");
    void setCallId(int callId, int file) __asm__("FUN_086cd6b4");
    void removeFile(int file) __asm__("FUN_086cd744");
    void removeRequest(int request) __asm__("FUN_086cd7cc");

private:
    CSWCallIdMap m_requests;
    CSWCallIdMap m_files;
    void *m_section;
};

class CASWDLFileAccessData {
public:
    virtual ~CASWDLFileAccessData();
    virtual int file();
    virtual int kind();
    virtual int type();
    virtual int result();
    int callId() const { return m_callId; }

    char m_4[16];
    int m_callId;
    int m_size;
    CSWString m_name;
};

class CASWDLFileAccessEvent {
public:
    CASWDLFileAccessData &data() { return m_data; }

private:
    char m_0[20];
    CASWDLFileAccessData m_data;
};

class CASWDLFileAccessClient {
public:
    CASWDLFileAccessClient();
    virtual ~CASWDLFileAccessClient();
    virtual void onEvent(CASWDLFileAccessEvent *event) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CASWDLFileAccessRequest {
public:
    CASWDLFileAccessRequest();
    virtual ~CASWDLFileAccessRequest();
    CASWDLFileAccessRequest &operator=(const CASWDLFileAccessRequest &other) __asm__("FUN_0869b248");

    int m_type;
    int m_callId;
    CHBString m_path;
    int m_16[4];
    int m_handle;
    CHBString m_36[6];
};

class CASWDLProcessFileAccessEvent : public CASWDLFileAccessClient, public CASWDLTimerListener {
public:
    CASWDLProcessFileAccessEvent(CASWDLFileAccessHandler *handler);
    virtual ~CASWDLProcessFileAccessEvent();
    virtual void onEvent(CASWDLFileAccessEvent *event) __asm__("FUN_086a95d8");
    virtual void onTimeout(const CSWTimer *timer) __asm__("FUN_086a98d8");
    void setWaitForThread(unsigned short thread, const CASWDLFileAccessRequest &request) __asm__("FUN_086a97ec");
    bool cancel(int handle) __asm__("FUN_086a9a40");

private:
    void processOpen(CASWDLFileAccessEvent *event) __asm__("FUN_086a9328");
    void processInfo(CASWDLFileAccessEvent *event) __asm__("FUN_086a936a");
    void processResult(CASWDLFileAccessEvent *event) __asm__("FUN_086a93b0");

    CASWDLFileAccessHandler *m_handler;
    short m_thread;
    int m_finished;
    CSWFileAccessQueue *m_queue;
    CSWTimer m_timer;
    CASWDLFileAccessRequest m_request;
};

#endif
