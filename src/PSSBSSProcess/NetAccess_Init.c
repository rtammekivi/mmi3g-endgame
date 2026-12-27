/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
/* asmtree-syms: memcpy=0x08047040 */
struct NetAccessInfo {
    void *service;
    const char *component;
};

struct NetAccessSerial {
    int port;
    int baud;
    int data;
    int parity;
    int flow;
    int stop;
};

struct NetAccessLine {
    char port[44];
    int polarity;
};

struct NetAccessCmd {
    int f0;
    const char *cmd;
    int f8;
    int type;
    int f10;
};

struct NetAccessNad {
    const char *name;
    int f4;
    int f8;
    int fc;
    struct NetAccessCmd *cmds;
};

struct SermuxChannel {
    char name[36];
    int dlci;
    int port;
};

struct NetAccessPort {
    int open;
    int owned;
    char flag;
    char pad9[3];
    char fc[8];
    int f14[9];
    int f38;
};

struct NetAccessCall {
    const char *name;
    const char *a;
    const char *b;
    void (*cb)(void);
};

struct NetAccess {
    void *owner;
    void *config;
    struct NetAccessInfo *info;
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
    char *ctrlDevice;
    struct NetAccessLine onOff;
    struct NetAccessLine reset;
    struct NetAccessLine statusLine;
    struct NetAccessLine enable;
    char *nadName;
    void *buf16c;
    void *buf170;
    void *buf174;
    char *settingsFile;
    int f17c;
    int f180;
    int f184;
    int f188;
    int powerStatus;
    int initialPower;
    int wakeUpDelay;
    int wakeUpRetries;
    int f19c;
    int f1a0;
    void *sema1a4;
    int f1a8;
    int f1ac;
    int f1b0;
    char f1b4[0x210];
    int f3c4;
    int f3c8;
    void *buf3cc;
    void *buf3d0;
    char pad3d4[0x3e0 - 0x3d4];
    struct NetAccessPort port[5];
    int f50c;
    int f510;
    unsigned int nmux;
    int f518;
    int f51c;
    int f520;
    struct SermuxChannel *channels;
    char f528[20];
    void *gcf53c;
    void *gcf540;
    void *readResp[4];
    int readPending[4];
    void *queues[4];
    char pad574[0x7f8 - 0x574];
    struct NetAccess *codecMgr;
    void *eventMgr;
    char log[0x104];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int ConfigMgr_Init(void **cfg) __asm__("FUN_08047548");
int ConfigMgr_LoadFile(void *cfg, const char *file, const char *mode) __asm__("FUN_08046cf8");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetIntArrayItem(void *cfg, const char *sec, const char *key, unsigned int idx, int *val) __asm__("FUN_08047e78");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned int *len) __asm__("FUN_08048070");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int StarRec_StrCodecMgrInit(void **mgr, const void **codecs) __asm__("FUN_08047c48");
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void *(*func)(void *), void *arg) __asm__("FUN_08048984");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int StarRec_PAL_NADOpen(void **nad, const char *device, struct NetAccessLine onOff, struct NetAccessLine reset,
                        struct NetAccessLine status, struct NetAccessLine enable) __asm__("FUN_0804687c");
int StarRec_PAL_NADEnableOutputs(void *nad, int enable) __asm__("FUN_0804775c");
int StarRec_PAL_NADGetPowerState(void *nad) __asm__("FUN_08047468");
int StarRec_PAL_NADReset(void *nad) __asm__("FUN_08046d84");
int NetAccess_DeInit(struct NetAccess **pp) __asm__("FUN_0814f2ac");
void *sNetAccess_NADPowerThread(void *arg) __asm__("FUN_08151cb4");

extern struct NetAccessNad netAccess_nads[] __asm__("d_083b16d0");
extern const void *netAccess_codecs[] __asm__("d_083b16ac");
extern struct NetAccessCall netAccess_calls[] __asm__("d_083b17e8");

