#include "usbPowerMonitor.h"

int parse_options(int argc, char *argv[])
{
    uintptr_t vaddr = 0;
    unsigned long addr = 0;
    uint32_t new_value = 0;
    unsigned i = 0;
    unsigned num_regs = 1;
    char *opts[] = { "addr", "num_regs", "new_value", "interval", "num_rootports", "switch_off_interval", NULL };
    int c;
    char *options;
    char *value;
    int nargc;
    int n;
    char **nargv;

    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s : Can't Get I/O rights, ThreadCtl(): %s", __progname,
                  strerror(errno));
        exit(1);
    }
    nargv = calloc(argc, sizeof(char *));
    n = 0;
    nargc = argc;
    while (argv && n < argc && argv[n]) {
        nargv[n] = strdup(argv[n]);
        n++;
    }
    while ((c = getopt(nargc, nargv, "r:w:m:vp:")) != -1) {
        switch (c) {
        case 'p':
            if (optarg)
                setprio(0, strtoul(optarg, NULL, 0));
            break;
        case 'v':
            verbose++;
            break;
        case 'r':
            options = optarg;
            while (*options) {
                switch (getsubopt(&options, opts, &value)) {
                case 0:
                    addr = strtoul(value, NULL, 0);
                    break;
                case 1:
                    num_regs = value ? strtoul(value, NULL, 0) : 1;
                    break;
                default:
                    fprintf(stderr, "%s : wrong suboption to -r \n", __progname);
                    break;
                }
            }
            vaddr = mmap_device_io(num_regs * 4, addr);
            for (i = 0; i < num_regs; i++)
                printf("Physical:%lx  Virtual:%lx  Value:%lx\n", addr + i * 4, vaddr + i * 4, in32(vaddr + i * 4));
            munmap_device_io(vaddr, num_regs * 4);
            break;
        case 'w':
            options = optarg;
            while (*options) {
                switch (getsubopt(&options, opts, &value)) {
                case 0:
                    addr = strtoul(value, NULL, 0);
                    break;
                case 2:
                    new_value = strtoul(value, NULL, 0);
                    break;
                default:
                    fprintf(stderr, "%s : wrong suboption to -w \n", __progname);
                    break;
                }
            }
            vaddr = mmap_device_io(4, addr);
            out32(vaddr, new_value);
            munmap_device_io(vaddr, 4);
            break;
        case 'm':
            options = optarg;
            monitor_mode = 1;
            while (*options) {
                switch (getsubopt(&options, opts, &value)) {
                case 3:
                    poll_interval = value ? strtoul(value, NULL, 0) : 5;
                    break;
                case 4:
                    num_rootports = value ? strtoul(value, NULL, 0) : 1;
                    break;
                case 5:
                    switch_off_interval = value ? strtoul(value, NULL, 0) : 300;
                    break;
                default:
                    fprintf(stderr, "%s : wrong suboption to -m \n", __progname);
                    break;
                }
            }
            break;
        default:
            fprintf(stderr, "%s : Incorrect command line parameter!\n", __progname);
            break;
        }
    }
    return 0;
}
