/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbusphonet.h"

struct FbusPhonetState {
    unsigned char type;
    char pad01[3];
    int state;
    unsigned int used;
    unsigned int total;
    char pad10[28 - 16];
};

struct FbusPhonetName {
    unsigned char type;
    char pad01[3];
    char name[21];
    unsigned char seq;
    char pad1a[28 - 26];
};

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08047e94");
int FbusPhonet_Error(struct FbusPhonet *p, unsigned char code) __asm__("FUN_080c3438");
int FbusPhonet_Nop(struct FbusPhonet *p) __asm__("FUN_080c36e0");
int FbusPhonet_TextDone(struct FbusPhonet *p) __asm__("FUN_080c36f0");

static int sFbusPhonet_IsSkipped(unsigned char type)
{
    switch (type) {
    case 8:
    case 9:
    case 10:
    case 12:
    case 19:
    case 27:
    case 28:
    case 30:
    case 44:
    case 47:
    case 56:
        return 2;
    default:
        return 2;
    case 1:
    case 7:
    case 11:
    case 15:
    case 25:
    case 51:
        return 0;
    }
}

static int sFbusPhonet_ParseHeader(struct FbusPhonet *p)
{
    if (p->buf[3] <= 15)
        return 3;
    p->ref = (p->buf[6] << 8) + p->buf[7];
    p->state = p->buf[5];
    p->segs = p->buf[15] + 1;
    return 0;
}

static int sFbusPhonet_ParseText(struct FbusPhonet *p)
{
    int i;
    int j;
    int n;

    if (p->buf[3] <= 5 || p->buf[3] - p->buf[5] <= 5)
        return 3;
    p->rxtextLen = 0;
    n = p->buf[5] + 6;
    for (i = 6, j = 0; i < n && j <= 255; i++, j++) {
        p->rxtext[j] = p->buf[i];
        p->rxtextLen++;
    }
    p->hasText = 1;
    return 0;
}

static int sFbusPhonet_NumberType(struct FbusPhonet *p)
{
    switch (p->numType) {
    case 0:
        if (p->state == 6)
            return 8;
        if (p->state == 1 || p->state == 2 || p->state == 3)
            return 9;
        return 7;
    case 1:
        return 7;
    case 2:
        return 1;
    case 3:
        return 3;
    case 4:
        return 4;
    case 6:
        return 0;
    case 10:
        return 2;
    case 17:
        return 6;
    case 18:
        return 7;
    case 19:
        return 7;
    case 21:
        return 7;
    case 22:
        return 7;
    case 255:
        return 7;
    default:
        return 7;
    }
}

static int sFbusPhonet_AddNumber(struct FbusPhonet *p, char *number)
{
    char name[257];
    int type;

    type = sFbusPhonet_NumberType(p);
    StarRec_PAL_strncpy(name, p->rxtext, 257);
    if (p->entries <= 4) {
        StarRec_PAL_strncpy(p->entry[p->entries].num, number, 65);
        p->entry[p->entries].type = type;
        p->entries++;
    }
    p->hasNumber = 0;
    p->numbers++;
    return 0;
}

static int sFbusPhonet_ParseNumber(struct FbusPhonet *p)
{
    int i;
    int j;
    int n;

    if (p->buf[3] <= 9 || p->buf[3] - p->buf[9] <= 9)
        return 3;
    n = p->buf[9] + 9;
    for (i = 11, j = 0; i < n && j <= 63; i += 2, j++)
        p->number[j] = p->buf[i];
    p->number[j] = 0;
    p->hasNumber = 1;
    p->numType = p->buf[5];
    return sFbusPhonet_AddNumber(p, p->number);
}

static int sFbusPhonet_Segment(struct FbusPhonet *p)
{
    int ret;

    if (p->pos > 256) {
        if (--p->segs == 0)
            FbusPhonet_TextDone(p);
        return 3;
    }
    ret = 0;
    switch (p->buf[0]) {
    case 1:
        ret = sFbusPhonet_ParseHeader(p);
        break;
    case 7:
        ret = sFbusPhonet_ParseText(p);
        break;
    case 11:
        ret = sFbusPhonet_ParseNumber(p);
        break;
    case 15:
        ret = FbusPhonet_TextDone(p);
        break;
    case 25:
        ret = FbusPhonet_TextDone(p);
        break;
    case 51:
        ret = FbusPhonet_TextDone(p);
        break;
    case 8:
        ret = FbusPhonet_Nop(p);
        break;
    case 9:
        ret = FbusPhonet_Nop(p);
        break;
    case 10:
        ret = FbusPhonet_Nop(p);
        break;
    case 44:
        ret = FbusPhonet_Nop(p);
        break;
    case 56:
        ret = FbusPhonet_Nop(p);
        break;
    case 12:
    case 19:
    case 27:
    case 28:
    case 30:
    case 47:
        break;
    default:
        ret = 3;
        break;
    }
    if (--p->segs == 0)
        ret = FbusPhonet_TextDone(p);
    return ret;
}

