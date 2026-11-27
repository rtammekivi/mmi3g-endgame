#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/neutrino.h>
#include <sys/netmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "mmeint.h"

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

struct ao_streamer {
    void *open;
    int (*close)(void *stream);
};

struct ao_stream {
    void *pad0;
    struct ao_streamer *streamer;
};

struct ao_metadata_parser {
    void *open;
    void (*close)(void *ctx);
    int (*get_extended)(void *ctx, const char *name, int index, void **data, int *type, int *size);
};

struct ao_stream *AoOpenFilespec(const char *path, const char *mode);
struct ao_metadata_parser *AoFindMetadataParser(struct ao_stream *stream, void **ctx);

struct getphoto_msg {
    uint64_t fid;
    int pad8;
    unsigned size;
    char data[1];
};

static int mme_mm_getartwork(const char *path, void **data, int *size) __asm__("FUN_081c7500");

static int mme_mm_getartwork(const char *path, void **data, int *size)
{
    void *ctx;
    void *art;
    int type;
    struct ao_stream *stream;
    struct ao_metadata_parser *parser;

    *size = 0;
    stream = AoOpenFilespec(path, "rb");
    if (stream == NULL)
        return EBADF;
    parser = AoFindMetadataParser(stream, &ctx);
    if (parser == NULL) {
        stream->streamer->close(stream);
        return ENODATA;
    }
    if (parser->get_extended(ctx, "AlbumArt", 0, &art, &type, size) == 0) {
        parser->close(ctx);
        stream->streamer->close(stream);
        return ENODATA;
    }
    *data = malloc(*size);
    if (*data == NULL) {
        MME_LOG(1, "mme_mm_getartwork", 63, 0, "Unable to allocate memory for album art\n");
        parser->close(ctx);
        stream->streamer->close(stream);
        return -1;
    }
    memcpy(*data, art, *size);
    parser->close(ctx);
    stream->streamer->close(stream);
    return 1;
}

int mme_getphoto(resmgr_context_t *ctp, void **db, struct getphoto_msg *msg, unsigned *nbytes, void **data)
{
    char path[4000];
    struct stat64 st;
    void *buf;
    int size;
    int first;
    uint64_t folderid;
    void *res;
    int rc;
    int ftype;
    int fd;
    int n;
    int off;
    int left;
    unsigned len;

    if (msg->fid == 0) {
        MME_LOG(2, "mme_getphoto", 86, 0, "Error");
        errno = EINVAL;
        return -1;
    }
    folderid = 0;
    first = 1;
    rc = qdb_statement(*db, "SELECT mediastores.mountpath || folders.basepath || library.filename AS path, ftype, library.folderid FROM library INNER JOIN mediastores ON library.msid=mediastores.msid INNER JOIN folders ON library.folderid=folders.folderid WHERE fid=%lld;", msg->fid);
again:
    if (rc == -1) {
        MME_LOG(2, "mme_getphoto", 103, 0, "Error");
        return -1;
    }
    res = qdb_getresult(*db);
    if (res == NULL) {
        MME_LOG(2, "mme_getphoto", 108, 0, "Error getting result");
        return -1;
    }
    if (qdb_rows(res) < 1) {
        MME_LOG(2, "mme_getphoto", 112, 0, "Error");
        qdb_freeresult(res);
        errno = EINVAL;
        return -1;
    }
    if ((unsigned)snprintf(path, sizeof path, "%s", (char *)qdb_cell(res, 0, 0)) > sizeof path - 1) {
        errno = ENAMETOOLONG;
        qdb_freeresult(res);
        return -1;
    }
    ftype = *(int *)qdb_cell(res, 0, 1);
    if (first) {
        folderid = *(uint64_t *)qdb_cell(res, 0, 2);
    } else if (ftype != 4) {
        qdb_freeresult(res);
        errno = EINVAL;
        return -1;
    }
    qdb_freeresult(res);
    if (path[0] == 0) {
        errno = ENODATA;
        MME_LOG(2, "mme_getphoto", 151, 0, "Error");
        return -1;
    }
    if (ftype == 1) {
        if (mme_mm_getartwork(path, &buf, &size) != 1) {
            first = 0;
            rc = qdb_statement(*db, "SELECT mediastores.mountpath || folders.basepath || library.filename AS path, ftype FROM library INNER JOIN mediastores ON library.msid=mediastores.msid INNER JOIN folders ON library.folderid=folders.folderid WHERE filename='%s' AND library.folderid=%lld;", "album.jpg", folderid);
            goto again;
        }
        if (size <= msg->size) {
            *nbytes = size;
            *data = buf;
        } else {
            *nbytes = 0;
            free(buf);
        }
        msg->size = size;
        *(int *)msg = 0;
        return 0;
    } else if (ftype == 4) {
        if (ND_NODE_CMP(ctp->info.nd, ND_LOCAL_NODE) == 0) {
            *nbytes = 0;
            len = strlen(path) + 1;
            if (len <= msg->size) {
                if (len > ctp->msg_max_size - (msg->data - (char *)ctp->msg)) {
                    if (MsgWrite(ctp->rcvid, path, len, msg->data - (char *)ctp->msg) == -1)
                        return -1;
                } else {
                    memcpy(msg->data, path, len);
                    *nbytes = len;
                }
            }
            msg->size = len;
            *(int *)msg = 1;
            return 0;
        }
        fd = open64(path, O_RDONLY);
        if (fd == -1)
            return -1;
        n = fstat64(fd, &st);
        if (n == -1) {
            close(fd);
            return -1;
        }
        size = st.st_size;
        if (size <= msg->size) {
            buf = malloc(size);
            if (buf == NULL) {
                close(fd);
                return -1;
            }
            for (off = 0, left = size; left > 0; left -= n, off += n) {
                n = read(fd, (char *)buf + off, left);
                if (n == -1) {
                    free(buf);
                    close(fd);
                    return -1;
                }
                if (n == 0) {
                    size = off;
                    break;
                }
            }
            *nbytes = size;
            *data = buf;
        }
        close(fd);
        msg->size = size;
        *(int *)msg = 0;
        return 0;
    } else {
        MME_LOG(2, "mme_getphoto", 266, 0, "Unsupported media type");
        errno = EINVAL;
        rc = -1;
    }
    return rc;
}
