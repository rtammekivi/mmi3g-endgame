#define OPTIONS_OWNER
#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <sched.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "info.h"
#include "log.h"
#include "sdc_card.h"
#include "sim.h"

#define MEDIALAUNCHER "/dev/medialauncher"
#define EXIT(code)                                                                                                   \
    do {                                                                                                             \
        LOG_ERROR("%s: exit(%d)", __progname, code);                                                                 \
        exit(code);                                                                                                  \
    } while (0)

typedef struct {
    int type;
    int sub_type;
    uint16_t vid;
    uint16_t did;
    uint32_t speed;
    char name[64];
    uint32_t serial;
    uint32_t reserved54;
    uint32_t reserved58;
    char diskname[60];
    uint32_t flags;
} media_info_t;

#define DCMD_MEDIA_INSERT __DIOT(_DCMD_MISC, 5, media_info_t)
#define DCMD_MEDIA_REMOVE __DIOT(_DCMD_MISC, 6, media_info_t)

extern char *__progname;
extern int driver_priority;
extern sdc_ext_t sdc_ext;

int sdc_attach(int arg);
int sdc_sim_init(hba_t *hba);
static int sdc_parse(char *opts);

sim_entry_t sdc_sim_entry = { sdc_sim_init, sdc_action };
options_t options = { 0, 0, -1, -1, -1, 0, -1, -1, 0x1800, 66000000, -1, 21, 0, 0 };
static const cam_module_t sdc_module = { "sdc", sdc_parse, sdc_attach, sdc_detach };
static char *subopts[] = { "name", "automount", NULL };
static media_info_t media;

static inline int sdc_parse_disk(int argc, char **argv)
{
    char **args = calloc(argc + 1, sizeof(*args));
    char *opts;
    char *value;
    int rc;
    int i;

    for (i = 0; i < argc; i++)
        args[i] = strdup(argv[i]);
    i = 0;
    media.diskname[0] = '\0';
    for (; i < argc; i++) {
        char *arg = args[i];

        if (strcmp("disk", arg) == 0)
            break;
    }
    if (i >= argc - 1)
        rc = -1;
    else {
        opts = args[i + 1];
        while (*opts != '\0') {
            switch (getsubopt(&opts, subopts, &value)) {
            case 0:
                if (value == NULL) {
                    LOG_ERROR("disk option name needs a value");
                    rc = -1;
                    goto out;
                }
                LOG(0, _SLOG_INFO, "disk name=%s", value);
                if (strlen(value) >= 50) {
                    LOG_ERROR("disk name too long, must not exceed %d characters", 49);
                    rc = -1;
                    goto out;
                }
                strcpy(media.diskname, value);
                break;
            case 1:
                LOG_ERROR("you must not specify 'disk automount' if medialauncher is used");
                rc = -1;
                goto out;
            }
        }
        if (media.diskname[0] != '\0')
            rc = 0;
        else {
            LOG_ERROR("you must specify the 'disk name=<diskname> option");
            rc = -1;
        }
    }
out:
    for (i = 0; i < argc; i++)
        free(args[i]);
    free(args);
    return rc;
}

static inline __attribute__((always_inline)) int sdc_getopt(int argc, char **argv)
{
    int prio;
    int c;

    prio = 0;
    while ((c = getopt(argc, argv, "dvV:D:A:B:I:C:F:c:m:no:p:s:")) != -1) {
        switch (c) {
        case 'v':
            options.level++;
            break;
        case 'p':
            prio = atoi(optarg);
            break;
        case 'o':
            options.clock_gate = atoi(optarg);
            break;
        case 'n':
            options.medialauncher = 1;
            break;
        case 'm':
            options.max_freq = atoi(optarg);
            break;
        case 'd':
            options.severity = 8;
            break;
        case 'c':
            options.clock = atoi(optarg);
            break;
        case 'V':
            options.vendor = atoh(optarg);
            break;
        case 'I':
            options.irq = atoi(optarg);
            break;
        case 'F':
            options.dma_offset = strtoul(optarg, NULL, 0);
            break;
        case 'D':
            options.device = atoh(optarg);
            break;
        case 'C':
            options.dma_channel = strtoul(optarg, NULL, 0);
            break;
        case 'B':
            options.index = atoi(optarg);
            break;
        case 'A':
            options.id = atoh(optarg);
            break;
        default:
            return -1;
        }
    }
    if (options.medialauncher && sdc_parse_disk(argc, argv) != 0)
        return -1;
    if (prio > 0 && sched_get_priority_min(SCHED_RR) <= prio && sched_get_priority_max(SCHED_RR) >= prio)
        options.priority = prio;
    if (options.vendor == -1 || options.device == -1 || options.id == -1 || options.irq == -1)
        return -1;
    if ((unsigned)options.clock_gate > 1)
        return -1;
    if (options.clock_gate != 0) {
        LOG(0, _SLOG_WARNING, "!!! You are using the undocumented command line option -o !!!");
        LOG(0, _SLOG_WARNING, "Switching off the Card clock when the bus is idle");
        LOG(0, _SLOG_WARNING, "was not elaboratately tested, yet.");
        LOG(0, _SLOG_WARNING, "Use this option only for test purposes!");
    }
    return optind;
}

