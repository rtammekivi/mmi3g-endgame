#ifndef CPMMEMEDIARECORDERFOLDERCTRL_H
#define CPMMEMEDIARECORDERFOLDERCTRL_H

#pragma interface

#include "CPMMEMediaRecorderDMS.h"
#include "CPMMEPlayerFolderCtrl.h"

class CPMMEMediaRecorderFolderCtrl : public CPMMEPlayerFolderCtrl {
public:
    CPMMEMediaRecorderFolderCtrl(CFolderResponses *responses, CPMMEMediaRecorderDMS *dms);
    virtual ~CPMMEMediaRecorderFolderCtrl();
    void onFolderRows(CMediaResultSet *folders, CMediaResultSet *tracks) __asm__("FUN_087a50b4");

private:
    CPMMEMediaRecorderDMS *m_dms;
};

#endif
