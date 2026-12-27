/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
/* asmtree-syms: memcpy=0x08047040 */
struct NetAccessSerial {
    int port;
    int baud;
    int data;
    int parity;
    int flow;
    int stop;
};

struct NetAccessCmd {
    int delay;
    const char *cmd;
    const char *response;
    int fc;
    int type;
};

struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
};

struct DPool {
    int words[9];
};

struct MuxChan;
struct SermuxChannel;

struct NetAccessPort {
    int open;
    int owned;
    char flag;
    char pad9[3];
    struct ListNode node;
    struct DPool pool;
    struct MuxChan *chan;
};

struct Sermux {
    char pad0[0x230];
    void (*write)(void *n, const void *buf, int len);
    int f234;
};

struct NetAccessMux {
    struct ListNode list;
    struct Sermux *sermux;
    struct NetAccessPort port[5];
    int f50c;
    int f510;
    unsigned int nmux;
    int f518;
};

struct NetAccessLog {
    unsigned int pos;
    char data[256];
};

struct NetAccess {
    void *owner;
    void *config;
    void *info;
    void *readThread;
    void *readSema;
    int readRunning;
    void *mutex18;
    void *powerThread;
    void *powerSema;
    int powerRunning;
    void *mutex28;
    void *updateThread;
    void *updateSema;
    int updateRunning;
    void *restoreThread;
    void *restoreSema;
    int restoreRunning;
    void *mutex44;
    void *escThread;
    void *escSema;
    int escRunning;
    void *mutex54;
    int portType;
    void *io;
    struct NetAccessSerial serial;
    struct NetAccessSerial serialCur;
    void *nad;
    struct NetAccessCmd *cmds;
    int f98;
    int f9c;
    int fa0;
    char pada4[0x16c - 0xa4];
    char *customerId;
    char *hwRevision;
    char *swRevision;
    char *settingsFile;
    int f17c;
    unsigned int nadStatus;
    unsigned int nadStatusSent;
    unsigned int newStatus;
    unsigned int powerStatus;
    int initialPower;
    int wakeUpDelay;
    int wakeUpRetries;
    int delay;
    int retries;
    void *updSema;
    char pad1a8[0x3c8 - 0x1a8];
    int updDone;
    char pad3cc[0x3d4 - 0x3cc];
    struct NetAccessMux mux;
    char pad51c[0x53c - 0x51c];
    void *restoreGcf;
    void *versionGcf;
    char pad544[0x574 - 0x544];
    unsigned int f574;
    int f578;
    char pad57c[0x7fc - 0x57c];
    void *eventMgr;
    struct NetAccessLog log;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int StarRec_PAL_ThreadCreate(void *thread, void *func, void *arg) __asm__("FUN_08048984");
int StarRec_PAL_ThreadWait(void *thread, int *ret) __asm__("FUN_080472fc");
int StarRec_PAL_NADWakeup(void *nad) __asm__("FUN_08047708");
int StarRec_PAL_NADGetPowerState(void *nad) __asm__("FUN_08047468");
int StarRec_PAL_NADEnableOutputs(void *nad, int enable) __asm__("FUN_0804775c");
int ConfigMgr_StoreFile(void *cfg, const char *file, const char *mode, int flags) __asm__("FUN_08046e10");
int ConfigMgr_SetValueStringElem(void *cfg, const char *section, const char *key, const char *value) __asm__("FUN_08048ad4");
int EventMgr_Send(void *mgr, const char *name, const void *data, void *composeFunc) __asm__("FUN_080483b8");
int DPool_Init(struct DPool *pool, unsigned int initial, unsigned int max, unsigned int grow, unsigned int size) __asm__("FUN_0815d24c");
int MuxChan_Create(struct Sermux *mux, unsigned int id, unsigned int txsize, unsigned int rxsize, int arg, struct MuxChan **out) __asm__("FUN_0815d8bc");
int Sermux_Create(void *owner, struct Sermux **pm) __asm__("FUN_0815e4fc");
void Sermux_SetVersion(struct Sermux *m, int version) __asm__("FUN_0815e65a");
int openNetAccessIO(void **io, int type, struct NetAccessSerial *cfg) __asm__("FUN_08154554");
void closeNetAccessIO(void **io) __asm__("FUN_081545a0");
int readNetAccessIO(void *io, void *buf, int len, long *nread, int timeout) __asm__("FUN_081545b4");
int writeNetAccessIO(void *io, const void *buf, int len, long *written) __asm__("FUN_08154600");
int sNetAccess_resetNAD(struct NetAccess *n, unsigned int delay) __asm__("FUN_0814bb9c");
int sNetAccess_checkEvent(struct NetAccess *n) __asm__("FUN_08151b70");
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68");
const char *sNetAccess_NADPowerStateToString(const unsigned int *state) __asm__("FUN_0814bce0");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");
int sNetAccess_SendVersionResponse(struct NetAccess *n, void *gcf, const char *result) __asm__("FUN_0814ec28");
void sNetAccess_ResetSermuxPorts(struct NetAccess *n) __asm__("FUN_0814f120");
void sNetAccess_CloseSermuxPorts(struct NetAccess *n, int wait) __asm__("FUN_0814f17c");
void *sNetAccess_RestoreThread(void *arg) __asm__("FUN_0814bdd4");
int sNetAccess_UpdateThread(void *arg) __asm__("FUN_0814c194");
void *sNetAccess_ESCSequenceThread(void *arg) __asm__("FUN_08151090");
void *sNetAccess_ProcessThread(void *arg) __asm__("FUN_08151344");
void sNetAccess_WriteFunction(void *n, const void *buf, int len) __asm__("FUN_08151a2c");
int sNetAccess_PhonePower_eventDataComposeFunc(void *gcf, const void *data) __asm__("FUN_08151b34");

extern const char at_check[] __asm__("s_08346d50");
extern const char str_undefined[] __asm__("s_083478e0");
extern const char str_check[] __asm__("s_083478ec");
extern const char str_off[] __asm__("s_083478f4");
extern const char str_on[] __asm__("s_08347908");
extern const char str_result[] __asm__("s_08347acc");
extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char str_shutdown[] __asm__("s_08347ba8");
extern const char str_systemError[] __asm__("s_08347c30");
extern const char at_sfdl[] __asm__("s_08347c50");
extern const char at_append[] __asm__("s_08347eb4");
extern const char str_evPhonePower[] __asm__("s_083482b0");
extern const char msg_openEventSend[] __asm__("s_083482cc");
extern const char str_section[] __asm__("s_08348f78");
extern const char key_swRevision[] __asm__("s_0834a5d8");
extern const char key_hwRevision[] __asm__("s_0834a5ec");
extern const char msg_checkStrcpy[] __asm__("s_0834aa1c");
extern const char msg_processEventSend[] __asm__("s_0834bacc");
extern const char msg_mutexWait[] __asm__("s_0834be8c");
extern const char msg_wakeUp[] __asm__("s_0834becc");
extern const char msg_stillOff[] __asm__("s_0834bf08");
extern const char msg_enableOutputs[] __asm__("s_0834bf68");
extern const char msg_startDelay[] __asm__("s_0834bfbc");
extern const char msg_wakeupFailed[] __asm__("s_0834c004");
extern const char msg_mutexSignal[] __asm__("s_0834c048");
extern const char fmt_switch[] __asm__("s_0834c088");
extern const char msg_cannotSwitch[] __asm__("s_0834c0c4");
extern const char msg_semaDeInit[] __asm__("s_0834c0fc");
extern const char msg_idCalloc[] __asm__("s_0834c158");
extern const char msg_idSprintf[] __asm__("s_0834c194");
extern const char msg_idWrite[] __asm__("s_0834c1d0");
extern const char msg_idShort[] __asm__("s_0834c20c");
extern const char msg_idRead[] __asm__("s_0834c24c");
extern const char msg_idNoResponse[] __asm__("s_0834c288");
extern const char msg_writeCustomerId[] __asm__("s_0834c2d8");
extern const char msg_stillOn[] __asm__("s_0834c31c");
extern const char msg_offAfterRestore[] __asm__("s_0834c36c");
extern const char msg_onAgain[] __asm__("s_0834c3bc");
extern const char msg_notWokenUp[] __asm__("s_0834c3f0");
extern const char msg_secondDelay[] __asm__("s_0834c424");
extern const char msg_eventSend[] __asm__("s_0834c468");
extern const char msg_onAfterReset[] __asm__("s_0834c4a0");
extern const char msg_notAvailable[] __asm__("s_0834c4f8");
extern const char msg_openIO[] __asm__("s_0834c538");
extern const char msg_threadCreate[] __asm__("s_0834c570");
extern const char msg_gcfResp[] __asm__("s_0834c5b0");
extern const char msg_invalidNew[] __asm__("s_0834c5ec");
extern const char fmt_statusOn[] __asm__("s_0834c620");
extern const char msg_runRead[] __asm__("s_0834c664");
extern const char str_sysstart[] __asm__("s_0834c698");
extern const char msg_runMemmove[] __asm__("s_0834c6a4");
extern const char msg_runMutex[] __asm__("s_0834c6dc");
extern const char msg_runReadTo[] __asm__("s_0834c714");
extern const char msg_runCalloc[] __asm__("s_0834c748");
extern const char msg_runStrcpy[] __asm__("s_0834c780");
extern const char msg_runSetValue[] __asm__("s_0834c7b0");
extern const char msg_runMemcpy[] __asm__("s_0834c7f4");
extern const char msg_getVerSetValue[] __asm__("s_0834c82c");
extern const char str_lineEnd[] __asm__("s_0834c874");
extern const char msg_runType[] __asm__("s_0834c878");
extern const char str_00[] __asm__("s_0834c8a8");
extern const char msg_runIOPort[] __asm__("s_0834c8ac");
extern const char msg_recoveryOpen[] __asm__("s_0834c8e8");
extern const char msg_recoveryRead[] __asm__("s_0834c924");
extern const char msg_storeFile[] __asm__("s_0834c960");
extern const char msg_inoperable[] __asm__("s_0834c99c");
extern const char msg_lastAttempt[] __asm__("s_0834c9e0");
extern const char msg_versionResponse[] __asm__("s_0834ca2c");
extern const char msg_initSermux[] __asm__("s_0834ca74");
extern const char at_cmux[] __asm__("s_0834cab4");
extern const char msg_sermuxRead[] __asm__("s_0834cac0");
extern const char fmt_attempt[] __asm__("s_0834caf8");
extern const char msg_offAfterWakeup[] __asm__("s_0834cb3c");
extern const char msg_switchingOn[] __asm__("s_0834cb7c");
extern const char msg_offWhileOn[] __asm__("s_0834cbb0");
extern const char fmt_statusOff[] __asm__("s_0834cbf8");
extern const char msg_illegal[] __asm__("s_0834cc3c");
extern const char msg_invalidActive[] __asm__("s_0834cc6c");
extern const char msg_inoperableRestore[] __asm__("s_0834cca4");
extern const char msg_mutexSignal2[] __asm__("s_0834ccec");
extern const char msg_inoperableNotAvail[] __asm__("s_0834cd2c");
extern const char msg_onByItself[] __asm__("s_0834cd7c");
extern const char msg_invalidPower[] __asm__("s_0834cdcc");
extern const char msg_semaTryWait[] __asm__("s_0834ce04");
extern const char str_ok[] __asm__("d_08346d49+11");

void *sNetAccess_NADPowerThread(void *arg) __asm__("FUN_08151cb4");

static __inline__ void list_add_tail(struct ListNode *node, struct ListNode *const prev)
{
    node->prev = prev;
    node->next = prev->next;
    prev->next->prev = node;
    prev->next = node;
}

static __inline__ int sNetAccess_writeCustomerID(struct NetAccess *const n)
{
    char *str;
    int waiting = 1;
    long written = 0;
    long nread = 0;
    int len = 0;
    int err = 0;
    int timeout;
    int size;
    int end;
    char *p;
    char *q;
    char cmd[] = "AT^SCFG=\"Misc/CId\",\"%s\"\r";
    char buf[116];

    StarRec_PAL_strcat(n->customerId, at_append);
    size = StarRec_PAL_strlen(cmd) + StarRec_PAL_strlen(n->customerId) - 2;
    str = internStarRec_PAL_calloc(size + 1, 1);
    if (str == 0) {
        CDispatcher_SendError2Router(n->owner, msg_idCalloc);
        err = 1;
    } else {
        if (StarRec_PAL_sprintf(str, cmd, n->customerId) == 0) {
            CDispatcher_SendError2Router(n->owner, msg_idSprintf);
            err = 1;
        } else if (writeNetAccessIO(n->io, str, size, &written) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_idWrite);
        } else if (size != written) {
            CDispatcher_SendError2Router(n->owner, msg_idShort);
        } else {
            timeout = 1000;
            do {
                if (readNetAccessIO(n->io, buf + len, 115 - len, &nread, 10) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_idRead);
                    err = 1;
                } else {
                    if (nread < 0)
                        nread = 0;
                    end = len + nread;
                    if (end > 1) {
                        q = 0;
                        p = buf;
                        buf[end] = 0;
                        while (p != 0 && waiting == 1) {
                            q = StarRec_PAL_strstr(p, str_ok);
                            if (q != 0) {
                                waiting = 0;
                                p = q + 2;
                            } else {
                                if (buf[end - 1] == 'O') {
                                    buf[0] = 'O';
                                    end = 1;
                                } else
                                    end = 0;
                                p = 0;
                            }
                        }
                    }
                    len = end < 0 ? 0 : end;
                    buf[len] = 0;
                }
                timeout -= 10;
            } while (waiting && timeout > 0);
            if (timeout <= 0) {
                CDispatcher_SendError2Router(n->owner, msg_idNoResponse);
                err = 1;
            }
        }
        internStarRec_PAL_free(str);
    }
    return err;
}

