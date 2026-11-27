#include "qnx.h"

#ifdef __USAGE
 -f mountpoint to flash system
 -p percentage free over stale (read devf-generic documentation)
 -c superseded count (also documentation)
 -t treshhold-size: trigger reclaims only if free space is < treshhold-size
 -r size (in k) to be freed
    forces a reclaim; after that there is size k of flash memory free
 -s [time in s] repeat measurement and reclaiming (if needed) every
    n seconds
 -d default - only trigger a devctl, which sets new values for the
    stale-over-free treshold and the supercount
 -v verbose
#endif

struct f3s_arrayinfo {
    int status;
    int spare[3];
};

struct f3s_partinfo {
    unsigned int info[7];
    unsigned int free_size;
    unsigned int stale_size;
    unsigned int spare;
};

struct f3s_reclaim_params {
    unsigned short supercount;
    unsigned short stale_over_free;
    unsigned short force;
    unsigned short spare;
};

#define DCMD_F3S_ARRAYINFO __DIOTF(_DCMD_F3S, 3, struct f3s_arrayinfo)
#define DCMD_F3S_PARTINFO __DIOTF(_DCMD_F3S, 4, struct f3s_partinfo)
#define DCMD_F3S_RECLAIM_PARAMS __DIOTF(_DCMD_F3S, 0x13, struct f3s_reclaim_params)

#define FLASH_BLOCK_SIZE 0x40000

int verbose = 0;

void usage(void)
{
    printf("mmi3g-flashctl\ncontrols the flashdriver devf-generic\n\n");
    printf("use with following options:\n"
           " -f [mountpoint to flash system]\n"
           " -p [percentage free over stale (read devf-generic documentation)]\n"
           " -c [superseded count (also documentation)]\n"
           " -t treshhold-size: trigger reclaims only if free space is < treshhold-size\n"
           " -r [size (in k) to be freed]\n"
           "    forces a reclaim; after that there is size k of flash memory free\n"
           " -d default - only trigger a devctl, which sets new values for the\n"
           "    stale-over-free treshold and the supercount\n"
           " -s [time in s] repeat measurement and reclaiming (if needed) every\n"
           "    n seconds\n"
           " -v verbose mode\n"
           " -h this message\n\n");
}

int set_params(int fd, int perc, int super)
{
    struct f3s_reclaim_params params;

    params.supercount = super;
    params.stale_over_free = perc;
    params.force = 1;
    devctl(fd, DCMD_F3S_RECLAIM_PARAMS, &params, sizeof(params), NULL);
}

int reclaim(int fd, int threshold, int size, int perc, int super)
{
    int ret;
    struct f3s_partinfo part;
    struct f3s_arrayinfo array;
    int unused[2];
    int blocks;
    int i;
    struct stat st;

    array.status = 0;
    if (devctl(fd, DCMD_F3S_ARRAYINFO, &array, sizeof(array), NULL) != 0) {
        fprintf(stderr, "mmi3g-flashctl: DCMD_F3S_ARRAYINFO failed\n");
        return -1;
    }
    ret = devctl(fd, DCMD_F3S_PARTINFO, &part, sizeof(part), NULL);
    if (ret != 0) {
        fprintf(stderr, "mmi3g-flashctl: DCMD_F3S_PARTINFO failed\n");
        return -1;
    }
    size = size << 10;
    threshold = threshold > 0 ? threshold * 1024 : size;
    if (part.free_size > threshold) {
        if (verbose)
            printf("mmi3g-flashctl: No reclaims neccessary; only setting params\n");
        set_params(fd, perc, super);
        return 0;
    }
    if (size > part.free_size + part.stale_size) {
        fprintf(stderr, "mmi3g-flashctl: Not enough flash memory available (max %dk)\n",
                (part.free_size + part.stale_size) >> 10);
        size = part.free_size + part.stale_size;
    }
    blocks = size - part.free_size;
    blocks = blocks >= 0 ? blocks / FLASH_BLOCK_SIZE + 1 : 0;
    if (blocks > 0) {
        printf("mmi3g-flashctl: Starting Reclaim for %d blocks\n", blocks);
        slogf(_SLOGC_FLASHCTL, _SLOG_INFO, "mmi3g-flashctl: Starting Reclaim for %d blocks", blocks);
    }
    for (i = 0; i < blocks; i++) {
        if (stat("/HBpersistence/SWDL/update.txt", &st) != -1) {
            printf("mmi3g-flashctl: aborting reclaim because a SWDL is started\n");
            i = blocks;
            close(fd);
            exit(0);
        }
        set_params(fd, perc, super);
        sleep(0);
    }
    slogf(_SLOGC_FLASHCTL, _SLOG_INFO, "mmi3g-flashctl: done");
    return 0;
}

int main(int argc, char *argv[])
{
    int unused = 0;
    int fd;
    int unused2;
    int c;
    char *filename = "";
    int size = 0;
    int perc = 0;
    int super = 0;
    int threshold = 0;
    int repeat = 0;
    int force = 0;

    while ((c = getopt(argc, argv, "f:p:c:t:r:ds:vh")) != -1) {
        switch (c) {
        case 'f':
            filename = optarg;
            break;
        case 'p':
            perc = strtol(optarg, NULL, 10);
            break;
        case 'c':
            super = strtol(optarg, NULL, 10);
            break;
        case 't':
            force = 1;
            threshold = strtol(optarg, NULL, 10);
            break;
        case 'r':
            force = 1;
            size = strtol(optarg, NULL, 10);
            break;
        case 'd':
            force = 0;
            break;
        case 's':
            repeat = strtol(optarg, NULL, 10);
            break;
        case 'h':
            usage();
            return 0;
        case 'v':
            verbose++;
            break;
        default:
            printf("Unkown options, use...\n");
            usage();
            return 0;
        }
    }
    if (verbose)
        printf("filename: %s\npercStaleOverFree: %d\nsuperCount: %d\nforceReclaim: %s\n"
               "   treshhold: %dk\n   freeSize: %dk\nrepeat mode: %s\n",
               filename, perc, super, force == 1 ? "true" : "false", threshold, size,
               repeat ? "true" : "false");
    fd = open(filename, O_RDONLY);
    if (fd == -1) {
        slogf(_SLOGC_FLASHCTL, _SLOG_ERROR, "Error with open() on %s.  Make sure exists.", filename);
        fprintf(stderr, "mmi3g-flashctl: Error with open() on %s.  Make sure exists.\n", filename);
        return -1;
    }
    if (force == 0) {
        if (set_params(fd, perc, super) != 0) {
            slogf(_SLOGC_FLASHCTL, _SLOG_ERROR, "mmi3g-flashctl: Error with setting parameters");
            fprintf(stderr, "mmi3g-flashctl: Error with setting parameters\n");
            return -1;
        }
    } else {
        do {
            if (verbose)
                printf("mmi3g-flashctl: doing flash check again...\n");
            if (reclaim(fd, threshold, size, perc, super) != 0) {
                slogf(_SLOGC_FLASHCTL, _SLOG_ERROR, "mmi3g-flashctl: Error with forcing reclaim");
                fprintf(stderr, "mmi3g-flashctl: Error with forcing reclaim\n");
                return -1;
            }
            sleep(repeat);
        } while (repeat != 0);
    }
    close(fd);
    return 0;
}

const int flash_block_size = FLASH_BLOCK_SIZE;
const int flash_block_count = 11;
