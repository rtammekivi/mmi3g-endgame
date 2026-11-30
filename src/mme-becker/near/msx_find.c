#include <alloca.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include "mmeint.h"

struct msx {
    const char *name;
    void *pad4;
    int (*init)(void);
    void *pad12;
    int (*probe)(const char *path, unsigned *rate);
    int (*start)(void *db, const char *path, uint64_t msid);
    int (*end)(void *db, int hdl);
    int (*get_items)(void *db, int hdl);
    int (*set_pos)(void *db, int hdl, unsigned offset, unsigned count);
    int (*get)(void *db, int hdl, void *buf, void *data, unsigned size);
};

struct md_buf {
    void *data;
    unsigned size;
    unsigned len;
};

struct explore_session {
    uint64_t msid;
    char *path;
    unsigned pathsize;
    struct msx *msx;
    int hdl;
    char *reply;
    unsigned replysize;
    char *metadata;
    unsigned mdsize;
    struct md_buf md;
    int client;
};

struct explore_msg {
    int f0;
    int f4;
    int type;
    struct explore_session *session;
    int f16;
    union {
        uint64_t msid;
        struct {
            unsigned offset;
            unsigned count;
        } pos;
    } u;
    char path[4];
};

struct md_hdr {
    void *data;
    unsigned len;
    unsigned size;
};

extern struct msx *msx_table[];
extern int max_sync_threads;

int mme_ms_mountpath_get(uint64_t msid, char *buf, int size);
int ms_state_get(void *db, uint64_t msid);
int ms_is_capability_supported(void *db, uint64_t msid, unsigned cap);
int metadata_parse(struct md_buf *md, int *fd, const char *types);

static struct explore_session *sessions = NULL;
static unsigned nsessions = 0;
static pthread_mutex_t sessions_mutex = PTHREAD_MUTEX_INITIALIZER;

static int msx_validate(struct msx *m)
{
    if (m->name == NULL) {
        MME_LOG(1, "msx_validate", 95, 0, "media store explorer (msx) plugin has a non-NULL name.");
        return -1;
    }
    if (m->probe == NULL || m->start == NULL || m->end == NULL || m->get_items == NULL || m->set_pos == NULL || m->get == NULL) {
        MME_LOG(1, "msx_validate", 105, 0, "media store explorer (msx) plugin \"%s\" has an incomplete implementation.", m->name);
        return -1;
    }
    return 0;
}

const char *explore_msg_type_get(unsigned type)
{
    const char *s = "<invalid>";

    switch (type) {
    case 0:
        s = "start";
        break;
    case 1:
        s = "end";
        break;
    case 2:
        s = "size";
        break;
    case 3:
        s = "seek";
        break;
    case 4:
        s = "get";
        break;
    }
    return s;
}

int explore_init(void)
{
    unsigned i;

    nsessions = max_sync_threads;
    sessions = malloc(nsessions * sizeof *sessions);
    if (sessions == NULL) {
        MME_LOG(1, "explore_init", 151, 0, "Unable to allocate explorer sessions list.");
        return -1;
    }
    for (i = 0; i < nsessions; i++) {
        sessions[i].msid = 0;
        sessions[i].path = NULL;
        sessions[i].pathsize = 0;
        sessions[i].metadata = NULL;
        sessions[i].mdsize = 0;
        sessions[i].reply = NULL;
        sessions[i].replysize = 0;
        sessions[i].md.data = NULL;
        sessions[i].md.size = 0;
        sessions[i].md.len = 0;
    }
    for (i = 0; msx_table[i] != NULL; i++) {
        if (msx_validate(msx_table[i]) == -1) {
            MME_LOG(1, "explore_init", 175, 0, "msx plug-in at entry %u is not valid.", i);
            return -1;
        }
        if (msx_table[i]->init != NULL) {
            MME_VLOG(3, 5, "explore_init", 179, 4, "Initializing msx entry \"%s\".", msx_table[i]->name);
            if (msx_table[i]->init() == -1) {
                MME_LOG(1, "explore_init", 186, 0, "msx plug-in \"%s\" failed to initialize.", msx_table[i]->name);
                return -1;
            }
        }
    }
    return 0;
}

int explore_client_terminated(int client, void *db)
{
    int rc = 0;
    unsigned i;
    struct explore_session *s;

    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, "explore_client_terminated", 202, 0, "Unable to take explorer sessions mutex.");
        return -1;
    }
    for (i = 0; i < nsessions; i++) {
        if (sessions[i].msid != 0 && sessions[i].client == client) {
            s = &sessions[i];
            if (s->msx->end(db, s->hdl) == -1) {
                MME_LOG(2, "explore_client_terminated", 219, 0, "msx plug-in \"%s\" reported error ending explore session on media store %llu.", s->msx->name, s->msid);
                rc = -1;
            }
            MME_VLOG(2, 5, "explore_client_terminated", 224, 3, "Explore session on media store %llu terminated.", s->msid);
            s->msid = 0;
        }
    }
    pthread_mutex_unlock(&sessions_mutex);
    return rc;
}