static __inline__ int sNetAccess_RunIOPort(struct NetAccess *const n, struct NetAccessCmd *const cmds, int *const recover)
{
    char buf[116];
    char at[35];
    int probed = 0;
    int done = 0;
    int len = 0;
    int timeout;
    int retries = 0;
    struct NetAccessCmd *resp;
    struct NetAccessCmd *cmd;
    int err = 0;
    long nread = 0;
    long written = 0;
    int end;
    int size;

    if (n->portType == 0) {
        timeout = 5000;
        while (*recover == 0 && timeout > 0) {
            if (readNetAccessIO(n->io, buf + len, 115 - len, &nread, 10) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_runRead);
                err = 1;
            } else {
                if (nread < 0)
                    nread = 0;
                end = len + nread;
                if (end > 6) {
                    char *p;
                    char *q;
                    char *ok;
                    int pos;

                    buf[end] = 0;
                    pos = 0;
                    p = buf;
                    while (end > 6 && *recover == 0) {
                        q = StarRec_PAL_strstr(p, str_sysstart);
                        ok = StarRec_PAL_strstr(p, str_ok);
                        if (q != 0 || ok != 0) {
                            if (q != 0) {
                                pos = q - p;
                                if (probed == 0) {
                                    *recover = 1;
                                    pos += 10;
                                } else {
                                    p += 7;
                                    end -= 7;
                                }
                            } else {
                                pos = ok - p;
                                pos += 4;
                                *recover = 1;
                            }
                        } else {
                            p++;
                            end--;
                        }
                    }
                    if (end > pos) {
                        int rest = end - pos;

                        if (StarRec_PAL_memmove(buf, p + pos, rest) == 0) {
                            CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                            err = 1;
                        } else
                            end = rest;
                    } else
                        end = 0;
                }
                len = end < 0 ? 0 : end;
                buf[len] = 0;
            }
            timeout -= 10;
            if (timeout <= 0 && !probed) {
                probed = 1;
                StarRec_PAL_strcpy(at, at_check);
                size = StarRec_PAL_strlen(at);
                if (writeNetAccessIO(n->io, at, size, &written) != 0)
                    err = 1;
                else if (size != written)
                    err = 1;
                else
                    timeout = 1000;
            }
            if (sNetAccess_checkEvent(n) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_runMutex);
                err = 1;
            }
        }
        cmd = cmds;
        resp = cmds;
        if (cmds != 0) {
            if (timeout > 0) {
            while (cmd->cmd != 0 && timeout > 0) {
                StarRec_PAL_msleep(cmd->delay);
                size = StarRec_PAL_strlen(cmd->cmd);
                if (writeNetAccessIO(n->io, cmd->cmd, size, &written) != 0)
                    err = 1;
                else if (size != written)
                    err = 1;
                timeout = 1000;
                while (cmd == resp && timeout > 0) {
                    if (readNetAccessIO(n->io, buf + len, 115 - len, &nread, 10) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_runReadTo);
                        err = 1;
                    } else {
                        if (nread < 0)
                            nread = 0;
                        end = len + nread;
                        if (resp != 0) {
                            switch (resp->type) {
                            case 2:
                                if (n->swRevision == 0) {
                                    if (end > 14) {
                                        char *p;
                                        int pos;

                                        buf[end] = 0;
                                        p = StarRec_PAL_strstr(buf, resp->response);
                                        if (p != 0) {
                                            pos = p - buf;
                                            if (end >= pos + 15) {
                                                n->swRevision = internStarRec_PAL_calloc(9, 1);
                                                if (n->swRevision == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runCalloc);
                                                    err = 1;
                                                } else if (StarRec_PAL_strncpy(n->swRevision, buf + pos + 9, 6) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runStrcpy);
                                                    err = 1;
                                                } else if (n->config != 0) {
                                                    if (ConfigMgr_SetValueStringElem(n->config, 0, key_swRevision, n->swRevision) != 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runSetValue);
                                                        err = 1;
                                                    }
                                                }
                                                pos += 17;
                                                if (end > pos) {
                                                    int rest = end - pos;

                                                    if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                        err = 1;
                                                    } else
                                                        end = rest;
                                                } else
                                                    end = 0;
                                                done = 1;
                                            } else if (end > pos) {
                                                int rest = end - pos;

                                                if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                    err = 1;
                                                } else
                                                    end = rest;
                                            } else
                                                end = 0;
                                        }
                                    }
                                }
                                break;
                            case 3:
                                if (n->swRevision != 0) {
                                    if (end > 51) {
                                        char *p;
                                        int pos;

                                        buf[end] = 0;
                                        p = StarRec_PAL_strstr(buf, resp->response);
                                        if (p != 0) {
                                            pos = p - buf;
                                            if (end >= pos + 52) {
                                                int off = pos + 50;
                                                char tail[3] = {0};

                                                StarRec_PAL_memcpy(tail, buf + off, 2);
                                                if (StarRec_PAL_strcat(n->swRevision, tail) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runMemcpy);
                                                    err = 1;
                                                } else if (n->config != 0) {
                                                    if (ConfigMgr_SetValueStringElem(n->config, 0, key_swRevision, n->swRevision) != 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runSetValue);
                                                        err = 1;
                                                    }
                                                }
                                                pos += 54;
                                                if (end > pos) {
                                                    int rest = end - pos;

                                                    if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                        err = 1;
                                                    } else
                                                        end = rest;
                                                } else
                                                    end = 0;
                                                done = 1;
                                            } else if (end > pos) {
                                                int rest = end - pos;

                                                if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                    err = 1;
                                                } else
                                                    end = rest;
                                            } else
                                                end = 0;
                                        }
                                    }
                                }
                                break;
                            case 4:
                                if (n->hwRevision == 0) {
                                    if (end > 5) {
                                        char *p;
                                        int pos;
                                        int i = 0;

                                        buf[end] = 0;
                                        p = StarRec_PAL_strstr(buf, resp->response);
                                        if (p != 0) {
                                            pos = p - buf;
                                            if (end >= pos + 6) {
                                                n->hwRevision = internStarRec_PAL_calloc(4, 1);
                                                if (n->hwRevision == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runCalloc);
                                                    err = 1;
                                                } else if (StarRec_PAL_strncpy(n->hwRevision, buf + pos + 3, 3) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_checkStrcpy);
                                                    err = 1;
                                                } else {
                                                    for (; i < 2; i++) {
                                                        if (n->hwRevision[2] < '0' || n->hwRevision[2] > '9') {
                                                            StarRec_PAL_memmove(n->hwRevision + 1, n->hwRevision, 2);
                                                            n->hwRevision[0] = '0';
                                                        } else
                                                            pos++;
                                                    }
                                                    if (n->config != 0) {
                                                        if (ConfigMgr_SetValueStringElem(n->config, 0, key_hwRevision, n->hwRevision) != 0) {
                                                            CDispatcher_SendError2Router(n->owner, msg_getVerSetValue);
                                                            err = 1;
                                                        }
                                                    }
                                                }
                                                pos += 8;
                                                if (end > pos) {
                                                    int rest = end - pos;

                                                    if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                        err = 1;
                                                    } else
                                                        end = rest;
                                                } else
                                                    end = 0;
                                                done = 1;
                                            } else if (end > pos) {
                                                int rest = end - pos;

                                                if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                    err = 1;
                                                } else
                                                    end = rest;
                                            } else
                                                end = 0;
                                        }
                                    }
                                }
                                break;
                            case 5:
                                if (n->customerId == 0) {
                                    if (end > 19) {
                                        char *p;
                                        char *q;
                                        int pos;
                                        int size;

                                        buf[end] = 0;
                                        p = StarRec_PAL_strstr(buf, resp->response);
                                        if (p != 0) {
                                            pos = p - buf;
                                            q = StarRec_PAL_strstr(p + 19, str_lineEnd);
                                            if (q != 0) {
                                                size = q - p - 19;
                                                n->customerId = internStarRec_PAL_calloc(size + 3, 1);
                                                if (n->customerId == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runCalloc);
                                                    err = 1;
                                                } else if (StarRec_PAL_strncpy(n->customerId, buf + pos + 19, size) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runStrcpy);
                                                    err = 1;
                                                }
                                                pos += size;
                                                pos += 22;
                                                if (end > pos) {
                                                    int rest = end - pos;

                                                    if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                        CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                        err = 1;
                                                    } else
                                                        end = rest;
                                                } else
                                                    end = 0;
                                                done = 1;
                                            } else if (pos > 0) {
                                                int rest = end - pos;

                                                if (StarRec_PAL_memmove(buf, buf + pos, rest) == 0) {
                                                    CDispatcher_SendError2Router(n->owner, msg_runMemmove);
                                                    err = 1;
                                                } else
                                                    end = rest;
                                            } else
                                                end = 0;
                                        }
                                    }
                                }
                                break;
                            case 1:
                                done = 1;
                                break;
                            default:
                                CDispatcher_SendError2Router(n->owner, msg_runType);
                                break;
                            }
                            if (end > 1 && done == 1) {
                                char *p;
                                char *q;
                                const char *response;

                                p = buf;
                                q = 0;
                                p[end] = 0;
                                response = resp->response;
                                while (response != 0 && p != 0) {
                                    q = StarRec_PAL_strstr(p, str_ok);
                                    if (q != 0) {
                                        resp++;
                                        done = 0;
                                        p = q + 2;
                                    } else {
                                        if (buf[end - 1] == 'O') {
                                            buf[0] = 'O';
                                            end = 1;
                                        } else
                                            end = 0;
                                        p = 0;
                                    }
                                    response = resp->response;
                                }
                            }
                            len = end < 0 ? 0 : end;
                            buf[len] = 0;
                        }
                    }
                    timeout -= 10;
                    if (sNetAccess_checkEvent(n) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                        err = 1;
                    }
                }
                if (timeout <= 0) {
                if (retries > 0) {
                    if (resp->type == 3 && !done) {
                        resp++;
                        cmd++;
                        timeout = 1000;
                        len = 0;
                        buf[len] = 0;
                        if (n->swRevision != 0)
                            StarRec_PAL_strcat(n->swRevision, str_00);
                        if (n->config != 0) {
                            if (ConfigMgr_SetValueStringElem(n->config, 0, key_swRevision, n->swRevision) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_runSetValue);
                                err = 1;
                            }
                        }
                    } else
                        err = 1;
                } else {
                    retries++;
                    timeout = 1000;
                }
                } else {
                    cmd++;
                    retries = 0;
                }
            }
            } else
                err = 1;
        } else
            err = 1;
    } else
        err = 1;
    return err;
}

