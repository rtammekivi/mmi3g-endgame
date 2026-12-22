/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int StarRec_PAL_SemaWait(void *s);
int StarRec_PAL_SemaSignal(void *s);
int AudioMatrix_HasInput(struct AmxMatrix *m, struct AmxInChan *c) __asm__("FUN_080f28c8");
int sAmx_MsgFree(struct AmxMatrix *m, char *body) __asm__("FUN_080f320c");
void AudioMatrix_TraceCount(struct AmxMatrix *m, const char *name, AmxTraceFn cb,
                            unsigned int *cnt) __asm__("FUN_080f34ac");
void AudioMatrix_TraceMsg(struct AmxMatrix *m, const char *name, AmxTraceFn cb, char *body) __asm__("FUN_080f3528");

void *sAmx_DispatchThread(void *arg) __asm__("FUN_080f35cc");

extern char s_08171f54[], s_08172730[], s_08172774[], s_081727ac[], s_081727f0[], s_08172830[], s_08172868[];

static inline int sAmx_SendCtrlModeSwitchOMQs(struct AmxMatrix *m, char **msg)
{
    int ret = 0;
    struct AmxMsg *h;
    struct AmxOutChan *o;
    struct AmxExOutChan *ex;

    if (m == 0) {
        CDC_ThrowMsg(0, "sAmx_SendCtrlModeSwitchOMQs(): invalid parameter \"pAudioMatrix\".", s_08171f54, 3090, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(0, "sAmx_SendCtrlModeSwitchOMQs(): invalid parameter \"ppMessage\".", s_08171f54, 3096, 1, 1);
        ret = 1;
    } else if (*msg == 0) {
        CDC_ThrowMsg(0, s_08172730, s_08171f54, 3102, 1, 1);
        ret = 1;
    } else {
        h = (struct AmxMsg *)*msg - 1;
        if (h->type != 2) {
            CDC_ThrowMsg(0, s_08172774, s_08171f54, 3115, 1, 1);
            ret = 2;
        } else {
            o = m->outputs;
            while (o != 0) {
                if (o->cbpending == 1) {
                    switch (MsgQueue_TrySendMsg(o->queue, *msg, 100)) {
                    case 0:
                        h->state++;
                        break;
                    case 4:
                        AudioMatrix_TraceCount(m, o->name, o->trace, &o->tracecnt);
                        CDC_ThrowMsg(0, s_081727ac, s_08171f54, 3151, 0, 0);
                        break;
                    default:
                        AudioMatrix_TraceCount(m, o->name, o->trace, &o->tracecnt);
                        CDC_ThrowMsg(0, s_081727f0, s_08171f54, 3159, 0, 0);
                        break;
                    }
                }
                o = o->next;
            }
            ex = m->exoutputs;
            while (ex != 0) {
                if (ex->cbpending == 1 && ex->mode == 0) {
                    if (ex->fn(ex, ex->arg, *msg, h->len, h->type) != 0) {
                        AudioMatrix_TraceCount(m, ex->name, ex->trace, &ex->tracecnt);
                        CDC_ThrowMsg(0, s_08172830, s_08171f54, 3195, 0, 0);
                    } else
                        h->state++;
                }
                ex = ex->next;
            }
            if (h->state == 1) {
                if (h->owner != 0 && (h->owner->links != 0 || h->owner->exlinks != 0))
                    AudioMatrix_TraceCount(m, h->owner->name, h->owner->trace, &h->owner->tracecnt);
                ret = sAmx_MsgFree(m, *msg);
                if (ret != 0) {
                    CDC_ThrowMsg(0, s_08172868, s_08171f54, 3230, 1, 1);
                } else
                    *msg = 0;
            } else
                h->state--;
        }
    }
    return ret;
}

void *sAmx_DispatchThread(void *arg)
{
    struct AmxMatrix *m = 0;
    char *msg = 0;
    int done = 0;
    int ret = 0;
    struct AmxMsg *h;
    struct AmxLink *l;
    struct AmxOutChan *o;
    struct AmxExOutChan *ex;

    m = arg;
    if (m != 0) {
    m->state = 1;
    do {
        if (MsgQueue_ReceiveMsg(m->queue, &msg) != 0)
            ret = 2;
        else if (msg == 0)
            done = 1;
        else {
            h = (struct AmxMsg *)msg - 1;
            if (h->type == 2) {
                if (StarRec_PAL_SemaSignal(m->sema44) != 0)
                    ret = 2;
                else if (StarRec_PAL_SemaWait(m->sema48) != 0)
                    ret = 2;
                else if (StarRec_PAL_MutexWait(m->mutex) != 0)
                    ret = 2;
                else {
                    ret = sAmx_SendCtrlModeSwitchOMQs(m, &msg);
                    if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                        ret = 2;
                }
            } else if (StarRec_PAL_MutexWait(m->mutex) != 0)
                ret = 2;
            else {
                if (h->owner == 0) {
                    ret = 2;
                    sAmx_MsgFree(m, msg);
                } else {
                    ret = AudioMatrix_HasInput(m, h->owner);
                switch (ret) {
                case 0:
                    if (h->owner->trace != 0 && h->len != 0)
                        AudioMatrix_TraceMsg(m, h->owner->name, h->owner->trace, msg);
                    l = h->owner->links;
                    while (l != 0) {
                        if (MsgQueue_TrySendMsg(((struct AmxOutChan *)l->out)->queue, msg, 100) == 0) {
                            h->state++;
                            if (((struct AmxOutChan *)l->out)->trace != 0 && h->len != 0)
                                AudioMatrix_TraceMsg(m, ((struct AmxOutChan *)l->out)->name,
                                                     ((struct AmxOutChan *)l->out)->trace, msg);
                        } else {
                            o = l->out;
                            AudioMatrix_TraceCount(m, o->name, o->trace, &o->tracecnt);
                        }
                        l = l->next;
                    }
                    l = h->owner->exlinks;
                    while (l != 0) {
                        if (((struct AmxExOutChan *)l->out)->mode == 0) {
                            if (((struct AmxExOutChan *)l->out)->fn(l->out, ((struct AmxExOutChan *)l->out)->arg, msg,
                                                                    h->len, h->type) != 0) {
                                ex = l->out;
                                AudioMatrix_TraceCount(m, ex->name, ex->trace, &ex->tracecnt);
                            } else {
                                h->state++;
                                if (((struct AmxExOutChan *)l->out)->trace != 0 && h->len != 0)
                                    AudioMatrix_TraceMsg(m, ((struct AmxExOutChan *)l->out)->name,
                                                         ((struct AmxExOutChan *)l->out)->trace, msg);
                            }
                        }
                        l = l->next;
                    }
                    if (h->state == 1) {
                        if (h->owner != 0 && (h->owner->links != 0 || h->owner->exlinks != 0))
                            AudioMatrix_TraceCount(m, h->owner->name, h->owner->trace, &h->owner->tracecnt);
                        if (sAmx_MsgFree(m, msg) != 0)
                            ret = 2;
                    } else
                        h->state--;
                    break;
                case 3:
                    ret = sAmx_MsgFree(m, msg);
                    break;
                default:
                    sAmx_MsgFree(m, msg);
                    break;
                }
                }
                if (StarRec_PAL_MutexSignal(m->mutex) != 0)
                    ret = 2;
            }
        }
    } while (done != 1 && ret == 0);
    m->state = 0;
    }
    return 0;
}
