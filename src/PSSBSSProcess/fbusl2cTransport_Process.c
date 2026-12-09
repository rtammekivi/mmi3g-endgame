/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusl2cTransport_evt {
    long type;
    int value;
    int pad[3];
};

struct fbusl2cTransport_link {
    int req;
    int a;
    int b;
};

struct fbusl2cTransport_linkEvt {
    long type;
    int value;
    struct fbusl2cTransport_link link;
};

struct fbusRead {
    int type;
    void *data;
    int len;
};

struct FbusPhonet_req {
    unsigned char type;
    unsigned char pad1[3];
    unsigned char mode;
    unsigned char pad5[3];
    int first;
    int last;
};

struct fbusl2cTransport {
    void (*cb)(void *evt, void *ctx);
    char name[0x14];
    void *ctx;
    int req;
    unsigned int mode2;
    int x24;
    int x28;
    int x2c;
    int x30;
    int x34;
    unsigned char mode;
    char pad039[0x40 - 0x39];
    int x40;
    int x44;
    int x48;
    struct fbusl2cTransport_link link;
    int busy;
    int queued;
    struct FbusPhonet_req pending;
    int state;
    int x74;
    int x78;
    int pad7c;
    unsigned int x80;
    int x84;
    unsigned int deadline;
    unsigned int deadline2;
    unsigned int deadline3;
    char pad094[0xbc - 0x94];
    unsigned char rx[0x35c - 0xbc];
    int rxlen;
    char pad360[0x368 - 0x360];
    char phonet[0x8e8 - 0x368];
    char queue[4];
};

int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int fbusl2cTransport_Close(void *h) __asm__("FUN_080c19c4");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");
int GPhoneTimer_Pending(unsigned int deadline) __asm__("FUN_0815ce04");
int FbusPhonet_Request(void *p, struct FbusPhonet_req *r) __asm__("FUN_080c3608");
int FbusPhonet_Step(void *p) __asm__("FUN_080c3468");
void FbusPhonet_Input(void *p, unsigned char *data, int len) __asm__("FUN_080c3798");
int FbusPhonet_Check(void *p) __asm__("FUN_080c3362");
int FbusPhonet_GetPhase(void *p) __asm__("FUN_080c337a");
void FbusPhonet_ResetPhase(void *p) __asm__("FUN_080c3396");
int FbusPhonet_SendReq(void *p) __asm__("FUN_080c33e0");

int fbusl2cTransport_Process(void *h) __asm__("FUN_080c2008");

static inline void sFbusl2cTransport_Msg(struct fbusl2cTransport *t, int type)
{
    struct fbusl2cTransport_evt evt;

    switch (type) {
    case 0:
        t->x80 = 3;
        break;
    case 1:
        evt.type = 12;
        evt.value = t->req;
        t->cb(&evt, t->ctx);
        break;
    case 2:
        switch (t->state) {
        case 0:
        case 1:
        case 2:
            return;
        case 7:
            t->x80 = 6;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            t->x80 = 5;
            break;
        case 8:
            t->state = 7;
            t->x80 = 5;
            break;
        }
        break;
    case 3:
    case 4:
        t->x74 = 1;
        break;
    }
}

static inline void sFbusl2cTransport_Timeout(struct fbusl2cTransport *t)
{
    if (GPhoneTimer_Pending(t->deadline) == 0)
        t->state = 8;
}

static inline void sFbusl2cTransport_Starting(struct fbusl2cTransport *t)
{
    switch (t->x80) {
    case 2:
        sFbusl2cTransport_Timeout(t);
        break;
    case 3:
        t->state = 4;
        t->x74 = 1;
        t->x78 = 1;
        t->rxlen = 0;
        break;
    case 4:
        break;
    case 5:
    case 6: {
        char buf[0x1668];

        memcpy(buf, t, 0x98c);
        fbusl2cTransport_Close(buf);
        break;
    }
    }
}

static inline void sFbusl2cTransport_Online(struct fbusl2cTransport *t)
{
    struct fbusl2cTransport_evt evt;
    int r;

    if (t->x80 == 5) {
        t->state = 8;
        evt.type = 9;
        evt.value = t->req;
        t->cb(&evt, t->ctx);
        return;
    }
    r = FbusPhonet_Step(t->phonet);
    if (r != 0)
        return;
    if (t->rxlen > 0) {
        FbusPhonet_Input(t->phonet, t->rx, t->rxlen);
        t->rxlen = r;
        t->x78 = 1;
    }
    sFbusl2cTransport_Timeout(t);
}

