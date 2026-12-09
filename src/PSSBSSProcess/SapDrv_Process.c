/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_Process(struct SapDrv *d) __asm__("FUN_08164984");

static __inline__ void sSapDrv_HandleMsg(struct SapDrv *d, struct SapDrvMsg *m, int open)
{
    struct SapDrvEvent ev2;
    struct SapStatus *s = 0;

    if (m->result != 6) {
        switch (m->result) {
        case 0:
            if (m->code == 22) {
                if (m->simapResult != 0) {
                    if (d->f24 != 0 || (unsigned)(m->simapResult - 5) > 1)
                        SapDrv_SetLinkState(d, 3);
                    else {
                        d->f24 = 1;
                        if (sSapDrv_SendDisconnect(d, 1) != 0)
                            SapDrv_SetLinkState(d, 3);
                    }
                } else
                    d->f24 = 0;
            } else if (m->code == 23) {
                if (m->simapResult != 0) {
                    if (m->simapResult == 6) {
                        if (d->f28 <= 0)
                            d->f28 = 2;
                    } else if (d->state == 6)
                        SapDrv_SetLinkState(d, 3);
                } else if (d->sub.discImmediate == 1 && d->f28 < 0)
                    d->f28 = 2;
                if (d->f24 == 1 && sSapDrv_SendConnect(d) != 0)
                    SapDrv_SetLinkState(d, 3);
            }
            break;
        case 2:
            if (m->code == 23)
                SapDrv_SetLinkState(d, 2);
            else
                SapDrv_SetLinkState(d, 3);
            break;
        case 3:
            SapDrv_SetLinkState(d, 3);
            if (m->code == 23)
                SapDrv_SetLinkState(d, 2);
            else
                SapDrv_SetLinkState(d, 3);
            break;
        case 1:
        case 4:
        case 5:
            SapDrv_SetLinkState(d, 3);
            break;
        default:
            SapDrv_SetLinkState(d, 3);
            break;
        }
    } else {
        s = (struct SapStatus *)&m->simapResult;
        if (s->simapResult == 16) {
            d->role = s->link.role;
            d->sub.f00 = s->link.conState;
            if (s->link.cause == 30)
                d->sub.f04 = open;
            if (s->link.conState == 0) {
                switch (d->state) {
                case 2:
                    Timer_Start(d->sub.timer, 20000);
                    d->sub.f08 = 1;
                    break;
                case 3:
                    if (d->f20 == 1)
                        SapDrv_SetLinkState(d, 3);
                    break;
                case 4:
                    if (s->link.role == 2) {
                        if (d->sub.f20 == 0) {
                            Timer_Start(d->sub.timer, 0);
                            d->sub.discPending = 0;
                            if (sSapDrv_SendDisconnect(d, 1) != 0)
                                SapDrv_SetLinkState(d, 3);
                        }
                    } else if (s->link.role == 0)
                        SapDrv_SetLinkState(d, 2);
                    break;
                case 6:
                    if (s->link.role == 0) {
                        SapDrv_SetState(d, 1);
                        if (d->sub.f04 == 1) {
                            ev2.f04 = 1;
                            d->sub.f04 = 0;
                        } else
                            ev2.f04 = 0;
                        ev2.type = 1;
                        d->cb(&ev2, d->ctx);
                    }
                    break;
                }
                d->f20 = 0;
            } else if (s->link.conState == 1) {
                d->f20 = 1;
                Timer_Start(d->sub.timer, 0);
                d->sub.f08 = 0;
                d->f28 = -1;
                SapDrv_SetLinkState(d, 1);
            }
        }
    }
}

