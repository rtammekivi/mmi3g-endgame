#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/slog.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "srv-starter.h"

config_t config = { -1, 0, 0, 0, 0, stderr, stderr };

void sigterm(int sig);

void usage(int argc, char *argv[])
{
    if (argv != NULL) {
        fprintf(stderr, "\n%s - Process launch manager (version core %d.%d.%d)\n", argv[0], 1, 2, 250);
        fprintf(stderr, "\n%s -c filename.cfg [options] &\n", argv[0]);
        fprintf(stderr, "\nOptions:\n");
        fprintf(stderr, " -c path      Full path to xml configuration file\n");
        fprintf(stderr, " -h           Help message\n");
        fprintf(stderr, " -o           Observe daemons\n");
        fprintf(stderr, " -p number    Set priority level of this process\n");
        fprintf(stderr, " -v           Increase verbosity level\n");
        fprintf(stderr, " -g           Send debug output to slog (default stderr)\n");
        fprintf(stderr, " -e           Send error output to slog (default stderr)\n");
        fprintf(stderr, " -d           Enable debug mode (default disabled)\n");
        fprintf(stderr, " -s           show status at termination on stdout\n");
        fprintf(stderr, "\nExamples:\n");
        fprintf(stderr, "%s -c filename.cfg -v &\n", argv[0]);
    }
}

int main(int argc, char *argv[])
{
    char path[1025];
    struct stat st;
    struct starter_info *info;
    int c;

    TraceEvent(_NTO_TRACE_INSERTSUSEREVENT, 142, 0, 0);
    memset(path, 0, sizeof(path) - 1);
    info = malloc(sizeof(*info));
    if (info == NULL) {
        utils_error(_SLOG_CRITICAL, "malloc() failed in 'sinfo' ERRNO: '%s'", strerror(errno));
        exit(1);
    }
    memset(info, 0, sizeof(*info));
    do {
        c = getopt(argc, argv, "c:dhop:vges");
        switch (c) {
        case 'c':
            sscanf(optarg, "%s", path);
            break;
        case 'd':
            config.debug = 1;
            break;
        case 'h':
            usage(argc, argv);
            exit(0);
            break;
        case 'o':
            config.observe = 1;
            break;
        case 'p':
            sscanf(optarg, "%d", &config.priority);
            utils_setPriority(config.priority);
            break;
        case 'v':
            config.verbose++;
            break;
        case 'g':
            config.dbg = NULL;
            break;
        case 'e':
            config.err = NULL;
            break;
        case 's':
            config.status = 1;
            break;
        }
    } while (c != -1);
    if (stat("/dev/starter/start", &st) != -1) {
        utils_error(_SLOG_CRITICAL, "srv-starter already running");
        exit(1);
    }
    if (config.verbose) {
        utils_debug("\nService Starter QNX - Process launch manager (version core %d.%d.%d)\n", 1, 2, 250);
    }
    utils_blockSignal(SIGTERM, 1);
    utils_blockSignal(SIGCHLD, 0);
    signal(SIGTERM, sigterm);
    sconfig_init(&info->sconfig, path);
    resmgr_init(info);
    startmgr_init(info);
    resmgr_start(info);
    return 0;
}

void sigterm(int sig)
{
    if (config.verbose) {
        utils_debug("%s", "Received SIGTERM");
    }
    status_print("signal_handler");
    startmgr_shutdown();
}