static inline void sFbusl2cTransport_Connected(struct fbusl2cTransport *t)
{
    struct FbusPhonet_req req;
    struct fbusl2cTransport_linkEvt evt;

    switch (t->x80) {
    case 3:
        break;
    case 5:
    case 6:
        FbusPhonet_Check(t->phonet);
        t->state = 7;
        return;
    default:
        return;
    }
    if (t->rxlen > 0) {
        FbusPhonet_Input(t->phonet, t->rx, t->rxlen);
        t->rxlen = 0;
        t->x78 = 1;
        t->deadline2 = GPhoneTimer_Deadline(40000);
    }
    if (FbusPhonet_Step(t->phonet) != 0)
        return;
    if ((unsigned int)(FbusPhonet_GetPhase(t->phonet) - 2) <= 1) {
        if (GPhoneTimer_Pending(t->deadline2) == 0) {
            t->mode2 = 1;
            FbusPhonet_ResetPhase(t->phonet);
            evt.type = 6;
            evt.value = t->req;
            t->cb(&evt, t->ctx);
            return;
        }
    } else if (t->queued == 1 && t->busy == 0) {
        if (FbusPhonet_Request(t->phonet, &t->pending) == 0) {
            t->queued = 0;
            t->deadline2 = GPhoneTimer_Deadline(40000);
            return;
        }
    } else if (t->x84 == 1 && GPhoneTimer_Pending(t->deadline3) == 0 && t->busy != 1) {
        FbusPhonet_SendReq(t->phonet);
        t->busy = 1;
    }
    if (t->x34 == 1 && t->mode2 != 4) {
        t->mode2 = t->x34;
        evt.type = 7;
        evt.value = t->req;
        t->cb(&evt, t->ctx);
        t->x34 = 0;
        return;
    }
    if (t->queued == 1)
        return;
    switch (t->req) {
    case 4:
        switch (t->mode2) {
        case 3:
        case 5:
            if (t->x30 != 0) {
                t->x28--;
                t->x30 = 0;
                t->x44++;
            }
            if (t->x28 <= 0 || t->x2c > t->x24) {
                t->mode2 = 1;
                evt.type = 5;
                evt.value = t->req;
                t->cb(&evt, t->ctx);
                return;
            } else if (t->x40 > t->x44) {
                if (t->x84 == 2)
                    return;
                t->mode2 = 4;
                req.type = 4;
                req.mode = t->mode;
                req.first = t->x2c;
                req.last = t->x2c;
                t->x2c++;
                if (t->busy == 1) {
                    memcpy(&t->pending, &req, sizeof(req));
                    t->queued = 1;
                    return;
                }
                FbusPhonet_Request(t->phonet, &req);
                t->deadline2 = GPhoneTimer_Deadline(40000);
                return;
            } else {
                t->x40 = 0;
                t->x44 = 0;
                t->mode2 = 6;
                t->x48 = 1;
                evt.type = 4;
                evt.value = t->req;
                t->cb(&evt, t->ctx);
                return;
            }
        case 6:
            if (t->x48 != 1)
                t->mode2 = 5;
            return;
        }
        break;
    case 2:
        t->link.req = t->req;
        t->link.a = 0;
        t->link.b = 0;
        t->mode2 = 1;
        evt.value = t->req;
        evt.link = t->link;
        evt.type = 5;
        t->cb(&evt, t->ctx);
        return;
    }
}

static inline void sFbusl2cTransport_Closing(struct fbusl2cTransport *t)
{
    struct {
        int type;
        int value;
        int pad[3];
    } e;

    switch (t->x80) {
    case 1:
    case 5:
        e.type = 9;
        break;
    case 6:
        e.type = 2;
        break;
    case 4:
        sFbusl2cTransport_Timeout(t);
        return;
    default:
        return;
    }
    e.value = t->req;
    t->cb(&e, t->ctx);
    t->state = 2;
    t->x80 = 0;
}

int fbusl2cTransport_Process(void *h)
{
    struct fbusl2cTransport *t;
    struct fbusRead msg;

    if (h == 0)
        return 4;
    t = h;
    if (MsgQ_Get(t->queue, &msg) > 0)
        sFbusl2cTransport_Msg(t, msg.type);
    switch (t->state) {
    case 3:
        sFbusl2cTransport_Starting(t);
        break;
    case 4: {
        struct FbusPhonet_req req;

        t->deadline = GPhoneTimer_Deadline(6000);
        t->state = 5;
        req.type = 1;
        if (FbusPhonet_Request(t->phonet, &req) != 0)
            t->state = 4;
        break;
    }
    case 5:
        sFbusl2cTransport_Online(t);
        break;
    case 6:
        sFbusl2cTransport_Connected(t);
        break;
    case 7:
        sFbusl2cTransport_Closing(t);
        break;
    }
    return 0;
}