static __inline__ int sNetAccess_CheckNADRecovery(struct NetAccess *const n)
{
    struct NetAccessSerial cfg;
    char buf[33];
    char cmd[36];
    int found = 0;
    long nread = 0;
    int len = 0;
    int timeout;
    long written = 0;
    int err = 0;
    int remain;
    int size;
    int end;

    if (n->portType == 0) {
        cfg = n->serialCur;
        cfg.baud = 11;
        if (openNetAccessIO(&n->io, n->portType, &cfg) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_recoveryOpen);
        } else {
            StarRec_PAL_strcpy(cmd, at_sfdl);
            size = StarRec_PAL_strlen(cmd);
            if (writeNetAccessIO(n->io, cmd, size, &written) == 0 && size == written) {
                timeout = 2000;
                remain = 32;
                do {
                    if (readNetAccessIO(n->io, buf + len, remain, &nread, 10) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_recoveryRead);
                        err = 1;
                    } else {
                        end = len + nread;
                        if (nread > 0) {
                            buf[end] = 0;
                            if (StarRec_PAL_strstr(buf, str_ok) != 0)
                                found = 1;
                            else if (StarRec_PAL_strstr(buf, str_shutdown) != 0)
                                err = 1;
                            else {
                                if (end > 7) {
                                    StarRec_PAL_memmove(buf, buf + end - 7, 7);
                                    len = 7;
                                } else
                                    len = end;
                                remain = 32 - len;
                            }
                        }
                    }
                    timeout -= 10;
                } while (!found && timeout > 0 && err == 0);
            }
            closeNetAccessIO(&n->io);
        }
    }
    return found;
}

