#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "resmgr.h"

#define DEFAULT_UNIT 0
#define DEFAULT_NPARTS_MAX 2
#define DEFAULT_MSG_MAX 128
#define DEFAULT_BUS_SPEED 100000

int i2c_parse_options(resmgr_opts_t *opts, int argc, char *argv[])
{
    int i;
    int n = 1;
    char *arg;
    char *val;
    char *opt;

    if (opts != NULL && argv != NULL) {
        opts->unit = DEFAULT_UNIT;
        opts->nparts_max = DEFAULT_NPARTS_MAX;
        opts->msg_max = DEFAULT_MSG_MAX;
        opts->bus_speed = DEFAULT_BUS_SPEED;
        for (i = 1; i < argc; i++) {
            arg = argv[i];
            if (arg[0] != '-' || arg[1] != '-' || arg[2] == '\0') {
                n++;
                continue;
            }
            argv[n] = argv[i + 1];
            opt = &arg[2];
            val = &arg[3];
            if (*val == '\0') {
                i++;
                if (i >= argc) {
                    val = NULL;
                } else {
                    val = argv[i];
                    if (*val == '-')
                        val = NULL;
                }
            }
            if (val != NULL)
                argv[n] = argv[i + 1];
            switch (*opt) {
            case 'u':
                if (val == NULL) {
                    fprintf(stderr, "%s: Missing argument for '--%c'\n", argv[0], *opt);
                    return -1;
                }
                opts->unit = strtoimax(val, NULL, 0);
                break;
            case 'b':
                if (val == NULL) {
                    fprintf(stderr, "%s: Missing argument for '--%c'\n", argv[0], *opt);
                    return -1;
                }
                opts->bus_speed = strtoul(val, NULL, 0);
                break;
            case 'n':
                if (val == NULL) {
                    fprintf(stderr, "%s: Missing argument for '--%c'\n", argv[0], *opt);
                    return -1;
                }
                opts->nparts_max = strtoimax(val, NULL, 0);
                break;
            case 'm':
                if (val == NULL) {
                    fprintf(stderr, "%s: Missing argument for '--%c'\n", argv[0], *opt);
                    return -1;
                }
                opts->msg_max = strtoul(val, NULL, 0);
                break;
            default:
                fprintf(stderr, "%s: Unrecognized option '--%c'\n", argv[0], *opt);
                return -1;
            }
        }
        if (opts->msg_max < 32)
            opts->msg_max = 28;
        if (opts->nparts_max < 2)
            opts->nparts_max = 2;
        optind = 1;
        return n;
    }
    return -1;
}