extern const char str_empty[] __asm__("s_0834707c");
extern const char str_OFF[] __asm__("s_083478f4");
extern const char str_ON[] __asm__("s_08347908");
extern const char key_defaultPower[] __asm__("s_08348f1c");
extern const char str_section[] __asm__("s_08348f78");
extern const char msg_malloc[] __asm__("s_0834a8c0");
extern const char msg_invalid[] __asm__("s_0834a8e8");
extern const char key_settingsFile[] __asm__("s_0834a918");
extern const char msg_getString[] __asm__("s_0834a928");
extern const char msg_configInit[] __asm__("s_0834a96c");
extern const char msg_loadFile[] __asm__("s_0834a9a4");
extern const char msg_calloc[] __asm__("s_0834a9e0");
extern const char msg_strcpy[] __asm__("s_0834aa1c");
extern const char key_nadName[] __asm__("s_0834aa50");
extern const char key_portType[] __asm__("s_0834aa58");
extern const char str_undefined[] __asm__("s_0834aa64");
extern const char msg_getInt[] __asm__("s_0834aa70");
extern const char str_serial[] __asm__("s_0834aab8");
extern const char key_portNumber[] __asm__("s_0834aac0");
extern const char key_bitrate[] __asm__("s_0834aacc");
extern const char at_ipr19200[] __asm__("s_0834aad4");
extern const char at_ipr38400[] __asm__("s_0834aae4");
extern const char at_ipr57600[] __asm__("s_0834aaf4");
extern const char at_ipr115200[] __asm__("s_0834ab04");
extern const char at_ipr230400[] __asm__("s_0834ab14");
extern const char at_ipr460800[] __asm__("s_0834ab24");
extern const char msg_bitrate[] __asm__("s_0834ab34");
extern const char msg_portType[] __asm__("s_0834ab64");
extern const char key_sermuxChannels[] __asm__("s_0834ab98");
extern const char at_mux3[] __asm__("s_0834aba8");
extern const char at_mux4[] __asm__("s_0834abd0");
extern const char msg_muxChannels[] __asm__("s_0834abf8");
extern const char key_sermuxNames[] __asm__("s_0834ac38");
extern const char msg_noChannels[] __asm__("s_0834ac48");
extern const char key_sermuxNumbers[] __asm__("s_0834ac8c");
extern const char msg_getCount[] __asm__("s_0834aca0");
extern const char msg_countMismatch[] __asm__("s_0834ace4");
extern const char msg_getIntElem[] __asm__("s_0834ad48");
extern const char fmt_dlci[] __asm__("s_0834ad90");
extern const char msg_getStringElem[] __asm__("s_0834add8");
extern const char fmt_channel[] __asm__("s_0834ae1c");
extern const char msg_nameLong[] __asm__("s_0834ae60");
extern const char key_ctrlDevice[] __asm__("s_0834aebc");
extern const char key_onOffPort[] __asm__("s_0834aec8");
extern const char msg_portLong[] __asm__("s_0834aed4");
extern const char key_resetPort[] __asm__("s_0834af20");
extern const char key_statusPort[] __asm__("s_0834af2c");
extern const char key_enablePort[] __asm__("s_0834af38");
extern const char key_onOffPolarity[] __asm__("s_0834af44");
extern const char str_activeLow[] __asm__("s_0834af54");
extern const char str_activeHigh[] __asm__("s_0834af60");
extern const char msg_polarity[] __asm__("s_0834af6c");
extern const char key_resetPolarity[] __asm__("s_0834afa4");
extern const char key_statusPolarity[] __asm__("s_0834afb4");
extern const char key_enablePolarity[] __asm__("s_0834afc4");
extern const char key_initialPower[] __asm__("s_0834afd4");
extern const char msg_initialPower[] __asm__("s_0834afe8");
extern const char key_wakeUpRetries[] __asm__("s_0834b024");
extern const char key_wakeUpDelay[] __asm__("s_0834b034");
extern const char msg_checkDef[] __asm__("s_0834b040");
extern const char msg_mutex[] __asm__("s_0834b074");
extern const char msg_sema[] __asm__("s_0834b0a8");
extern const char msg_eventMgr[] __asm__("s_0834b0dc");
extern const char msg_codec[] __asm__("s_0834b108");
extern const char str_processThread[] __asm__("s_0834b13c");
extern const char str_powerThread[] __asm__("s_0834b14c");
extern const char str_updateThread[] __asm__("s_0834b15c");
extern const char str_restoreThread[] __asm__("s_0834b16c");
extern const char str_escThread[] __asm__("s_0834b17c");
extern const char msg_threadInit[] __asm__("s_0834b190");
extern const char msg_addListener[] __asm__("s_0834b1c4");
extern const char msg_regCb[] __asm__("s_0834b20c");
extern const char msg_msgQueue[] __asm__("s_0834b248");
extern const char msg_nadOpen[] __asm__("s_0834b274");
extern const char msg_enableOutputs[] __asm__("s_0834b2b0");
extern const char msg_nadOn[] __asm__("s_0834b2f8");
extern const char msg_nadReset[] __asm__("s_0834b324");
extern const char fmt_nadOff[] __asm__("s_0834b358");
extern const char fmt_nadStillOn[] __asm__("s_0834b3a4");
extern const char msg_nadNotAvail[] __asm__("s_0834b3fc");
extern const char msg_threadCreate[] __asm__("s_0834b42c");