static void sFbusPhonet_Body(struct FbusPhonet *p, unsigned char c)
{
    if (p == 0)
        return;
    if (p->skip == 0 && p->pos <= 255)
        p->buf[p->pos] = c;
    p->pos++;
    if (p->need > p->pos)
        return;
    p->skip = 0;
    switch (p->msgState) {
    case 0:
        if (p->frame == 0xff) {
            p->msgState = 8;
            return;
        }
        if (p->frame == 0xd0 || (p->frame == 27 && p->req != 2))
            p->msgState = 7;
        else if (p->len > 3) {
            p->need = 4;
            p->msgState = 1;
        } else
            p->msgState = 8;
        break;
    case 1:
        p->seq = p->buf[1];
        p->msgType = p->buf[3];
        switch (p->msgType) {
        case 4:
        case 22:
            p->need = p->len;
            p->msgState = 2;
            break;
        case 8:
            p->hasText = 0;
            p->hasNumber = 0;
            p->active = 0;
            p->numbers = 0;
            p->ref = 0;
            p->segs = 1;
            p->rxtext[0] = 0;
            p->rxtextLen = 0;
            p->entries = 0;
            p->need = 6;
            p->msgState = 3;
            break;
        default:
            p->msgState = 8;
            break;
        }
        break;
    case 2:
        break;
    case 4:
        p->need = (p->buf[2] << 8) + p->buf[3];
        if (p->need - p->pos > p->len - p->count) {
            p->msgState = 8;
            return;
        }
        if (sFbusPhonet_IsSkipped(p->buf[0]) != 0) {
            p->active = 1;
            p->msgState = 3;
            p->skip = 1;
            if (--p->segs == 0)
                FbusPhonet_TextDone(p);
        } else
            p->msgState = 5;
        break;
    case 5:
        p->active = 1;
        if (sFbusPhonet_Segment(p) != 0) {
            p->msgState = 8;
            return;
        }
        if (p->msgState > 5)
            return;
    case 3:
        if (p->len - p->count <= 3) {
            if (p->active != 0)
                p->msgState = 6;
            else
                p->msgState = 8;
        } else {
            p->msgState = 4;
            p->pos = 0;
            p->need = 4;
        }
        break;
    case 6:
    case 7:
    case 8:
        p->pos--;
        break;
    }
}

static int sFbusPhonet_OnState(struct FbusPhonet *p)
{
    struct FbusPhonetState ev;
    unsigned int used;
    unsigned int total;
    int state;

    if (p->len <= 15 || FbusPhonet_SetState(p, p->buf[5]) != 0)
        return FbusPhonet_Error(p, 2);
    state = p->state;
    if (state == 1 || state == 2 || state == 3) {
        total = p->buf[21];
        used = total;
        if (total == 0)
            total = 1;
    } else {
        used = (p->buf[20] << 8) + p->buf[21];
        total = (p->buf[18] << 8) + p->buf[19];
    }
    if (total == 0 && used == 0)
        total = 1;
    if (total < used)
        total = used;
    ev.type = 2;
    ev.state = p->state;
    ev.used = used;
    ev.total = total;
    p->phase = 4;
    return FbusPhonet_Notify(p, &ev);
}

static int sFbusPhonet_OnName(struct FbusPhonet *p)
{
    struct FbusPhonetName ev;

    if (p->len <= 10)
        return FbusPhonet_Error(p, 2);
    p->buf[p->len - 1] = 0;
    p->seq = p->buf[1];
    ev.type = 4;
    ev.seq = p->seq;
    if (p->buf[9] - 1 > 20) {
        StarRec_PAL_strncpy(ev.name, (char *)&p->buf[10], 20);
        ev.name[20] = 0;
    } else {
        StarRec_PAL_strncpy(ev.name, (char *)&p->buf[10], p->buf[9]);
        ev.name[p->buf[9]] = 0;
    }
    FbusPhonet_Notify(p, &ev);
    p->phase = 4;
    return 0;
}

static void sFbusPhonet_End(struct FbusPhonet *p)
{
    if (p == 0)
        return;
    switch (p->msgState) {
    case 2:
        switch (p->msgType) {
        case 4:
            sFbusPhonet_OnState(p);
            return;
        case 22:
            sFbusPhonet_OnName(p);
            return;
        }
        break;
    case 6:
        if (p->msgType == 8) {
            if (p->last < p->index)
                FbusPhonet_Error(p, 1);
            else
                p->phase = 1;
            return;
        }
        break;
    case 7:
        if (p->frame == 0xd0 || (p->frame == 27 && p->req != 2))
            FbusPhonet_Error(p, 3);
        else
            FbusPhonet_Error(p, 1);
        return;
    }
    FbusPhonet_Error(p, 2);
}

static void sFbusPhonet_Byte(struct FbusPhonet *p, unsigned char c)
{
    if (p == 0)
        return;
    switch (p->byteState) {
    case 0:
        if (c != 25)
            p->byteState = 11;
        else
            p->byteState = 1;
        break;
    case 1:
        p->byteState = 2;
        break;
    case 2:
        p->byteState = 3;
        break;
    case 3:
        switch (c) {
        case 3:
        case 27:
        case 0xd0:
        case 0xd2:
            p->frame = c;
            break;
        default:
            p->frame = 0xff;
            break;
        }
        p->byteState = 4;
        break;
    case 4:
        p->len = c << 8;
        p->byteState = 5;
        break;
    case 5:
        p->len += c;
        if (p->len <= 0)
            p->byteState = 11;
        else {
            p->count = 0;
            p->byteState = 10;
            p->msgState = 0;
            p->need = 1;
            p->pos = 0;
            p->msgType = 0xff;
        }
        break;
    case 10:
        p->count++;
        sFbusPhonet_Body(p, c);
        if (p->count >= p->len) {
            sFbusPhonet_End(p);
            p->byteState = 0;
        }
        break;
    case 11:
        if (c == 25)
            p->byteState = 1;
        break;
    }
}

void FbusPhonet_Input(struct FbusPhonet *p, unsigned char *data, int len) __asm__("FUN_080c3798");

void FbusPhonet_Input(struct FbusPhonet *p, unsigned char *data, int len)
{
    int i;

    if (p == 0)
        return;
    if (len <= 0)
        return;
    if (data == 0)
        return;
    if (p->phase == 1)
        return;
    for (i = 0; i < len; i++)
        sFbusPhonet_Byte(p, data[i]);
}
