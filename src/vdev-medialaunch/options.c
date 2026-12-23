#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sched.h>
#include <pthread.h>
#include "vdev-medialaunch.h"

struct ml_state ml_state __attribute__((aligned(8))) = { { 0 } };
pthread_mutex_t massctrl_mutex = { 0 };
struct ml_attr ml_attr __attribute__((aligned(8))) = { { 0 } };
struct ml_clients clients = { 0 };
struct ml_cards cards = { 0 };
pthread_mutex_t dev_attr_mutex = { 0 };

char *dos_parts[] = {
    "t1", "t4", "t6", "t11", "t12", "t14", "t16",
    "t1.1", "t4.1", "t6.1", "t11.1", "t12.1", "t14.1", "t16.1",
    "t1.2", "t4.2", "t6.2", "t11.2", "t12.2", "t14.2", "t16.2",
    "t1.3", "t4.3", "t6.3", "t11.3", "t12.3", "t14.3", "t16.3",
    "t1.4", "t4.4", "t6.4", "t11.4", "t12.4", "t14.4", "t16.4",
    "t1.5", "t4.5", "t6.5", "t11.5", "t12.5", "t14.5", "t16.5",
    "t1.6", "t4.6", "t6.6", "t11.6", "t12.6", "t14.6", "t16.6",
    "t1.7", "t4.7", "t6.7", "t11.7", "t12.7", "t14.7", "t16.7",
    "t1.8", "t4.8", "t6.8", "t11.8", "t12.8", "t14.8", "t16.8",
    "t1.9", "t4.9", "t6.9", "t11.9", "t12.9", "t14.9", "t16.9",
    NULL,
};

char *qnx_parts[] = {
    "t77", "t78", "t79",
    "t77.1", "t78.1", "t79.1",
    "t77.2", "t78.2", "t79.2",
    "t77.3", "t78.3", "t79.3",
    NULL,
};

char *dos_hidden_parts[] = {
    "t22", "t27", "t28", "t29", "t17", "t20",
    "t22.1", "t27.1", "t28.1", "t29.1", "t17.1", "t20.1",
    "t22.2", "t27.2", "t28.2", "t29.2", "t17.2", "t20.2",
    "t22.3", "t27.3", "t28.3", "t29.3", "t17.3", "t20.3",
    "t22.4", "t27.4", "t28.4", "t29.4", "t17.4", "t20.4",
    "t22.5", "t27.5", "t28.5", "t29.5", "t17.5", "t20.5",
    "t22.6", "t27.6", "t28.6", "t29.6", "t17.6", "t20.6",
    "t22.7", "t27.7", "t28.7", "t29.7", "t17.7", "t20.7",
    "t22.8", "t27.8", "t28.8", "t29.8", "t17.8", "t20.8",
    "t22.9", "t27.9", "t28.9", "t29.9", "t17.9", "t20.9",
    NULL,
};

char *bad_parts[] = { "t7.1", "t131.1", "t7.2", "t131.2", "t7.3", "t131.3", NULL };

void init_globals(void)
{
    pthread_mutexattr_t attr;

    progname = strdup("vdev-medialaunch");
    terminate = 0;
    drvopts = NULL;
    serial_delay = 0;
    TAILQ_INIT(&ml_state.cfgs);
    TAILQ_INIT(&ml_state.devs);
    TAILQ_INIT(&ml_attr.pending);
    TAILQ_INIT(&clients);
    TAILQ_INIT(&cards);
    ml_attr.umass_ignore = 0;
    ml_attr.mtp_ignore = 0;
    ml_attr.serial_ignore = 0;
    ml_attr.net_ignore = 0;
    ml_attr.card_ignore = 0;
    ml_attr.dhcp = 0;
    ml_attr.net_path = strdup("/dev/io-net");
    ml_attr.net_free = 1;
    ml_attr.net_pending = 0;
    ml_attr.net_ready = 1;
    ml_attr.umass_free = 50;
    ml_attr.usb_path = strdup("/dev/io-usb/io-usb");
    ml_attr.usb_ready = 1;
    ml_attr.umass_ignored = 0;
    ml_attr.serial_free = 1;
    ml_attr.card_path = strdup("/dev/io-sdc/io-sdc");
    ml_attr.card_free = 1;
    ml_attr.ctrl.mount_flags = 0x10;
    ml_attr.ctrl.str[0] = NULL;
    ml_attr.ctrl.str[2] = NULL;
    ml_attr.ctrl.str[1] = NULL;
    ml_attr.ctrl.timestamps = 0;
    ml_attr.ctrl.cfgfile = strdup("/etc/config/umass-enum.cfg");
    ml_attr.ctrl.dev_ign_off = 1;
    ml_attr.ctrl.hub_detect = 0;
    ml_attr.ctrl.poll = 2000;
    usb_parm.argc = ml_attr.ctrl.argc;
    usb_parm.argv = ml_attr.ctrl.argv;
    ml_state.prefix = strdup("usb\0");
    ml_state.max_luns = 4;
    ml_state.verbosity = 1;
    if (pthread_mutexattr_init(&attr) != EOK)
        ml_log(0x8000, 1, 1, "%s: pthread_mutexattr_init:<%s>", progname, strerror(errno));
    if (pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_ERRORCHECK) != EOK)
        ml_log(0x8000, 1, 1, "%s: pthread_mutexattr_settype:<%s>", progname, strerror(errno));
    if (pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT) != EOK)
        ml_log(0x8000, 1, 1, "%s: pthread_mutexattr_setprotocol:<%s>", progname, strerror(errno));
    if (pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_PRIVATE) != EOK)
        ml_log(0x8000, 1, 1, "%s: ppthread_mutexattr_setpshared:<%s>", progname, strerror(errno));
    if (pthread_mutex_init(&dev_attr_mutex, &attr) != EOK || pthread_mutex_init(&massctrl_mutex, &attr) != EOK)
        ml_log(0x8000, 1, 1, "%s: pthread_mutex_init:<%s>", progname, strerror(errno));
}