static struct msx *msx_find(const char *path)
{
    struct msx *best = NULL;
    unsigned bestrate = 0;
    unsigned rate;
    unsigned i;

    for (i = 0; msx_table[i] != NULL; i++) {
        if (msx_table[i]->probe(path, &rate) == -1) {
            mme_log(1, "msx_find", 263, 0, "msx plug-in \"%s\" failed to probe path \"%s\".", msx_table[i]->name, path);
            return NULL;
        }
        if (verbose > 2) mme_log(5, "msx_find", 267, 3, "msx plug-in \"%s\" rated \"%s\" %u.", msx_table[i]->name, path, rate);
        if (rate > bestrate) {
            bestrate = rate;
            best = msx_table[i];
        }
    }
    do {
        do {
            MME_VLOG(2, 5, "msx_find", 275, 3, "Selecting msx plug-in \"%s\" for media store at \"%s\".", best ? best->name : "<none>", path);
        } while (0);
    } while (0);
    return best;
}

static struct explore_session *explore_session_add(int client, uint64_t msid, const char *path, int hdl, struct msx *msx)
{
    unsigned i = 0;
    struct explore_session *ret = NULL;
    struct explore_session *s;
    int len;
    char *p;

    len = mme_ms_mountpath_get(msid, NULL, 0);
    if (len == -1) {
        MME_LOG(2, "explore_session_add", 308, 0, "Unable to get mountpath for media store with ID %llu.", msid);
        return NULL;
    }
    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, "explore_session_add", 313, 0, "Unable to take explorer sessions mutex.");
        return NULL;
    }
    for (; i < nsessions; i++) {
        if (sessions[i].msid == 0) {
            s = &sessions[i];
            s->hdl = hdl;
            s->msx = msx;
            if (len > s->pathsize) {
                p = realloc(s->path, (len + 255) & ~255);
                if (p == NULL) {
                    mme_log(2, "explore_session_add", 340, 0, "Unable to allocate path buffer.");
                    break;
                }
                s->path = p;
                s->pathsize = (len + 255) & ~255;
            }
            len = mme_ms_mountpath_get(msid, s->path, s->pathsize);
            if (len == -1) {
                MME_LOG(2, "explore_session_add", 348, 0, "Unable to get mountpath for media store with ID %llu.", msid);
                break;
            }
            if (s->reply == NULL) {
                s->reply = malloc(4000);
                if (s->reply == NULL) {
                    MME_LOG(2, "explore_session_add", 358, 0, "Unable to allocate reply buffer.");
                    break;
                }
                s->replysize = 4000;
            }
            s->client = client;
            s->msid = msid;
            ret = s;
            break;
        }
    }
    pthread_mutex_unlock(&sessions_mutex);
    return ret;
}

static struct explore_session *explore_session_find(struct explore_session *s)
{
    struct explore_session *found = NULL;
    unsigned i;

    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, "explore_session_find", 399, 0, "Unable to take explorer sessions mutex.");
        return NULL;
    }
    for (i = 0; i < nsessions; i++) {
        if (s == &sessions[i] && sessions[i].msid != 0) {
            found = &sessions[i];
            break;
        }
    }
    pthread_mutex_unlock(&sessions_mutex);
    return found;
}

static int explore_session_remove(struct explore_session *s)
{
    unsigned i;

    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, "explore_session_remove", 428, 0, "Unable to take explorer sessions mutex.");
        return 0;
    }
    for (i = 0; i < nsessions; i++) {
        if (&sessions[i] == s) {
            s->msid = 0;
            break;
        }
    }
    pthread_mutex_unlock(&sessions_mutex);
    return i < nsessions ? 0 : -1;
}

