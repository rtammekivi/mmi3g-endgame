#ifndef CGMMERIPDELETEJOB_H
#define CGMMERIPDELETEJOB_H

#pragma interface

#include "CGMmeJobEvent.h"
#include "CGMmeRipDmsAccess.h"
#include "CReMoveHelper.h"

class CMmeApi {
public:
    CMmeApi(const CHBString &path, const CHBString &name, int checkTimeouts, unsigned timeout, unsigned b);
    virtual ~CMmeApi();
    int open(int flags) __asm__("FUN_08f9c418");
    int syncFile(unsigned long long mediaId, const CHBString &path, unsigned long long fileId, int &syncId)
        __asm__("FUN_08f97970");
    int isConnected() const { return m_connected; }

private:
    CHBString m_path;
    CHBString m_name;
    void *m_handle;
    int m_connected;
    char m_20[56];
};

const char *apiResultName(int result) __asm__("FUN_08f95eec");

class CGMmeRipJobDeleteMultiple : public CHBJob {
public:
    CGMmeRipJobDeleteMultiple(CMmeConfig *config, CReMoveHelper *helper, CGMmeRipDmsAccess *dmsAccess,
                              unsigned viewSize, int skipSync);
    virtual ~CGMmeRipJobDeleteMultiple();
    virtual int execute() __asm__("FUN_083e8ec0");

private:
    int hasMore(int loops) const { return m_index < m_viewSize && loops > 0; }

    CMmeApi m_api;
    CReMoveHelper *m_helper;
    CGMmeRipDmsAccess *m_dmsAccess;
    CMmeConfig *m_config;
    unsigned m_viewSize;
    unsigned m_index;
    int m_skipSync;
};

class CGMmeRipJobFolderDelete : public CHBJob {
public:
    virtual ~CGMmeRipJobFolderDelete();
    virtual int execute() __asm__("FUN_083e95b4");

private:
    enum EState { STATE_START, STATE_CONTINUE };

    const char *stateName(int state) __asm__("FUN_083e9588");

    int m_state;
    CReMoveHelper *m_helper;
    CHBString m_path;
    int m_deleteMode;
};

#endif