static __inline__ int sNetAccess_InitSermuxPort(struct NetAccessMux *const mux, const int i, const int arg)
{
    struct NetAccessPort *port;
    int ret = 0;

    if (i > 4)
        ret = 1;
    else {
        port = &mux->port[i];
        port->chan = 0;
        port->flag = 0;
        port->owned = 0;
        StarRec_PAL_memset(&port->node, 0, sizeof(port->node));
        StarRec_PAL_memset(&port->pool, 0, sizeof(port->pool));
        port->node.next = port->node.prev = &port->node;
        DPool_Init(&port->pool, 10, 100, 10, 28);
        ret = MuxChan_Create(mux->sermux, i, 0x800, 0x800, arg, &port->chan);
        if (ret == 0)
            list_add_tail(&port->node, mux->list.prev);
    }
    return ret;
}

static __inline__ int sNetAccess_InitSermux(struct NetAccess *n)
{
    int i;
    int err = 0;

    StarRec_PAL_memset(&n->mux.list, 0, sizeof(n->mux.list));
    n->mux.sermux = 0;
    n->mux.list.next = n->mux.list.prev = &n->mux.list;
    if (Sermux_Create(n, &n->mux.sermux) != 0)
        err = 1;
    else {
        n->mux.sermux->write = sNetAccess_WriteFunction;
        for (i = 1; i <= n->mux.nmux; i++) {
            if (sNetAccess_InitSermuxPort(&n->mux, i, n->fa0) != 0) {
                err = 1;
                break;
            }
        }
        if (n->f9c == 0)
            Sermux_SetVersion(n->mux.sermux, 3);
    }
    return err;
}

