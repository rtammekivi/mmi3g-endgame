#include "cc.h"

#define EINTR 4

int trk_getabortcount(uint64_t trksid, unsigned *count);
int trk_fid_next(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba600");
int trk_fid_prev(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba620");
int _play(struct cc *cc, uint64_t fid, const char *path, int flags) __asm__("FUN_081b4d80");
int _playuntilok(struct cc *cc, uint64_t fid, int a, char next) __asm__("FUN_081b9360");

int _playuntilok(struct cc *cc, uint64_t fid, int a, char next)
{
    unsigned count;
    unsigned i = 0;
    int r;

    if (trk_getabortcount(cc->trksid, &count) == -1) {
        MME_LOG(2, "_playuntilok", 4945, 0, "Couldn't get the abort count from trk_getabortcount");
        count = *(unsigned *)0x0822ba2c;
    }
    if (*(unsigned *)0x0822ba2c)
        count = count < *(unsigned *)0x0822ba2c ? count : *(unsigned *)0x0822ba2c;
    for (;;) {
        if (cc->stop_pending) {
            if (VERBOSE > 0)
                MME_LOG(5, "_playuntilok", 4959, 1, "Aborting play due to stop request");
            ntfy_add_event(cc->id, 1, 5, &cc->trksid, 8);
            play_stop(cc, 1);
            errno = EINTR;
            return -1;
        }
        if (fid == 0) {
            if (VERBOSE > 0)
                MME_LOG(5, "_playuntilok", 4968, 1, "No files to play");
            play_done(cc);
            play_stop(cc, 1);
            ntfy_add_event(cc->id, 1, 5, 0, 0);
            return -1;
        }
        r = _play(cc, fid, 0, a);
        if (r == 0)
            return 0;
        if (r == -2) {
            ntfy_add_event(cc->id, 1, 45, &cc->trksid, 8);
            play_stop(cc, 1);
            return -1;
        }
        if (next) {
            if (trk_fid_next(cc, &fid) == -1)
                fid = 0;
        } else if (trk_fid_prev(cc, &fid) == -1)
            fid = 0;
        i++;
        if (i >= count) {
            MME_LOG(2, "_playuntilok", 5005, 0, "Stopping playback because %u errors were hit consecutively while playing track session %llu", count, cc->trksid);
            ntfy_add_event(cc->id, 1, 45, &cc->trksid, 8);
            play_stop(cc, 1);
            errno = EINVAL;
            return -1;
        }
    }
}

int play_done(struct cc *cc)
{
    _getstatus(cc);
    if (cc->playstate.state != cc->state || cc->playstate.speed != cc->defspeed) {
        cc->playstate.state = cc->state;
        cc->playstate.speed = cc->defspeed;
        ntfy_add_event(cc->id, 1, 4, &cc->playstate, 8);
    }
    return 0;
}

int _setiomoutputattr(struct cc *cc, struct cc_output *o) __asm__("FUN_081b9b80");

int _addoutput(struct cc *cc, struct cc_output **out, int type, uint64_t id, int iomid, const char *path)
{
    struct cc_output *o;
    struct cc_output *p;

    *out = 0;
    o = calloc(1, sizeof(*o));
    if (o == NULL) {
        MME_LOG(1, "_newoutputdevice", 5045, 0, "Could not allocate output device. %d", errno);
        return -1;
    }
    o->id = id;
    o->iomid = iomid;
    o->type = type;
    if (outputdevices_getattr(&cc->db, cc->outputs, id, &o->attr) == -1) {
        MME_LOG(1, "_newoutputdevice", 5055, 0, "Could not lookup output attributes for device %lld. %d", id, errno);
        free(o);
        return -1;
    }
    o->name = strdup(path);
    if (o->name == NULL) {
        MME_LOG(1, "_newoutputdevice", 5061, 0, "Could not allocate output device. %d", errno);
        free(o);
        return -1;
    }
    *out = o;
    _setiomoutputattr(cc, o);
    if (pthread_mutex_lock(&cc->mutex) != 0)
        MME_LOG(1, "_newoutputdevice", 5070, 0, ((const char *)0x08219628));
    if (cc->outputlist == NULL) {
        cc->outputlist = o;
    } else {
        for (p = cc->outputlist; p->next; p = p->next)
            ;
        p->next = o;
        o->prev = p;
    }
    pthread_mutex_unlock(&cc->mutex);
    return 0;
}

int _delalloutputdevices(struct cc *cc)
{
    struct cc_output *o;
    struct cc_output *next;

    if (pthread_mutex_lock(&cc->mutex) != 0)
        MME_LOG(1, "_delalloutputdevices", 5093, 0, ((const char *)0x08219628));
    o = cc->outputlist;
    for (;;) {
        if (o == NULL) {
            cc->outputlist = NULL;
            pthread_mutex_unlock(&cc->mutex);
            return 0;
        }
        next = o->next;
        free(o->name);
        free(o);
        o = next;
    }
}
