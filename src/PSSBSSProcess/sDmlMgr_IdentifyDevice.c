/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgr_service {
    char service[16];
    char syscall[64];
};

struct DmlMgr_dmlService {
    char address[18];
    struct DmlMgr_service svc[8];
};

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
    struct DmlMgr_dmlService *services;
    char pad10[0x30 - 0x10];
    const char *listPath;
    unsigned int nServices;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DmlMgr_IdentifyModel_Call(struct DmlMgr *m, const char *name, void *deviceData) __asm__("FUN_0804b7c0");

extern const char msg_noAddress[] __asm__("s_0823fd98");
extern const char msg_noService[] __asm__("s_0823fdd4");
extern const char msg_noDevice[] __asm__("s_0823fe0c");
extern const char msg_saveFailed[] __asm__("s_0823fe44");
extern const char msg_removeFailed[] __asm__("s_0823fe8c");

int sDmlMgr_IdentifyDevice(struct DmlMgr *m, const char *addr, const char *service, struct DmlMgrDevice **dev,
                           struct DmlMgrModelInfo **info) __asm__("FUN_0804a190");

int sDmlMgr_IdentifyDevice(struct DmlMgr *m, const char *addr, const char *service, struct DmlMgrDevice **dev,
                           struct DmlMgrModelInfo **info)
{
    int ret = 0;
    int fail = 1;
    int acquired = 0;
    struct {
        const char *syscall;
        struct DmlMgrModel *model;
    } x;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    const char *a;
    const char *svc;
    unsigned int found;
    int err;

    x.syscall = 0;
    x.model = 0;

    if (m == 0)
        ;
    else if (addr == 0) {
        CDispatcher_SendError2Router(m->owner, msg_noAddress);
    } else if (service == 0) {
        CDispatcher_SendError2Router(m->owner, msg_noService);
    } else if (dev == 0) {
        CDispatcher_SendError2Router(m->owner, msg_noDevice);
    } else {
        svc = service;
        a = addr;
        found = 0;
        i = 0;
        while (!found & (i < m->nServices)) {
            if (StarRec_PAL_strcmp(m->services[i].address, a) == 0)
                found = 1;
            else
                i++;
        }
        if (found == 1) {
            k = 8;
            for (j = 0; j < 8; j++) {
                if (StarRec_PAL_strcmp(m->services[i].svc[j].service, svc) == 0) {
                    k = j;
                    j = 8;
                }
            }
            if (k < 8)
                x.syscall = m->services[i].svc[k].syscall;
            else
                found = 0;
        }
        ret = found;
        if (ret == 1) {
            if (*dev == 0) {
                err = DmlMgrDeviceList_Acquire(m->devList, addr, dev);
                if (err == 0)
                    acquired = 1;
            } else
                err = 0;
            if (err != 0)
                ret = 0;
            else {
                if (DmlMgrDeviceList_FreeModel(*dev, &x.model) == 0) {
                    *info = &x.model->info;
                    fail = DmlMgr_IdentifyModel_Call(m, x.syscall, &x.model->info);
                }
                if (fail == 0) {
                    StarRec_PAL_memset(x.model->name, 0, sizeof(x.model->name));
                    StarRec_PAL_strcpy(x.model->name, service);
                    (*dev)->nModels++;
                    if (DmlMgrDeviceList_Save(m->devList, m->listPath) != 0) {
                        ret = 0;
                        CDispatcher_SendError2Router(m->owner, msg_saveFailed);
                    }
                } else {
                    if (acquired == 1) {
                        if (DmlMgrDeviceList_Remove(m->devList, addr) != 0)
                            CDispatcher_SendError2Router(m->owner, msg_removeFailed);
                    }
                    ret = 0;
                }
            }
        }
    }
    {
        int r;
        unsigned int za, zb;
        __asm__ ("" : "=r" (r) : "0" (ret));
        za = zb + i;
        zb = za;
        return r;
    }
}
