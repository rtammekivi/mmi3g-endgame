#include "mmeint.h"

void *qdb_cell(void *res, int row, int col);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
int iom_open_ctrlpnt(const char *path, int flags);
int iom_set_resource(int fd, const char *resource, void *value, int size);
int iom_close_ctrlpnt(int fd);

int renderers_set_resource(void *db, const char *ctrl, const char *resource, void *value, int size, unsigned flags)
{
    char path[256];
    void *res;
    unsigned i;
    unsigned rows;
    int rc;
    int err;
    char *cell;
    int fd;

    i = 0;
    rc = 0;
    err = 0;
    if (sql_exec(db, 343, "SELECT path  FROM renderers", NULL, 0, &res) == -1)
        return -1;
    rows = qdb_rows(res);
    if ((int)rows <= 0) {
        MME_LOG(2, "renderers_set_resource", 55, 0, "No renderers found.");
        qdb_freeresult(res);
        errno = ENOENT;
        return -1;
    }
    for (; i < rows; i++) {
        cell = qdb_cell(res, i, 0);
        if (cell == NULL)
            continue;
        snprintf(path, sizeof path, "%s/%s/%s", cell, "controls", ctrl);
        fd = iom_open_ctrlpnt(path, 0);
        if (fd < 0) {
            if (errno == ENOENT && (flags & 1)) {
                if (verbose > 2)
                    MME_LOG(5, "renderers_set_resource", 82, 3, "Control point \"%s\" not found for \"%s\"; ignoring...", path, cell);
                continue;
            }
            if (rc == 0) {
                rc = -1;
                err = errno;
            }
            if (flags & 2) {
                if (verbose > 2)
                    MME_LOG(5, "renderers_set_resource", 97, 3, "Unable to open io-media control point \"%s\"; ignoring %s (%d).", path, strerror(errno), errno);
                continue;
            }
            MME_LOG(2, "renderers_set_resource", 101, 0, "Unable to open io-media control point \"%s\": %s (%d).", path, strerror(errno), errno);
            break;
        }
        if (iom_set_resource(fd, resource, value, size) == -1) {
            if (rc == 0) {
                rc = -1;
                err = errno;
            }
            if (flags & 2) {
                if (verbose > 2)
                    MME_LOG(5, "renderers_set_resource", 118, 3, "Error setting resource '%s' on \"%s\": ignoring %s (%d).", resource, path, strerror(errno), errno);
            } else {
                MME_LOG(2, "renderers_set_resource", 121, 0, "Error setting resource '%s' on \"%s\": %s (%d).", resource, path, strerror(errno), errno);
            }
        }
        iom_close_ctrlpnt(fd);
        if (rc == -1 && !(flags & 2))
            break;
    }
    qdb_freeresult(res);
    errno = err;
    return rc;
}
