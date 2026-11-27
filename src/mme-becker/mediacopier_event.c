#include "mediacopier.h"

int mediacopier_event(int graph, uint64_t msid, void *e)
{
    struct mc_error_event *ev = e;
    struct iom_error err;

    if (ev == 0) {
        if (errno == EIO && iom_get_error_info(graph, &err) != -1)
            goto have;
        goto unknown;
    }
    if (ev->size != sizeof(*ev))
        goto unknown;
    err = ev->err;
have:
    switch (err.code) {
    case 0x50001:
        ntfy_add_event_copy_error(0, 5, msid, 0);
        return 0;
    case 0x50002:
    case 0x50004:
        ntfy_add_event_copy_error(0, 4, msid, 0);
        return 0;
    case 0x50003:
        ntfy_add_event_copy_error(0, 2, msid, 0);
        return 0;
    case 0x40003:
    case 0x70001:
        ntfy_add_event_copy_error(0, 8, msid, 0);
        return 0;
    default:
    unknown:
        ntfy_add_event_copy_error(0, 7, msid, 0);
        return 0;
    }
    return 0;
}

int mediacopier_delete_incomplete(void *db, char library, uint64_t fid, const char *path)
{
    struct sql_arg arg;

    if (fid == 0 && path == 0) {
        errno = EINVAL;
        return -1;
    }
    if (path && remove(path) == -1 && errno != ENOENT) {
        MME_LOG(2, "mediacopier_delete_incomplete", 564, 0, "Could not delete file '%s' from the filesystem", path);
        return -1;
    }
    if (fid != 0) {
        arg.idx = 1;
        arg.type = 1;
        arg.len = 8;
        arg.data = &fid;
        if (sql_exec(db, 187, "DELETE FROM copy_incomplete WHERE fid=?1;", &arg, 1, 0) == -1) {
            MME_LOG(2, "mediacopier_delete_incomplete", 576, 0, "Could not delete fid %llu from copy_incomplete", fid);
            return -1;
        }
        if (library && sql_exec(db, 188, "DELETE FROM library WHERE fid=?1;", &arg, 1, 0) == -1) {
            MME_LOG(2, "mediacopier_delete_incomplete", 584, 0, "Could not delete fid %llu from library", fid);
            return -1;
        }
    }
    return 0;
}
