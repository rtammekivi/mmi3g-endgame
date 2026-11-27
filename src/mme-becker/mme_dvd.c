#include <fcntl.h>
#include <unistd.h>
#include "mmeint.h"

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int mmpl_ms_isactive(void *db, uint64_t msid);
int mmpl_ms_getstoragetype(void *db, uint64_t msid);
int mmpl_ms_getmountpath_bymsid(void *db, uint64_t msid, char *path, int size);
int iom_set_dvd_region_code(const char *path, unsigned char region);

static const char *dvd_region_files[] = {
    "/VIDEO_TS/VIDEO_TS.IFO",
    "/VIDEO_TS/VIDEO_TS.BUP",
    "/AUDIO_TS/AUDIO_TS.IFO",
    "/AUDIO_TS/AUDIO_TS.BUP",
    NULL
};

int mme_dvd_get_disc_region(void *db, uint64_t msid, unsigned *region)
{
    char path[4000];
    char mask;
    int64_t type;
    int len;
    int i;
    int fd;

    if (!mmpl_ms_isactive(db, msid)) {
        errno = ENODEV;
        return -1;
    }
    type = mmpl_ms_getstoragetype(db, msid);
    if (type != 6 && type != 3) {
        errno = ENOSYS;
        return -1;
    }
    if (mmpl_ms_getmountpath_bymsid(db, msid, path, sizeof path - sizeof "/VIDEO_TS/VIDEO_TS.IFO") != -1) {
        len = strlen(path);
        mask = 0;
        for (i = 0; dvd_region_files[i]; i++) {
            strcpy(path + len, dvd_region_files[i]);
            fd = open64(path, O_RDONLY);
            if (fd >= 0) {
                if (lseek64(fd, 35, SEEK_SET) != -1 && read(fd, &mask, 1) == 1) {
                    *region = (unsigned char)~mask;
                    close(fd);
                    return 0;
                }
                close(fd);
            }
        }
    }
    errno = ENOSYS;
    return -1;
}

int mme_dvd_set_drive_region(void *db, int region)
{
    void *res;
    int rc = 0;
    int err = 0;
    int n;
    char *path;

    if (sql_exec(db, 0, "SELECT path  FROM renderers", 0, 0, &res) == -1)
        return -1;
    n = qdb_rows(res);
    if (n <= 0) {
        MME_LOG(2, "mme_dvd_set_drive_region", 123, 0, "Couldn't set the drive region code");
        qdb_freeresult(res);
        return -1;
    }
    for (; n > 0; n--) {
        path = qdb_cell(res, n - 1, 0);
        if (path && iom_set_dvd_region_code(path, region) == -1) {
            if (rc == 0) {
                rc = -1;
                err = errno;
            }
            MME_LOG(2, "mme_dvd_set_drive_region", 138, 0, "Couldn't set region code %x on %s: %s", region, path, strerror(errno));
        }
    }
    qdb_freeresult(res);
    errno = err;
    return rc;
}
