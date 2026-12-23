#include <arpa/inet.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "addr_trace.h"
#include "conn.h"
#include "mc_log.h"

struct ifaddrs {
    struct ifaddrs *ifa_next;
    char *ifa_name;
    unsigned int ifa_flags;
    struct sockaddr *ifa_addr;
    struct sockaddr *ifa_netmask;
    struct sockaddr *ifa_dstaddr;
    void *ifa_data;
};

extern char multicored_version[] __asm__("d_080602cc");
extern char *log_wanted __asm__("d_08060030");
extern int log_size __asm__("d_08060034");
extern int log_toggle __asm__("d_08060038");
extern unsigned int mc_slog_scope __asm__("d_08060044");
extern unsigned short mc_config_flags __asm__("d_08060294");
extern unsigned int net_masks[] __asm__("d_080602d0");
extern char mc_console_path[0x80] __asm__("d_080602e0");
extern int mc_no_process_info __asm__("d_08060368");
extern const char *mc_mount_path __asm__("d_0806036c");
extern int net_nmasks __asm__("d_080603dc");
extern int net_sent[] __asm__("d_080603e0");
extern const char announce_text[] __asm__("d_080606cc");

unsigned int verbose_parse(unsigned int *flags, const char *options, int single) __asm__("FUN_0804bb60");
void multicons_set_state(multicons_t *mc, unsigned int level) __asm__("FUN_08047fc0");
void announce_init(conn_t *conn, const char *text) __asm__("FUN_08058960");
conn_buffers_t *conn_buffers_init(int size, int count) __asm__("FUN_0804a3e0");
conn_t *resmgr_connection_init(int port, void *poll, int quiet) __asm__("FUN_08053c20");
int addr_trace_add(struct ifaddrs *ifa, int unused) __asm__("FUN_08055700");
void options(int argc, char **argv) __asm__("FUN_0804bf20");

unsigned int verbose_parse(unsigned int *flags, const char *options, int single)
{
    const char *p = options;
    int c;
    int known;

    c = *p;
    while (c != 0) {
        known = 1;
        switch (c) {
        case 'v':
            *flags |= 0x80000;
            break;
        case '0':
            *flags |= 0x1;
            break;
        case 'B':
            *flags |= 0x1000;
            break;
        case 'L':
            *flags |= 0x20000;
            break;
        case 'M':
            *flags |= 0x4000;
            break;
        case 'T':
            *flags |= 0x100000;
            break;
        case 'b':
            *flags |= 0x2000;
            break;
        case 'c':
            *flags |= 0x100;
            break;
        case 'd':
            *flags |= 0x800;
            break;
        case 'g':
            *flags |= 0x2;
            break;
        case 'i':
            *flags |= 0x8;
            break;
        case 'l':
            *flags |= 0x4;
            break;
        case 'm':
            *flags |= 0x40;
            break;
        case 'n':
            *flags |= 0x400;
            break;
        case 'o':
            *flags |= 0x200;
            break;
        case 'p':
            *flags |= 0x10;
            break;
        case 'r':
            *flags |= 0x10000;
            break;
        case 's':
            *flags |= 0x20;
            break;
        case 't':
            *flags |= 0x80;
            break;
        case 'u':
            *flags |= 0x40000;
            break;
        default:
            known = 0;
            break;
        }
        if (!known)
            MC_DEBUG(0, 1, "verbose option '%c' not supported\n", *p);
        if (single)
            break;
        p++;
        c = *p;
    }
    return *flags;
}