int main(int argc, char **argv)
{
    char version[256];
    int severity;
    int rc;

    driver_priority = getprio(0);
    memset(&sdc_ext, 0, sizeof(sdc_ext));
    severity = _SLOG_INFO;
    if (get_info("PLABEL") == NULL)
        severity = _SLOG_ERROR | 8;
    LOG(0, _SLOG_INFO, "%s: started, pid=%d", __progname, getpid());
    LOG(0, severity, "%s", version_string(version, sizeof(version)));
    if (sdc_getopt(argc, argv) < 0) {
        LOG(0, _SLOG_ERROR | 8, "invalid or missing command line option");
        EXIT(1);
    }
    rc = sdc_init(&sdc_ext);
    if (rc != 0) {
        LOG_ERROR("initialization failed: %s", strerror(rc));
        EXIT(1);
    }
    return cam_configure(&sdc_module, 1, argc, argv);
}

void sdc_free_hba(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    int slot = sdc->slot;

    dx_fini(&sdc->dx);
    sdc_ext.hba[slot] = NULL;
    free(sdc);
    free(hba);
}

static int sdc_parse(char *opts)
{
    if (*opts == '\0')
        return 0;
    LOG_ERROR("unexpected/invalid command line option(s): \"sdc %s\"", opts);
    return -1;
}

static int launcher_fd = -1;

static inline void media_set_type(sdc_info_t *info)
{
    media.type = 2;
    switch (info->type) {
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        media.sub_type = 0x1bb;
        break;
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        media.sub_type = 0x1b9;
        break;
    default:
        media.sub_type = 0x1c3;
        break;
    }
}

static inline int media_devctl(int insert)
{
    return devctl(launcher_fd, insert ? DCMD_MEDIA_INSERT : DCMD_MEDIA_REMOVE, &media, sizeof(media), NULL);
}

int sdc_notify_launcher(hba_t *hba, int event, const char *name)
{
    if (hba != NULL) {
        sdc_info_t *info = &hba->sdc->info;

        if (info != NULL) {
            media.flags = 0;
            switch (event) {
            case 3:
                media.flags = 0x1000;
            case 7:
                media_set_type(info);
                media.vid = 0;
                media.did = 0;
                media.speed = 0;
                if (name == NULL)
                    name = "error";
                strncpy(media.name, name, sizeof(media.name));
                media.serial = 0;
                media.reserved58 = 0;
                media.flags |= 0x100;
                break;
            case 1:
                media.flags = 0x1000;
            case 5:
                media_set_type(info);
                media.vid = info->mid;
                media.did = info->oemid;
                media.speed = info->speed;
                strncpy(media.name, info->name, sizeof(media.name));
                media.serial = info->serial;
                media.reserved58 = 0;
                media.flags |= info->write_protect != 0;
                break;
            }
        }
    }
    if (!options.medialauncher)
        return 0;
    LOG(0, _SLOG_INFO, "%s: ins:%d", __progname, event & 7);
    LOG(0, _SLOG_INFO, "%s: type:%d sub_type:%d vid:%x did:%x speed:%d", __progname, media.type, media.sub_type, media.vid,
        media.did, media.speed);
    LOG(0, _SLOG_INFO, "%s: product:'%s' s/n:%x", __progname, media.name, media.serial);
    LOG(0, _SLOG_INFO, "%s: diskname:'%s'", __progname, media.diskname);
    LOG(0, _SLOG_INFO, "%s: write prot.: %s", __progname, media.flags & 1 ? "true" : "false");
    LOG(0, _SLOG_INFO, "%s: device not used: %s", __progname, media.flags >> 8 & 1 ? "true" : "false");
    if (launcher_fd == -1) {
        launcher_fd = open(MEDIALAUNCHER, O_RDWR);
        if (launcher_fd == -1) {
            LOG_ERROR("%s: %s - %s", __progname, MEDIALAUNCHER, strerror(errno));
            return -1;
        }
    }
    if (media_devctl(event & 1) != 0) {
        LOG_ERROR("%s: %s - %s", __progname, MEDIALAUNCHER, strerror(errno));
        LOG(0, _SLOG_INFO, "%s: try to reopen/devctl %s", __progname, MEDIALAUNCHER);
        close(launcher_fd);
        launcher_fd = open(MEDIALAUNCHER, O_RDWR);
        if (launcher_fd == -1)
            return -1;
        if (media_devctl(event & 1) != 0) {
            close(launcher_fd);
            launcher_fd = -1;
            return -1;
        }
    }
    return 0;
}
