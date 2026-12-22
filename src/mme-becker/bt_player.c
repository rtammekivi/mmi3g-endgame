#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <devctl.h>
#include <time.h>
#include <signal.h>
#include <sys/neutrino.h>
#include "sync.h"
#include "bt_player.h"

#define CLOCK_NS 500000000

int updatenowplaying_metadata(void *db, uint64_t ccid, struct md *md);
int qdb_statement(void *hdl, const char *fmt, ...);

static struct {
    char running;
    char playing;
    char new_track;
    char opened;
    int coid;
    timer_t timer;
    int fd;
    int reports;
    uint64_t position;
    uint64_t read_at;
    char last[3][256];
} bt;

static void bt_close(void)
{
    if (bt.opened)
        close(bt.fd);
    bt.opened = 0;
}

static int bt_devctl(const char *device, int dcmd, void *data, int size, int *info)
{
    int r;

    if (!bt.opened) {
        if ((bt.fd = open(device, O_RDONLY)) == -1)
            return -1;
        bt.opened = 1;
    }
    if ((r = devctl(bt.fd, dcmd, data, size, info)) != 0)
        bt_close();
    return r;
}

static uint64_t mono_ms(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

void bt_player_stop(int coid)
{
    if (!bt.running || bt.coid != coid)
        return;
    timer_delete(bt.timer);
    bt.running = 0;
    bt_close();
}

int bt_player_start(int coid)
{
    struct sigevent event;
    struct itimerspec its;

    if (bt.running && bt.coid == coid)
        return 0;
    bt_player_stop(bt.coid);
    SIGEV_PULSE_INIT(&event, coid, SIGEV_PULSE_PRIO_INHERIT, BT_PLAYER_PULSE, 0);
    if (timer_create(CLOCK_MONOTONIC, &event, &bt.timer) == -1)
        return 0;
    bt.running = 1;
    bt.playing = 0;
    bt.coid = coid;
    memset(&its, 0, sizeof its);
    its.it_value.tv_nsec = CLOCK_NS;
    its.it_interval.tv_nsec = CLOCK_NS;
    timer_settime(bt.timer, 0, &its, NULL);
    return 1;
}

static int bt_string(const char *device, int dcmd, char *out, int *info)
{
    char buf[256];

    memset(buf, 0, sizeof buf);
    if (bt_devctl(device, dcmd, buf, sizeof buf - 1, info) != 0)
        return -1;
    strcpy(out, buf);
    return 0;
}

static int bt_read(const char *device, struct md *md)
{
    int track = 0;
    int info = 0;

    if (bt_string(device, 0x40010564, md->title, &info) != 0 || (md->title[0] == 0 && info == 0))
        return -1;
    if (bt_string(device, 0x40010565, md->artist, NULL) != 0 || bt_string(device, 0x40010566, md->album, NULL) != 0 ||
        bt_string(device, 0x40010567, md->genre, NULL) != 0 || bt_devctl(device, 0x40040568, &track, sizeof track, NULL) != 0)
        return -1;
    md->tracknum = track;
    return 0;
}

int bt_player_metadata(void *db, uint64_t ccid, const char *device, int force)
{
    struct md md;
    int changed;
    int r;

    memset(&md, 0, sizeof md);
    r = bt_read(device, &md);
    if (!bt.running)
        bt_close();
    if (r != 0)
        return 0;
    changed = strcmp(md.title, bt.last[0]) != 0 || strcmp(md.artist, bt.last[1]) != 0 || strcmp(md.album, bt.last[2]) != 0;
    if (!changed && !force)
        return 0;
    if (updatenowplaying_metadata(db, ccid, &md) == -1)
        return 0;
    if (md.title[0] == 0 && qdb_statement(*(void **)db, "UPDATE nowplaying SET title='' WHERE ccid=%lld;", ccid) == -1)
        return 0;
    strcpy(bt.last[0], md.title);
    strcpy(bt.last[1], md.artist);
    strcpy(bt.last[2], md.album);
    if (changed)
        bt.new_track = 1;
    return 1;
}

int bt_player_time(const char *device, uint64_t *time, uint64_t *duration)
{
    int tp[4];
    uint64_t now;

    if (bt_devctl(device, 0x4010057c, tp, sizeof tp, NULL) != 0)
        return -1;
    now = mono_ms();
    if (bt.new_track || tp[2] != bt.reports)
        bt.position = tp[0] > 0 ? tp[0] : 0;
    else if (bt.playing && tp[3])
        bt.position += now - bt.read_at;
    bt.new_track = 0;
    bt.playing = tp[3];
    bt.reports = tp[2];
    bt.read_at = now;
    if (tp[1] <= 0) {
        *time = 0;
        *duration = 0;
        return 0;
    }
    *time = bt.position < (uint64_t)tp[1] ? bt.position : (uint64_t)tp[1];
    *duration = tp[1];
    return 0;
}
