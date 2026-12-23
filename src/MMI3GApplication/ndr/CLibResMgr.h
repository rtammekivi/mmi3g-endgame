#ifndef MMI3GAPPLICATION_CLIBRESMGR_H
#define MMI3GAPPLICATION_CLIBRESMGR_H

#pragma interface

#include "CNdrConnection.h"
#include "CNdrTelegram.h"

namespace Ndr {

class CLibResMgr : public CNdrConnection {
public:
    CLibResMgr();
    virtual ~CLibResMgr();
    virtual int open(const char *name) __asm__("FUN_08f55918");
    virtual int openNotification(const char *name) __asm__("FUN_08f55990");
    virtual int close(int descriptor) __asm__("FUN_08f559a4");
    virtual CInfoXMessage command(int descriptor, const CInfoXMessage &message) __asm__("FUN_08f55a04");
    virtual int read(int descriptor, int id, CValue &value, int index) __asm__("FUN_08f56060");
    virtual int write(int descriptor, int id, int index, CValue &value) __asm__("FUN_08f561e4");
    virtual int getLibraryVersion(int *major, int *minor, const char **date) __asm__("FUN_08f56328");
    virtual int getServerVersion(int *major, int *minor, const char **date) __asm__("FUN_08f5634c");
    virtual int wait(int descriptor, int timeout) __asm__("FUN_08f5636c");
    virtual int readNotification(int descriptor, CInfoXMessage &message) __asm__("FUN_08f564cc");
    virtual int cancel() __asm__("FUN_08f56318");
    virtual char *receive(int descriptor, int *status) __asm__("FUN_08f565b0");
    virtual int checkVersion(int descriptor) __asm__("FUN_08f56704");

private:
    int m_isOpen;
    int m_major;
    int m_minor;
    const char *m_date;
    char *m_input;
    char *m_message;
    char *m_position;
    int m_available;
    int m_received;
    int m_hasStamps;
};

}

#endif