static int explore_start(int client, void *db, void *ctp, struct explore_msg *msg, int msglen, void *reply)
{
    int len;
    char *mountpath;
    struct msx *msx;
    int hdl;
    struct explore_session *s;

    if (msg->path[msglen - 29] != '\0') {
        MME_LOG(2, "explore_start", 475, 0, "Invalid path; not terminated.");
        errno = EINVAL;
        return -1;
    }
    switch (ms_state_get(db, msg->u.msid)) {
    case 0:
        MME_VLOG(2, 5, "explore_start", 486, 3, "Media store %llu does not exist.", msg->u.msid);
        errno = ENOENT;
        return -1;
    case 1:
    case 2:
        MME_VLOG(2, 5, "explore_start", 491, 3, "Media store %llu not active.", msg->u.msid);
        errno = EAGAIN;
        return -1;
    case 3:
        break;
    }
    if (ms_is_capability_supported(db, msg->u.msid, 0x4000) != 1) {
        MME_VLOG(2, 5, "explore_start", 504, 3, "Explore API not supported on media store %llu.", msg->u.msid);
        errno = ENOTSUP;
        return -1;
    }
    len = mme_ms_mountpath_get(msg->u.msid, NULL, 0);
    if (len == -1) {
        MME_LOG(2, "explore_start", 519, 0, "Unable to get mountpath for media store with ID %llu.", msg->u.msid);
        return -1;
    }
    mountpath = alloca(len);
    if (mountpath == NULL) {
        MME_LOG(2, "explore_start", 525, 0, "Cannot allocate space for mountpath for media store with ID %llu.", msg->u.msid);
        return -1;
    }
    if (mme_ms_mountpath_get(msg->u.msid, mountpath, len) == -1) {
        MME_LOG(2, "explore_start", 532, 0, "Unable to get mountpath for media store with ID %llu.", msg->u.msid);
        return -1;
    }
    msx = msx_find(mountpath);
    if (msx == NULL) {
        MME_LOG(2, "explore_start", 545, 0, "No msx plug-in found for \"%s\" even though is supported.", mountpath);
        return -1;
    }
    hdl = msx->start(db, msg->path, msg->u.msid);
    if (hdl == -1) {
        MME_LOG(2, "explore_start", 558, 0, "msx plug-in \"%s\" reported error starting to explore \"%s\" on media store %llu.", msx->name, msg->path, msg->u.msid);
        return -1;
    }
    s = explore_session_add(client, msg->u.msid, msg->path, hdl, msx);
    if (s == NULL) {
        msx->end(db, hdl);
        MME_LOG(2, "explore_start", 573, 0, "Error saving explore session.");
        errno = EINVAL;
        return -1;
    }
    MME_VLOG(3, 5, "explore_start", 579, 4, "Started explorer session on media store %llu, path \"%s\" using msx plug-in \"%s\".", msg->u.msid, msg->path, msx->name);
    *(struct explore_session **)reply = s;
    return 4;
}

static int explore_end(void *db, void *ctp, struct explore_session *session)
{
    struct explore_session *s;

    s = explore_session_find(session);
    if (s == NULL)
        return -1;
    if (s->msx->end(db, s->hdl) == -1) {
        MME_LOG(2, "explore_end", 618, 0, "msx plug-in \"%s\" reported error ending explore session on media store %llu.", s->msx->name, s->msid);
        return -1;
    }
    explore_session_remove(s);
    s->path[0] = '\0';
    return 0;
}

int explore_get_items(void *db, void *ctp, struct explore_msg *msg, void *reply)
{
    struct explore_session *s;
    int n;

    s = explore_session_find(msg->session);
    if (s == NULL)
        return -1;
    n = s->msx->get_items(db, s->hdl);
    if (n == -1) {
        MME_LOG(2, "explore_get_items", 669, 0, "msx plug-in \"%s\" reported error getting items for session on media store %llu.", s->msx->name, s->msid);
        return -1;
    }
    MME_VLOG(3, 5, "explore_get_items", 673, 4, "Path on media store %llu has %d items.", s->msid, n);
    *(int *)reply = n;
    return 4;
}

int explore_set_pos(void *db, void *ctp, struct explore_msg *msg)
{
    struct explore_session *s;
    int rc;
    unsigned len;
    char *p;
    char *types;

    s = explore_session_find(msg->session);
    if (s == NULL)
        return -1;
    MME_VLOG(3, 5, "explore_set_pos", 709, 4, "Received set position call on media store %llu for offset %u and metadata \"%s\".", s->msid, msg->u.pos.offset, msg->path ? msg->path : "<none>");
    rc = s->msx->set_pos(db, s->hdl, msg->u.pos.offset, msg->u.pos.count);
    if (rc == -1) {
        MME_LOG(2, "explore_set_pos", 719, 0, "msx plug-in \"%s\" reported error setting position for session on media store %llu.", s->msx->name, s->msid);
        return -1;
    }
    types = msg->path;
    if (types != NULL && types[0] != '\0') {
        len = strlen(types) + 1;
        if (len > s->mdsize) {
            p = realloc(s->metadata, len + 256);
            if (p != NULL) {
                s->metadata = p;
                s->mdsize = len + 256;
                strcpy(p, types);
                MME_VLOG(3, 5, "explore_set_pos", 742, 4, "Set metadata types to \"%s\" for media store %llu.", s->metadata, s->msid);
            } else {
                s->metadata[0] = '\0';
                MME_LOG(2, "explore_set_pos", 748, 0, "Unable to save metadata types; no memory.");
            }
        } else {
            strcpy(s->metadata, msg->path);
            MME_VLOG(3, 5, "explore_set_pos", 753, 4, "Set metadata types to \"%s\" for media store %llu.", s->metadata, s->msid);
        }
    } else if (s->metadata != NULL) {
        s->metadata[0] = '\0';
        MME_VLOG(3, 5, "explore_set_pos", 762, 4, "Cleared metadata types for media store %llu.", s->msid);
    }
    return rc;
}

