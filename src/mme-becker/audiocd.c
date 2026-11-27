#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/cdrom.h>
#include <sys/dcmd_cam.h>
#include "mmeint.h"

struct audiocd_trackinfo {
    int ntracks;
    int naudio;
    unsigned duration[CDROM_MAX_TRACKS];
    unsigned bytes[CDROM_MAX_TRACKS];
    unsigned flags[CDROM_MAX_TRACKS];
    int isdata[CDROM_MAX_TRACKS];
};

#define DTS_SECTORS 16
#define DTS_BUFSIZE (DTS_SECTORS * CDROM_CDDA_FRAME_SIZE)

int audiocd_check_dts(const char *path)
{
    cdrom_read_toc_t toc;
    cdrom_raw_read_t rr;
    iov_t siov[1];
    iov_t riov[1];
    int found = 0;
    int size = DTS_BUFSIZE;
    int fd;
    unsigned char *buf;
    int i;
    int j;

    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "audiocd_check_dts", 56, 0, "Unable to open %s: %s\n", path, strerror(errno));
        return found;
    }
    buf = calloc(1, size + 6);
    if (buf == NULL) {
        MME_LOG(2, "audiocd_check_dts", 62, 0, "Couldn't allocate memory : %s", strerror(errno));
        goto done;
    }
    if (devctl(fd, DCMD_CAM_CDROMREADTOC, &toc, sizeof toc, NULL) != 0 || toc.length == 0 || toc.last_track - toc.first_track > 98 || (toc.toc_entry[0].control_adr & CDROM_CTRL_DATA_TRACK))
        goto done;
    SETIOV(siov, &rr, sizeof rr);
    SETIOV(riov, buf + 6, size);
    for (i = 0; i <= 100; i += DTS_SECTORS) {
        rr.lba = toc.toc_entry[0].addr.lba + i;
        rr.nsectors = DTS_SECTORS;
        rr.est = CDROM_EST_CDDA;
        if (devctlv(fd, DCMD_CAM_CDROMREAD, 1, 1, siov, riov, NULL) != 0)
            goto done;
        for (j = 0; j < DTS_BUFSIZE + 6; j++) {
            if (buf[j] == 0xff && buf[j + 1] == 0x1f && buf[j + 2] == 0x00 && buf[j + 3] == 0xe8 && (buf[j + 4] & 0xf0) == 0xf0 && buf[j + 5] == 0x07) {
                found = 1;
                goto done;
            }
            if (buf[j] == 0xfe && buf[j + 1] == 0x7f && buf[j + 2] == 0x01 && buf[j + 3] == 0x80 && (buf[j + 5] & 0xfc) == 0xfc) {
                found = 1;
                goto done;
            }
        }
        memcpy(buf, buf + DTS_BUFSIZE, 6);
    }
done:
    free(buf);
    close(fd);
    return found;
}

int audiocd_trackinfo_get(const char *path, struct audiocd_trackinfo *ti, cdrom_read_toc_t *tocout)
{
    cdrom_read_toc_t toc;
    int fd;
    int n;
    int i;
    int isdata;
    unsigned start;
    unsigned end;

    fd = open64(path, O_RDONLY);
    if (fd == -1)
        return -1;
    if (devctl(fd, DCMD_CAM_CDROMREADTOC, &toc, sizeof toc, NULL) != 0) {
        close(fd);
        return -1;
    }
    close(fd);
    if (toc.length == 0)
        return -1;
    n = toc.last_track - toc.first_track + 1;
    if (n <= 0)
        return -1;
    memset(ti, 0, sizeof *ti);
    isdata = 0;
    ti->ntracks = n;
    ti->naudio = 0;
    for (i = 1; i <= n; i++) {
        start = toc.toc_entry[i - 1].addr.lba;
        end = toc.toc_entry[i].addr.lba;
        if (start > end) {
            if (i == 1)
                start = 0;
            else
                MME_LOG(2, "audiocd_trackinfo_get", 197, 0, "Invalid TOC entry, lba start: %u, lba end: %u", start, end);
        }
        if (toc.toc_entry[i].control_adr & CDROM_CTRL_DATA_TRACK)
            end -= 11400;
        ti->duration[i - 1] = (end - start) * 40 / 3;
        ti->bytes[i - 1] = (end - start) * CDROM_CDDA_FRAME_SIZE;
        if (toc.toc_entry[i - 1].control_adr & CDROM_CTRL_DATA_TRACK) {
            ti->flags[i - 1] |= 1;
            isdata = 1;
        }
        ti->isdata[i - 1] = isdata;
        if (!isdata)
            ti->naudio++;
    }
    if (tocout)
        *tocout = toc;
    return 0;
}
