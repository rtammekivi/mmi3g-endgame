#include "proc_scriptlauncher.h"

static int verbose;

int options(int argc, char *argv[])
{
    int ret = 0;
    int c;
    unsigned long level;

    while ((c = getopt(argc, argv, "s:v")) != -1) {
        switch (c) {
        case 'v':
            verbose++;
            break;
        case 's':
            level = strtoul(optarg, NULL, 0);
            if (level > 7) {
                hb_error("Slog severity out of range 0...7");
                ret = -1;
            } else {
                hb_slog_level = level & 7;
            }
            break;
        }
    }
    return ret;
}
