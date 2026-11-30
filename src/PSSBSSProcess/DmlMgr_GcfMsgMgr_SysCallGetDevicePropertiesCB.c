/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
    char pad0c[0x18 - 0x0c];
    char seAddr[18];
    char pad2a[0x2c - 0x2a];
    unsigned int seCount;
    char pad30[0x3c - 0x30];
    unsigned int seMax;
};

struct DmlMgr_propertiesCtx {
    struct DmlMgr *m;
    void *req;
    char addr[18];
    char service[18];
};

struct DmlMgr_vendor {
    const char *name;
    char (*prefixes)[9];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *resp, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");
int sDmlMgr_IdentifyDevice(struct DmlMgr *m, const char *addr, const char *service, struct DmlMgrDevice **dev,
                           struct DmlMgrModelInfo **info) __asm__("FUN_0804a190");

extern struct DmlMgr_vendor dml_vendors[] __asm__("d_0839ed2c");
extern struct DmlMgrDevice dml_unknownDevice __asm__("d_083d37b0");
extern const char str_vendorSonyEricsson[] __asm__("s_0823f614");
extern const char dml_ok[] __asm__("s_0823f644");
extern const char dml_error[] __asm__("s_0823f650");
extern const char id_result[] __asm__("s_0823f660");
extern const char str_modelUndefinedDml[] __asm__("s_0824027c");
extern const char str_modelUndefined[] __asm__("s_08240290");
extern const char str_vendorUndefined[] __asm__("s_082402a8");
extern const char msg_invalidAddr[] __asm__("s_082402c0");
extern const char msg_invalidModelData[] __asm__("s_08240304");
extern const char id_manufacturer[] __asm__("s_08240348");
extern const char msg_appendStringFailed[] __asm__("s_08240358");
extern const char id_model[] __asm__("s_082403bc");
extern const char id_version[] __asm__("s_082403c4");
extern const char id_serviceList[] __asm__("s_082403cc");
extern const char msg_initFailed[] __asm__("s_082403dc");
extern const char msg_appendListFailed[] __asm__("s_08240438");
extern const char msg_appendFailed[] __asm__("s_082404a0");
extern const char id_featureList[] __asm__("s_082404fc");
extern const char msg_appendIdentFailed[] __asm__("s_0824050c");
extern const char msg_sendFailed[] __asm__("s_0824056c");
extern const char msg_respFailed[] __asm__("s_082405d8");
extern const char msg_aborted[] __asm__("s_0824063c");
extern const char msg_discarded[] __asm__("s_082406a0");

static void sDmlMgr_IdentifyVendorByBTAdr(struct DmlMgr *m, const char *pDeviceAddr, char *pModelData)
{
    int again = 1;
    unsigned int i;
    unsigned int j;
    int more;

    if (m == 0)
        ;
    else if (pDeviceAddr == 0)
        CDispatcher_SendError2Router(m->owner, msg_invalidAddr);
    else if (pModelData == 0)
        CDispatcher_SendError2Router(m->owner, msg_invalidModelData);
    else {
        i = 0;
        while (again) {
            if (dml_vendors[i].name != 0) {
                more = 1;
                j = 0;
                while (more) {
                    if (StarRec_PAL_strlen(dml_vendors[i].prefixes[j]) != 0) {
                        if (StarRec_PAL_strncmp(dml_vendors[i].prefixes[j], pDeviceAddr,
                                                StarRec_PAL_strlen(dml_vendors[i].prefixes[j])) == 0) {
                            more = 0;
                            again = 0;
                            StarRec_PAL_strncpy(pModelData, dml_vendors[i].name, 127);
                        }
                        j++;
                    } else
                        more = 0;
                }
                i++;
            } else
                again = 0;
        }
    }
}

void DmlMgr_GcfMsgMgr_SysCallGetDevicePropertiesCB(void *arg, int status) __asm__("FUN_0804a6d4");

void DmlMgr_GcfMsgMgr_SysCallGetDevicePropertiesCB(void *arg, int status)
{
    struct DmlMgr_propertiesCtx *ctx = arg;
    int err = 0;
    int found;
    void *serviceList = 0;
    const char *result = dml_ok;
    void *featureList = 0;
    struct DmlMgrDevice *dev = 0;
    struct DmlMgrModelInfo *info = 0;
    int r;
    unsigned int i;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            r = DmlMgrDeviceList_Get(ctx->m->devList, ctx->addr, &dev);
            if (r == 0)
                r = DmlMgrDeviceList_FindModel(dev, ctx->service, &info);
            else
                dev = 0;
            if (r == 0) {
                found = 1;
                if (StarRec_PAL_strcmp(info->model, str_modelUndefinedDml) == 0) {
                    if (sDmlMgr_IdentifyDevice(ctx->m, ctx->addr, ctx->service, &dev, &info) != 1) {
                        dev = &dml_unknownDevice;
                        info = &dml_unknownDevice.models[0].info;
                    }
                }
            } else {
                found = sDmlMgr_IdentifyDevice(ctx->m, ctx->addr, ctx->service, &dev, &info);
                if (found != 1) {
                    dev = &dml_unknownDevice;
                    info = &dml_unknownDevice.models[0].info;
                }
            }
            if (found == 1)
                dev->age = 0;
            if (StarRec_PAL_strcmp(info->model, str_modelUndefined) == 0
                && StarRec_PAL_strcmp(info->vendor, str_vendorUndefined) == 0) {
                sDmlMgr_IdentifyVendorByBTAdr(ctx->m, ctx->addr, info->vendor);
                if (ctx->m->seMax != 0 && StarRec_PAL_strcmp(str_vendorSonyEricsson, info->vendor) == 0) {
                    if (ctx->m->seCount == 0) {
                        StarRec_PAL_strcpy(ctx->m->seAddr, ctx->addr);
                        ctx->m->seCount++;
                        found = 0;
                    } else if (StarRec_PAL_strcmp(ctx->addr, ctx->m->seAddr) == 0) {
                        ctx->m->seCount++;
                        if (ctx->m->seMax < ctx->m->seCount) {
                            ctx->m->seCount = 0;
                            found = 1;
                        } else
                            found = 0;
                    } else {
                        StarRec_PAL_strcpy(ctx->m->seAddr, ctx->addr);
                        ctx->m->seCount = 1;
                        found = 0;
                    }
                }
            }
            if (GCFStruct_AppendStringFV(ctx->req, id_manufacturer, info->vendor) != 0) {
                err = 1;
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendStringFailed);
            }
            if (err == 0) {
                if (GCFStruct_AppendStringFV(ctx->req, id_model, info->model) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_appendStringFailed);
                }
                if (err == 0) {
                    if (GCFStruct_AppendStringFV(ctx->req, id_version, info->version) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_appendStringFailed);
                    }
                    if (err == 0) {
                        if (GCFStruct_InitListFV(&serviceList, id_serviceList) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_initFailed);
                        } else {
                            for (i = 0; i < dev->nModels; i++) {
                                if (StringList_Append(serviceList, dev->models[i].name) != 0) {
                                    err = 1;
                                    i = dev->nModels;
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_appendListFailed);
                                }
                            }
                            if (err == 0) {
                                if (GCFStruct_AppendFV(ctx->req, serviceList) != 0) {
                                    err = 1;
                                    GCFStruct_FreeFV(serviceList);
                                    CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
                                }
                            } else
                                GCFStruct_FreeFV(serviceList);
                        }
                        if (err == 0) {
                            if (GCFStruct_InitListFV(&featureList, id_featureList) != 0) {
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_initFailed);
                            } else {
                                for (i = 0; i < dev->nServices; i++) {
                                    if (StringList_Append(featureList, dev->services[i]) != 0) {
                                        err = 1;
                                        i = dev->nServices;
                                        CDispatcher_SendError2Router(ctx->m->owner, msg_appendListFailed);
                                    }
                                }
                                if (err == 0) {
                                    if (GCFStruct_AppendFV(ctx->req, featureList) != 0) {
                                        err = 1;
                                        GCFStruct_FreeFV(featureList);
                                        CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
                                    }
                                } else
                                    GCFStruct_FreeFV(featureList);
                            }
                        }
                    }
                }
            }
            if (found != 1 || err != 0)
                result = dml_error;
            if (GCFStruct_AppendIdentFV(ctx->req, id_result, result) != 0) {
                GCFStruct_FreeGCFStruct(ctx->req);
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendIdentFailed);
            } else if (CDispatcher_SendGCFStruct2Router(ctx->m->owner, ctx->req) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DmlMgr_Common_SysCallResp(ctx->m, ctx->req, id_result, dml_error) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