int NetAccess_Init(struct NetAccess **pp, void *owner, void *cfg, struct NetAccessInfo *info) __asm__("FUN_0814f688");

static __inline__ int sNetAccess_CheckDefValues(struct NetAccess *const m, void *const cfg)
{
    int err;
    char buf[128];
    const char *value;
    unsigned int len;
    int val;
    unsigned int names;
    unsigned int numbers;
    unsigned int i;
    unsigned int j;
    int chan;
    int id = -1;
    int r;

    value = 0;
    i = 0;
    len = 0;
    names = 0;
    numbers = 0;
    val = 0;
    err = 0;
    if (m == 0)
        err = 1;
    else if (cfg == 0) {
        CDispatcher_SendError2Router(m->owner, msg_invalid);
        err = 1;
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_settingsFile, str_empty, &value, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getString);
            err = 1;
        } else if (len != 0) {
            if (ConfigMgr_Init(&m->config) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_configInit);
                err = 1;
            } else {
                r = ConfigMgr_LoadFile(m->config, value, str_section);
                if (r != 0) {
                    if (r != 5 && r != 6 && r != 8 && r != 9) {
                        CDispatcher_SendError2Router(m->owner, msg_loadFile);
                        err = 1;
                    }
                }
            }
            if ((m->settingsFile = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_calloc);
                err = 1;
            } else if (StarRec_PAL_strcpy(m->settingsFile, value) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
                err = 1;
            }
        }
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_nadName, str_empty, &value, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getString);
            err = 1;
        } else if ((m->nadName = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_calloc);
            err = 1;
        } else if (StarRec_PAL_strcpy(m->nadName, value) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_strcpy);
            err = 1;
        } else {
            i = 0;
            id = -1;
            while ((netAccess_nads[i].name != 0) & (id == -1)) {
                if (StarRec_PAL_strcmp(m->nadName, netAccess_nads[i].name) == 0)
                    id = i;
                else
                    i++;
            }
            if (id >= 0) {
                m->cmds = netAccess_nads[i].cmds;
                m->f98 = netAccess_nads[i].f4;
                m->fa0 = netAccess_nads[i].f8;
                m->f9c = netAccess_nads[i].fc;
            }
        }
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_portType, str_undefined, &value, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else if (StarRec_PAL_strcmp(value, str_serial) == 0)
            m->portType = 0;
        else
            m->portType = 0;
        if (m->portType == 0) {
        if (Config_GetInt(cfg, m->info->component, key_portNumber, 0, 1, 10, 1, &m->serial.port) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else if (Config_GetInt(cfg, m->info->component, key_bitrate, 0, 19200, 921600, 115200, &val) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else {
            i = 0;
            id = -1;
            if (m->cmds != 0) {
                while ((m->cmds[i].cmd != 0) & (id == -1)) {
                    if (m->cmds[i].type == 1)
                        id = i;
                    else
                        i++;
                }
            }
            switch (val) {
            case 19200:
                m->serial.baud = 8;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr19200;
                break;
            case 38400:
                m->serial.baud = 9;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr38400;
                break;
            case 57600:
                m->serial.baud = 11;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr57600;
                break;
            case 115200:
                m->serial.baud = 12;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr115200;
                break;
            case 230400:
                m->serial.baud = 13;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr230400;
                break;
            case 460800:
                m->serial.baud = 14;
                if (id >= 0)
                    m->cmds[id].cmd = at_ipr460800;
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_bitrate);
                err = 1;
                break;
            }
            m->serial.data = 1;
            m->serial.parity = 0;
            m->serial.flow = 0;
            m->serial.stop = 2;
        }
        } else {
            CDispatcher_SendError2Router(m->owner, msg_portType);
            err = 1;
        }
        m->serialCur = m->serial;
        if (Config_GetInt(cfg, m->info->component, key_sermuxChannels, 0, 0, 4, 1, (int *)&m->nmux) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else if (m->nmux != 0) {
            i = 0;
            id = -1;
            if (m->cmds != 0) {
                while ((m->cmds[i].cmd != 0) & (id == -1)) {
                    if (m->cmds[i].type == 2)
                        id = i;
                    else
                        i++;
                }
            if (id >= 0) {
                if (m->nmux <= 3)
                    m->cmds[id].cmd = at_mux3;
                else if (m->nmux == 4)
                    m->cmds[id].cmd = at_mux4;
                else {
                    CDispatcher_SendError2Router(m->owner, msg_muxChannels);
                    err = 1;
                }
            }
            }
        }
        if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_sermuxNames, &names) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getCount);
            err = 1;
        } else if (names == 0) {
            CDispatcher_SendError2Router(m->owner, msg_noChannels);
            err = 1;
        } else if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_sermuxNumbers, &numbers) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getCount);
            err = 1;
        } else if (names != numbers) {
            CDispatcher_SendError2Router(m->owner, msg_countMismatch);
            err = 1;
        } else if ((m->channels = internStarRec_PAL_calloc(names + 1, sizeof(struct SermuxChannel))) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_calloc);
            err = 1;
        } else {
            chan = 0;
            for (i = 0; (names > i) & !err; i++) {
                if (ConfigMgr_GetIntArrayItem(cfg, m->info->component, key_sermuxNumbers, i, &val) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_getIntElem);
                    err = 1;
                } else if ((unsigned int)val > 61) {
                    StarRec_PAL_sprintf(buf, fmt_dlci, key_sermuxNumbers, i, val, 61);
                    CDispatcher_SendError2Router(m->owner, buf);
                    err = 1;
                } else if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_sermuxNames, i, &value, &len) != 0) {
                    CDispatcher_SendError2Router(m->owner, msg_getStringElem);
                    err = 1;
                } else if (len <= 32) {
                    StarRec_PAL_strncpy(m->channels[i].name, value, len);
                    m->channels[i].dlci = val;
                    m->channels[i].port = chan;
                    chan++;
                    for (j = 0; j < i; j++) {
                        if (val == m->channels[j].dlci) {
                            m->channels[i].port = m->channels[j].port;
                            chan--;
                        }
                    }
                    StarRec_PAL_sprintf(buf, fmt_channel, m->channels[i].dlci, m->channels[i].port, m->channels[i].name);
                    CDispatcher_SendInfo2Router(m->owner, buf);
                } else {
                    CDispatcher_SendError2Router(m->owner, msg_nameLong);
                    err = 1;
                }
            }
            m->channels[names].dlci = 0;
        }
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_ctrlDevice, str_empty, &value, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getString);
            err = 1;
        } else if ((m->ctrlDevice = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_calloc);
            err = 1;
        } else if (StarRec_PAL_strcpy(m->ctrlDevice, value) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_strcpy);
            err = 1;
        }
        if (len != 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_onOffPort, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (len > 40) {
                CDispatcher_SendError2Router(m->owner, msg_portLong);
                err = 1;
            } else if (StarRec_PAL_strcpy(m->onOff.port, value) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_resetPort, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (len > 40) {
                CDispatcher_SendError2Router(m->owner, msg_portLong);
                err = 1;
            } else if (StarRec_PAL_strcpy(m->reset.port, value) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_statusPort, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (len > 40) {
                CDispatcher_SendError2Router(m->owner, msg_portLong);
                err = 1;
            } else if (StarRec_PAL_strcpy(m->statusLine.port, value) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_enablePort, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (len > 40) {
                CDispatcher_SendError2Router(m->owner, msg_portLong);
                err = 1;
            } else if (StarRec_PAL_strcpy(m->enable.port, value) == 0) {
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_onOffPolarity, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (StarRec_PAL_strcmp(value, str_activeLow) == 0)
                m->onOff.polarity = -1;
            else if (StarRec_PAL_strcmp(value, str_activeHigh) == 0)
                m->onOff.polarity = 1;
            else {
                CDispatcher_SendError2Router(m->owner, msg_polarity);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_resetPolarity, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (StarRec_PAL_strcmp(value, str_activeLow) == 0)
                m->reset.polarity = -1;
            else if (StarRec_PAL_strcmp(value, str_activeHigh) == 0)
                m->reset.polarity = 1;
            else {
                CDispatcher_SendError2Router(m->owner, msg_polarity);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_statusPolarity, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (StarRec_PAL_strcmp(value, str_activeLow) == 0)
                m->statusLine.polarity = -1;
            else if (StarRec_PAL_strcmp(value, str_activeHigh) == 0)
                m->statusLine.polarity = 1;
            else {
                CDispatcher_SendError2Router(m->owner, msg_polarity);
                err = 1;
            }
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_enablePolarity, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getString);
                err = 1;
            } else if (StarRec_PAL_strcmp(value, str_activeLow) == 0)
                m->enable.polarity = -1;
            else if (StarRec_PAL_strcmp(value, str_activeHigh) == 0)
                m->enable.polarity = 1;
            else {
                CDispatcher_SendError2Router(m->owner, msg_polarity);
                err = 1;
            }
        }
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_initialPower, str_ON, &value, &len) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getString);
            err = 1;
        } else if (StarRec_PAL_strcmp(value, str_OFF) == 0)
            m->initialPower = 2;
        else if (StarRec_PAL_strcmp(value, str_ON) == 0)
            m->initialPower = 4;
        else {
            CDispatcher_SendError2Router(m->owner, msg_initialPower);
            err = 1;
        }
        if (m->config != 0) {
            if (ConfigMgr_GetValueStringDef(m->config, 0, key_defaultPower, str_empty, &value, &len) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_getInt);
                err = 1;
            } else if (StarRec_PAL_strcmp(value, str_OFF) == 0)
                m->initialPower = 2;
            else if (StarRec_PAL_strcmp(value, str_ON) == 0)
                m->initialPower = 4;
        }
        if (Config_GetInt(cfg, m->info->component, key_wakeUpRetries, 0, 1, 10000, 10, &val) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else
            m->wakeUpRetries = val;
        if (Config_GetInt(cfg, m->info->component, key_wakeUpDelay, 0, 15, 300, 30, &val) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_getInt);
            err = 1;
        } else
            m->wakeUpDelay = val * 10;
    }
    return err;
}

