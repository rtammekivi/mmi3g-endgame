/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN5TListIP10CIOSObjectED1Ev=0x08083420 _ZN5TListIP10CIOSObjectED0Ev=0x08083518 _ZN5TListIP10CIOSObjectE3addEiS1_=0x08083600 _ZN5TListIP10CIOSObjectE9removeObjES1_=0x08083afc _ZN5TListIP10CIOSObjectE6removeEiS1_=0x08083b5a _ZN5TListIP10CIOSObjectE7replaceES1_S1_=0x08083b8c _ZN5TListIP10CIOSObjectE7replaceEiS1_S1_=0x08083bda _ZN5TListIP10CIOSObjectE7findKeyEi=0x08083c16 _ZN5TListIP10CIOSObjectE7findObjES1_=0x08083c4c _ZN5TListIP10CIOSObjectE8objOfKeyEi=0x08083c86 _ZN5TListIP10CIOSObjectE5objAtEi=0x0808247c _ZN5TListIP10CIOSObjectE5keyAtEi=0x08083cc6 _ZN5TListIP10CIOSObjectE5countEv=0x080833d0 _ZN5TListIP10CIOSObjectE5clearEv=0x080833e0 _ZN5TListIP10CIOSObjectE4findEiS1_=0x08083544 _ZN5TListIP10CIOSObjectE8removeAtEi=0x08083cf4 _ZN5TListIP10CIOSObjectE6setObjEiS1_=0x08083d70 _ZN5TListIP10CIOSObjectE4initERKiS4_=0x08083998 _ZN5TListIP10CIOSObjectE4growERKi=0x08083588 _ZN5TListIP10CIOSObjectE9freeIndexEv=0x080833b8 _ZN5TListIP10CIOSObjectEC1ES1_RKiS4_=0x080839b8 _ZTV5TListIP10CIOSObjectE=0x080968e8 */
/* asmtree-syms: _ZTV7CResMgr=0x08096280 _ZN7CResMgrC1Ev=0x080839dc _ZN7CResMgrD1Ev=0x080834a4 _ZN7CResMgrD0Ev=0x08083440 _ZN6DevOcbD1Ev=0x080845fc _ZN6DevOcbC1Ev=0x080845d4 _ZN6CArrayD1Ev=0x08084614 _ZN7CDeviceD1Ev=0x08084814 _ZN7CDeviceC1EPKci=0x080848e8 _ZN6CArrayC1Eii=0x08084668 */
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include "CIOSObject.h"
#include "TList.h"
#include "CTrace.h"
#include "CValueQueue.h"

class CDevice;

class CResMgr {
public:
    CResMgr();
    virtual ~CResMgr();
    static CResMgr *instance() __asm__("FUN_08083a4c");
    dispatch_context_t *start() __asm__("FUN_0808235c");
    dispatch_context_t *loop(dispatch_context_t *ctp) __asm__("FUN_080823c4");
    int stop() __asm__("FUN_08082460");
    CDevice *findDevice(const char *name) __asm__("FUN_08083134");
    int send(const void *buf, unsigned n, const char *dev) __asm__("FUN_080831d0");
    int detachAll() __asm__("FUN_080824ac");
    int init() __asm__("FUN_08083690");

    int mMaxDevices;
    dispatch_t *mDpp;
    resmgr_connect_funcs_t mConnect;
    resmgr_io_funcs_t mIo;
    int mPulseCoid;
    TList<CIOSObject *> mDevices;
    struct sigevent mEvent;
};


struct DevAttr {
    iofunc_attr_t attr;
    iofunc_notify_t notify[3];
    int m112[3];
    unsigned nClients;
    CValueQueue queue;
};

struct DevOcb {
    iofunc_ocb_t ocb;
    int handle;
    int rcvid;
    unsigned blocked;
    int m36;
    CMutex mutex;
    DevOcb();
    ~DevOcb();
};