void options(int argc, char **argv)
{
    int quiet;
    int n;
    int port;
    char count[8];
    struct ifaddrs ifa;
    char name[8];
    struct sockaddr addr;
    struct sockaddr mask;
    struct sockaddr dest;
    conn_t *conn;
    char *p;
    char c;
    int value;
    int i;

    quiet = 0;
    port = 0;
    addr_traces = NULL;
    memset(&ifa, 0, sizeof(ifa));
    memset(&addr, 0, sizeof(addr));
    memset(&mask, 0, sizeof(mask));
    memset(&dest, 0, sizeof(dest));
    ifa.ifa_name = name;
    ifa.ifa_addr = &addr;
    ifa.ifa_netmask = &mask;
    ifa.ifa_dstaddr = &dest;
    memset(count, 0, sizeof(count));
    multicored_version[0] = 4;
    multicored_version[1] = 1;
    mc_verbosity = 0;
    mc_features |= 0x47;
    mc_no_process_info = 0;
    net_nmasks = 0;
    log_wanted = NULL;
    log_toggle = 0;
    log_size = 0;
    for (i = 0; i < 4; i++) {
        net_masks[i] = -1;
        net_sent[i] = 0;
    }
    if (argc > 1 && argv != NULL) {
        while ((c = getopt(argc, argv, "D:F:L:MPQSTc:d:f:i:l:m:n:o:p:qrs:t:v?")) != -1) {
            switch (c) {
            case 'D':
                if (optarg != NULL) {
                    count[4]++;
                    if (count[4] < 4) {
                        if (mc_config.nconns < count[4]) {
                            conn = mc_config.conns[count[4] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[4] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[4] - 1];
                        value = atoi(optarg);
                        if (value > 4) {
                            MC_DEBUG(1, 1, "Max debuglevel is %d\n", 4);
                            value = 4;
                        } else if (value < 0) {
                            MC_DEBUG(1, 1, "Negative debuglevel, using default level %d\n", 1);
                            value = 1;
                        }
                        conn->desc->init_level = value;
                    }
                }
                break;
            case 'F':
                if (optarg != NULL) {
                    count[5]++;
                    if (count[5] < 4) {
                        if (mc_config.nconns < count[5]) {
                            conn = mc_config.conns[count[5] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[5] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[5] - 1];
                        value = atoi(optarg);
                        if (value > 4) {
                            MC_DEBUG(1, 1, "Max debuglevel is %d\n", 4);
                            value = 4;
                        } else if (value < 0) {
                            MC_DEBUG(1, 1, "Negative debuglevel, using default level %d\n", 1);
                            value = 1;
                        }
                        conn->desc->level = value;
                    }
                }
                break;
            case 'M':
                break;
            case 'Q':
                mc_features ^= 3;
                break;
            case 'S':
                mc_features ^= 0x40;
                break;
            case 'T':
                mc_features ^= 0x80;
                break;
            case 'P':
                mc_no_process_info = 1;
                break;
            case 'c':
                break;
            case 'f':
                if (optarg != NULL) {
                    log_wanted = strdup(optarg);
                    if (log_wanted == NULL) {
                        mc_print(0, "can't allocate memory in options(), exit..\n");
                        exit(-1);
                    }
                    if (!(mc_config_flags & 2))
                        mc_config_flags |= 2;
                }
                break;
            case 'g':
                mc_print(0, "Logfile toggling not supported\n");
                log_toggle = 1;
                break;
            case 'i':
                mc_print(0, "Sync messages currently disabled\n");
                if (optarg != NULL && net_nmasks < 4) {
                    n = 0;
                    i = 0;
                    name[0] = '\0';
                    for (p = optarg; ; p++) {
                        if (*p == ':' || *p == '\0') {
                            name[i] = '\0';
                            MC_DEBUG(1, 0x40000, "\tinterface\t%s\n", name);
                            p++;
                            n = 1;
                            break;
                        }
                        name[i] = *p;
                        i++;
                        if (i == 5) {
                            i = 0;
                            p = optarg;
                            name[0] = '\0';
                            break;
                        }
                    }
                    net_masks[net_nmasks] = htonl(inet_addr(p));
                    if (net_masks[net_nmasks] != -1) {
                        MC_DEBUG(1, 0x40000, "\taddress\t\t%08x\n", net_masks[net_nmasks]);
                        n++;
                        net_nmasks++;
                    } else {
                        MC_DEBUG(0, 0x40000, "\tinvalid or no address\n");
                    }
                    if (n > 0)
                        addr_trace_add(&ifa, 0x2000000);
                }
                break;
            case 'l':
                if (optarg != NULL)
                    verbose_parse(&mc_slog_scope, optarg, 0);
                break;
            case 'm':
                if (optarg != NULL) {
                    count[0]++;
                    if (count[0] < 4) {
                        if (mc_config.nconns < count[0]) {
                            conn = mc_config.conns[count[0] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[0] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[0] - 1];
                        conn->desc->f10 = strlen(optarg);
                        conn->desc->name = strdup(optarg);
                    }
                }
                break;
            case 'L':
                if (optarg != NULL) {
                    for (p = optarg; *p != '\0'; p++) {
                        switch (*p) {
                        case 'p':
                            mc_config_flags |= 0x2000;
                            break;
                        case 'w':
                            mc_config_flags |= 0x4000;
                            break;
                        default:
                            MC_DEBUG(0, 1, "logmode '%c' not supported\n", *p);
                            break;
                        }
                    }
                }
                break;
            case 'd':
                if (optarg != NULL) {
                    if (snprintf(mc_console_path, 0x80, "%s", optarg) > 0x7f) {
                        MC_DEBUG(0, 1, "fallback console name too long, using default\n");
                        snprintf(mc_console_path, 0x80, "%s", "/dev/ser1");
                    }
                }
                break;
            case 'n':
                if (optarg != NULL) {
                    count[1]++;
                    if (count[1] < 4) {
                        if (mc_config.nconns < count[1]) {
                            conn = mc_config.conns[count[1] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[1] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[1] - 1];
                        value = atoi(optarg);
                        if (value < 8) {
                            mc_print(0, "wrong number of buffers, using default\n");
                            value = 8;
                        }
                        conn->buffers = conn_buffers_init(0x5b4, value);
                    }
                }
                break;
            case 'o':
                if (optarg != NULL)
                    verbose_parse(&mc_scope, optarg, 0);
                break;
            case 'p':
                if (optarg != NULL) {
                    count[2]++;
                    if (count[2] < 4) {
                        if (mc_config.nconns < count[2]) {
                            conn = mc_config.conns[count[2] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[2] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[2] - 1];
                        value = atoi(optarg);
                        if (value > 0 && value < 0xffff)
                            conn->port = value;
                    }
                }
                break;
            case 'q':
                quiet = 1;
                break;
            case 'r':
                mc_features |= 0x20;
                break;
            case 's':
                if (optarg != NULL) {
                    log_size = atoi(optarg);
                    if (!(mc_config_flags & 2))
                        mc_config_flags |= 2;
                }
                break;
            case 't':
                if (optarg != NULL) {
                    count[3]++;
                    if (count[3] < 4) {
                        if (mc_config.nconns < count[3]) {
                            conn = mc_config.conns[count[3] - 1];
                            if (conn == NULL)
                                mc_config.conns[count[3] - 1] = resmgr_connection_init(0x353, mc_config.poll, 0);
                            mc_config.nconns++;
                        }
                        conn = mc_config.conns[count[3] - 1];
                        value = atoi(optarg);
                        if (value >= 0)
                            conn->startup_time = value * 1000;
                    }
                }
                break;
            case 'v':
                if (mc_verbosity < 4)
                    mc_verbosity++;
                else
                    MC_DEBUG(1, 1, "max verbosity is %d\n", 4);
                break;
            default:
                MC_DEBUG(0, 1, "unknown option\n");
                exit(-1);
            }
        }
    }
    i = 0;
    if ((mc_config_flags & 2) && log_wanted != NULL && log_size == 0)
        log_size = 0x7d000;
    for (; i < mc_config.nconns; i++) {
        conn = mc_config.conns[i];
        if (conn->desc->name == NULL) {
            mc_print(0, "NO mountpoint for connection %d\n", i + 1);
            exit(-1);
        }
        if (conn->buffers == NULL) {
            mc_print(0, "using default number of buffers (%d)\n", 8);
            conn->buffers = conn_buffers_init(0x5b4, 8);
        }
        if (mc_config_flags & 2)
            mc_config.conns[i]->file_state |= 2;
        if (conn->port == 0x353 && i > 0) {
            if (port == 0)
                port = conn->port;
            conn->port = ++port;
        }
        port = conn->port;
        if (conn->buffers == NULL) {
            mc_print(0, "using default number of buffers (%d)\n", 8);
            conn->buffers = conn_buffers_init(0x5b4, 8);
        }
        multicons_set_state(conn->multicons, conn->desc->init_level);
        announce_init(conn, announce_text);
    }
    mc_mount_path = mc_config.conns[0]->desc->name;
    mc_console_open(quiet);
}
