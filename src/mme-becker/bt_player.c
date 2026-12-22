#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <devctl.h>
#include "sync.h"
#include "bt_player.h"

int updatenowplaying_metadata(void *db, uint64_t ccid, struct md *md);
int qdb_statement(void *hdl, const char *fmt, ...);

static char last[3][256];

static int bt_string(int fd, int dcmd, char *out, int *info)
{
    char buf[256];

    memset(buf, 0, sizeof buf);
    if (devctl(fd, dcmd, buf, sizeof buf - 1, info) != 0)
        return -1;
    strcpy(out, buf);
    return 0;
}

static int bt_read(int fd, struct md *md)
{
    int track = 0;
    int info = 0;

    if (bt_string(fd, 0x40010564, md->title, &info) != 0 || (md->title[0] == 0 && info == 0))
        return -1;
    if (bt_string(fd, 0x40010565, md->artist, NULL) != 0 || bt_string(fd, 0x40010566, md->album, NULL) != 0 ||
        bt_string(fd, 0x40010567, md->genre, NULL) != 0 || devctl(fd, 0x40040568, &track, sizeof track, NULL) != 0)
        return -1;
    md->tracknum = track;
    return 0;
}

int bt_player_metadata(void *db, uint64_t ccid, const char *device, int force)
{
    struct md md;
    int fd;
    int r;

    if ((fd = open(device, O_RDONLY)) == -1)
        return 0;
    memset(&md, 0, sizeof md);
    r = bt_read(fd, &md);
    close(fd);
    if (r != 0)
        return 0;
    if (!force && strcmp(md.title, last[0]) == 0 && strcmp(md.artist, last[1]) == 0 && strcmp(md.album, last[2]) == 0)
        return 0;
    if (updatenowplaying_metadata(db, ccid, &md) == -1)
        return 0;
    if (md.title[0] == 0 && qdb_statement(*(void **)db, "UPDATE nowplaying SET title='' WHERE ccid=%lld;", ccid) == -1)
        return 0;
    strcpy(last[0], md.title);
    strcpy(last[1], md.artist);
    strcpy(last[2], md.album);
    return 1;
}
