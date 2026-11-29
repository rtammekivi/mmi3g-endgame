#include "explore.h"

struct explore_session *explore_session_add(int client, uint64_t msid, const char *path, int hdl, struct msx *msx)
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
        MME_LOG(1, "explore_session_add", 313, 0, explore_str_mutex);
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

__asm__(".global s_082080c8\n\t.set s_082080c8, .LC1");
