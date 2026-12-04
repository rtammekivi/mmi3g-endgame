#include "mediacopier.h"

void mediacopier_copy_progress_set(int state)
{
    pthread_mutex_lock(&mutex);
    copy_progress = state;
    pthread_cond_signal(&cond_CopyinProgress);
    pthread_mutex_unlock(&mutex);
}

int mediacopier_copy_progress_block(void)
{
    int rc = 0;

    pthread_mutex_lock(&mutex);
    while (copy_progress == 0)
        pthread_cond_wait(&cond_CopyinProgress, &mutex);
    if (copy_progress == 2) {
        copy_progress = 0;
        rc = -1;
    }
    pthread_mutex_unlock(&mutex);
    return rc;
}

void mediacopier_cancel_block(void)
{
    pthread_mutex_lock(&mutex);
    while (copy_cancel != 0)
        pthread_cond_wait(&cond_CopyCancel, &mutex);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_cancel_clear(void)
{
    pthread_mutex_lock(&mutex);
    copy_cancel = 0;
    pthread_cond_signal(&cond_CopyCancel);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_enable_clear(void)
{
    pthread_mutex_lock(&mutex);
    mediacopier_Enabled = 0;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_continue(void)
{
    pthread_mutex_lock(&mutex);
    copy_cancel = 0;
    mediacopier_Enabled = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_block(void)
{
    pthread_mutex_lock(&mutex);
    while (mediacopier_Enabled == 0)
        pthread_cond_wait(&cond, &mutex);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_cancel(int how)
{
    if (verbose > 0)
        MME_LOG(5, "mediacopier_cancel", 224, 1, "Cancel Request");
    pthread_mutex_lock(&mutex);
    mediacopier_Enabled = 0;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    pthread_mutex_lock(&mutex);
    if (how == 1)
        copy_cancel = 2;
    else
        copy_cancel = 1;
    pthread_cond_signal(&cond_CopyCancel);
    pthread_mutex_unlock(&mutex);
}

int mediacopier_copy(void *db, const char *src, const char *dst, uint64_t msid, int flags, uint64_t srcfid, void *md) __asm__("FUN_081c0900");
int mediacopier_copy(void *db, const char *src, const char *dst, uint64_t msid, int flags, uint64_t srcfid, void *md)
{
    int done = 0;
    int failed = 0;
    const char *url = dst;
    char tmpurl[4000] = "tmpfile://";
    int err = 0;
    struct sigevent sev;
    char evbuf[108];
    struct mc_time tm;
    struct timespec tmo;
    struct mc_event *ev;
    int graph;
    int len;
    unsigned n;

    SIGEV_UNBLOCK_INIT(&sev);
    tmo.tv_sec = 5;
    tmo.tv_nsec = 0;
    if (mediacopier_mode == 1) {
        strcat(tmpurl, dst);
        url = tmpurl;
    }
    if (verbose > 0)
        MME_LOG(5, "mediacopier_copy", 270, 1, "Creating 'trackcopier' graph: srcfid %llu -> dstfid %llu ", srcfid, mediacopier_DestFid);
    if (verbose > 0)
        MME_LOG(5, "mediacopier_copy", 271, 1, "source URL=%s -> dest URL=%s", src, url);
    graph = iom_create_graph("trackcopier", "mme_mediacopier", 0);
    if (graph == -1) {
        MME_LOG(2, "mediacopier_copy", 275, 0, "Error calling iom_create_graph, '%s'", strerror(errno));
        goto fail;
    }
    if (iom_set_output_file(graph, url, flags) == -1) {
        MME_LOG(2, "mediacopier_copy", 280, 0, "Error calling iom_set_output_file, %s", strerror(errno));
        err = 1;
        goto fail;
    }
    if (iom_attach_input(graph, src, 1, 0) == -1) {
        MME_LOG(2, "mediacopier_copy", 286, 0, "Error calling iom_attach_input, '%s'", strerror(errno));
        err = 1;
        goto fail;
    }
    if (iom_set_time_notification(graph, 1000) == -1) {
        MME_LOG(2, "mediacopier_copy", 293, 0, "Error calling iom_set_time_notification, '%s'", strerror(errno));
        err = 1;
        goto fail;
    }
    if (md && flags) {
        if (iom_set_metadata(graph, md) == -1 && verbose > 0)
            MME_LOG(3, "mediacopier_copy", 302, 1, "Error calling iom_set_metadata, '%s'", strerror(errno));
        if (verbose > 5)
            mediacopier_dump_metadata(md);
    }
    if (iom_play(graph) == -1) {
        MME_LOG(2, "mediacopier_copy", 309, 0, "Error calling iom_play, '%s'", strerror(errno));
        err = 1;
        goto fail;
    }
    if (pthread_mutex_lock(&mc_current.mutex) != 0) {
        MME_LOG(1, "mediacopier_copy", 315, 0, "Could not lock mutex, errno %d", errno);
        goto fail;
    }
    mc_current.status.msid = msid;
    mc_current.status.srcfid = srcfid;
    mc_current.status.dstfid = mediacopier_DestFid;
    mc_current.status.pos = 0;
    mc_current.status.len = 0;
    if (flags == 0)
        mc_current.status.state = 2;
    else
        mc_current.status.state = 1;
    if (pthread_mutex_unlock(&mc_current.mutex) != 0) {
        MME_LOG(1, "mediacopier_copy", 331, 0, "Could not unlock mutex, errno %d", errno);
        goto fail;
    }
    mediacopier_copy_progress_set(1);
    do {
        if (copy_cancel) {
            if (verbose > 0)
                MME_LOG(5, "mediacopier_copy", 345, 1, "Cancel Request.");
            failed = 1;
            break;
        }
        timer_timeout(CLOCK_REALTIME, 0x50, &sev, &tmo, 0);
        len = iom_read_events(graph, evbuf, sizeof(evbuf), 0);
        if (len < 0) {
            if (errno == EINTR) {
                if (verbose > 0)
                    MME_LOG(3, "mediacopier_copy", 360, 1, "Timeout on iom_read_events()");
                continue;
            }
            MME_LOG(2, "mediacopier_copy", 362, 0, "iom_read_events: %s", strerror(errno));
            goto copyerr;
        }
        ev = (struct mc_event *)evbuf;
        if (ev->size > sizeof(evbuf)) {
            MME_LOG(2, "mediacopier_copy", 373, 0, "Event buffer too small!\n");
        copyerr:
            ntfy_add_event_copy_error(0, 7, msid, 0);
            failed = 1;
            break;
        }
        do {
            switch (ev->type) {
            case 1:
                break;
            case 2:
                if (iom_get_time(graph, &tm) < 0)
                    MME_LOG(2, "mediacopier_copy", 386, 0, "iom_get_time failed(%d)", errno);
                if (pthread_mutex_lock(&mc_current.mutex) != 0) {
                    MME_LOG(1, "mediacopier_copy", 391, 0, "Could not lock mutex, errno %d", errno);
                    ntfy_add_event_copy_error(0, 7, msid, 0);
                    failed = 1;
                    done = 1;
                } else {
                    mc_current.status.pos = tm.pos;
                    mc_current.status.len = tm.len;
                    if (pthread_mutex_unlock(&mc_current.mutex) != 0) {
                        MME_LOG(1, "mediacopier_copy", 405, 0, "Could not unlock mutex, errno %d", errno);
                        ntfy_add_event_copy_error(0, 7, msid, 0);
                    failed = 1;
                    done = 1;
                    }
                }
                break;
            case 8:
                mediacopier_event(graph, msid, ev);
                failed = 1;
                done = 1;
                break;
            case 5:
                done = 1;
                break;
            }
            n = (ev->size + 7) & ~7;
            len -= n;
            ev = (struct mc_event *)((char *)ev + n);
        } while (len > 7);
    } while (!done);
    if (verbose > 0)
        MME_LOG(5, "mediacopier_copy", 434, 1, "Destroying 'trackcopier' graph (%s)", failed ? "Cancelled/Failed" : "Finished");
    if (iom_destroy_graph(graph) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_copy", 437, 1, "iom_destroy failed, errno %d", errno);
    mediacopier_copy_progress_set(0);
    if (pthread_mutex_lock(&mc_current.mutex) != 0)
        MME_LOG(1, "mediacopier_copy", 443, 0, "Could not lock mutex, errno %d", errno);
    if (failed)
        mediacopier_delete_incomplete(db, 0, 0, dst);
    else
        mediacopier_delete_incomplete(db, 0, mc_current.status.dstfid, 0);
    mc_current.status.msid = 0;
    mc_current.status.srcfid = 0;
    mc_current.status.dstfid = 0;
    mc_current.status.pos = 0;
    mc_current.status.len = 0;
    mc_current.status.state = 0;
    if (pthread_mutex_unlock(&mc_current.mutex) != 0)
        MME_LOG(1, "mediacopier_copy", 460, 0, "Could not unlock mutex, errno %d", errno);
    if (failed)
        return -1;
    return 0;
fail:
    mediacopier_delete_incomplete(db, 0, 0, dst);
    mediacopier_copy_progress_set(2);
    if (err && graph != -1)
        mediacopier_event(graph, msid, 0);
    else
        ntfy_add_event_copy_error(0, 7, msid, 0);
    if (graph != -1 && iom_destroy_graph(graph) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_copy", 486, 1, "iom_destroy failed, errno %d", errno);
    return -1;
}
