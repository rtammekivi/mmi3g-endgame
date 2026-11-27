/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess_Device {
    char name[36];
    int dlci;
    int port;
};

struct NetAccess_Port {
    int open;
    int owned;
    char pad8[60 - 8];
};

struct NetAccess {
    void *owner;
    char pad4[0x24 - 4];
    void *nad;
    char pad28[0x17c - 0x28];
    int active;
    int status;
    char pad184[0x18c - 0x184];
    int powerState;
    char pad190[0x3cc - 0x190];
    char *ownerName;
    char pad3d0[0x41c - 0x3d0];
    struct NetAccess_Port ports[4];
    char pad50c[0x514 - 0x50c];
    unsigned int openCount;
    unsigned int maxOpen;
    char pad51c[0x520 - 0x51c];
    int dunPort;
    struct NetAccess_Device *devs;
    char dunData[20];
    char pad53c[0x7fc - 0x53c];
    void *eventMgr;
};

struct NetAccess_Call {
    int type;
    char pad4[8];
    const char **sender;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int EventMgr_Send(void *mgr, const char *name, const void *data, void *composeFunc) __asm__("FUN_080483b8");
void sNetAccess_PhonePower_eventDataComposeFunc(void) __asm__("FUN_08151b34");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char msg_invalidMsg[] __asm__("s_08347f38");
extern const char msg_badType[] __asm__("s_08347f64");
extern const char msg_respFailed[] __asm__("s_08347f98");
extern const char msg_noNad[] __asm__("s_08347fd8");
extern const char msg_illegalStatus[] __asm__("s_08348010");
extern const char str_device[] __asm__("s_0834803c");
extern const char msg_getString[] __asm__("s_08348044");
extern const char str_resultParamError[] __asm__("s_08348084");
extern const char str_resultSystemError[] __asm__("s_08347c30");
extern const char str_dungwData[] __asm__("s_083480a8");
extern const char str_modemPort[] __asm__("s_083480b4");
extern const char str_handle[] __asm__("s_083480c0");
extern const char str_dlci[] __asm__("s_083480c8");
extern const char msg_appendFailed[] __asm__("s_083480d0");
extern const char msg_portOpen[] __asm__("s_0834810c");
extern const char str_resultNotAllowed[] __asm__("s_0834813c");
extern const char msg_invalidDevice[] __asm__("s_0834815c");
extern const char msg_noDevice[] __asm__("s_0834818c");
extern const char str_phoneCtrl[] __asm__("s_083481c0");
extern const char msg_callocFailed[] __asm__("s_083481cc");
extern const char msg_strcpyFailed[] __asm__("s_08348204");
extern const char msg_version[] __asm__("s_08348234");
extern const char str_maxRead[] __asm__("s_08348260");
extern const char str_maxWrite[] __asm__("s_0834826c");
extern const char str_result[] __asm__("s_08347acc");
extern const char msg_sendFailed[] __asm__("s_08348278");
extern const char str_evPhonePower[] __asm__("s_083482b0");
extern const char str_on[] __asm__("d_08347905+3");
extern const char str_off[] __asm__("d_083478f2+2");
extern const char msg_eventSend[] __asm__("s_083482cc");

int sNetAccess_OpenCallback(void *h, struct NetAccess_Call *call) __asm__("FUN_0814c818");

int sNetAccess_OpenCallback(void *h, struct NetAccess_Call *call)
{
    struct NetAccess *n;
    int err = 0;
    int cmp = -1;
    const char *result = str_resultOk;
    int first = 0;
    int port = 0;
    void *resp = 0;
    const char *device = 0;
    int count;
    int i;
    int st;
    const char *sender;
    char *name;

    if (h == 0)
        err = 1;
    else {
        n = h;
        if (call == 0) {
            CDispatcher_SendError2Router(n->owner, msg_invalidMsg);
            err = 1;
        } else if (call->type != 1) {
            CDispatcher_SendError2Router(n->owner, msg_badType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_respFailed);
                err = 1;
            } else if (n->nad == 0) {
                CDispatcher_SendError2Router(n->owner, msg_noNad);
                result = str_resultNotAllowed;
            } else if (n->status != 0 && n->status != 2 && n->status != 3 && n->status != 6 && n->status != 7) {
                CDispatcher_SendError2Router(n->owner, msg_illegalStatus);
                result = str_resultNotAllowed;
            } else if (GCFStruct_GetString(call, str_device, &device) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_getString);
                result = str_resultParamError;
            } else {
                if (n->status == 0) {
                    count = 100;
                    do {
                        StarRec_PAL_msleep(100);
                        count--;
                        st = n->status;
                    } while (st == 0 && count != 0);
                    if (st != 2 && st != 3 && st != 6 && st != 7)
                        result = str_resultSystemError;
                }
                if (StarRec_PAL_strcmp(result, str_resultOk) == 0) {
                    if (StarRec_PAL_strlen(device) != 0) {
                        i = 0;
                        cmp = -1;
                        while (cmp != 0 && n->devs[i].dlci != 0) {
                            cmp = StarRec_PAL_strcmp(n->devs[i].name, device);
                            if (cmp != 0)
                                i++;
                        }
                        port = n->devs[i].port;
                        if (cmp == 0) {
                            if (n->ports[port].open == 0 || n->openCount == 0) {
                                if (n->openCount == 0)
                                    n->dunPort = 0;
                                else if (StarRec_PAL_strcmp(n->devs[i].name, str_dungwData) == 0
                                         || StarRec_PAL_strcmp(n->devs[i].name, str_modemPort) == 0) {
                                    n->dunPort = port + 1;
                                    StarRec_PAL_memset(n->dunData, 0, 20);
                                }
                                if (GCFStruct_AppendIntFV(resp, str_handle, port + 1) != 0
                                    || GCFStruct_AppendIntFV(resp, str_dlci, n->devs[i].dlci) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                                    err = 1;
                                } else if (n->active == 0)
                                    n->active = 1;
                            } else {
                                CDispatcher_SendError2Router(n->owner, msg_portOpen);
                                result = str_resultNotAllowed;
                            }
                        } else {
                            CDispatcher_SendError2Router(n->owner, msg_invalidDevice);
                            result = str_resultNotAllowed;
                        }
                    } else {
                        CDispatcher_SendError2Router(n->owner, msg_noDevice);
                        result = str_resultNotAllowed;
                    }
                }
            }
            if (err == 0) {
                sender = *call->sender;
                if (n->ownerName == 0 && StarRec_PAL_strcmp(sender, str_phoneCtrl) == 0) {
                    first = 1;
                    name = internStarRec_PAL_calloc(StarRec_PAL_strlen(sender) + 1, 1);
                    n->ownerName = name;
                    if (name == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_callocFailed);
                        err = 1;
                    } else if (StarRec_PAL_strcpy(name, sender) == 0) {
                        CDispatcher_SendError2Router(n->owner, msg_strcpyFailed);
                        err = 1;
                    }
                }
            }
            if (err == 0) {
                if (first == 1)
                    CDispatcher_SendInfo2Router(n->owner, msg_version);
                if (StarRec_PAL_strcmp(result, str_resultOk) == 0) {
                    if (GCFStruct_AppendIntFV(resp, str_maxRead, 128) != 0
                        || GCFStruct_AppendIntFV(resp, str_maxWrite, 256) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                    }
                    n->ports[port].open = 1;
                    if (n->openCount == 0)
                        n->ports[port].owned = 1;
                } else if (GCFStruct_AppendIntFV(resp, str_handle, -1) != 0
                           || GCFStruct_AppendIntFV(resp, str_maxRead, -1) != 0
                           || GCFStruct_AppendIntFV(resp, str_maxWrite, -1) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(n->owner, msg_appendFailed);
                }
                if (err == 0) {
                    if (sNetAccess_SendGCFResp(n, resp, str_result, result) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_sendFailed);
                        internStarRec_PAL_free(resp);
                        resp = 0;
                        err = 1;
                    }
                    if (first == 1) {
                        st = n->status;
                        if (st == 2)
                            ;
                        else if (st == 3) {
                            if (n->powerState == 4) {
                                if (n->openCount < n->maxOpen) {
                                    st = EventMgr_Send(n->eventMgr, str_evPhonePower, str_on, sNetAccess_PhonePower_eventDataComposeFunc);
                                    if (st != 0 && st != 3)
                                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                }
                            } else if (n->powerState == 2 || n->powerState == 3) {
                                st = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                                if (st != 0 && st != 3)
                                    CDispatcher_SendError2Router(n->owner, msg_eventSend);
                            }
                        } else {
                            st = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                            if (st != 0 && st != 3)
                                CDispatcher_SendError2Router(n->owner, msg_eventSend);
                        }
                    }
                }
            } else if (resp != 0) {
                internStarRec_PAL_free(resp);
                resp = 0;
            }
        }
    }
    return err;
}
