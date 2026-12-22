#ifndef CHBPOSIXDEVICE_H
#define CHBPOSIXDEVICE_H

#pragma interface
struct CHBPOSIXAttr;
struct CHBPOSIXOcb;
#define IOFUNC_ATTR_T struct CHBPOSIXAttr
#define IOFUNC_OCB_T struct CHBPOSIXOcb
#include <sys/iofunc.h>
#include <sys/dispatch.h>

class CHBPOSIXDevice;

struct CHBPOSIXAttr {
    iofunc_attr_t m_attr;
    CHBPOSIXDevice *m_device;
    unsigned m_nextHandle;
    iofunc_notify_t m_notify[3];
};

struct CHBPOSIXOcb {
    iofunc_ocb_t m_ocb;
    unsigned m_handle;
    int m_28;
};

struct CHBPOSIXFunctions {
    int (*open)(resmgr_context_t *ctp, io_open_t *msg, CHBPOSIXAttr *attr, void *extra);
    int (*close)(resmgr_context_t *ctp, void *reserved, CHBPOSIXOcb *ocb);
    int (*read)(resmgr_context_t *ctp, io_read_t *msg, CHBPOSIXOcb *ocb);
    int (*write)(resmgr_context_t *ctp, io_write_t *msg, CHBPOSIXOcb *ocb);
    int (*devctl)(resmgr_context_t *ctp, io_devctl_t *msg, CHBPOSIXOcb *ocb);
    int (*unblock)(resmgr_context_t *ctp, io_pulse_t *msg, CHBPOSIXOcb *ocb);
    int (*notify)(resmgr_context_t *ctp, io_notify_t *msg, CHBPOSIXOcb *ocb);
};

class CHBPOSIXInterface {
public:
    CHBPOSIXInterface(const char *path, unsigned mode, const CHBPOSIXFunctions *functions, CHBPOSIXDevice *device);
    ~CHBPOSIXInterface();
    void detach() __asm__("FUN_08c76b7c");
    int dispatch() __asm__("FUN_08c76dd0");
    void updateTime(int written, int read) __asm__("FUN_08c76e38");
    void triggerNotify(int event) __asm__("FUN_08c76e80");

    resmgr_attr_t m_resmgrAttr;
    resmgr_connect_funcs_t m_connectFuncs;
    resmgr_io_funcs_t m_ioFuncs;
    iofunc_funcs_t m_ocbFuncs;
    iofunc_mount_t m_mount;
    dispatch_t *m_dispatch;
    dispatch_context_t *m_context;
    CHBPOSIXAttr m_attr;
    int m_id;
};

class CHBMutex {
public:
    CHBMutex();
    ~CHBMutex();
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");

private:
    int m_0[2];
};

union CHBDeviceMessage {
    struct {
        int m_rcvid;
        unsigned m_number;
    };
    unsigned long long m_value;
};

struct CHBDeviceRequestId {
    CHBDeviceMessage m_message;
    unsigned m_handle;
};

union CHBDeviceEventData {
    unsigned m_handle;
    struct {
        CHBDeviceRequestId m_id;
        int m_argument;
        unsigned m_readSize;
        unsigned m_writeSize;
    } m_request;
};

class CHBDeviceEvent {
public:
    enum {
        OPENED = 0,
        CLOSED = 1,
        UNBLOCKED = 2,
        READ = 3,
        WRITE = 4,
        DEVCTL = 5,
        NOTIFY = 6
    };

    CHBDeviceEvent(int deviceId, int kind, const CHBDeviceEventData &data);
    virtual ~CHBDeviceEvent();
    virtual void deliver(void *receiver);
    virtual void send();

    int m_4[4];
    CHBDeviceEventData m_data;
    int m_deviceId;
    unsigned m_kind;
};

class CHBDeviceListener {
public:
    virtual ~CHBDeviceListener();
    virtual void onOpen(CHBPOSIXDevice *device, unsigned handle);
    virtual void onClose(CHBPOSIXDevice *device, unsigned handle);
    virtual void onRead(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &size);
    virtual void onWrite(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &size);
    virtual void onDevctl(CHBPOSIXDevice *device, const CHBDeviceRequestId &id, const int &command);
    virtual void onUnblock(CHBPOSIXDevice *device, const CHBDeviceRequestId &id);
    virtual void onNotify(CHBPOSIXDevice *device, const int &flags);
};

struct CHBPOSIXRequestKey {
    unsigned m_handle;
    CHBDeviceMessage m_message;
};

