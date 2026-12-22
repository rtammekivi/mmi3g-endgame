#ifndef CGMMEJOBEVENT_H
#define CGMMEJOBEVENT_H

#pragma interface

#include "CHBJob.h"

enum EJobEvent {
    JOB_EVENT_DELETE_FOLDER,
    JOB_EVENT_DELETE_MULTIPLE_FILES,
    JOB_EVENT_DELETE_FILE_DELETED,
    JOB_EVENT_DELETE_FILE_FAILED,
    JOB_EVENT_MME_DEAD
};

enum EJobResult {
    JOB_RESULT_OK_CONTINUE,
    JOB_RESULT_OK_COMPLETE,
    JOB_RESULT_ERROR_CONTINUE,
    JOB_RESULT_ERROR_COMPLETE,
    JOB_RESULT_ERROR_UNRECOVERABLE,
    JOB_RESULT_ERROR_FOLDER_NOT_EMPTY,
    JOB_RESULT_ERROR_FOLDER_DOES_NOT_EXIST,
    JOB_RESULT_ABORTED
};

class CGMmeJobEvent {
public:
    CGMmeJobEvent(EJobEvent type, const CHBJobId &id, EJobResult result, unsigned long long fileId);
    CGMmeJobEvent(const CGMmeJobEvent &other);
    virtual ~CGMmeJobEvent();
    CHBJobId jobId() const __asm__("FUN_083d808c");
    EJobEvent type() const { return m_type; }
    EJobResult result() const { return m_result; }
    unsigned long long fileId() const { return *(const unsigned long long *)m_data.m_fileId; }
    void send() __asm__("FUN_083e8ea0");
    const char *typeName() const __asm__("FUN_083e9888");
    const char *resultName() const __asm__("FUN_083e98e0");

private:
    EJobEvent m_type;
    CHBJobId m_id;
    struct {
        char m_fileId[8];
    } m_data;
    EJobResult m_result;
};

class CGMmeJobEventMessage {
public:
    virtual ~CGMmeJobEventMessage();
    const CGMmeJobEvent &event() const { return m_event; }

private:
    int m_4[4];
    CGMmeJobEvent m_event;
};

class CGMmeJobEventReceiver {
public:
    CGMmeJobEventReceiver();
    virtual ~CGMmeJobEventReceiver();
    virtual void onJobEvent(const CGMmeJobEventMessage &message);

private:
    int m_4[3];
};

void unsubscribeJobEvents(CGMmeJobEventReceiver *receiver) __asm__("FUN_083d8180");

#endif
