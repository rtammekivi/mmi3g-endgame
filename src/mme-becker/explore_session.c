#include <alloca.h>
#include <fcntl.h>
#include <unistd.h>
#include "explore.h"

extern const char str_no_mountpath[] __asm__("s_082080c8");
extern const char str_none[] __asm__("s_082080ac");

struct explore_session *explore_session_find(struct explore_session *s)
{
    struct explore_session *found = NULL;
    unsigned i;

    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, "explore_session_find", 399, 0, explore_str_mutex);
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
        MME_LOG(1, "explore_session_remove", 428, 0, explore_str_mutex);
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

int explore_start(int client, void *db, void *ctp, struct explore_msg *msg, int msglen, void *reply)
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
        MME_LOG(2, "explore_start", 519, 0, str_no_mountpath, msg->u.msid);
        return -1;
    }
    mountpath = alloca(len);
    if (mountpath == NULL) {
        MME_LOG(2, "explore_start", 525, 0, "Cannot allocate space for mountpath for media store with ID %llu.", msg->u.msid);
        return -1;
    }
    if (mme_ms_mountpath_get(msg->u.msid, mountpath, len) == -1) {
        MME_LOG(2, "explore_start", 532, 0, str_no_mountpath, msg->u.msid);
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

int explore_end(void *db, void *ctp, struct explore_session *session)
{
    struct explore_session *s;

    s = explore_session_find(session);
    if (s == NULL)
        return -1;
    if (s->msx->end(db, s->hdl) == -1) {
        MME_LOG(2, "explore_end", 618, 0, explore_str_end_error, s->msx->name, s->msid);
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
    MME_VLOG(3, 5, "explore_set_pos", 709, 4, "Received set position call on media store %llu for offset %u and metadata \"%s\".", s->msid, msg->u.pos.offset, msg->path ? msg->path : str_none);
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
        do { do { need = len + strlen(buf + 4) + 1; } while (0); } while (0);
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
        if (s->md.len + (12 + off) > size) {
            errno = ENOMEM;
            MME_VLOG(0, 3, "explore_get", 923, 1, "Insufficient reply space for metadata for \"%s\".", buf + 4);
            goto out;
        }
        hdr = (struct md_hdr *)(buf + 4 + off);
        hdr->data = hdr + 1;
        memcpy(hdr + 1, s->md.data, s->md.len);
        hdr->len = hdr->size = s->md.len;
        n = off + 12 + hdr->len;
        MME_VLOG(3, 5, "explore_get", 951, 4, "Found metadata for \"%s\".", buf + 4);
        *(int *)buf |= 2;
    }
out:
    __asm__("" : : "r"(size));
    *reply = buf;
    return n + 4;
}