int explore_get(void *db, void *ctp, struct explore_msg *msg, void **reply, unsigned replysize)
{
    struct explore_session *s;
    char *buf;
    unsigned size;
    int n;
    char *p;
    char *np;
    unsigned len;
    unsigned need;
    int fd;
    unsigned off;
    struct md_hdr *hdr;

    s = explore_session_find(msg->session);
    if (s == NULL) {
        MME_LOG(2, "explore_get", 796, 0, "Media store explorer with session ID of %p not found.", msg->session);
        return -1;
    }
    buf = s->reply;
    size = s->replysize;
    if (size > replysize)
        size = replysize;
    size -= 4;
    n = s->msx->get(db, s->hdl, buf, buf + 4, size);
    if (n == -1) {
        if (errno == 0)
            errno = ENODATA;
        if (errno != ENODATA)
            MME_LOG(2, "explore_get", 822, 0, "msx plug-in \"%s\" reported error getting items for session on media store %llu: %s (%d).", s->msx->name, s->msid, strerror(errno), errno);
        return -1;
    }
    if (s->metadata != NULL && s->metadata[0] != '\0') {
        p = s->path + strlen(s->path);
        len = strlen(s->path);
        need = len + strlen(buf + 4) + 1;
        if (need > s->pathsize) {
            np = realloc(s->path, (need + 255) & ~255);
            if (np == NULL) {
                MME_LOG(2, "explore_get", 865, 0, "Unable to build full filename; no memory.");
                goto out;
            }
            s->path = np;
            s->pathsize = (need + 255) & ~255;
        }
        strcpy(p, buf + 4);
        fd = open64(s->path, O_RDONLY);
        if (fd == -1) {
            MME_LOG(2, "explore_get", 879, 0, "Unable to get metadata from \"%s\": %s (%d).", s->path, strerror(errno), errno);
            *p = '\0';
            goto out;
        }
        *p = '\0';
        s->md.len = 0;
        metadata_parse(&s->md, &fd, s->metadata);
        close(fd);
        if (s->md.data == NULL) {
            errno = ENOMEM;
            MME_VLOG(0, 3, "explore_get", 910, 1, "No metadata retrieved for \"%s\".", buf + 4);
            goto out;
        }
        off = (n + 3) & ~3;
        if (s->md.len + 12 + off > size) {
            errno = ENOMEM;
            MME_VLOG(0, 3, "explore_get", 923, 1, "Insufficient reply space for metadata for \"%s\".", buf + 4);
            goto out;
        }
        hdr = (struct md_hdr *)(buf + 4 + off);
        *(void **)(buf + off + 4) = hdr + 1;
        memcpy(hdr + 1, s->md.data, s->md.len);
        hdr->size = s->md.len;
        hdr->len = s->md.len;
        n = off + s->md.len + 12;
        MME_VLOG(3, 5, "explore_get", 951, 4, "Found metadata for \"%s\".", buf + 4);
        *(int *)buf |= 2;
    }
out:
    *reply = buf;
    return n + 4;
}

int explore(int client, void *db, void *ctp, struct explore_msg *msg, int msglen, void **reply, unsigned replysize)
{
    int rc = -1;

    switch (msg->type) {
    case 0:
        rc = explore_start(client, db, ctp, msg, msglen, *reply);
        break;
    case 1:
        rc = explore_end(db, ctp, msg->session);
        break;
    case 2:
        rc = explore_get_items(db, ctp, msg, *reply);
        break;
    case 3:
        rc = explore_set_pos(db, ctp, msg);
        break;
    case 4:
        rc = explore_get(db, ctp, msg, reply, replysize);
        break;
    default:
        MME_LOG(2, "explore", 994, 0, "Unsupported explore message type received (%d).", msg->type);
        errno = ENOSYS;
        break;
    }
    return rc;
}
