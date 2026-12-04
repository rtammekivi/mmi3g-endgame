/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *str;
} dynstring_t;

struct SamService {
    const char *name;
    int f4;
    int f8;
    int f12;
    void *transport;
};

struct SamConfig {
    int f0;
    int f4;
    int f8;
    struct SamService *services;
};

struct DdsPort {
    int f0;
    int port;
};

struct DdsCfg {
    int f0;
    int f4;
    int f8;
    struct DdsPort *port;
};

struct DdsTransport {
    int f0;
    struct DdsCfg *cfg;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_printf(const char *fmt, ...) __asm__("FUN_080471c8");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int strtoi(const char *s, int len, int *value) __asm__("strtoi");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int StarRec_PAL_SemaDeInit(void **s) __asm__("FUN_080480a8");
int SAM_Init(void **sam, struct SamConfig *cfg) __asm__("FUN_0804672c");
int SAM_Run(void *sam) __asm__("FUN_08047d44");
int SAM_Stop(void *sam) __asm__("FUN_08047f04");
int SAM_DeInit(void **sam) __asm__("FUN_08049148");
int SSSConfigMgr_Request(const char *file, void **cfg) __asm__("FUN_08047d0c");
int SSSConfigMgr_Free(void **cfg) __asm__("FUN_08047ac0");
int ConfigMgr_SetValueStringElem(void *cfg, const char *section, const char *key, const char *value)
    __asm__("FUN_08048ad4");

extern struct SamConfig sam_config __asm__("d_0839e030");
extern struct DdsTransport dds_transport __asm__("d_0839ed04");
extern struct DdsTransport nodds_transport __asm__("d_0839e464");
extern char config_file[100] __asm__("d_0839e484");
extern dynstring_t *channel_names __asm__("d_0839ed00");
extern void *main_sema __asm__("d_0839ecfc");

extern const char opt_debug[] __asm__("d_0823e524");
extern const char str_dds[] __asm__("d_0823e528");
extern const char str_nodds[] __asm__("s_0823e52c");
extern const char msg_debugFailed[] __asm__("s_0823e534");
extern const char opt_port[] __asm__("d_0823e554");
extern const char msg_portFailed[] __asm__("s_0823e558");
extern const char opt_file[] __asm__("d_0823e578");
extern const char msg_fileFailed[] __asm__("s_0823e57c");
extern const char opt_channels[] __asm__("d_0823e5a8");
extern const char fmt_first[] __asm__("d_0823e5ac");
extern const char fmt_next[] __asm__("d_0823e5b0");
extern const char msg_channelsFailed[] __asm__("s_0823e5b4");
extern const char msg_usage[] __asm__("s_0823e5dc");
extern const char msg_start[] __asm__("s_0823ee20");
extern const char msg_semInitFailed[] __asm__("s_0823ee4c");
extern const char msg_samInitFailed[] __asm__("s_0823ee70");
extern const char msg_cfgRequestFailed[] __asm__("s_0823ee90");
extern const char str_sam[] __asm__("d_0823eec0");
extern const char str_channelNames[] __asm__("s_0823eec4");
extern const char msg_cfgSetFailed[] __asm__("s_0823eed4");
extern const char msg_samRunFailed[] __asm__("s_0823eef8");
extern const char msg_samRunning[] __asm__("s_0823ef10");
extern const char msg_semWaitFailed[] __asm__("s_0823ef28");
extern const char msg_samStopFailed[] __asm__("s_0823ef4c");
extern const char msg_samStopped[] __asm__("s_0823ef68");
extern const char msg_samDeInitFailed[] __asm__("s_0823ef80");
extern const char msg_samDeInitialized[] __asm__("s_0823efa0");
extern const char msg_semDeInitFailed[] __asm__("s_0823efbc");
extern const char msg_cfgFreeFailed[] __asm__("s_0823efe4");
extern const char msg_dynFreeFailed[] __asm__("s_0823f010");

int main(int argc, char **argv) __asm__("main");

static int Main_SetDebugMode(const char *mode)
{
    struct SamService *s = sam_config.services;
    int ok;

    if (StarRec_PAL_strcmp(mode, str_dds) == 0) {
        s->transport = &dds_transport;
        ok = 1;
    } else if (StarRec_PAL_strcmp(mode, str_nodds) == 0) {
        s->transport = &nodds_transport;
        ok = 1;
    } else
        ok = 0;
    return ok;
}

static int Main_SetPort(const char *str)
{
    int port = 0;
    int ok;

    if (strtoi(str, StarRec_PAL_strlen(str), &port) != 0) {
        dds_transport.cfg->port->port = port;
        ok = 1;
    } else
        ok = 0;
    return ok;
}

static int Main_SetConfigFile(const char *file)
{
    int ret = 0;

    if (*file == 0 || StarRec_PAL_strlen(file) > 100)
        ret = -1;
    else {
        StarRec_PAL_memset(config_file, 0, 100);
        StarRec_PAL_strcpy(config_file, file);
    }
    return ret;
}

static int Main_SetChannels(char **argv, int i)
{
    dynstring_t **names = &channel_names;
    int err = 0;
    int found;
    int j;
    struct SamService *e;

    if (argv == 0)
        err = -1;
    else if (i == 0)
        err = -1;
    else if (channel_names != 0)
        err = -1;
    else if (dynstring_init(&channel_names) != 0)
        err = -1;
    else {
        j = i;
        while ((argv[j] != 0) & (err == 0)) {
            e = sam_config.services;
            found = 0;
            while (((err == 0) & (found != 1)) && e != 0 && e->name != 0) {
                if (StarRec_PAL_strcmp(argv[j], e->name) == 0) {
                    int r;
                    if (j == i) {
                        register dynstring_t **p __asm__("r2") = &channel_names;
                        r = dynstring_sprintf(*p, fmt_first, argv[j]);
                    }
                    else
                        r = dynstring_sprintf(channel_names, fmt_next, argv[j]);
                    if (r != 0)
                        err = -1;
                    if (err == 0)
                        found = 1;
                } else
                    e++;
            }
            if (found == 0)
                err = -1;
            j++;
        }
        if (err != 0)
            dynstring_free(names);
    }
    return err;
}

int main(int argc, char **argv)
{
    void *sam = 0;
    void *cfg = 0;
    int ret = 0;
    int i;

    if (argc > 1) {
        i = 1;
        while ((argv[i] != 0) & (ret == 0)) {
            if (StarRec_PAL_strcmp(argv[i], opt_debug) == 0 && argv[i + 1] != 0) {
                if (!Main_SetDebugMode(argv[i + 1])) {
                    StarRec_PAL_printf(msg_debugFailed);
                    ret = -1;
                }
                i++;
            } else if (StarRec_PAL_strcmp(argv[i], opt_port) == 0 && argv[i + 1] != 0) {
                if (!Main_SetPort(argv[i + 1])) {
                    StarRec_PAL_printf(msg_portFailed);
                    ret = -1;
                }
                i++;
            } else if (StarRec_PAL_strcmp(argv[i], opt_file) == 0 && argv[i + 1] != 0) {
                if ((ret = Main_SetConfigFile(argv[i + 1])) != 0)
                    StarRec_PAL_printf(msg_fileFailed);
                i++;
            } else if (StarRec_PAL_strcmp(argv[i], opt_channels) == 0 && argv[i + 1] != 0) {
                if (Main_SetChannels(argv, i + 1) != 0) {
                    StarRec_PAL_printf(msg_channelsFailed);
                    ret = -1;
                }
                break;
            } else {
                StarRec_PAL_printf(msg_usage);
                return 0;
            }
            i++;
        }
    }
    if (ret == 0) {
        StarRec_PAL_printf(msg_start, config_file);
        if (StarRec_PAL_SemaInit(&main_sema, 0) != 0) {
            StarRec_PAL_printf(msg_semInitFailed);
            ret = -1;
        } else if (SAM_Init(&sam, &sam_config) != 0) {
            StarRec_PAL_printf(msg_samInitFailed);
            ret = -1;
        } else {
            if (channel_names != 0) {
                if (SSSConfigMgr_Request(config_file, &cfg) != 0) {
                    StarRec_PAL_printf(msg_cfgRequestFailed);
                    ret = -1;
                } else if (ConfigMgr_SetValueStringElem(cfg, str_sam, str_channelNames, channel_names->str) != 0) {
                    StarRec_PAL_printf(msg_cfgSetFailed);
                    ret = -1;
                }
            }
            if (SAM_Run(sam) != 0) {
                StarRec_PAL_printf(msg_samRunFailed);
                ret = -1;
            } else {
                StarRec_PAL_printf(msg_samRunning);
                if (StarRec_PAL_SemaWait(main_sema) != 0) {
                    StarRec_PAL_printf(msg_semWaitFailed);
                    ret = -1;
                } else if (SAM_Stop(sam) != 0) {
                    StarRec_PAL_printf(msg_samStopFailed);
                    ret = -1;
                } else {
                    StarRec_PAL_printf(msg_samStopped);
                    if (SAM_DeInit(&sam) != 0) {
                        StarRec_PAL_printf(msg_samDeInitFailed);
                        ret = -1;
                    } else
                        StarRec_PAL_printf(msg_samDeInitialized);
                }
            }
        }
    }
    if (main_sema != 0 && StarRec_PAL_SemaDeInit(&main_sema) != 0) {
        StarRec_PAL_printf(msg_semDeInitFailed);
        ret = -1;
    }
    if (cfg != 0 && SSSConfigMgr_Free(&cfg) != 0) {
        StarRec_PAL_printf(msg_cfgFreeFailed);
        ret = -1;
    }
    if (channel_names != 0 && dynstring_free(&channel_names) != 0) {
        StarRec_PAL_printf(msg_dynFreeFailed);
        ret = -1;
    }
    return ret;
}
