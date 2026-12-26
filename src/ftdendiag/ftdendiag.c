#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <process.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/cpt.h>
#include <sys/dcmd_cam.h>
#include <sys/slog.h>

#define HB_SLOG_MAJOR 20001
#define HB_SLOG_CODE(minor) ((minor) << 20 | HB_SLOG_MAJOR)

#define CDB_LEN 12
#define SENSE_LEN 19
#define TIMEOUT_MS 30000

#define DATA_IN 0U
#define DATA_OUT 1U
#define DATA_NONE 2U

enum { OPT_NONE, OPT_DECK_MECH_DIAG };

typedef struct {
    int option;
    int verbose;
    char device[50];
    char reserved[52];
    char speed;
} atapi_options_t;

typedef struct {
    int fd;
    char direction;
    unsigned char *data;
    int datalen;
    unsigned char cdb[CDB_LEN];
    int status;
    unsigned char sense[SENSE_LEN];
    char reserved[51];
    char device[50];
    int timeout;
    int cdblen;
    char speed;
} atapi_cmd_t;

typedef struct {
    CAM_PASS_THRU cpt;
    unsigned char sense[SENSE_LEN];
    unsigned char data[1];
} pass_thru_t;

#define PASS_THRU_HDR ((int)&((pass_thru_t *)0)->data)

extern char *__progname;

unsigned char slogSeverity = _SLOG_INFO;