class CArray {
public:
    CArray(int esize, int cap);
    int count() __asm__("FUN_080846b0");
    int remove(unsigned i) __asm__("FUN_080846f4");
    void *add() __asm__("FUN_080846c0");
    ~CArray();
    void *at(unsigned i) __asm__("FUN_08084764");
    int lock() __asm__("FUN_08084790");
    int unlock() __asm__("FUN_080847ac");

    int mStorage[9];
};

class CDevice {
public:
    const char *name() __asm__("FUN_0808493c");
    int nameLen() __asm__("FUN_08084950");

    iofunc_attr_t attr;
    iofunc_notify_t mNotify[3];
    int mPulseCode;
    int m116;
    CArray *mOcbs;
    int mClients;
    CValueQueue mQueue;
    int mResId;
    char *mName;
    int mNameLen;
    CDevice(const char *name, int size);
    ~CDevice();
};

int ioOpen(resmgr_context_t *ctp, io_open_t *msg, DevAttr *attr, void *extra) __asm__("FUN_08082a6c");
int ioUnsupported() __asm__("FUN_08082bec");
int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, DevOcb *ocb) __asm__("FUN_08082bfc");
int ioStat(resmgr_context_t *ctp, io_stat_t *msg, DevOcb *ocb) __asm__("FUN_08082cd4");
int onPulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08082584");
int ioCloseOcb(resmgr_context_t *ctp, void *reserved, DevOcb *ocb) __asm__("FUN_08082a18");
int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, DevOcb *ocb) __asm__("FUN_080830a8");
void freeOcb(DevOcb *ocb) __asm__("FUN_08082940");
DevOcb *ocbCalloc(resmgr_context_t *ctp, CDevice *d) __asm__("FUN_080827d0");
int sendReadReply(int rcvid, CDevice *d, DevOcb *ocb) __asm__("FUN_080825a4");
int ioRead(resmgr_context_t *ctp, io_read_t *msg, DevOcb *ocb) __asm__("FUN_08082a98");
int ioWrite() __asm__("FUN_08082bec");
int handleReceivePulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_080826b4");
int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08082d3c");
void parseConfig(dispatch_t *dpp, const char *file) __asm__("FUN_08083dd8");
extern const char *devNames[] __asm__("d_0809a8fc");
extern int devSizes[] __asm__("d_0809a8f0");
extern const char *devPaths[] __asm__("d_0809a908");
extern iofunc_mount_t resmgrMount __asm__("d_0809a8bc");
extern const char *resmgrConfig __asm__("d_0809956c");
int timerTick(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_0808327c");

void *operator new(unsigned n) throw();
void checkTimeDbg(int start, int max, const char *name) __asm__("FUN_08043840");
extern volatile int resmgrRunning __asm__("d_0809a8ec");
extern char resmgrGuard __asm__("d_080a3c38");
extern CResMgr resmgr __asm__("d_080a3c40");
extern CIOSObject resmgrInvalid __asm__("d_080a3a08");
void sleepMs(unsigned ms) __asm__("FUN_080822f8");
static void resmgrDestroy() __asm__("FUN_080834fc");

inline void *operator new(unsigned, void *p) { return p; }

dispatch_context_t *CResMgr::start()
{
    dispatch_context_t *ctp = dispatch_context_alloc(mDpp);
    if (ctp == 0) {
        CTrace::instance();
        CTrace::point(0x578, 15);
        CTrace::log(2, "CResMgr::start Could not allocate dispatch context");
    }
    resmgrRunning = 1;
    return ctp;
}

dispatch_context_t *CResMgr::loop(dispatch_context_t *ctp)
{
    if (resmgrRunning) {
        dispatch_context_t *c = dispatch_block(ctp);
        if (c != 0) {
            dispatch_handler(c);
            return c;
        }
        CTrace::instance();
        CTrace::point(0x578, 15);
        CTrace::log(2, "CResMgr::loop dispatch_block error with (%s)", strerror(errno));
    }
    sleepMs(1000);
    return ctp;
}

int CResMgr::stop()
{
    resmgrRunning = 0;
    return 0;
}

CResMgr::~CResMgr()
{
    if (mDpp != 0) {
        int r = dispatch_destroy(mDpp);
        if (r == 0)
            mDpp = 0;
    }
}

int timerTick(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    TList<CIOSObject *> *l = (TList<CIOSObject *> *)handle;
    if (l == 0) {
        debugErr("CResMgr::timerTick, no access to device list\n");
        return 0;
    }
    for (int i = 0; i < l->count(); i++) {
        CDevice *d = (CDevice *)l->objAt(i);
        if (d != 0) {
            d->mOcbs->lock();
            for (int j = 0; j < d->mOcbs->count(); j++) {
                DevOcb **p = (DevOcb **)d->mOcbs->at(j);
                if (p == 0) {
                    debugErr("CResMgr::timerTick (pOcb = 0)\n");
                } else {
                    (*p)->mutex.lock(-1);
                    if ((*p)->rcvid != -1) {
                        if ((*p)->blocked > 5) {
                            debugErr("CResMgr::timerTick, client blocked for at least %d s, we're unblocking this client\n",
                                     (*p)->blocked);
                            MsgReply((*p)->rcvid, 0, 0, 0);
                        } else {
                            (*p)->blocked++;
                        }
                    }
                    (*p)->mutex.unlock();
                }
            }
            d->mOcbs->unlock();
        } else {
            debugErr("CResMgr::timerTick (pDeviceAttr = 0)\n");
        }
    }
    return 0;
}

static void resmgrDestroy()
{
    resmgr.~CResMgr();
}

CResMgr::CResMgr()
    : mMaxDevices(3), mDpp(0), mPulseCoid(-1), mDevices(&resmgrInvalid, 3, 1)
{
    memset(&mEvent, 0, 16);
    mEvent.sigev_code = -1;
}

CResMgr *CResMgr::instance()
{
    if (!resmgrGuard) {
        new (&resmgr) CResMgr;
        resmgrGuard = 1;
        atexit(resmgrDestroy);
    }
    return &resmgr;
}

template class TList<CIOSObject *>;

int onPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    iofunc_notify_trigger(((DevAttr *)handle)->notify, 1, IOFUNC_NOTIFY_OBAND);
    return 0;
}

