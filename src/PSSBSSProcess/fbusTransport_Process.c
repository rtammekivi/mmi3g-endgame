/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTransport_evt {
    int type;
    int value;
    int pad[3];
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

struct fbusTransport {
    void (*cb)(struct fbusTransport_evt *evt, void *ctx);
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
    char pad039[0x3c - 0x39];
    int x3c;
    int x40;
    int x44;
    int x48;
    char pad04c[0x58 - 0x4c];
    int state;
    int x5c;
    int x60;
    int pad064;
    unsigned int x68;
    unsigned int x6c;
    unsigned int x70;
    char pad074[0x9c - 0x74];
    unsigned char rx[700];
    int rxlen;
    char pad35c[0x364 - 0x35c];
    char phonet[0x8e0 - 0x364];
    void *fd;
    char queue[4];
};

int MsgQ_Get(void *q, void *msg) __asm__("FUN_081595b4");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int fbusTransport_Close(void *h) __asm__("FUN_080c2820");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");
int GPhoneTimer_Pending(unsigned int deadline) __asm__("FUN_0815ce04");
int FbusPhonet_Request(void *p, struct FbusPhonet_req *r) __asm__("FUN_080c3608");
int FbusPhonet_Step(void *p) __asm__("FUN_080c3468");
void FbusPhonet_Input(void *p, unsigned char *data, int len) __asm__("FUN_080c3798");
int FbusPhonet_Check(void *p) __asm__("FUN_080c3362");
int FbusPhonet_GetPhase(void *p) __asm__("FUN_080c337a");
int FbusPhonet_SendReq(void *p) __asm__("FUN_080c33e0");

int fbusTransport_Process(void *h) __asm__("FUN_080c2e68");

static inline void sFbusTransport_Msg(struct fbusTransport *t, int type)
{
    struct fbusTransport_evt evt;

    switch (type) {
    case 0:
        t->x68 = 3;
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
            t->x68 = 6;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            t->x68 = 5;
            break;
        case 8:
            t->state = 7;
            t->x68 = 5;
            break;
        }
        break;
    case 3:
    case 4:
        t->x5c = 1;
        break;
    }
}

static inline void sFbusTransport_Timeout(struct fbusTransport *t)
{
    if (GPhoneTimer_Pending(t->x6c) == 0)
        t->state = 8;
}

static inline void sFbusTransport_Starting(struct fbusTransport *t)
{
    switch (t->x68) {
    case 2:
        sFbusTransport_Timeout(t);
        break;
    case 3:
        t->state = 4;
        t->x5c = 1;
        t->x60 = 1;
        t->rxlen = 0;
        break;
    case 4:
        break;
    case 5:
    case 6: {
        char buf[0x1668];

        memcpy(buf, t, 0x988);
        fbusTransport_Close(buf);
        break;
    }
    }
}

static inline void sFbusTransport_Connected(struct fbusTransport *t)
{
    struct fbusTransport_evt evt;
    int ev;

    switch (t->x68) {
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
        t->x60 = 1;
        t->x70 = GPhoneTimer_Deadline(2000);
    }
    if (FbusPhonet_Step(t->phonet) != 0)
        return;
    if ((unsigned int)(FbusPhonet_GetPhase(t->phonet) - 2) <= 1 && GPhoneTimer_Pending(t->x70) == 0) {
        FbusPhonet_SendReq(t->phonet);
        t->x70 = GPhoneTimer_Deadline(2000);
    }
    if (t->x34 == 1 && t->mode2 != 4) {
        t->mode2 = t->x34;
        evt.type = 7;
        evt.value = t->req;
        t->cb(&evt, t->ctx);
        t->x34 = 0;
        return;
    }
    if (t->req != 4)
        return;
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
            ev = 5;
        } else if (t->x40 > t->x44) {
            struct FbusPhonet_req req;

            t->mode2 = 4;
            req.type = 4;
            req.mode = t->mode;
            req.first = t->x2c;
            req.last = t->x2c;
            t->x2c++;
            FbusPhonet_Request(t->phonet, &req);
            t->x70 = GPhoneTimer_Deadline(2000);
            return;
        } else {
            t->x40 = 0;
            t->x44 = 0;
            t->mode2 = 6;
            t->x48 = 1;
            ev = 4;
        }
        evt.type = ev;
        evt.value = t->req;
        t->cb(&evt, t->ctx);
        return;
    case 6:
        if (t->x48 != 1)
            t->mode2 = 5;
        return;
    }
}

static inline void sFbusTransport_Closing(struct fbusTransport *t)
{
    struct {
        int type;
        int value;
        int pad[3];
    } e;

    switch (t->x68) {
    case 1:
    case 5:
        e.type = 9;
        break;
    case 6:
        e.type = 2;
        break;
    case 4:
        sFbusTransport_Timeout(t);
        return;
    default:
        return;
    }
    e.value = t->req;
    t->cb((struct fbusTransport_evt *)&e, t->ctx);
    t->state = 2;
    t->x68 = 0;
}

int fbusTransport_Process(void *h)
{
    struct fbusTransport *t;
    struct fbusRead msg;

    if (h == 0)
        return 4;
    t = h;
    if (MsgQ_Get(t->queue, &msg) > 0)
        sFbusTransport_Msg(t, msg.type);
    switch (t->state) {
    case 3:
        sFbusTransport_Starting(t);
        break;
    case 4: {
        struct FbusPhonet_req req;

        t->x6c = GPhoneTimer_Deadline(6000);
        t->state = 5;
        req.type = 1;
        if (FbusPhonet_Request(t->phonet, &req) != 0)
            t->state = 4;
        break;
    }
    case 5: {
        int r = FbusPhonet_Step(t->phonet);

        if (r != 0)
            break;
        if (t->rxlen > 0) {
            FbusPhonet_Input(t->phonet, t->rx, t->rxlen);
            t->rxlen = r;
            t->x60 = 1;
        }
        sFbusTransport_Timeout(t);
        break;
    }
    case 6:
        sFbusTransport_Connected(t);
        break;
    case 7:
        sFbusTransport_Closing(t);
        break;
    }
    return 0;
}
