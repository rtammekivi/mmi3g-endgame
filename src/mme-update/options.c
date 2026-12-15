#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/slog.h>
#include <sys/neutrino.h>
#include "mme-update.h"

int mode = 2;
int use_qdb = 0;
char *exclude = NULL;
int exclude_set = 0;
unsigned usb_links = 0;
unsigned sd_links = 0;
unsigned sd0_links = 0;
unsigned sd1_links = 0;
char *progname;
unsigned max_sd0_links;
TAILQ_HEAD(link_map, link_entry) link_map;
qdb_hdl_t *db;
int unused;
char *signature;
unsigned max_sd1_links;
unsigned max_usb_links;
unsigned max_sd_links;
int fd;

int parse_options(int argc, char *argv[])
{
    int c;
    int master = 0;
    char *dbname = NULL;
    char buf[20];
    int clear = 0;

    max_usb_links = 2;
    max_sd_links = 2;
    max_sd1_links = 1;
    max_sd0_links = 1;
    mode = 2;
    while ((c = getopt(argc, argv, "MS:u:s:E:n:N:cP:")) != -1) {
        memset(buf, 0, sizeof(buf));
        switch (c) {
        case 'M':
            if (write(fd, itoa(8, buf, 10), strlen(buf) + 1) == -1)
                slogf(0x8000, 1, "%s: write() failed: %s \n", progname, strerror(errno));
            master = 1;
            break;
        case 'S':
            if (optarg) {
                if (!strcmp("static", optarg))
                    mode = 1;
                else
                    mode = 2;
            }
            if (write(fd, itoa(441, buf, 10), strlen(buf) + 1) == -1)
                slogf(0x8000, 1, "%s: write() failed: %s \n", progname, strerror(errno));
            master = 1;
            break;
        case 'u':
            if (optarg) {
                dbname = strdup(optarg);
                use_qdb = 1;
            }
            break;
        case 'c':
            clear = 1;
            break;
        case 'n':
            if (optarg)
                max_usb_links = strtol(optarg, NULL, 0);
            break;
        case 'N':
            if (optarg)
                max_sd_links = strtol(optarg, NULL, 0);
            break;
        case 's':
            if (optarg)
                signature = strdup(optarg);
            break;
        case 'P':
            if (optarg) {
                if (setprio(0, strtol(optarg, NULL, 0)) == -1)
                    slogf(0x8000, 1, "%s: - Error setting priority !", progname);
            }
            break;
        case 'E':
            exclude = optarg ? strdup(optarg) : "";
            exclude_set = 1;
            break;
        }
    }
    if (master != 1) {
        fprintf(stderr, " Either -M or -S must be specified\n");
        return -1;
    }
    if (use_qdb) {
        if ((db = qdb_connect(dbname, 0)) == NULL) {
            fprintf(stderr, " qdb_connect() failed! \n");
            return -1;
        }
    }
    if (use_qdb && clear && qdb_statement(db, "DELETE FROM devices;") == -1) {
        fprintf(stderr, " qdb_statement(DELETE) failed\n");
        return -1;
    }
    init_link_map();
    return 0;
}