int ioOpen(resmgr_context_t *ctp, io_open_t *msg, DevAttr *attr, void *extra)
{
    if (attr->nClients > 9)
        return EMFILE;
    return iofunc_open_default(ctp, msg, &attr->attr, extra);
}

int ioRead(resmgr_context_t *ctp, io_read_t *msg, DevOcb *ocb)
{
    CDevice *d = (CDevice *)ocb->ocb.attr;
    int nonblock;
    int ret = 0;
    int status = iofunc_read_verify(ctp, msg, &ocb->ocb, &nonblock);
    if (status != EOK) {
        debugErr("CResMgr::io_read error in iofunc_read_verify (status = %d)", status);
        return status;
    }
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    if (msg->i.nbytes < 0) {
        ret = ENOMEM;
    } else {
        d->mQueue.lock();
        if (d->mQueue.empty(ocb->handle) != 0) {
            if (nonblock != 0) {
                ret = EAGAIN;
            } else {
                ocb->mutex.lock(-1);
                ocb->blocked = 0;
                ocb->rcvid = ctp->rcvid;
                ocb->m36 = msg->i.nbytes;
                ret = _RESMGR_NOREPLY;
                ocb->mutex.unlock();
            }
        } else {
            ocb->m36 = msg->i.nbytes;
            int n = sendReadReply(ctp->rcvid, d, ocb);
            if (n == 0) {
                debugCrit("io_read() error: we got no data, but mQueue.isEmpty signalled non-zero length\n", n,
                          msg->i.nbytes);
                if (nonblock != 0) {
                    ret = EAGAIN;
                } else {
                    ocb->mutex.lock(-1);
                    ocb->blocked = 0;
                    ocb->rcvid = ctp->rcvid;
                    ret = _RESMGR_NOREPLY;
                    ocb->mutex.unlock();
                }
            }
        }
        d->mQueue.unlock();
    }
    if (msg->i.nbytes > 0)
        d->attr.flags |= IOFUNC_ATTR_ATIME;
    return ret;
}

