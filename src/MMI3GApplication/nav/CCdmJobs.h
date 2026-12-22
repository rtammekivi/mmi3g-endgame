#ifndef CCDMJOBS_H
#define CCDMJOBS_H

#include "cdmFileHandle.h"

enum ECdmUser {
    CDM_USER_FIRST,
    CDM_USERS = 10
};

inline ECdmUser nextUser(ECdmUser user)
{
    int next = user;
    next++;
    return ECdmUser(next);
}

class ICdmJob {
public:
    enum State {
        STATE_FREE,
        STATE_PENDING,
        STATE_ACTIVE,
        STATE_CANCELING,
        STATE_DONE,
        STATE_FAILED
    };

    enum Kind {
        KIND_NONE,
        KIND_READ,
        KIND_MOUNT,
        KIND_ATTACH = 4,
        KIND_DETACH
    };

    ICdmJob();
    virtual ~ICdmJob();
    virtual int execute();
    virtual void cancel();
    virtual void finish();
    virtual int getKind();
    virtual ECdmUser getUser();
    virtual int getState() __asm__("FUN_08e910e4");
    virtual int getResult();
    virtual void setUser(ECdmUser user);
    virtual void setState(int state) __asm__("FUN_08e91114");
    virtual void setResult(int result) __asm__("FUN_08e91124");
    virtual void setCallback(int callback, int context) __asm__("FUN_08e91164");

protected:
    int m_user;
    int m_state;
    int m_result;
    int m_kind;
    int m_callback;
    int m_context;
};

struct SCdmFile {
    int m_isOpen;
    SCdmFileHandle m_handle;

    void set(const SCdmFileHandle *handle) __asm__("FUN_08e8ee58");
    int read(long long offset, void *buffer, int length) __asm__("FUN_08e9c9e0");
};

class CCdmReadJob : public ICdmJob {
public:
    CCdmReadJob();
    virtual ~CCdmReadJob();
    virtual int execute() __asm__("FUN_08e9ca08");
    virtual void cancel();
    int init(ECdmUser user, const SCdmFileHandle *file, int start, void *buffer, int length) __asm__("FUN_08e9c98c");

private:
    SCdmFile m_file;
    int m_start;
    void *m_buffer;
    int m_length;
    int m_isPrepared;
};

class CCdmMountJob : public ICdmJob {
public:
    CCdmMountJob();
    virtual ~CCdmMountJob();
    virtual int execute();
    virtual void cancel();
    int init(ECdmUser user, const SCdmFileHandle *file, int start, int buffer, int length) __asm__("FUN_08e8f798");

private:
    SCdmFileHandle m_file;
    int m_start;
    int m_buffer;
    int m_length;
};

class CCdmDetachJob : public ICdmJob {
public:
    enum {
        MAX_FILES = 32,
        NAME_SIZE = 300
    };

    struct SFile {
        int m_file;
        long long m_size;
        int m_region;
        char m_name[NAME_SIZE];
    };

    CCdmDetachJob();
    virtual ~CCdmDetachJob();
    virtual int execute() __asm__("FUN_08e9c854");
    virtual void cancel();

    int m_count;
    SFile m_files[MAX_FILES];
    int m_isDetached;
};

class CCdmAttachJob : public ICdmJob {
public:
    CCdmAttachJob();
    virtual ~CCdmAttachJob();
    virtual int execute() __asm__("FUN_08e9b398");
    virtual void cancel();
    void setDetachJob(CCdmDetachJob *job) __asm__("FUN_08e9b388");

private:
    CCdmDetachJob *m_detachJob;
};

#endif
