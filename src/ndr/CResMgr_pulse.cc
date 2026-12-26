/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include "CTrace.h"
#include "CValueQueue.h"

struct DevOcb {
    iofunc_ocb_t ocb;
    int handle;
    int rcvid;
    unsigned blocked;
    int m36;
    CMutex mutex;
};

class CArray {
public:
    int count() __asm__("FUN_080846b0");
    void *at(unsigned i) __asm__("FUN_08084764");
    int lock() __asm__("FUN_08084790");
    int unlock() __asm__("FUN_080847ac");
};

class CDevice {
public:
    iofunc_attr_t attr;
    char m88[24];
    int mPulseCode;
    int m116;
    CArray *mOcbs;
    int mClients;
    CValueQueue mQueue;
};

int sendReadReply(int rcvid, CDevice *d, DevOcb *ocb) __asm__("FUN_080825a4");
int handleReceivePulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_080826b4");

int handleReceivePulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    CDevice *d = (CDevice *)handle;
    iofunc_notify_trigger((iofunc_notify_t *)d->m88, 1, IOFUNC_NOTIFY_INPUT);
    if (d != 0) {
        d->mOcbs->lock();
        for (int i = 0; i < d->mOcbs->count(); i++) {
            DevOcb **pp = (DevOcb **)d->mOcbs->at(i);
            (*pp)->mutex.lock(-1);
            if ((*pp)->rcvid != -1) {
                d->mQueue.lock();
                int n = sendReadReply((*pp)->rcvid, d, *pp);
                d->mQueue.unlock();
                if (n > 0) {
                    (*pp)->rcvid = -1;
                    (*pp)->blocked = 0;
                } else {
                    CTrace::instance();
                    CTrace::point(0x578, 15);
                    CTrace::log(2, "CResMgr::resmgrHandleReceivePulse failed, no data");
                }
            }
            (*pp)->mutex.unlock();
        }
        d->mOcbs->unlock();
    }
    return 0;
}