void hb_slogi(int code, int severity, int nargs, ...)
{
    int ret = 0;
    va_list ap;

    if (severity <= slogSeverity) {
        va_start(ap, nargs);
        ret = slogi(code, severity, nargs, ap);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
}

void hb_slogb(int code, int severity, void *data, int size)
{
    int ret = 0;

    if (severity <= slogSeverity) {
        ret = slogb(code, severity, data, size);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
}

void hb_slogf(int code, int severity, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= slogSeverity) {
        if ((buf = malloc(strlen(fmt) + prefixlen + 3)) != NULL) {
            strcpy(buf, __progname);
            buf[prefixlen] = ':';
            buf[prefixlen + 1] = ' ';
            strcpy(&buf[prefixlen + 2], fmt);
            va_start(ap, fmt);
            ret = vslogf(code, severity, buf, ap);
            free(buf);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

static void hb_slogf_intern(int code, int severity, const char *fmt, va_list ap)
{
    int ret = 0;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= slogSeverity) {
        if ((buf = malloc(strlen(fmt) + prefixlen + 3)) != NULL) {
            strcpy(buf, __progname);
            buf[prefixlen] = ':';
            buf[prefixlen + 1] = ' ';
            strcpy(&buf[prefixlen + 2], fmt);
            ret = vslogf(code, severity, buf, ap);
            free(buf);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void hb_slogf_error(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_slogf_intern(HB_SLOG_CODE(0), _SLOG_ERROR, fmt, ap);
}

void hb_slogf_warning(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_slogf_intern(HB_SLOG_CODE(0), _SLOG_WARNING, fmt, ap);
}

void hb_slogf_info(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_slogf_intern(HB_SLOG_CODE(0), _SLOG_INFO, fmt, ap);
}

void hbSlogProcessStart(void)
{
    hb_slogf(HB_SLOG_CODE(1), _SLOG_INFO, "process started PID=0x%08X", getpid());
}

void hbSlogProcessTerminate(void)
{
    hb_slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=0x%08X", getpid());
}

const char _QNX_info[256] = "";

char *progName = "ften-deckdiag";
const char VERSION_TEXT1[] = "v0.0";
const char VERSION_TEXT2[] = "Dec 11 2013 09:21:48";
const unsigned char FTEN_ATAPI_DECK_MECH_DIA_CMD[CDB_LEN] = { 0xf9 };

void generic_atapi_cmd(atapi_cmd_t *cmd, atapi_options_t *opts)
{
    pass_thru_t *pass;
    int size;
    int i;

    if (cmd == NULL) {
        printf("%s: Null pointer error...\n", __FUNCTION__);
        return;
    }
    size = cmd->datalen + PASS_THRU_HDR;
    if ((pass = malloc(size)) == NULL) {
        printf("%s: Malloc failed...\n", __FUNCTION__);
        return;
    }
    memset(pass, 0, size);
    pass->cpt.cam_data_ptr = PASS_THRU_HDR;
    pass->cpt.cam_sense_ptr = sizeof(pass->cpt);
    pass->cpt.cam_dxfer_len = cmd->datalen;
    pass->cpt.cam_sense_len = sizeof(pass->sense);
    pass->cpt.cam_timeout = cmd->timeout;
    if (cmd->direction == DATA_NONE)
        pass->cpt.cam_flags = CAM_DIR_NONE;
    if (cmd->direction == DATA_IN)
        pass->cpt.cam_flags = CAM_DIR_IN;
    if (cmd->direction == DATA_OUT) {
        memcpy(pass->data, cmd->data, cmd->datalen);
        pass->cpt.cam_flags = CAM_DIR_OUT;
    }
    if (cmd->cdblen == CDB_LEN)
        pass->cpt.cam_cdb_len = CDB_LEN;
    if (opts->verbose)
        printf("\nRequest cmd info: ");
    for (i = 0; i < pass->cpt.cam_cdb_len; i++) {
        pass->cpt.cam_cdb[i] = cmd->cdb[i];
        if (opts->verbose)
            printf("0x%X ", pass->cpt.cam_cdb[i]);
    }
    if (opts->verbose)
        printf("\n\n");
    if ((cmd->status = devctl(cmd->fd, DCMD_CAM_PASS_THRU, pass, size, NULL)) != EOK) {
        fprintf(stderr, "%s: devctl command failed: %s\n", __FUNCTION__, strerror(cmd->status));
        exit(1);
    }
    memcpy(cmd->sense, pass->sense, sizeof(cmd->sense));
    if (cmd->datalen != 0)
        memcpy(cmd->data, pass->data, cmd->datalen);
    if (cmd->sense[2] != 0) {
        cmd->status = -1;
        printf("Request cmd failed: SenseKey: %02x asc: %02x ascq: %02x\n\n", cmd->sense[2], cmd->sense[12],
               cmd->sense[13]);
    } else {
        if (opts->verbose)
            printf("Request cmd success: SenseKey: %02x asc: %02x ascq: %02x\n\n", cmd->sense[2], cmd->sense[12],
                   cmd->sense[13]);
        cmd->status = 0;
    }
    free(pass);
}

static char *get_QNX_info(char *key)
{
    int len;
    const char *p;
    const char *end;

    if (key != NULL) {
        len = strlen(key);
        p = _QNX_info;
        end = p + sizeof(_QNX_info);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return (char *)p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}

void ften_deck_mech_diagnostic(atapi_cmd_t *cmd, atapi_options_t *opts)
{
    int i;
    int k;

    if (opts->verbose)
        printf("\n***FTEN Deck mechanism diagnostic cmd***\n");
    if (cmd == NULL) {
        printf("%s: Null pointer error...\n", __FUNCTION__);
        return;
    }
    cmd->cdblen = CDB_LEN;
    for (i = 0; i < cmd->cdblen; i++)
        cmd->cdb[i] = FTEN_ATAPI_DECK_MECH_DIA_CMD[i];
    generic_atapi_cmd(cmd, opts);
    if (cmd->status != -1) {
        printf("Response data: ");
        for (k = 0; k < 2; k++)
            printf("%X ", cmd->data[k]);
    }
    printf("\n\n");
}

static void atapi_help(int status)
{
    FILE *out = status != 0 ? stderr : stdout;

    fprintf(out, "\n%s - set/get CD/DVD drive parameters- Version %s, by Ramanna Madival.\n\n", progName, VERSION_TEXT1);
    fprintf(out, "Usage:  %s  [options] -A[devName]\n\n", progName);
    fprintf(out, "[devName]:  -A /dev/cam0/000 ATAPI device Name\n\n");
    fprintf(out, "[Options]:\n -d   deck mech diagnostic-ften\n -h   Help\n\n");
    exit(status);
}

int atapi_options(int argc, char *argv[], atapi_options_t *opts)
{
    int ret = 1;
    int c;

    if (argv != NULL && opts != NULL) {
        memset(opts, 0, sizeof(*opts));
        if (argc > 0) {
            while ((c = getopt(argc, argv, "A:dhR:sv")) != -1 && opts->option == OPT_NONE) {
                switch (c) {
                case 'A':
                    strncpy(opts->device, optarg, sizeof(opts->device));
                    break;
                case 'h':
                    atapi_help(0);
                    break;
                case 'd':
                    opts->option = OPT_DECK_MECH_DIAG;
                    break;
                case 'v':
                    opts->verbose++;
                    break;
                default:
                    printf("Error: Unknown option '%c', try again!\n", c);
                    atapi_help(-1);
                    break;
                }
            }
            if (opts->device[0] == '\0') {
                strncpy(opts->device, "/dev/cam0/000", sizeof(opts->device));
                ret = 1;
            }
            if (opts->option == OPT_NONE) {
                printf("Options missing, refer usage\n");
                atapi_help(-1);
            }
        } else {
            printf("%s: command line parameters missing!", __FUNCTION__);
            ret = 0;
        }
    } else {
        printf("%s: Null pointer error...!", __FUNCTION__);
        ret = 0;
    }
    if (ret == 0)
        atapi_help(-1);
    return ret;
}

int main(int argc, char *argv[])
{
    atapi_cmd_t cmd;
    atapi_options_t opts;
    int fd;

    if (opts.verbose)
        printf("\n%s started: Version: %s from %s \n\n", progName, VERSION_TEXT1, VERSION_TEXT2);
    if (opts.verbose)
        hb_slogf_info("Label: %s QNX: %s Built: %s", get_QNX_info("PLABEL"), get_QNX_info("QNX_LABEL"),
                      get_QNX_info("DATE"));
    atapi_options(argc, argv, &opts);
    memset(&cmd, 0, sizeof(cmd));
    cmd.timeout = TIMEOUT_MS;
    strcpy(cmd.device, opts.device);
    cmd.speed = opts.speed;
    fd = open(cmd.device, O_RDONLY);
    cmd.fd = fd;
    if (fd == -1) {
        printf("Error, cannot open device %s\n", cmd.device);
        exit(fd);
    }
    if (opts.verbose)
        printf("Device open[%s] success\n", cmd.device);
    cmd.direction = DATA_IN;
    cmd.datalen = 2;
    if ((cmd.data = malloc(2)) == NULL) {
        printf("Malloc failed...\n");
        exit(-1);
    }
    memset(cmd.data, 0, 2);
    if (opts.option == OPT_DECK_MECH_DIAG) {
        ften_deck_mech_diagnostic(&cmd, &opts);
    } else {
        printf("Invalid option '%d'! Try again....\n", opts.option);
        atapi_help(-1);
    }
    close(cmd.fd);
    return 0;
}
