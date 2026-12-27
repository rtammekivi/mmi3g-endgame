/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

struct sdp_query {
    char pad0[0x2a];
    unsigned short attr;
    unsigned short sub;
    unsigned char state;
    char pad2f;
    int type;
    unsigned short len;
    char pad36[2];
    unsigned char *data;
};

int sdp_parse(struct sdp_query *q) __asm__("FUN_081f7f48");
unsigned short bt_getBE16(const unsigned char *p) __asm__("FUN_081ea024");

int sppch_sdpParse(unsigned char idx, struct sdp_query *q) __asm__("FUN_081e88c8");

static __inline__ int sppch_sdpQuery(struct sdp_query *q, const unsigned short attr, const unsigned short sub)
{
    q->attr = attr;
    q->sub = sub;
    return sdp_parse(q);
}

int sppch_sdpParse(unsigned char idx, struct sdp_query *q)
{
    int ret = 1;

    if (!(sppch.ch[idx].f129 & 1)) {
        ret = sppch_sdpQuery(q, 4, 3);
        if (ret == 0 && q->type == 1 && q->len == 1) {
            sppch.ch[idx].f128 = *q->data;
            sppch.ch[idx].f129 |= 1;
            q->state = 1;
        }
        if (ret == 24)
            goto more;
    }
    if ((sppch.ch[idx].f129 & 2) == 0) {
        ret = sppch_sdpQuery(q, 9, 0x111e);
        if (ret == 0) {
            if (q->type == 2 && (q->len == 1 || q->len == 2)) {
                sppch.ch[idx].evt.f14.proto.id = q->sub;
                if (q->len == 1)
                    sppch.ch[idx].evt.f14.proto.ver += *q->data;
                else
                    sppch.ch[idx].evt.f14.proto.ver = bt_getBE16(q->data);
                sppch.ch[idx].evt.type = 6;
                sppch.ch[idx].evt.fc = 0;
                sppch.ch[idx].evt.idx = idx;
                sppch.ch[idx].f240(&sppch.ch[idx].evt);
                sppch.ch[idx].f129 |= 2;
                q->state = 1;
            }
        } else if (ret == 1) {
            ret = sppch_sdpQuery(q, 9, 0x111f);
            if (ret == 0 && q->type == 2 && (q->len == 1 || q->len == 2)) {
                sppch.ch[idx].evt.f14.proto.id = q->sub;
                if (q->len == 1)
                    sppch.ch[idx].evt.f14.proto.ver += *q->data;
                else
                    sppch.ch[idx].evt.f14.proto.ver = bt_getBE16(q->data);
                sppch.ch[idx].evt.type = 6;
                sppch.ch[idx].evt.fc = 0;
                sppch.ch[idx].evt.idx = idx;
                sppch.ch[idx].f240(&sppch.ch[idx].evt);
                sppch.ch[idx].f129 |= 2;
                q->state = 1;
            }
        }
        if (ret == 24) {
            if (q->len == 1)
                sppch.ch[idx].evt.f14.proto.ver = *(signed char *)q->data << 8;
            goto more;
        }
    }
    if ((sppch.ch[idx].f129 & 4) == 0) {
        ret = sppch_sdpQuery(q, 0x301, 0);
        if (ret == 0 && q->type == 1 && q->len == 1) {
            sppch.ch[idx].evt.f14.b = *q->data;
            sppch.ch[idx].evt.type = 5;
            sppch.ch[idx].evt.fc = 0;
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
            sppch.ch[idx].f129 |= 4;
            q->state = 1;
        }
        if (ret == 24)
            goto more;
    }
    if ((sppch.ch[idx].f129 & 8) == 0) {
        ret = sppch_sdpQuery(q, 0x311, 0);
        if (ret == 0 && q->type == 2 && (q->len == 1 || q->len == 2)) {
            if (q->len == 1)
                sppch.ch[idx].evt.f14.proto.id += *q->data;
            else
                sppch.ch[idx].evt.f14.proto.id = bt_getBE16(q->data);
            sppch.ch[idx].f10 = sppch.ch[idx].evt.f14.proto.id;
            sppch.ch[idx].evt.type = 4;
            sppch.ch[idx].evt.fc = 0;
            sppch.ch[idx].evt.idx = idx;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
            sppch.ch[idx].f129 |= 8;
        }
        if (ret == 24 && q->len == 1)
            sppch.ch[idx].evt.f14.proto.id = *(signed char *)q->data << 8;
    }
    if (ret == 24) {
more:
        q->state = 2;
        return ret;
    }
    q->attr = 4;
    q->state = 0;
    return (sppch.ch[idx].f129 & 1) ^ 1;
}
