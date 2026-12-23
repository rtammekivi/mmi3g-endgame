#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/slog.h>
#include "vdev-medialaunch.h"

static char *config_opts[] = {
    "vendor", "device", "protocol", "serial_num", "blk", "cam", "disk", "umass", "qnx4", "dos", "cd", "smask",
    "mount", "driver", "type", "args", "netif", "netip", "netmsk", NULL,
};

int load_config(char *file)
{
    char buf[1024];
    char *p;
    char *opts;
    char *value;
    struct ml_cfg *cfg;
    int ret = 0;
    int version = -1;
    FILE *fp = NULL;
    const char *v = NULL;

    if (file == NULL) {
        slogf(12, _SLOG_ERROR, "%s: No config file specified", progname);
        ret = ENOENT;
    } else if ((fp = fopen64(file, "r")) == NULL) {
        slogf(12, _SLOG_ERROR, "%s: Could not open config file %s (%x)", progname, file, strerror(errno));
        ret = ENOENT;
    } else {
        if (fgets(buf, 1024, fp) != NULL) {
            if ((v = strstr(buf, "VERSION=")) != NULL) {
                if ((version = atoi(v + 8)) < 2)
                    slogf(12, _SLOG_ERROR, "%s: config file requires update [used: %d] [reqd: %d] ", progname,
                          version, 2);
                else
                    version = 0;
            }
        }
        if (version != 0)
            exit(-1);
        while (fgets(buf, 1024, fp) != NULL) {
            if ((cfg = calloc(1, sizeof(*cfg))) == NULL) {
                ret = ENOMEM;
                break;
            }
            cfg->line = strdup(buf);
            cfg->vendor = 0xffff;
            cfg->device = 0xffff;
            p = cfg->line;
            while (*p == ' ' || *p == '\t')
                p++;
            if (*p == '\r' || *p == 0x1a || *p == '\0' || *p == '\n' || *p == '#')
                continue;
            opts = p;
            while (*p == '\r' || *p == 0x1a || (*p != '\0' && *p != '\n' && *p != '#'))
                p++;
            *p = '\0';
            while (*opts != '\0') {
                p = opts;
                switch (getsubopt(&opts, config_opts, &value)) {
                case 0:
                    cfg->vendor = strtoul(value, NULL, 0);
                    break;
                case 1:
                    cfg->device = strtoul(value, NULL, 0);
                    break;
                case 2:
                    cfg->protocol = strtoul(value, NULL, 0);
                    break;
                case 3:
                    cfg->serial_num = value;
                    break;
                case 4:
                    cfg->blk = value;
                    break;
                case 5:
                    cfg->cam = value;
                    break;
                case 7:
                    cfg->umass = value;
                    break;
                case 6:
                    cfg->disk = value;
                    break;
                case 8:
                    cfg->qnx4 = value;
                    break;
                case 9:
                    cfg->dos = value;
                    break;
                case 10:
                    cfg->cd = value;
                    break;
                case 11:
                    cfg->smask = value;
                    break;
                case 12:
                    cfg->mount = value;
                    break;
                case 13:
                    cfg->driver = value;
                    break;
                case 15:
                    cfg->args = value;
                    break;
                case 14:
                    cfg->type = value;
                    break;
                case 16:
                    cfg->en_start = strtoul(value, NULL, 0);
                    break;
                case 17:
                    cfg->ip = value;
                    break;
                case 18:
                    cfg->netmask = value;
                    break;
                }
            }
            TAILQ_INSERT_TAIL(&ml_state.cfgs, cfg, link);
        }
    }
    if (fp != NULL)
        fclose(fp);
    return ret;
}

struct ml_cfg *find_config(unsigned vendor, unsigned device, const char *type)
{
    struct ml_cfg *cfg = NULL;

    TAILQ_FOREACH(cfg, &ml_state.cfgs, link) {
        if (cfg->vendor == vendor && cfg->device == device)
            break;
        if (cfg->vendor == 0xffff && cfg->device == 0xffff && strcmp(type, cfg->type) == 0)
            break;
    }
    return cfg;
}

int free_config(void)
{
    struct ml_cfg *cfg;
    struct ml_cfg *next;

    cfg = TAILQ_FIRST(&ml_state.cfgs);
    while (cfg != NULL) {
        next = TAILQ_NEXT(cfg, link);
        free(cfg->line);
        free(cfg);
        cfg = next;
    }
    return 0;
}
