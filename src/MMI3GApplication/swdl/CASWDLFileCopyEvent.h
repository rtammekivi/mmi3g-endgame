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

    int m_0[2];
    CASWDLFileCopyInfo m_info;
    int m_1c4;
    int m_failed;
    unsigned char m_error;
};

class CASWDLFileCopyEvent {
public:
    enum Kind { Error = 2, Finished = 3, ModuleFinished = 4 };

    virtual ~CASWDLFileCopyEvent();
    virtual void slot2();
    virtual void send();

    int m_4[4];
    CASWDLFileCopyEventData m_data;
};

class CASWDLFileCopyEventCreator {
public:
    CASWDLFileCopyEventCreator(int kind);
    ~CASWDLFileCopyEventCreator();
    CASWDLFileCopyEvent *event() __asm__("FUN_0861fde0");

private:
    int m_0[117];
};

#endif