static __inline__ int sNetAccess_StartSermux(struct NetAccess *const n)
{
    char cmd[36];
    char buf[115];
    int found = 0;
    int len = 0;
    long nread = 0;
    long written = 0;
    int err = 0;
    int timeout;
    int remain;
    int size;
    int end;

    if (sNetAccess_InitSermux(n) != 0) {
        CDispatcher_SendError2Router(n->owner, msg_initSermux);
        err = 1;
    } else {
        StarRec_PAL_strcpy(cmd, at_cmux);
        size = StarRec_PAL_strlen(cmd);
        if (writeNetAccessIO(n->io, cmd, size, &written) != 0)
            err = 1;
        else if (size != written)
            err = 1;
        else {
            timeout = 300;
            remain = 115;
            while (!found && timeout > 0 && err == 0) {
                if (readNetAccessIO(n->io, buf + len, remain, &nread, 10) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_sermuxRead);
                    err = 1;
                } else {
                    end = len + nread;
                    if (nread > 0) {
                        __asm__ ("" : : : "r0");
                        buf[end] = 0;
                        if (StarRec_PAL_strstr(buf, str_ok) != 0)
                            found = 1;
                    }
                }
                timeout -= 10;
            }
            if (timeout <= 0)
                err = 1;
        }
    }
    return err;
}