void read_config(void)
{
    if (load_config(ml_attr.ctrl.cfgfile) != 0) {
        ml_log(0x8000, 1, 2, "%s: - Error reading config file", progname);
        exit(-1);
    }
}

void parse_options(void)
{
    int c;
    char *s = NULL;
    char *args = NULL;
    char *opts;
    char *value;
    char *ignore[] = { "usbmsd", "usbpfs", "usbser", "usbnet", "sdcard", NULL };
    char *hub[] = { "disable_doh", "poll", "hub_detect", NULL };

    while ((c = getopt(ml_attr.ctrl.argc, ml_attr.ctrl.argv, "Aadf:h:H:I:l:m:n:N:p:P:r:Rs:Tvw:")) != -1) {
        switch (c) {
        case 'A':
            ml_state.flags |= 8;
            break;
        case 'a':
            ml_state.flags |= 1;
            break;
        case 'd':
            ml_attr.dhcp = 1;
            break;
        case 'f':
            if (optarg != NULL)
                ml_attr.ctrl.cfgfile = strdup(optarg);
            break;
        case 'h':
            if (optarg != NULL) {
                drvopts = calloc(1, sizeof(*drvopts));
                if ((s = strstr(optarg, "blk")) != NULL) {
                    s += 4;
                    args = strdup(s);
                    drvopts->blk.args = args;
                    drvopts->blk.set = 1;
                } else if ((s = strstr(optarg, "cam")) != NULL) {
                    s += 4;
                    args = strdup(s);
                    drvopts->cam.args = args;
                    drvopts->cam.set = 1;
                } else if ((s = strstr(optarg, "umass")) != NULL) {
                    s += 6;
                    args = strdup(s);
                    drvopts->umass.args = args;
                    drvopts->umass.set = 1;
                } else if ((s = strstr(optarg, "dos")) != NULL) {
                    s += 4;
                    args = strdup(s);
                    drvopts->dos.args = args;
                    drvopts->dos.set = 1;
                } else if ((s = strstr(optarg, "qnx")) != NULL) {
                    s += 4;
                    args = strdup(s);
                    drvopts->qnx.args = args;
                    drvopts->qnx.set = 1;
                } else if ((s = strstr(optarg, "disk")) != NULL) {
                    s += 5;
                    args = strdup(s);
                    drvopts->disk.args = args;
                    drvopts->disk.set = 1;
                } else if ((s = strstr(optarg, "char")) != NULL) {
                    s += 5;
                    args = strdup(s);
                    drvopts->serial.args = args;
                    drvopts->serial.set = 1;
                } else if ((s = strstr(optarg, "net")) != NULL) {
                    s += 4;
                    args = strdup(s);
                    drvopts->net.args = args;
                    drvopts->net.set = 1;
                }
            }
            break;
        case 'H':
            opts = strdup(optarg);
            while (*opts != '\0') {
                switch (getsubopt(&opts, hub, &value)) {
                case 0:
                    ml_attr.ctrl.dev_ign_off = 0;
                    break;
                case 2:
                    ml_attr.ctrl.hub_detect = 1;
                    break;
                case 1:
                    ml_attr.ctrl.poll = strtoul(value, NULL, 0);
                    break;
                }
            }
            break;
        case 'I':
            if (optarg != NULL) {
                opts = strdup(optarg);
                while (*opts != '\0') {
                    switch (getsubopt(&opts, ignore, &value)) {
                    case 0:
                        ml_attr.umass_ignore = 1;
                        break;
                    case 1:
                        ml_attr.mtp_ignore = 1;
                        break;
                    case 2:
                        ml_attr.serial_ignore = 1;
                        break;
                    case 3:
                        ml_attr.net_ignore = 1;
                        break;
                    case 4:
                        ml_attr.card_ignore = 1;
                        break;
                    }
                }
            }
            break;
        case 'l':
            if (optarg != NULL)
                ml_state.max_luns = strtoul(optarg, NULL, 0);
            break;
        case 'm':
            if (optarg != NULL)
                ml_state.prefix = strdup(optarg);
            break;
        case 'n':
            if (optarg != NULL)
                ml_attr.umass_free = strtoul(optarg, NULL, 0);
            break;
        case 'N':
            if (optarg != NULL)
                ml_attr.net_free = strtoul(optarg, NULL, 0);
            break;
        case 'p':
            if (setprio(0, strtol(optarg, NULL, 0)) == -1)
                ml_log(0x8000, 1, 1, "%s: - Error setting priority !", progname);
            break;
        case 'P':
            if (optarg != NULL)
                serial_delay = strtol(optarg, NULL, 0);
            break;
        case 'r':
            ml_state.stack = optarg;
            break;
        case 'R':
            ml_attr.ctrl.mount_flags = 1;
            break;
        case 's':
            if (optarg != NULL) {
                usb_parm.path = strdup(optarg);
                ml_attr.usb_path = strdup(optarg);
            }
            break;
        case 'T':
            ml_attr.ctrl.timestamps = 1;
            break;
        case 'v':
            ml_state.verbosity++;
            break;
        case 'w':
            if (optarg != NULL)
                usb_parm.connect_wait = strtol(optarg, NULL, 0);
            break;
        default:
            ml_log(0x8000, 1, 2, "%s: - Invalid option: %c ", progname, c);
            break;
        }
    }
}