struct CHBPOSIXRequest : public CHBPOSIXRequestKey {
    enum {
        OPEN = 0,
        READ = 1,
        WRITE = 2,
        DEVCTL = 3
    };
    enum {
        CLOSED = 1,
        UNBLOCKED = 2
    };

    bool isOpen() const { return !(m_flags & CLOSED); }
    bool isWaiting() const { return !(m_flags & UNBLOCKED); }

    void *m_eventMemory;
    unsigned m_readSize;
    unsigned m_readOffset;
    unsigned m_writeSize;
    unsigned m_writeOffset;
    int m_flags;
    int m_kind;
    int m_command;
    int m_offset;
};

typedef int (*CHBPOSIXRequestCompare)(const CHBPOSIXRequest &a, const CHBPOSIXRequestKey &b);

class CHBPOSIXRequestList {
public:
    struct Block {
        unsigned m_count;
        unsigned m_capacity;
        CHBPOSIXRequest m_items[1];
    };

    CHBPOSIXRequestList() : m_block(0) {}
    ~CHBPOSIXRequestList() { ::operator delete(m_block); }
    unsigned count() const { return m_block ? m_block->m_count : 0; }
    CHBPOSIXRequest *at(unsigned index) const __asm__("FUN_08c75170");
    void remove(unsigned index) __asm__("FUN_08c75678");
    int insert(const CHBPOSIXRequest &request, unsigned index) __asm__("FUN_08c75b34");
    int replace(const CHBPOSIXRequest &request, unsigned index) __asm__("FUN_08c75c78");

private:
    Block *m_block;
};

class CHBEventReceiver {
public:
    CHBEventReceiver();
    virtual ~CHBEventReceiver();

private:
    int m_4[3];
};

class CHBPOSIXDevice : public CHBEventReceiver {
public:
    CHBPOSIXDevice(const char *path, unsigned mode, CHBDeviceListener *listener, int priority);
    virtual ~CHBPOSIXDevice();

    void onEvent(CHBDeviceEvent *event) __asm__("FUN_08c75968");
    void notify(const int &events) __asm__("FUN_08c75604");
    int reply(const CHBDeviceRequestId &id, const void *data, unsigned size, int result) __asm__("FUN_08c75724");
    int replyError(const CHBDeviceRequestId &id, int error) __asm__("FUN_08c75870");
    int readData(const CHBDeviceRequestId &id, void *data, unsigned size) __asm__("FUN_08c75cc0");

private:
    static int open(resmgr_context_t *ctp, io_open_t *msg, CHBPOSIXAttr *attr, void *extra) __asm__("FUN_08c767ec");
    static int close(resmgr_context_t *ctp, void *reserved, CHBPOSIXOcb *ocb) __asm__("FUN_08c760b8");
    static int read(resmgr_context_t *ctp, io_read_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_08c76624");
    static int write(resmgr_context_t *ctp, io_write_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_08c76450");
    static int devctl(resmgr_context_t *ctp, io_devctl_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_08c76264");
    static int unblock(resmgr_context_t *ctp, io_pulse_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_08c75ed8");
    static int notify(resmgr_context_t *ctp, io_notify_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_08c75290");
    static const CHBPOSIXFunctions s_functions __asm__("d_098061b4");

    unsigned indexOf(const CHBPOSIXRequestKey &key) __asm__("FUN_08c75208");
    unsigned firstOf(unsigned handle) __asm__("FUN_08c7526c");
    CHBPOSIXRequest *find(const CHBDeviceRequestId &id, int *status, unsigned *index) __asm__("FUN_08c75524");
    int opened(unsigned handle) __asm__("FUN_08c766f4");
    void closed(unsigned handle) __asm__("FUN_08c75f68");
    int addRead(CHBPOSIXRequest &request) __asm__("FUN_08c76520");
    int addWrite(CHBPOSIXRequest &request) __asm__("FUN_08c7634c");
    int addDevctl(CHBPOSIXRequest &request) __asm__("FUN_08c76158");
    int unblocked(unsigned handle, int rcvid) __asm__("FUN_08c75da8");

    CHBMutex m_mutex;
    unsigned short m_threadId;
    int m_deviceId;
    CHBDeviceListener *m_listener;
    unsigned m_requestNumber;
    CHBPOSIXRequestList m_requests;
    int m_44;
    CHBPOSIXInterface m_interface;
};

#endif
