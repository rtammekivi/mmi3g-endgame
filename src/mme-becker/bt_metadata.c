#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <devctl.h>
#include <time.h>
#include "sync.h"

int updatenowplaying_metadata(void *db, uint64_t ccid, struct md *md);

static char last[3][256];
static char new_track;

static int bt_string(int fd, int dcmd, char *out)
{
    char buf[256];

    memset(buf, 0, sizeof buf);
    if (devctl(fd, dcmd, buf, sizeof buf - 1, NULL) != 0)
        return -1;
    strcpy(out, buf);
    return 0;
}

int bt_metadata_update(void *db, uint64_t ccid, const char *device, int force)
{
    struct md md;
    int track = 0;
    int fd;
    int r;
    int changed;

    if ((fd = open(device, O_RDONLY)) == -1)
        return 0;
    memset(&md, 0, sizeof md);
    r = bt_string(fd, 0x40010564, md.title);
    if (r == 0 && md.title[0] != 0) {
        r |= bt_string(fd, 0x40010565, md.artist);
        r |= bt_string(fd, 0x40010566, md.album);
        r |= bt_string(fd, 0x40010567, md.genre);
        if (devctl(fd, 0x40040568, &track, sizeof track, NULL) == 0)
            md.tracknum = track;
    }
    close(fd);
    if (r != 0 || md.title[0] == 0)
        return 0;
    changed = strcmp(md.title, last[0]) != 0 || strcmp(md.artist, last[1]) != 0 || strcmp(md.album, last[2]) != 0;
    if (!changed && !force)
        return 0;
    if (updatenowplaying_metadata(db, ccid, &md) == -1)
        return 0;
    strcpy(last[0], md.title);
    strcpy(last[1], md.artist);
    strcpy(last[2], md.album);
    if (changed)
        new_track = 1;
    return 1;
}

static uint64_t mono_ms(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int bt_player_time(const char *device, int resumed, uint64_t *time, uint64_t *duration)
{
    static int reported[2];
    static uint64_t position;
    static uint64_t read_at;
    int tp[2];
    int fd;
    int r;
    uint64_t now;

    if ((fd = open(device, O_RDONLY)) == -1)
        return -1;
    r = devctl(fd, 0x4008056e, tp, sizeof tp, NULL);
    close(fd);
    if (r != 0 || tp[0] < 0 || tp[1] <= 0)
        return -1;
    now = mono_ms();
    if (new_track || tp[0] != reported[0] || tp[1] != reported[1])
        position = tp[0];
    else if (!resumed)
        position += now - read_at;
    new_track = 0;
    read_at = now;
    reported[0] = tp[0];
    reported[1] = tp[1];
    if (position > (uint64_t)tp[1])
        position = tp[1];
    *time = position;
    *duration = tp[1];
    return 0;
}
