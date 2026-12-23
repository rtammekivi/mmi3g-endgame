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
    void detach() __asm__("FUN_08070be4");
    int dispatch() __asm__("FUN_08070e38");
    void updateTime(int written, int read) __asm__("FUN_08070ea0");
    void triggerNotify(int event) __asm__("FUN_08070ee8");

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
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");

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
    CHBPOSIXRequest *at(unsigned index) const __asm__("FUN_0806f0cc");
    void remove(unsigned index) __asm__("FUN_0806f5d4");
    int insert(const CHBPOSIXRequest &request, unsigned index) __asm__("FUN_0806fab0");
    int replace(const CHBPOSIXRequest &request, unsigned index) __asm__("FUN_0806fbf4");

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
    CHBPOSIXDevice(const char *path, unsigned mode, CHBDeviceListener *listener, const char *name);
    virtual ~CHBPOSIXDevice();

    void onEvent(CHBDeviceEvent *event) __asm__("FUN_0806f8e4");
    void notify(const int &events) __asm__("FUN_0806f560");
    int reply(const CHBDeviceRequestId &id, const void *data, unsigned size, int result) __asm__("FUN_0806f680");
    int replyError(const CHBDeviceRequestId &id, int error) __asm__("FUN_0806f7ec");
    int fail(const CHBDeviceRequestId &id, int error) __asm__("FUN_0806f8a8");
    int acknowledge(const CHBDeviceRequestId &id) __asm__("FUN_0806f7cc");
    int writeData(const CHBDeviceRequestId &id, const void *data, unsigned size) __asm__("FUN_0806fd24");
    int readData(const CHBDeviceRequestId &id, void *data, unsigned size) __asm__("FUN_0806fc3c");

private:
    static int open(resmgr_context_t *ctp, io_open_t *msg, CHBPOSIXAttr *attr, void *extra) __asm__("FUN_08070854");
    static int close(resmgr_context_t *ctp, void *reserved, CHBPOSIXOcb *ocb) __asm__("FUN_08070120");
    static int read(resmgr_context_t *ctp, io_read_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_0807068c");
    static int write(resmgr_context_t *ctp, io_write_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_080704b8");
    static int devctl(resmgr_context_t *ctp, io_devctl_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_080702cc");
    static int unblock(resmgr_context_t *ctp, io_pulse_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_0806ff40");
    static int notify(resmgr_context_t *ctp, io_notify_t *msg, CHBPOSIXOcb *ocb) __asm__("FUN_0806f1ec");
    static const CHBPOSIXFunctions s_functions __asm__("d_0807daf0");

    unsigned indexOf(const CHBPOSIXRequestKey &key) __asm__("FUN_0806f164");
    unsigned firstOf(unsigned handle) __asm__("FUN_0806f1c8");
    CHBPOSIXRequest *find(const CHBDeviceRequestId &id, int *status, unsigned *index) __asm__("FUN_0806f480");
    int opened(unsigned handle) __asm__("FUN_0807075c");
    void closed(unsigned handle) __asm__("FUN_0806ffd0");
    int addRead(CHBPOSIXRequest &request) __asm__("FUN_08070588");
    int addWrite(CHBPOSIXRequest &request) __asm__("FUN_080703b4");
    int addDevctl(CHBPOSIXRequest &request) __asm__("FUN_080701c0");
    int unblocked(unsigned handle, int rcvid) __asm__("FUN_0806fe10");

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
