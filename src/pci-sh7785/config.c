#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>

#define SLOGC_PCI 17

#define PCI_SLOTS 16
#define PCI_PINS 8

struct cfg_cmd {
    const char *name;
    int (*func)(int argc, char **argv);
};

extern int pci_slogf(int code, int severity, const char *fmt, ...) __asm__("FUN_08042980");
extern int pcicr_valid(int value) __asm__("FUN_0804e3a0");

extern int pci_irq[PCI_SLOTS][PCI_PINS] __asm__("d_080525fc");
extern int pci_irq_level[PCI_SLOTS][PCI_PINS] __asm__("d_080527fc");
extern int pci_pcicr __asm__("d_0805229c");
extern int pci_pciltm __asm__("d_08052298");
extern int cfg_argc __asm__("d_080522f0");
extern char *cfg_argv[] __asm__("d_080522f4");
extern char cfg_line[80] __asm__("d_080522a0");

int pci_default_board = 1;

const int pci_default_irq[PCI_SLOTS][PCI_PINS] = {
    { 0x2031, 0x2034, 0x2033, 0x2032, -1, -1, -1, -1 },
    { 0x2032, 0x2031, 0x2034, 0x2033, -1, -1, -1, -1 },
    { 0x2033, 0x2032, 0x2031, 0x2034, -1, -1, -1, -1 },
    { 0x2034, 0x2033, 0x2032, 0x2031, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
};

static int cmd_setirq(int argc, char **argv)
{
    int c;
    int slot = -1, func = -1, irq = -1, level = 0;

    while ((c = getopt(cfg_argc, cfg_argv, "s:f:i:l:")) != -1) {
        switch (c) {
        case 's':
            slot = strtol(optarg, NULL, 0);
            break;
        case 'f':
            func = strtol(optarg, NULL, 0);
            break;
        case 'i':
            irq = strtol(optarg, NULL, 0);
            break;
        case 'l':
            level = strtol(optarg, NULL, 0);
            break;
        default:
            pci_slogf(SLOGC_PCI, 11, "PCI config: setirq: invalid option '%c'", c);
            break;
        }
    }
    if (slot == -1 || func == -1 || irq == -1 || slot >= PCI_SLOTS || func >= PCI_PINS) {
        pci_slogf(SLOGC_PCI, 3, "entry \"setirq -s %d -f %d -i %d\" discarded", slot, func, irq);
        return 0;
    }
    pci_irq[slot][func] = irq;
    pci_irq_level[slot][func] = level;
    return 0;
}

static int cmd_board(int argc, char **argv)
{
    pci_default_board = 1;
    return 0;
}

static int cmd_pcicr(int argc, char **argv)
{
    int value;

    if (argc == 2 && (value = strtol(argv[1], NULL, 0)) >= 0 && pcicr_valid(value)) {
        pci_slogf(SLOGC_PCI, 3, "PCI: PCICR override=0x%x", value);
        pci_pcicr = value | 1;
        return 0;
    }
    pci_slogf(SLOGC_PCI, 11, "PCI config: invalid or missing '%s' option value", argv[0]);
    return -1;
}

static int cmd_pciltm(int argc, char **argv)
{
    int value;

    if (argc == 2 && (value = strtol(argv[1], NULL, 0)) >= 0) {
        pci_slogf(SLOGC_PCI, 3, "PCI: PCILTM override=0x%x", value);
        pci_pciltm = value;
        return 0;
    }
    pci_slogf(SLOGC_PCI, 11, "PCI config: invalid or missing '%s' option value", argv[0]);
    return 0;
}

static int cmd_unknown(int argc, char **argv)
{
    pci_slogf(SLOGC_PCI, 11, "PCI config: unknown command \"%s\"", cfg_argv[0]);
    return -1;
}

struct cfg_cmd pci_cfg_cmds[] = {
    { "setirq", cmd_setirq },
    { "is_sdk", cmd_board },
    { "is_edosk7780", cmd_board },
    { "is_sdk7785", cmd_board },
    { "pcicr", cmd_pcicr },
    { "pciltm", cmd_pciltm },
    { NULL, cmd_unknown },
};

int load_config(const char *file)
{
    char buf[160];
    struct cfg_cmd *cmd;
    int i, j, k, n, start, any;
    FILE *fp;
    char *p;

    for (i = 0; i < PCI_SLOTS; i++)
        for (j = 0; j < PCI_PINS; j++)
            pci_irq[i][j] = -1;
    if (file != NULL) {
        if ((fp = fopen(file, "r")) == NULL) {
fail:
            pci_slogf(SLOGC_PCI, 10, "%s: %s", file, strerror(errno));
            return -1;
        }
    } else {
        file = "/proc/boot/pci.cfg";
        if ((fp = fopen(file, "r")) == NULL) {
            memcpy(pci_irq, pci_default_irq, sizeof(pci_irq));
            pci_slogf(SLOGC_PCI, 5, "default config file not found, use EDOSK7780 configuration");
            pci_default_board = 1;
            return 0;
        }
    }
    pci_default_board = 0;
    for (;;) {
        if (fgets(cfg_line, sizeof(cfg_line), fp) == NULL) {
            if (feof(fp)) {
                fclose(fp);
                for (i = 0; i < PCI_SLOTS; i++) {
                    any = 0;
                    n = snprintf(buf, sizeof(buf) - 1, "PCI IRQ slot %d ", i);
                    for (j = 0; j < PCI_PINS - 1; j++) {
                        if (pci_irq[i][j] == -1)
                            continue;
                        any = 1;
                        n += snprintf(buf + n, sizeof(buf) - 1 - n, " %d:%x", j, pci_irq[i][j]);
                    }
                    if (any)
                        pci_slogf(SLOGC_PCI, 5, "%s", buf);
                }
                return 0;
            }
            if (ferror(fp))
                goto fail;
        }
        if (strlen(cfg_line) == sizeof(cfg_line) - 1) {
            pci_slogf(SLOGC_PCI, 10, "%s: line too long", file);
            return -1;
        }
        if ((p = strchr(cfg_line, '#')) != NULL)
            *p = '\0';
        for (cfg_argc = k = 0, start = 1; cfg_line[k] != '\0'; k++) {
            if (isspace(cfg_line[k])) {
                cfg_line[k] = '\0';
                start = 1;
            } else if (start) {
                cfg_argv[cfg_argc++] = &cfg_line[k];
                start = 0;
            }
        }
        if (cfg_argc == 0)
            continue;
        for (cmd = pci_cfg_cmds; cmd->name != NULL; cmd++)
            if (strcmp(cmd->name, cfg_argv[0]) == 0)
                break;
        optind = 1;
        if (cmd->func(cfg_argc, cfg_argv) != 0) {
            pci_slogf(SLOGC_PCI, 10, "%s: error during command execution", file);
            break;
        }
    }
    fclose(fp);
    return -1;
}