void *sNetAccess_NADPowerThread(void *arg)
{
    char dump[257];
    char msg[256];
    struct NetAccess *n;
    int recover = 0;
    int result = 0;
    int err = 0;
    int state = 1;
    int sem;
    int last;
    int r;
    int ret;
    unsigned int i;
    unsigned char c;

    if (arg != 0) {
        n = arg;
        if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
            err = 1;
        } else {
            if (n->powerStatus == 2) {
                CDispatcher_SendInfo2Router(n->owner, msg_wakeUp);
                n->powerStatus = 1;
                if (StarRec_PAL_NADWakeup(n->nad) == 0) {
                    state = StarRec_PAL_NADGetPowerState(n->nad);
                    if (state == 1) {
                        CDispatcher_SendInfo2Router(n->owner, msg_stillOff);
                        if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                            CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                        n->nadStatus = 7;
                        n->retries = n->wakeUpRetries;
                        CDispatcher_SendInfo2Router(n->owner, msg_startDelay);
                        n->delay = n->wakeUpDelay;
                    } else
                        n->newStatus = 2;
                } else
                    CDispatcher_SendInfo2Router(n->owner, msg_wakeupFailed);
            } else
                state = StarRec_PAL_NADGetPowerState(n->nad);
            if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                err = 1;
            }
        }
        sem = StarRec_PAL_SemaTryWait(n->powerSema);
        while (sem != 0 && !err) {
            switch (sem) {
            case 0:
                break;
            case 1:
                if (n->newStatus != 0 && n->nadStatus != n->newStatus) {
                    StarRec_PAL_sprintf(msg, fmt_switch, sNetAccess_NADStatusToString(&n->newStatus),
                                        sNetAccess_NADStatusToString(&n->nadStatus));
                    CDispatcher_SendInfo2Router(n->owner, msg);
                    switch (n->newStatus) {
                    case 2:
                        if (n->nadStatus == 0) {
                            n->nadStatus = 2;
                            break;
                        }
                    case 0:
                    case 1:
                    case 7:
                        CDispatcher_SendError2Router(n->owner, msg_cannotSwitch);
                        break;
                    case 3:
                        if (n->nadStatus == 5) {
                            if (n->updateRunning == 1) {
                                StarRec_PAL_SemaSignal(n->updateSema);
                                if (n->updSema != 0)
                                    StarRec_PAL_SemaSignal(n->updSema);
                                StarRec_PAL_ThreadWait(n->updateThread, &result);
                            }
                            if (n->updSema != 0) {
                                if (StarRec_PAL_SemaDeInit(&n->updSema) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_semaDeInit);
                                    err = 1;
                                } else
                                    n->updSema = 0;
                            }
                            if (n->updDone == 1) {
                                if (result == 1) {
                                    state = StarRec_PAL_NADGetPowerState(n->nad);
                                    while (state == 0) {
                                        StarRec_PAL_msleep(100);
                                        state = StarRec_PAL_NADGetPowerState(n->nad);
                                    }
                                    r = StarRec_PAL_NADWakeup(n->nad);
                                    if (r == 0) {
                                        state = r = StarRec_PAL_NADGetPowerState(n->nad);
                                        if (state == 1) {
                                            if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                                                CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                                        } else {
                                            StarRec_PAL_msleep(3000);
                                            r = 0;
                                            if (sNetAccess_writeCustomerID(n) != 0)
                                                CDispatcher_SendError2Router(n->owner, msg_writeCustomerId);
                                            sNetAccess_resetNAD(n, 10);
                                        }
                                    } else
                                        CDispatcher_SendInfo2Router(n->owner, msg_wakeupFailed);
                                }
                                n->nadStatus = 3;
                                closeNetAccessIO(&n->io);
                            } else {
                                if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                    err = 1;
                                } else {
                                    state = StarRec_PAL_NADGetPowerState(n->nad);
                                    if (state == 0) {
                                        CDispatcher_SendInfo2Router(n->owner, msg_stillOn);
                                        sNetAccess_resetNAD(n, 10);
                                    }
                                    if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                        err = 1;
                                    }
                                }
                                n->nadStatus = 7;
                                closeNetAccessIO(&n->io);
                            }
                        } else if (n->nadStatus == 4) {
                            if (n->restoreRunning == 1) {
                                StarRec_PAL_SemaSignal(n->restoreSema);
                                StarRec_PAL_ThreadWait(n->restoreThread, &result);
                            }
                            closeNetAccessIO(&n->io);
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                CDispatcher_SendInfo2Router(n->owner, msg_offAfterRestore);
                                if (sNetAccess_resetNAD(n, 10) == 0) {
                                    CDispatcher_SendInfo2Router(n->owner, msg_onAgain);
                                    if (StarRec_PAL_NADWakeup(n->nad) == 0) {
                                        state = StarRec_PAL_NADGetPowerState(n->nad);
                                        if (state == 1) {
                                            CDispatcher_SendInfo2Router(n->owner, msg_notWokenUp);
                                            if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                                                CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                                            CDispatcher_SendInfo2Router(n->owner, msg_secondDelay);
                                            n->retries = n->wakeUpRetries;
                                            n->delay = n->wakeUpDelay;
                                            n->powerStatus = 1;
                                            n->nadStatus = 7;
                                            r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_check, sNetAccess_PhonePower_eventDataComposeFunc);
                                            if (r != 0 && r != 3)
                                                CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                        } else {
                                            n->powerStatus = 3;
                                            n->nadStatus = 3;
                                            n->nadStatusSent = 3;
                                        }
                                    } else
                                        CDispatcher_SendInfo2Router(n->owner, msg_wakeupFailed);
                                } else {
                                    CDispatcher_SendInfo2Router(n->owner, msg_onAfterReset);
                                    n->powerStatus = 0;
                                    r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_undefined, sNetAccess_PhonePower_eventDataComposeFunc);
                                    if (r != 0 && r != 3)
                                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                    CDispatcher_SendInfo2Router(n->owner, msg_notAvailable);
                                    n->nadStatus = 1;
                                }
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                        } else
                            n->nadStatus = 3;
                        break;
                    case 5:
                        if (n->powerStatus == 4 && n->readRunning != 0) {
                            r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                            if (r != 0 && r != 3) {
                                CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                err = 1;
                            }
                            if (n->mux.nmux != 0)
                                sNetAccess_CloseSermuxPorts(n, 1);
                            StarRec_PAL_SemaSignal(n->readSema);
                            StarRec_PAL_ThreadWait(n->readThread, &result);
                            if (n->escRunning != 0) {
                                StarRec_PAL_SemaSignal(n->escSema);
                                StarRec_PAL_ThreadWait(n->escThread, &result);
                            }
                            if (n->mux.nmux != 0)
                                sNetAccess_ResetSermuxPorts(n);
                            closeNetAccessIO(&n->io);
                        }
                        if (openNetAccessIO(&n->io, n->portType, &n->serialCur) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_openIO);
                            err = 1;
                        } else if (StarRec_PAL_ThreadCreate(n->updateThread, sNetAccess_UpdateThread, n) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_threadCreate);
                            err = 1;
                            closeNetAccessIO(&n->io);
                        } else {
                            n->updateRunning = 1;
                            if (n->swRevision != 0) {
                                internStarRec_PAL_free(n->swRevision);
                                n->swRevision = 0;
                            }
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->powerStatus = 5;
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                        }
                        n->nadStatus = 5;
                        break;
                    case 4:
                        if (n->powerStatus == 4) {
                            if (n->readRunning != 0) {
                                r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                                if (r != 0 && r != 3) {
                                    CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                    err = 1;
                                }
                                if (n->mux.nmux != 0)
                                    sNetAccess_CloseSermuxPorts(n, 1);
                                StarRec_PAL_SemaSignal(n->readSema);
                                StarRec_PAL_ThreadWait(n->readThread, &result);
                                if (n->escRunning != 0) {
                                    StarRec_PAL_SemaSignal(n->escSema);
                                    StarRec_PAL_ThreadWait(n->escThread, &result);
                                }
                                if (n->mux.nmux != 0)
                                    sNetAccess_ResetSermuxPorts(n);
                                closeNetAccessIO(&n->io);
                            }
                            if (openNetAccessIO(&n->io, n->portType, &n->serial) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_openIO);
                                err = 1;
                            } else if (StarRec_PAL_ThreadCreate(n->restoreThread, sNetAccess_RestoreThread, n) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_threadCreate);
                                err = 1;
                                closeNetAccessIO(&n->io);
                            } else {
                                n->restoreRunning = 1;
                                if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                    err = 1;
                                } else {
                                    n->powerStatus = 6;
                                    if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                        err = 1;
                                    }
                                }
                            }
                            n->nadStatus = 4;
                            n->nadStatusSent = 4;
                        } else if (StarRec_PAL_MutexWait(n->mutex44) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                            err = 1;
                        } else {
                            if (n->restoreGcf != 0) {
                                if (sNetAccess_SendGCFResp(n, n->restoreGcf, str_result, str_systemError) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_gcfResp);
                                    internStarRec_PAL_free(n->restoreGcf);
                                    n->restoreGcf = 0;
                                    err = 1;
                                }
                                n->restoreGcf = 0;
                            }
                            if (StarRec_PAL_MutexSignal(n->mutex44) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                err = 1;
                            }
                        }
                        break;
                    case 6:
                    default:
                        CDispatcher_SendError2Router(n->owner, msg_invalidNew);
                        break;
                    }
                    n->newStatus = 0;
                } else if (n->powerStatus == 3 || n->powerStatus == 1) {
                    if (state == 0) {
                        StarRec_PAL_sprintf(msg, fmt_statusOn, sNetAccess_NADPowerStateToString(&n->powerStatus));
                        CDispatcher_SendInfo2Router(n->owner, msg);
                        switch (n->nadStatus) {
                        case 0:
                        case 1:
                        case 4:
                        case 5:
                            CDispatcher_SendError2Router(n->owner, msg_illegal);
                            break;
                        case 2:
                        case 3:
                        case 7:
                            n->mux.f518 = 0;
                            n->mux.f50c = 0;
                            n->mux.f510 = 0;
                            recover = n->f98 == 0;
                            if (n->swRevision != 0) {
                                internStarRec_PAL_free(n->swRevision);
                                n->swRevision = 0;
                            }
                            if (n->hwRevision != 0) {
                                internStarRec_PAL_free(n->hwRevision);
                                n->hwRevision = 0;
                            }
                            if (n->customerId != 0) {
                                internStarRec_PAL_free(n->customerId);
                                n->customerId = 0;
                            }
                            if (openNetAccessIO(&n->io, n->portType, &n->serial) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_openIO);
                                err = 1;
                            } else if (sNetAccess_RunIOPort(n, n->cmds, &recover) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_runIOPort);
                                closeNetAccessIO(&n->io);
                                if (recover == 0) {
                                    int found = sNetAccess_CheckNADRecovery(n);

                                    switch (found) {
                                    case 1:
                                        n->nadStatus = 6;
                                        if (n->portType == 0)
                                            n->serialCur.baud = 11;
                                        break;
                                    default:
                                        n->nadStatus = 7;
                                        break;
                                    }
                                } else
                                    n->nadStatus = 7;
                            } else {
                                n->nadStatus = 3;
                                StarRec_PAL_memset(&n->log, 0, sizeof(n->log));
                            }
                            if (n->config != 0) {
                                if (ConfigMgr_StoreFile(n->config, n->settingsFile, str_section, 0) != 0)
                                    CDispatcher_SendError2Router(n->owner, msg_storeFile);
                            }
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                if (n->nadStatus == 7) {
                                    last = 0;
                                    CDispatcher_SendInfo2Router(n->owner, msg_inoperable);
                                    if (sNetAccess_resetNAD(n, 10) == 0) {
                                        if (n->retries > 0)
                                            n->retries--;
                                        else
                                            n->retries = n->wakeUpRetries;
                                        if (n->retries <= 0) {
                                            n->retries = -1;
                                            n->delay = -1;
                                            CDispatcher_SendInfo2Router(n->owner, msg_lastAttempt);
                                            n->powerStatus = 0;
                                            r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_undefined, sNetAccess_PhonePower_eventDataComposeFunc);
                                            if (r != 0 && r != 3)
                                                CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                            last = 1;
                                        } else {
                                            CDispatcher_SendInfo2Router(n->owner, msg_startDelay);
                                            n->delay = n->wakeUpDelay;
                                            if (n->powerStatus != 1) {
                                                n->powerStatus = 1;
                                                r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_check, sNetAccess_PhonePower_eventDataComposeFunc);
                                                if (r != 0 && r != 3) {
                                                    CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                                    err = 1;
                                                }
                                            }
                                        }
                                    } else {
                                        CDispatcher_SendInfo2Router(n->owner, msg_onAfterReset);
                                        n->powerStatus = 0;
                                        CDispatcher_SendInfo2Router(n->owner, msg_notAvailable);
                                        n->nadStatus = 1;
                                        last = 1;
                                    }
                                    if (last == 1 && n->versionGcf != 0) {
                                        if (sNetAccess_SendVersionResponse(n, n->versionGcf, str_systemError) != 0) {
                                            CDispatcher_SendError2Router(n->owner, msg_versionResponse);
                                            err = 1;
                                        }
                                        n->versionGcf = 0;
                                    }
                                } else {
                                    if (n->versionGcf != 0) {
                                        if (sNetAccess_SendVersionResponse(n, n->versionGcf, str_resultOk) != 0) {
                                            CDispatcher_SendError2Router(n->owner, msg_versionResponse);
                                            err = 1;
                                        }
                                        n->versionGcf = 0;
                                    }
                                    if (n->powerStatus == 1) {
                                        n->retries = -1;
                                        n->delay = -1;
                                        if (n->initialPower == 4)
                                            n->powerStatus = 4;
                                        else {
                                            closeNetAccessIO(&n->io);
                                            if (sNetAccess_resetNAD(n, 10) == 0) {
                                                n->powerStatus = 2;
                                                r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                                                if (r != 0 && r != 3)
                                                    CDispatcher_SendError2Router(n->owner, msg_openEventSend);
                                            } else
                                                n->powerStatus = 0;
                                        }
                                    } else
                                        n->powerStatus = 4;
                                }
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                                if (n->nadStatus == 3 && n->powerStatus == 4) {
                                    ret = 0;
                                    if (n->mux.nmux == 0) {
                                        n->f578 = 0;
                                        n->f574 = StarRec_PAL_GetTickCount();
                                    } else {
                                        ret = sNetAccess_StartSermux(n);
                                        if (ret == 0)
                                            StarRec_PAL_msleep(100);
                                    }
                                    if (ret != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_initSermux);
                                        err = 1;
                                    } else if (StarRec_PAL_ThreadCreate(n->readThread, sNetAccess_ProcessThread, n) != 0) {
                                        CDispatcher_SendError2Router(n->owner, msg_threadCreate);
                                        err = 1;
                                        closeNetAccessIO(&n->io);
                                    } else {
                                        n->readRunning = 1;
                                        if (StarRec_PAL_ThreadCreate(n->escThread, sNetAccess_ESCSequenceThread, n) != 0) {
                                            CDispatcher_SendError2Router(n->owner, msg_threadCreate);
                                            err = 1;
                                            closeNetAccessIO(&n->io);
                                        } else {
                                            n->escRunning = 1;
                                            if (n->mux.nmux == 0) {
                                                r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_on, sNetAccess_PhonePower_eventDataComposeFunc);
                                                if (r != 0 && r != 3) {
                                                    CDispatcher_SendError2Router(n->owner, msg_processEventSend);
                                                    err = 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        case 6:
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->powerStatus = 4;
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                    } else {
                        switch (n->nadStatus) {
                        case 0:
                        case 1:
                        case 2:
                        case 5:
                        case 6:
                            break;
                        case 7:
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                if (n->delay > 0) {
                                    n->delay--;
                                    if (n->delay <= 0) {
                                        StarRec_PAL_sprintf(msg, fmt_attempt, n->wakeUpRetries - n->retries + 1);
                                        CDispatcher_SendInfo2Router(n->owner, msg);
                                        if (n->powerStatus != 3) {
                                            if (StarRec_PAL_NADWakeup(n->nad) == 0) {
                                                state = StarRec_PAL_NADGetPowerState(n->nad);
                                                if (state == 1) {
                                                    CDispatcher_SendInfo2Router(n->owner, msg_offAfterWakeup);
                                                    if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                                                        CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                                                    n->retries--;
                                                    if (n->retries <= 0) {
                                                        CDispatcher_SendInfo2Router(n->owner, msg_lastAttempt);
                                                        n->retries = -1;
                                                        n->delay = -1;
                                                        n->powerStatus = 0;
                                                        r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_undefined, sNetAccess_PhonePower_eventDataComposeFunc);
                                                        if (r != 0 && r != 3)
                                                            CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                                        if (n->versionGcf != 0) {
                                                            if (sNetAccess_SendVersionResponse(n, n->versionGcf, str_systemError) != 0) {
                                                                CDispatcher_SendError2Router(n->owner, msg_versionResponse);
                                                                err = 1;
                                                            }
                                                            n->versionGcf = 0;
                                                        }
                                                    } else {
                                                        CDispatcher_SendInfo2Router(n->owner, msg_startDelay);
                                                        n->delay = n->wakeUpDelay;
                                                    }
                                                }
                                            } else
                                                CDispatcher_SendInfo2Router(n->owner, msg_wakeupFailed);
                                        } else
                                            CDispatcher_SendInfo2Router(n->owner, msg_switchingOn);
                                    }
                                }
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            break;
                        case 3:
                            CDispatcher_SendInfo2Router(n->owner, msg_offWhileOn);
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->retries = n->wakeUpRetries;
                                n->delay = n->wakeUpDelay;
                                if (n->nadStatus != 7)
                                    n->nadStatus = 7;
                                if (n->powerStatus != 1) {
                                    n->powerStatus = 1;
                                    r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_check, sNetAccess_PhonePower_eventDataComposeFunc);
                                    if (r != 0 && r != 3) {
                                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                        err = 1;
                                    }
                                }
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                    }
                } else if (n->powerStatus == 4) {
                    if (state == 1) {
                        StarRec_PAL_sprintf(msg, fmt_statusOff, sNetAccess_NADPowerStateToString(&n->powerStatus));
                        CDispatcher_SendInfo2Router(n->owner, msg);
                        if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                            CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                        switch (n->nadStatus) {
                        case 0:
                        case 1:
                        case 7:
                            CDispatcher_SendError2Router(n->owner, msg_illegal);
                            break;
                        case 2:
                        case 3:
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->powerStatus = 2;
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            if (n->mux.nmux != 0)
                                sNetAccess_CloseSermuxPorts(n, 0);
                            if (n->readRunning != 0) {
                                StarRec_PAL_SemaSignal(n->readSema);
                                StarRec_PAL_ThreadWait(n->readThread, &result);
                            }
                            if (n->escRunning != 0) {
                                StarRec_PAL_SemaSignal(n->escSema);
                                StarRec_PAL_ThreadWait(n->escThread, &result);
                            }
                            if (n->mux.nmux != 0)
                                sNetAccess_ResetSermuxPorts(n);
                            closeNetAccessIO(&n->io);
                            struct NetAccessLog *const log = &n->log;

                            i = 0;
                            while (log->data[log->pos] != 0) {
                                c = log->data[log->pos];
                                if (c == '\n' || c == '\r' || (c >= 32 && c <= 127))
                                    *(char *)(i + (unsigned int)dump) = c;
                                else
                                    *(char *)(i + (unsigned int)dump) = '.';
                                i++;
                                log->pos = (log->pos + 1) & 0xff;
                                if (i > 255)
                                    break;
                            }
                            if (i != 0) {
                                dump[i] = 0;
                                CDispatcher_SendInfo2Router(n->owner, dump);
                            }
                            r = EventMgr_Send(n->eventMgr, str_evPhonePower, str_off, sNetAccess_PhonePower_eventDataComposeFunc);
                            if (r != 0 && r != 3) {
                                CDispatcher_SendError2Router(n->owner, msg_eventSend);
                                err = 1;
                            }
                            break;
                        case 5:
                            break;
                        case 6:
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->powerStatus = 2;
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            break;
                        case 4:
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                    }
                } else if (n->powerStatus == 5) {
                    if (state == 1) {
                        StarRec_PAL_sprintf(msg, fmt_statusOff, sNetAccess_NADPowerStateToString(&n->powerStatus));
                        CDispatcher_SendInfo2Router(n->owner, msg);
                        if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                            CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                        switch (n->nadStatus) {
                        case 0:
                        case 1:
                        case 2:
                        case 4:
                        case 6:
                            break;
                        case 7:
                            closeNetAccessIO(&n->io);
                            break;
                        case 5:
                            if (n->updateRunning == 1) {
                                StarRec_PAL_SemaSignal(n->updateSema);
                                if (n->updSema != 0)
                                    StarRec_PAL_SemaSignal(n->updSema);
                                StarRec_PAL_ThreadWait(n->updateThread, &result);
                                if (n->updDone != 1)
                                    n->nadStatus = 7;
                            }
                            if (n->updSema != 0) {
                                if (StarRec_PAL_SemaDeInit(&n->updSema) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_semaDeInit);
                                    err = 1;
                                } else
                                    n->updSema = 0;
                            }
                        case 3:
                            n->serialCur = n->serial;
                            break;
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                        if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                            err = 1;
                        } else {
                            n->powerStatus = 2;
                            if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                err = 1;
                            }
                        }
                    }
                } else if (n->powerStatus == 6) {
                    if (state == 1) {
                        StarRec_PAL_sprintf(msg, fmt_statusOff, sNetAccess_NADPowerStateToString(&n->powerStatus));
                        CDispatcher_SendInfo2Router(n->owner, msg);
                        if (StarRec_PAL_NADEnableOutputs(n->nad, 0) != 0)
                            CDispatcher_SendInfo2Router(n->owner, msg_enableOutputs);
                        switch (n->nadStatus) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 5:
                        case 6:
                        case 7:
                            break;
                        case 4:
                            if (n->restoreRunning == 1) {
                                StarRec_PAL_SemaSignal(n->restoreSema);
                                StarRec_PAL_ThreadWait(n->restoreThread, &result);
                            }
                            closeNetAccessIO(&n->io);
                            if (n->restoreGcf != 0) {
                                if (sNetAccess_SendGCFResp(n, n->restoreGcf, str_result, str_systemError) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_gcfResp);
                                    internStarRec_PAL_free(n->restoreGcf);
                                    n->restoreGcf = 0;
                                    err = 1;
                                }
                                n->restoreGcf = 0;
                            }
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->nadStatus = 7;
                                CDispatcher_SendInfo2Router(n->owner, msg_inoperableRestore);
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal2);
                                    err = 1;
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                        if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                            err = 1;
                        } else {
                            n->powerStatus = 2;
                            if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                err = 1;
                            }
                        }
                    }
                } else if (n->powerStatus == 0) {
                    if (state == 1) {
                        switch (n->nadStatus) {
                        case 0:
                        case 2:
                        case 3:
                        case 5:
                        case 6:
                        case 7:
                            break;
                        case 1:
                            StarRec_PAL_sprintf(msg, fmt_statusOff, sNetAccess_NADPowerStateToString(&n->powerStatus));
                            CDispatcher_SendInfo2Router(n->owner, msg);
                            if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                                err = 1;
                            } else {
                                n->nadStatus = 7;
                                CDispatcher_SendInfo2Router(n->owner, msg_inoperableNotAvail);
                                if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                    CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                    err = 1;
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(n->owner, msg_invalidActive);
                            err = 1;
                            break;
                        }
                    }
                } else if (n->powerStatus == 2) {
                    if (state == 0) {
                        StarRec_PAL_sprintf(msg, fmt_statusOn, sNetAccess_NADPowerStateToString(&n->powerStatus));
                        CDispatcher_SendInfo2Router(n->owner, msg);
                        if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                            err = 1;
                        } else {
                            if (n->powerStatus == 2) {
                                CDispatcher_SendInfo2Router(n->owner, msg_onByItself);
                                if (sNetAccess_resetNAD(n, 10) != 0) {
                                    CDispatcher_SendInfo2Router(n->owner, msg_onAfterReset);
                                    n->powerStatus = 0;
                                    CDispatcher_SendInfo2Router(n->owner, msg_notAvailable);
                                    n->nadStatus = 1;
                                }
                            }
                            if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                                CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                                err = 1;
                            }
                        }
                    }
                } else
                    CDispatcher_SendError2Router(n->owner, msg_invalidPower);
                if (sNetAccess_checkEvent(n) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                    err = 1;
                }
                StarRec_PAL_msleep(100);
                if (StarRec_PAL_MutexWait(n->mutex28) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                    err = 1;
                } else {
                    state = StarRec_PAL_NADGetPowerState(n->nad);
                    if (StarRec_PAL_MutexSignal(n->mutex28) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                        err = 1;
                    }
                }
                sem = StarRec_PAL_SemaTryWait(n->powerSema);
                break;
            default:
                CDispatcher_SendError2Router(n->owner, msg_semaTryWait);
                err = 1;
                break;
            }
        }
        n->powerRunning = 0;
    }
    return arg;
}