static __inline__ int sNetAccess_RegisterCallbacks(struct NetAccess *const m)
{
    int err = 0;
    struct NetAccessCall *p;
    int go;

    if (m == 0)
        err = 1;
    else {
        p = netAccess_calls;
        go = (p->name != 0) & !err;
        for (;;) {
            if (!go)
                break;
            if (CDispatcher_AddCallMsgListener(m->owner, m->info->service, p->name, p->a, p->b, p->cb, m) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_addListener);
                err = 1;
            }
            p++;
            go = (p->name != 0) & !err;
        }
    }
    return err;
}

int NetAccess_Init(struct NetAccess **pp, void *owner, void *cfg, struct NetAccessInfo *info)
{
    int ret = 0;
    char buf[256];
    struct NetAccess *m = 0;
    int state = 1;
    int i;
    int j;
    int resets;
    int n;
    struct NetAccessPort *port;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof(struct NetAccess))) == 0) {
        CDispatcher_SendError2Router(owner, msg_malloc);
        ret = 1;
    } else {
        m->owner = owner;
        m->escThread = 0;
        m->info = info;
        m->escSema = 0;
        m->mutex44 = 0;
        m->mutex54 = 0;
        m->restoreRunning = 0;
        m->escRunning = 0;
        m->portType = 1;
        m->io = 0;
        m->config = 0;
        m->readThread = 0;
        m->powerThread = 0;
        m->updateThread = 0;
        m->restoreThread = 0;
        m->readSema = 0;
        m->powerSema = 0;
        m->updateSema = 0;
        m->restoreSema = 0;
        m->mutex18 = 0;
        m->mutex28 = 0;
        m->readRunning = 0;
        m->powerRunning = 0;
        m->updateRunning = 0;
        m->nad = 0;
        m->ctrlDevice = 0;
        m->nadName = 0;
        m->buf16c = 0;
        m->buf174 = 0;
        m->buf170 = 0;
        m->settingsFile = 0;
        m->cmds = 0;
        m->fa0 = 98;
        m->f98 = 0;
        m->f9c = 0;
        m->f17c = 0;
        m->f180 = 0;
        m->wakeUpDelay = -1;
        m->wakeUpRetries = -1;
        m->f19c = -1;
        m->f1a0 = -1;
        m->f184 = 0;
        m->f188 = 0;
        m->powerStatus = 0;
        m->initialPower = 0;
        m->sema1a4 = 0;
        m->f1a8 = 0;
        m->f1ac = 1;
        m->f1b0 = 0;
        m->gcf53c = 0;
        m->gcf540 = 0;
        m->f3c4 = 0;
        m->f3c8 = 0;
        m->nmux = 1;
        m->f510 = 0;
        m->f518 = 0;
        m->f51c = 0;
        m->f50c = 0;
        m->f520 = 0;
        m->channels = 0;
        m->buf3cc = 0;
        m->codecMgr = 0;
        m->buf3d0 = 0;
        m->eventMgr = 0;
        for (i = 0; i < 4; i++) {
            m->readResp[i] = 0;
            m->readPending[i] = 0;
            m->queues[i] = 0;
        }
        for (j = 0; j <= 4; j++) {
            port = &m->port[j];
            port->f38 = 0;
            port->flag = 0;
            port->open = 0;
            port->owned = 0;
            StarRec_PAL_memset(port->fc, 0, sizeof(port->fc));
            StarRec_PAL_memset(port->f14, 0, sizeof(port->f14));
            port->f14[0] = 0;
        }
        StarRec_PAL_memset(&m->onOff, 0, sizeof(m->onOff));
        StarRec_PAL_memset(&m->reset, 0, sizeof(m->reset));
        StarRec_PAL_memset(&m->statusLine, 0, sizeof(m->statusLine));
        StarRec_PAL_memset(&m->enable, 0, sizeof(m->enable));
        StarRec_PAL_memset(m->log, 0, sizeof(m->log));
        StarRec_PAL_memset(m->f528, 0, sizeof(m->f528));
        StarRec_PAL_memset(m->f1b4, 0, sizeof(m->f1b4));
        if (sNetAccess_CheckDefValues(m, cfg) != 0) {
            CDispatcher_SendError2Router(owner, msg_checkDef);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex18) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutex);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex28) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutex);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex44) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutex);
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&m->mutex54) != 0) {
            CDispatcher_SendError2Router(owner, msg_mutex);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->readSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->powerSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->updateSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->restoreSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&m->escSema, 0) != 0) {
            CDispatcher_SendError2Router(owner, msg_sema);
            ret = 1;
        } else if (EventMgr_Init(&m->eventMgr, m->owner) != 0) {
            CDispatcher_SendError2Router(owner, msg_eventMgr);
            ret = 1;
        } else if (StarRec_StrCodecMgrInit((void **)&m->codecMgr, netAccess_codecs) != 0) {
            CDispatcher_SendError2Router(owner, msg_codec);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->readThread, str_processThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->powerThread, str_powerThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->updateThread, str_updateThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->restoreThread, str_restoreThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (StarRec_PAL_ThreadInit(&m->escThread, str_escThread, 3) != 0) {
            CDispatcher_SendError2Router(owner, msg_threadInit);
            ret = 1;
        } else if (sNetAccess_RegisterCallbacks(m) != 0) {
            CDispatcher_SendError2Router(owner, msg_regCb);
            ret = 1;
        }
        n = m->nmux == 0 ? 1 : m->nmux;
        for (i = 0; i < n; i++) {
            if (MsgQueue_Init(&m->queues[i], 32) != 0) {
                CDispatcher_SendError2Router(owner, msg_msgQueue);
                ret = 1;
                break;
            }
        }
        if (ret == 0) {
            switch (StarRec_PAL_NADOpen(&m->nad, m->ctrlDevice, m->onOff, m->reset, m->statusLine, m->enable)) {
            case 1:
                CDispatcher_SendError2Router(owner, msg_nadOpen);
                break;
            case 0:
                if (StarRec_PAL_NADEnableOutputs(m->nad, 0) != 0)
                    CDispatcher_SendInfo2Router(m->owner, msg_enableOutputs);
                state = StarRec_PAL_NADGetPowerState(m->nad);
                if (state != 1) {
                    CDispatcher_SendInfo2Router(m->owner, msg_nadOn);
                    resets = 0;
                    do {
                        StarRec_PAL_msleep(100);
                        if (StarRec_PAL_NADReset(m->nad) == 0) {
                            StarRec_PAL_msleep(10);
                            resets++;
                            state = StarRec_PAL_NADGetPowerState(m->nad);
                        } else {
                            resets = 2;
                            CDispatcher_SendError2Router(m->owner, msg_nadReset);
                            m->powerStatus = 0;
                        }
                    } while ((state != 1) & (resets <= 1));
                    if (state == 1) {
                        StarRec_PAL_sprintf(buf, fmt_nadOff, resets);
                        CDispatcher_SendInfo2Router(m->owner, buf);
                        m->powerStatus = 2;
                    } else {
                        StarRec_PAL_sprintf(buf, fmt_nadStillOn, resets);
                        CDispatcher_SendInfo2Router(m->owner, buf);
                        m->powerStatus = 0;
                        CDispatcher_SendInfo2Router(m->owner, msg_nadNotAvail);
                        m->f180 = 1;
                    }
                } else
                    m->powerStatus = 2;
                if (StarRec_PAL_ThreadCreate(m->powerThread, sNetAccess_NADPowerThread, m) != 0) {
                    CDispatcher_SendError2Router(owner, msg_threadCreate);
                    ret = 1;
                } else
                    m->powerRunning = 1;
                break;
            }
        }
        if (ret == 0)
            *pp = m;
        else
            NetAccess_DeInit(&m);
    }
    return ret;
}
