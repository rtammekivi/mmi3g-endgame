#ifndef CDSIMSGCHANNELTHREAD_H
#define CDSIMSGCHANNELTHREAD_H

#include "CDSIStreamQueue.h"

#pragma interface

struct dispatch_t;

struct pulse_t {
    unsigned short type;
    unsigned short subtype;
    signed char code;
    char zero[3];
    int value;
};

struct message_context_t {
    int rcvid;
    char info[48];
    pulse_t *msg;
};

struct resmgr_context_t {
    int rcvid;
    char info[68];
    int status;
};

struct io_open_t {
    char m_0[20];
    unsigned ioflag;
};

struct io_read_t {
    unsigned short type;
    unsigned short combineLen;
    int nbytes;
    unsigned xtype;
    unsigned zero;
};

struct iofunc_funcs_t {
    unsigned nfuncs;
    void *(*ocbCalloc)(resmgr_context_t *ctp, void *attr);
    void (*ocbFree)(void *ocb);
    void *m_12[3];
};

struct iofunc_mount_t {
    char m_0[16];
    iofunc_funcs_t *funcs;
    int m_20;
};

struct iofunc_attr_t {
    iofunc_mount_t *mount;
    unsigned flags;
    int lockTid;
    unsigned short lockCount;
    unsigned short count;
    unsigned short rcount;
    unsigned short wcount;
    char m_20[68];
};

struct resmgr_attr_t {
    unsigned flags;
    unsigned npartsMax;
    unsigned msgMaxSize;
    char m_12[20];
};

struct resmgr_connect_funcs_t {
    unsigned nfuncs;
    int (*open)(resmgr_context_t *ctp, io_open_t *msg, struct CDSIDataAttr *attr, void *extra);
    void *m_8[7];
};

struct resmgr_io_funcs_t {
    unsigned nfuncs;
    int (*read)(resmgr_context_t *ctp, io_read_t *msg, struct CDSIOcb *ocb);
    int (*write)(resmgr_context_t *ctp, io_read_t *msg, struct CDSIOcb *ocb);
    void *m_12[19];
    int (*closeDup)(resmgr_context_t *ctp, void *msg, struct CDSIOcb *ocb);
    void *m_92[4];
};

struct CDSIDataAttr {
    iofunc_attr_t attr;
    const char *m_name;
    CDSIStreamQueue *m_queue;
    int m_rcvid;
    struct CDSIOcb *m_ocb;
    char *m_buffer;
    int m_bufferSize;
};

struct CDSIDbgAttr {
    iofunc_attr_t attr;
    const char *m_name;
    CDSIDataAttr *m_data;
};

struct CDSIOcb {
    CDSIDataAttr *attr;
    unsigned ioflag;
    long long offset;
    unsigned short sflag;
    unsigned short flags;
    void *reserved;
    CHBMemoryStream *m_buffer;
    int m_28;
};

struct CDSIDbgOcb {
    CDSIDbgAttr *attr;
    unsigned ioflag;
    long long offset;
    unsigned short sflag;
    unsigned short flags;
    void *reserved;
    char *m_text;
    int m_28;
};

struct CDSIDeviceFuncs {
    CDSIDeviceFuncs();
    int m_id;
    resmgr_connect_funcs_t m_connect;
    resmgr_io_funcs_t m_io;
};

struct CDSIMsgChannelConfig {
    CDSIStreamQueue *m_queue;
    int m_timeout;
    int m_bufferSize;
};

class CDSIMsgChannelThread : public CDSIThread {
public:
    CDSIMsgChannelThread(const CDSIMsgChannelConfig &config);
    virtual ~CDSIMsgChannelThread();
    int execute() __asm__("FUN_08702354");

    static int openData(resmgr_context_t *ctp, io_open_t *msg, CDSIDataAttr *attr, void *extra) __asm__("FUN_08702490");
    static int closeData(resmgr_context_t *ctp, void *msg, CDSIOcb *ocb) __asm__("FUN_0870259c");
    static int readData(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb) __asm__("FUN_08702690");
    static int writeData(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb) __asm__("FUN_08702874");
    static int readDbg(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb) __asm__("FUN_08702b04");
    static int writeDbg(resmgr_context_t *ctp, io_read_t *msg, CDSIOcb *ocb) __asm__("FUN_08702d10");
    static int pulseHandler(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08702d40");

private:
    static void unblockClient(pulse_t *msg, CDSIDataAttr *attr);

    CDSIMsgChannelConfig m_config;
    int m_started;
    resmgr_attr_t m_resmgrAttr;
    dispatch_t *m_dispatch;
    message_context_t *m_context;
    CDSIDeviceFuncs m_data;
    CDSIDeviceFuncs m_dbg;
    int m_396;
    CDSIDataAttr m_dataAttr;
    CDSIDbgAttr m_dbgAttr;
    iofunc_mount_t m_mount;
    iofunc_funcs_t m_funcs;
    int m_pulseCode;
    int m_initialized;
};

#endif