int ioUnsupported()
{
    return ENOSYS;
}

int ioNotify(resmgr_context_t *ctp, io_notify_t *msg, DevOcb *ocb)
{
    DevAttr *a = (DevAttr *)ocb->ocb.attr;
    int trig = _NOTIFY_COND_OUTPUT;
    if (msg->i.flags & _NOTIFY_COND_INPUT) {
        a->queue.lock();
        if (a->queue.empty(ocb->handle) == 0)
            trig |= _NOTIFY_COND_INPUT;
        a->queue.unlock();
    } else if ((msg->i.flags & _NOTIFY_COND_OBAND) && a->nClients != 0) {
        trig |= _NOTIFY_COND_OBAND;
    }
    return iofunc_notify(ctp, msg, a->notify, trig, 0, 0);
}

int ioStat(resmgr_context_t *ctp, io_stat_t *msg, DevOcb *ocb)
{
    DevAttr *a = (DevAttr *)ocb->ocb.attr;
    a->queue.lock();
    a->attr.nbytes = a->queue.size(ocb->handle);
    a->queue.unlock();
    return iofunc_stat_default(ctp, msg, &ocb->ocb);
}

void freeOcb(DevOcb *ocb)
{
    CDevice *d = (CDevice *)ocb->ocb.attr;
    ocb->mutex.lock(-1);
    d->mOcbs->lock();
    for (int i = 0; i < d->mOcbs->count(); i++) {
        DevOcb **p = (DevOcb **)d->mOcbs->at(i);
        if (p != 0 && *p == ocb) {
            d->mOcbs->remove(i);
            break;
        }
    }
    d->mOcbs->unlock();
    if (ocb->handle >= 0) {
        d->mQueue.lock();
        d->mQueue.deleteReadHandle(ocb->handle);
        d->mQueue.unlock();
    }
    ocb->mutex.unlock();
    delete ocb;
}

int ioCloseOcb(resmgr_context_t *ctp, void *reserved, DevOcb *ocb)
{
    ((DevAttr *)ocb->ocb.attr)->nClients--;
    iofunc_notify_remove(ctp, ((DevAttr *)ocb->ocb.attr)->notify);
    if (ocb->rcvid != -1) {
        MsgReply(ocb->rcvid, 0, 0, 0);
        ocb->rcvid = -1;
        ocb->blocked = 0;
    }
    freeOcb(ocb);
    return 0;
}

int ioUnblock(resmgr_context_t *ctp, io_pulse_t *msg, DevOcb *ocb)
{
    int r = _RESMGR_DEFAULT;
    if (ocb != 0) {
        r = iofunc_unblock_default(ctp, msg, &ocb->ocb);
        if (r == _RESMGR_DEFAULT) {
            if (ctp != 0) {
                if (ctp->rcvid == ocb->rcvid) {
                    ocb->blocked = 0;
                    ocb->rcvid = -1;
                    r = EINTR;
                }
            }
        }
    } else {
        debugErr("CResMgr::io_unblock unhandled due to ocb = NULL");
    }
    return r;
}

CDevice *CResMgr::findDevice(const char *name)
{
    for (unsigned i = 0; i < (unsigned)mMaxDevices; i++) {
        CDevice *d = (CDevice *)mDevices.objAt(i);
        if (strnicmp(d->name(), name, d->nameLen()) == 0 && d->nameLen() > 0)
            return d;
    }
    return 0;
}

