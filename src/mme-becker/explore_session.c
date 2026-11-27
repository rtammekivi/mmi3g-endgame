#include <alloca.h>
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
