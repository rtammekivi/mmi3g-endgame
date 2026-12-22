#ifndef CASWDLFILECOPYEVENT_H
#define CASWDLFILECOPYEVENT_H

#pragma interface

#include "CASWDLFileCopyInfo.h"

struct CASWDLFileCopyEventData {
    void setModuleFinished(const CASWDLFileCopyInfo &info, int failed)
    {
        m_info = info;
        m_failed = failed;
    }

    CHBString device() const __asm__("FUN_08640e44");
    void setInfo(const CASWDLFileCopyInfo &info) { m_info = info; }
    void setProgress(int progress) { m_progress = progress; }
    void setError(int error) { m_error = error; }

    int m_0;
    int m_kind;
    CASWDLFileCopyInfo m_info;
    signed char m_progress;
    int m_failed;
    unsigned char m_error;
};

class CASWDLFileCopyEvent {
public:
    enum Kind { Progress = 1, Error = 2, Finished = 3, ModuleFinished = 4, Skipped = 5, Aborted = 6, Restarted = 7 };

    virtual ~CASWDLFileCopyEvent();
    virtual void slot2();
    virtual void send();

    int m_4[4];
    CASWDLFileCopyEventData m_data;
};

class CSwdlStateEvent {
public:
    static CSwdlStateEvent *create() __asm__("FUN_0862c7e0");
    virtual ~CSwdlStateEvent();
    virtual void slot2();
    virtual void send();
    void setText(const CHBString &text) { m_text = text; }

    int m_4[5];
    int m_state;
    int m_1c;
    CHBString m_text;
};

class CASWDLFileCopyEventCreator {
public:
    CASWDLFileCopyEventCreator(int kind);
    virtual ~CASWDLFileCopyEventCreator();
    CASWDLFileCopyEvent *event() __asm__("FUN_0861fde0");

private:
    int m_kind;
    CASWDLFileCopyInfo m_info;
    signed char m_progress;
    int m_failed;
    unsigned char m_error;
    CHBString m_text;
};

#endif