int CResMgr::send(const void *buf, unsigned n, const char *dev)
{
    CDevice *d = findDevice(dev);
    if (d != 0) {
        d->mQueue.lock();
        int r = d->mQueue.write(buf, n);
        d->mQueue.unlock();
        if (r == 0)
            MsgSendPulse(mPulseCoid, -1, d->mPulseCode, 0);
        return 0;
    }
    debugErr("sismain (send) Message for unknown device %s received", dev);
    return -2;
}

DevOcb *ocbCalloc(resmgr_context_t *ctp, CDevice *d)
{
    DevOcb *ocb = new DevOcb;
    if (ocb == 0) {
        CTrace::instance();
        CTrace::point(0x578, 15);
        CTrace::log(2, "CResMgr::ocb_calloc failed, no memory for allocating OCB buffer");
        return 0;
    }
    ocb->mutex.lock(-1);
    d->mClients++;
    d->mQueue.lock();
    if (((struct _io_connect *)ctp->msg)->ioflag & _IO_FLAG_RD)
        ocb->handle = d->mQueue.createReadHandle();
    d->mQueue.unlock();
    d->mOcbs->lock();
    DevOcb **pp = (DevOcb **)d->mOcbs->add();
    if (pp == 0) {
        CTrace::instance();
        CTrace::point(0x578, 15);
        CTrace::log(2, "arrayAdd failed, maximum number of clients reached");
        d->mClients--;
        d->mOcbs->unlock();
        ocb->mutex.unlock();
        delete ocb;
        return 0;
    }
    *pp = ocb;
    d->mOcbs->unlock();
    ocb->mutex.unlock();
    debugErr("new client connected to device %s\n", d->name());
    return ocb;
}

int CResMgr::detachAll()
{
    for (unsigned i = 0; i < (unsigned)mMaxDevices; i++) {
        CDevice *d = (CDevice *)mDevices.objAt(i);
        if (d == 0)
            continue;
        if (d->mOcbs != 0)
            delete d->mOcbs;
        if (resmgr_detach(mDpp, d->mResId, 0) == -1) {
            d->name();
            return -1;
        }
        d->mResId = 0;
        delete d;
    }
    return 1;
}

int sendReadReply(int rcvid, CDevice *d, DevOcb *ocb)
{
    int ret = 0;
    int t;
    void *buf = 0;
    if ((d == 0 || ocb == 0) != 0) {
        debugErr("CResMgr::resmgrSendReadReply zero pointer for pDeviceAttr or pOcb\n");
        return 0;
    }
    int max = 0x3ff8;
    int n = d->mQueue.read(ocb->handle, &buf);
    if (n > max) {
        debugErr("CResMgr::resmgrSendReadReply with too much data (%d Bytes), we're cutting off the last bytes\n", n);
        n = max;
    }
    if (n > 0) {
        if (n > ocb->m36) {
            debugErr("CResMgr: data loss, having more data (%d) than requested (%d)\n", n, ocb->m36);
            t = getTimeMs();
            MsgReply(rcvid, ocb->m36, buf, ocb->m36);
            checkTimeDbg(t, 1, "Ndr::CResMgr resmgrSendReadReply");
        } else {
            t = getTimeMs();
            MsgReply(rcvid, n, buf, n);
            checkTimeDbg(t, 1, "Ndr::CResMgr resmgrSendReadReply");
        }
        ret = n;
    } else {
        debugErr("CResMgr::resmgrSendReadReply with negative data length (%d Bytes), waiting for next data ...\n", n);
    }
    return ret;
}

void deviceInit(CIOSObject *d, int id) __asm__("FUN_080847c8");
void deviceExit(CIOSObject *d) __asm__("FUN_08084814");

void staticInit(int init, int prio) __asm__("FUN_08083a9c");
void globalInit() __asm__("FUN_08083da0");
void globalExit() __asm__("FUN_08083dbc");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        deviceInit(&resmgrInvalid, -1);
    if (int c = (prio == 0xffff) & (init == 0))
        deviceExit(&resmgrInvalid);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}