int SapDrv_Process(struct SapDrv *d)
{
    struct SapDrvEvent ev;
    struct SapDrvMsg msg;
    int len;
    int n;
    int open;
    struct SapDrv *p;

    if (d == 0)
        goto out;
    p = d;
    open = p->open;
    if (open != 1)
        goto out;
    n = MsgQ_Get(&p->q, &msg);
    if (n < 0)
        ;
    else if (n <= 0)
        ;
    else
        sSapDrv_HandleMsg(p, &msg, open);
    ev.data = 0;
    ev.len = 0;
    switch (p->state) {
    case 2:
        if (p->idle == 1)
            SapDrv_Receive(p, &len);
        if (p->sub.f08 == 1 && Timer_Running(p->sub.timer) == 0) {
            Timer_Start(p->sub.timer, 0);
            p->sub.f08 = 0;
            SapDrv_SetState(p, 5);
        }
        if (p->f34 == 1) {
            SapDrv_SetState(p, 3);
            SapDrv_SetLinkState(p, 0);
            ev.type = 0;
            p->cb(&ev, p->ctx);
        } else if (p->f34 == 3) {
            SapDrv_SetState(p, 5);
            SapDrv_SetLinkState(p, 0);
        }
        break;
    case 3:
        if (p->idle == 1)
            SapDrv_Receive(p, &len);
        if (p->f34 == 3) {
            SapDrv_SetState(p, 5);
            SapDrv_SetLinkState(p, 0);
        }
        break;
    case 4:
        if (p->idle == 1)
            SapDrv_Receive(p, &len);
        if (p->f34 == 2) {
            do
                SapDrv_Receive(p, &len);
            while (len > 0);
            SapDrv_SetState(p, 1);
            SapDrv_SetLinkState(p, 0);
            ev.type = 1;
            p->cb(&ev, p->ctx);
        } else if (p->sub.discPending == 1) {
            if (Timer_Running(p->sub.timer) == 0) {
                Timer_Start(p->sub.timer, 0);
                p->sub.discPending = 0;
                if (sSapDrv_SendDisconnect(p, 1) != 0)
                    SapDrv_SetState(p, 5);
            }
        } else if (p->sub.discImmediate == 1) {
            if (Timer_Running(p->sub.timer) == 0) {
                Timer_Start(p->sub.timer, 0);
                p->sub.discImmediate = 0;
                if (p->f28 > 0) {
                    if (sSapDrv_SendDisconnect(p, 1) != 0) {
                        SapDrv_SetState(p, 1);
                        SapDrv_SetLinkState(p, 0);
                        ev.type = 3;
                        ev.f04 = 0;
                        p->cb(&ev, p->ctx);
                    }
                    p->f28--;
                    SapDrv_SetState(p, 6);
                } else {
                    SapDrv_SetState(p, 1);
                    SapDrv_SetLinkState(p, 0);
                    ev.f04 = 0;
                    ev.type = 3;
                    p->cb(&ev, p->ctx);
                }
            }
        } else if (p->f34 == 3) {
            SapDrv_SetState(p, 5);
            SapDrv_SetLinkState(p, 0);
        }
        break;
    case 5:
        SapDrv_SetState(p, 6);
        SapDrv_SetLinkState(p, 0);
        if (sSapDrv_SendDisconnect(p, 1) != 0) {
            SapDrv_SetState(p, 1);
            ev.f04 = 0;
            ev.type = 3;
            p->cb(&ev, p->ctx);
        }
        break;
    case 6:
        if (p->f34 == 3) {
            SapDrv_SetState(p, 1);
            SapDrv_SetLinkState(p, 0);
            ev.type = 3;
            p->cb(&ev, p->ctx);
        } else if (p->sub.discImmediate == 1 && Timer_Running(p->sub.timer) == 0) {
            if (p->f28 > 0) {
                if (sSapDrv_SendDisconnect(p, 1) != 0) {
                    SapDrv_SetState(p, 1);
                    SapDrv_SetLinkState(p, 0);
                    ev.type = 3;
                    ev.f04 = 0;
                    p->cb(&ev, p->ctx);
                }
                p->f28--;
            } else {
                Timer_Start(p->sub.timer, 0);
                p->sub.discImmediate = 0;
                SapDrv_SetState(p, 1);
                SapDrv_SetLinkState(p, 0);
                ev.f04 = 0;
                ev.type = 3;
                p->cb(&ev, p->ctx);
            }
        }
        break;
    }
out:
    return 0;
}
