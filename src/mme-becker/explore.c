#include "explore.h"

struct explore_session *sessions = NULL;
unsigned nsessions = 0;
pthread_mutex_t sessions_mutex = PTHREAD_MUTEX_INITIALIZER;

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

const char explore_str_terminated[] = "explore_client_terminated";
const char explore_str_mutex[] = "Unable to take explorer sessions mutex.";
const char explore_str_end_error[] = "msx plug-in \"%s\" reported error ending explore session on media store %llu.";

int explore_client_terminated(int client, void *db)
{
    int rc = 0;
    unsigned i;
    struct explore_session *s;

    if (pthread_mutex_lock(&sessions_mutex) == -1) {
        MME_LOG(1, explore_str_terminated, 202, 0, explore_str_mutex);
        return -1;
    }
    for (i = 0; i < nsessions; i++) {
        if (sessions[i].msid != 0 && sessions[i].client == client) {
            s = &sessions[i];
            if (s->msx->end(db, s->hdl) == -1) {
                MME_LOG(2, explore_str_terminated, 219, 0, explore_str_end_error, s->msx->name, s->msid);
                rc = -1;
            }
            MME_VLOG(2, 5, explore_str_terminated, 224, 3, "Explore session on media store %llu terminated.", s->msid);
            s->msid = 0;
        }
    }
    pthread_mutex_unlock(&sessions_mutex);
    return rc;
}