int CResMgr::init()
{
    int ret = -1;
    unsigned i;
    resmgr_attr_t rattr;
    CDevice *d;
    mDpp = dispatch_create();
    if (mDpp == 0)
        return ret;
    ret = 1;
    d = 0;
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 1;
    rattr.msg_max_size = 0x3ff8;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &mConnect, _RESMGR_IO_NFUNCS, &mIo);
    mConnect.open = (int (*)(resmgr_context_t *, io_open_t *, RESMGR_HANDLE_T *, void *))ioOpen;
    mIo.read = (int (*)(resmgr_context_t *, io_read_t *, RESMGR_OCB_T *))ioRead;
    mIo.write = (int (*)(resmgr_context_t *, io_write_t *, RESMGR_OCB_T *))ioWrite;
    mIo.notify = (int (*)(resmgr_context_t *, io_notify_t *, RESMGR_OCB_T *))ioNotify;
    mIo.devctl = (int (*)(resmgr_context_t *, io_devctl_t *, RESMGR_OCB_T *))ioDevctl;
    mIo.close_ocb = (int (*)(resmgr_context_t *, void *, RESMGR_OCB_T *))ioCloseOcb;
    mIo.unblock = (int (*)(resmgr_context_t *, io_pulse_t *, RESMGR_OCB_T *))ioUnblock;
    mIo.stat = (int (*)(resmgr_context_t *, io_stat_t *, RESMGR_OCB_T *))ioStat;
    for (i = 0; i < (unsigned)mMaxDevices; i++) {
        d = new CDevice(devNames[i], devSizes[i]);
        if (d == 0) {
            CTrace::instance();
            CTrace::point(0x578, 15);
            CTrace::log(2, "CResMgr: could not allocate memory for CDeviceAttribute");
            return -1;
        }
        mDevices.add(0, (CIOSObject *)d);
        iofunc_attr_init(&d->attr, S_IFNAM | 0666, 0, 0);
        d->attr.nbytes = 0U;
        d->attr.mount = &resmgrMount;
        d->mClients = 0;
        d->mOcbs = new CArray(4, 10);
        IOFUNC_NOTIFY_INIT(d->mNotify);
        d->mResId = resmgr_attach(mDpp, &rattr, devPaths[i], _FTYPE_ANY, 0, &mConnect, &mIo, &d->attr);
        if (d->mResId == -1)
            return -2;
        d->mPulseCode = pulse_attach(mDpp, MSG_FLAG_ALLOC_PULSE, 0, handleReceivePulse, d);
        d->m116 = pulse_attach(mDpp, MSG_FLAG_ALLOC_PULSE, 0, onPulse, d);
    }
    const char *cf = resmgrConfig;
    if (cf != 0)
        parseConfig(mDpp, cf);
    mPulseCoid = message_connect(mDpp, MSG_FLAG_SIDE_CHANNEL);
    mEvent.sigev_code = pulse_attach(mDpp, MSG_FLAG_ALLOC_PULSE, 0, timerTick, &mDevices);
    if (mEvent.sigev_code == -1) {
        debugErr("CResMgr::init() Unable to attach timer pulse.\n");
        return ret;
    }
    mEvent.sigev_coid = mPulseCoid;
    mEvent.sigev_notify = SIGEV_PULSE;
    mEvent.sigev_priority = -1;
    mEvent.sigev_value.sival_int = 0;
    int t = TimerCreate(CLOCK_MONOTONIC, &mEvent);
    if (t == -1) {
        debugErr("CResMgr::init() Unable to attach channel and connection.\n");
        return ret;
    }
    struct _itimer it;
    it.nsec = 1000000000;
    it.interval_nsec = 1000000000;
    TimerSettime(t, 0, &it, 0);
    return ret;
}
