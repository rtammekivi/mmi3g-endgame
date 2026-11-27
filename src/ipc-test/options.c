#include "ipc-test.h"

static const char info[256] =
    "NAME=ipc-test\0"
    "DATE=2006/11/03_12-10-21_UTC\0"
    "HOST=OEKAP84H\0"
    "USER=TLink\0"
    "PLABEL=PL_qnx_ipc-test_06445A\0"
    "QNX_VERSION=632\0"
    "QNX_LABEL=RL_qnx_os_632_PSP1_06233A\0"
    "GCC_VERSION=3.4.4\0"
    "CPU=sh";

void init_cfg(void)
{
    unsigned int i;

    strcpy(cfg.name, "ipc");
    cfg.channel = 2;
    cfg.mode = -1;
    cfg.prio = 100;
    cfg.delay = 0;
    cfg.onoff = -1;
    cfg.verbose = 0;
    cfg.interval = 0;
    cfg.count = 0;
    cfg.length = 254;
    for (i = 0; i < cfg.length; i++)
        cfg.data[i] = i;
}

void print_cfg(void)
{
    unsigned int i;

    printf("   Name      : %s\n", cfg.name);
    printf("   Channel   : %i\n", cfg.channel);
    printf("   Priority  : %u\n", cfg.prio);
    printf("   Exit delay: %u\n", cfg.delay);
    printf("   Verbose   : %i\n", cfg.verbose);
    if (cfg.mode & O_WRONLY) {
        printf("   Interval  : %i\n", cfg.interval);
        printf("   Count     : %i\n", cfg.count);
        printf("   Length    : %u\n", cfg.length);
        printf("   Data      :");
        for (i = 0; i < cfg.length; i++)
            printf(" %02X", cfg.data[i]);
        printf("\n");
    } else {
        printf("   Length    : %u\n", cfg.length);
    }
}

void parse_args(int argc, char *argv[])
{
    unsigned int val;
    int flags = 0;
    int show = 0;
    int block = 0;
    int c;

    while ((c = getopt(argc, argv, "c:rwbn:p:o:vd:l:")) != -1) {
        switch (c) {
        case 'c':
            sscanf(optarg, "%u", &val);
            cfg.channel = val;
            show = 1;
            break;
        case 'r':
            flags |= 1;
            break;
        case 'w':
            flags |= 2;
            break;
        case 'b':
            block = 1;
            break;
        case 'n':
            sscanf(optarg, "%s", cfg.name);
            break;
        case 'p':
            sscanf(optarg, "%u", &val);
            cfg.prio = val;
            break;
        case 'o':
            sscanf(optarg, "%u", &cfg.onoff);
            break;
        case 'd':
            sscanf(optarg, "%u", &cfg.delay);
            break;
        case 'l':
            sscanf(optarg, "%u", &cfg.length);
            break;
        case 'v':
            cfg.verbose = 1;
            break;
        }
    }
    switch (flags) {
    case 1:
        cfg.mode = O_RDONLY;
        if (!block)
            cfg.mode |= O_NONBLOCK;
        break;
    case 2:
        cfg.mode = O_WRONLY;
        break;
    case 3:
        cfg.mode = O_RDWR;
        break;
    }
    argv += optind;
    if (*argv && argc == 2)
        run_script(*argv);
    if (show == 1)
        print_cfg();
}
