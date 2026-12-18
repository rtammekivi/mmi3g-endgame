/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse --param max-cse-path-length=5 */
#include "a2dpdev.h"

struct avrcp_conn;

struct avrcp_values {
    unsigned int n;
    int *attrs;
    int *values;
};

struct avrcp_attrSel {
    int title;
    int artist;
    int album;
    int number;
    int total;
    int genre;
    int time;
};

struct avrcp_charsets {
    unsigned char count;
    unsigned short *charsets;
};

struct avrcp_wmsg {
    int type;
    void *resp;
    union {
        struct {
            const char *str;
            union {
                int *uuid;
                const char *press;
                int *ids;
            };
        };
        int attr;
        unsigned int n;
        struct avrcp_values values;
        struct avrcp_attrSel sel;
        struct avrcp_charsets cs;
    };
};

struct avrcp_wev {
    signed char type;
    signed char status;
    signed char reason;
    char pad3;
    void *resp;
    char pad8[88];
};

struct avrcp_sconn {
    void *busy;
    struct avrcp_conn *conn;
    int type;
    char addr[20];
    void *slot;
    void *resp;
};

typedef void (*avrcp_slotFn)(struct avrcp_wev *ev, void *ctx);

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern int avrcp_tgActive __asm__("d_083b6cc0");
extern void *avrcp_ctList __asm__("d_083b8b80");
extern void *avrcp_tgList __asm__("d_083b8b84");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");

extern const char str_press[] __asm__("s_083863fc");
extern const char str_release[] __asm__("s_08386404");
extern const char bs_normal[] __asm__("s_0838640c");
extern const char bs_warning[] __asm__("s_0838642c");
extern const char bs_critical[] __asm__("s_0838644c");
extern const char bs_external[] __asm__("s_0838646c");
extern const char bs_fullCharge[] __asm__("s_0838648c");
extern const char kn_0[] __asm__("s_08385ea8");
extern const char kn_1[] __asm__("s_08385eb8");
extern const char kn_2[] __asm__("s_08385ec8");
extern const char kn_3[] __asm__("s_08385ed8");
extern const char kn_4[] __asm__("s_08385ee8");
extern const char kn_5[] __asm__("s_08385ef8");
extern const char kn_6[] __asm__("s_08385f08");
extern const char kn_7[] __asm__("s_08385f18");
extern const char kn_8[] __asm__("s_08385f28");
extern const char kn_9[] __asm__("s_08385f38");
extern const char kn_DOT[] __asm__("s_08385f48");
extern const char kn_ENTER[] __asm__("s_08385f5c");
extern const char kn_CLEAR[] __asm__("s_08385f70");
extern const char kn_SOUND_SELECT[] __asm__("s_08385f84");
extern const char kn_INPUT_SELECT[] __asm__("s_08385fa0");
extern const char kn_DISPLAY_INFORMATION[] __asm__("s_08385fbc");
extern const char kn_HELP[] __asm__("s_08385fe0");
extern const char kn_POWER[] __asm__("s_08385ff4");
extern const char kn_PLAY[] __asm__("s_08386008");
extern const char kn_STOP[] __asm__("s_0838601c");
extern const char kn_PAUSE[] __asm__("s_08386030");
extern const char kn_RECORD[] __asm__("s_08386044");
extern const char kn_REWIND[] __asm__("s_0838605c");
extern const char kn_FAST_FORWARD[] __asm__("s_08386074");
extern const char kn_EJECT[] __asm__("s_08386090");
extern const char kn_FORWARD[] __asm__("s_083860a4");
extern const char kn_BACKWARD[] __asm__("s_083860bc");
extern const char kn_ANGLE[] __asm__("s_083860d4");
extern const char kn_SUBPICTURE[] __asm__("s_083860e8");
extern const char kn_F1[] __asm__("s_08386104");
extern const char kn_F2[] __asm__("s_08386118");
extern const char kn_F3[] __asm__("s_0838612c");
extern const char kn_F4[] __asm__("s_08386140");
extern const char kn_F5[] __asm__("s_08386154");
extern const char kn_NEXT_GROUP[] __asm__("s_08386168");
extern const char kn_PREV_GROUP[] __asm__("s_08386184");
extern const char kn_SELECT[] __asm__("s_083861a0");
extern const char kn_UP[] __asm__("s_083861b8");
extern const char kn_DOWN[] __asm__("s_083861cc");
extern const char kn_LEFT[] __asm__("s_083861e0");
extern const char kn_RIGHT[] __asm__("s_083861f4");
extern const char kn_RIGHT_UP[] __asm__("s_08386208");
extern const char kn_RIGHT_DOWN[] __asm__("s_08386220");
extern const char kn_LEFT_UP[] __asm__("s_0838623c");
extern const char kn_LEFT_DOWN[] __asm__("s_08386254");
extern const char kn_ROOT_MENU[] __asm__("s_0838626c");
extern const char kn_SETUP_MENU[] __asm__("s_08386284");
extern const char kn_CONTENTS_MENU[] __asm__("s_083862a0");
extern const char kn_FAVORITE_MENU[] __asm__("s_083862bc");
extern const char kn_EXIT[] __asm__("s_083862d8");
extern const char kn_CHANNEL_UP[] __asm__("s_083862ec");
extern const char kn_CHANNEL_DOWN[] __asm__("s_08386308");
extern const char kn_PREVIOUS_CHANNEL[] __asm__("s_08386324");
extern const char kn_PAGE_UP[] __asm__("s_08386344");
extern const char kn_PAGE_DOWN[] __asm__("s_0838635c");
extern const char kn_VOLUME_UP[] __asm__("s_08386374");
extern const char kn_VOLUME_DOWN[] __asm__("s_0838638c");
extern const char kn_MUTE[] __asm__("s_083863a8");
extern const unsigned short kc_0 __asm__("d_08390092");
extern const unsigned short kc_1 __asm__("d_08390090");
extern const unsigned short kc_2 __asm__("d_0839008e");
extern const unsigned short kc_3 __asm__("d_0839008c");
extern const unsigned short kc_4 __asm__("d_0839008a");
extern const unsigned short kc_5 __asm__("d_08390088");
extern const unsigned short kc_6 __asm__("d_08390086");
extern const unsigned short kc_7 __asm__("d_08390084");
extern const unsigned short kc_8 __asm__("d_08390082");
extern const unsigned short kc_9 __asm__("d_08390080");
extern const unsigned short kc_DOT __asm__("d_0839007e");
extern const unsigned short kc_ENTER __asm__("d_0839007c");
extern const unsigned short kc_CLEAR __asm__("d_0839007a");
extern const unsigned short kc_SOUND_SELECT __asm__("d_08390072");
extern const unsigned short kc_INPUT_SELECT __asm__("d_08390070");
extern const unsigned short kc_DISPLAY_INFORMATION __asm__("d_0839006e");
extern const unsigned short kc_HELP __asm__("d_0839006c");
extern const unsigned short kc_POWER __asm__("d_08390066");
extern const unsigned short kc_PLAY __asm__("d_0839005e");
extern const unsigned short kc_STOP __asm__("d_0839005c");
extern const unsigned short kc_PAUSE __asm__("d_0839005a");
extern const unsigned short kc_RECORD __asm__("d_08390058");
extern const unsigned short kc_REWIND __asm__("d_08390056");
extern const unsigned short kc_FAST_FORWARD __asm__("d_08390054");
extern const unsigned short kc_EJECT __asm__("d_08390052");
extern const unsigned short kc_FORWARD __asm__("d_08390050");
extern const unsigned short kc_BACKWARD __asm__("d_0839004e");
extern const unsigned short kc_SUBPICTURE __asm__("d_0839004a");
extern const unsigned short kc_F1 __asm__("d_08390048");
extern const unsigned short kc_F2 __asm__("d_08390046");
extern const unsigned short kc_F3 __asm__("d_08390044");
extern const unsigned short kc_F4 __asm__("d_08390042");
extern const unsigned short kc_F5 __asm__("d_08390040");
extern const unsigned short kc_NEXT_GROUP __asm__("d_0839003e");
extern const unsigned short kc_PREV_GROUP __asm__("d_0839003c");
extern const unsigned short kc_SELECT __asm__("d_083900ae");
extern const unsigned short kc_UP __asm__("d_083900ac");
extern const unsigned short kc_DOWN __asm__("d_083900aa");
extern const unsigned short kc_LEFT __asm__("d_083900a8");
extern const unsigned short kc_RIGHT __asm__("d_083900a6");
extern const unsigned short kc_RIGHT_UP __asm__("d_083900a4");
extern const unsigned short kc_RIGHT_DOWN __asm__("d_083900a2");
extern const unsigned short kc_LEFT_UP __asm__("d_083900a0");
extern const unsigned short kc_LEFT_DOWN __asm__("d_0839009e");
extern const unsigned short kc_ROOT_MENU __asm__("d_0839009c");
extern const unsigned short kc_SETUP_MENU __asm__("d_0839009a");
extern const unsigned short kc_CONTENTS_MENU __asm__("d_08390098");
extern const unsigned short kc_FAVORITE_MENU __asm__("d_08390096");
extern const unsigned short kc_EXIT __asm__("d_08390094");
extern const unsigned short kc_CHANNEL_UP __asm__("d_08390078");
extern const unsigned short kc_CHANNEL_DOWN __asm__("d_08390076");
extern const unsigned short kc_PREVIOUS_CHANNEL __asm__("d_08390074");
extern const unsigned short kc_PAGE_UP __asm__("d_0839006a");
extern const unsigned short kc_PAGE_DOWN __asm__("d_08390068");
extern const unsigned short kc_VOLUME_UP __asm__("d_08390064");
extern const unsigned short kc_VOLUME_DOWN __asm__("d_08390062");
extern const unsigned short kc_MUTE __asm__("d_08390060");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
struct avrcp_sconn *avrcp_findAddr(const char *addr, void *list) __asm__("FUN_081db52c");
int avrcp_connConnect(struct avrcp_conn *c, const char *addr) __asm__("FUN_082099f8");
int avrcp_connChanOpen(struct avrcp_conn *c) __asm__("FUN_08209aa0");
int avrcp_connChanClose(struct avrcp_conn *c) __asm__("FUN_08209b0c");
int avrcp_connSendKey(struct avrcp_conn *c, unsigned short *key, int press) __asm__("FUN_08209b70");
int avrcp_connGetCompanyIds(struct avrcp_conn *c) __asm__("FUN_08209bd4");
int avrcp_connGetEvents(struct avrcp_conn *c) __asm__("FUN_08209c38");
int avrcp_connListAttrs(struct avrcp_conn *c) __asm__("FUN_08209c9c");
int avrcp_connListValues(struct avrcp_conn *c, int attr) __asm__("FUN_08209d00");
int avrcp_connSetValues(struct avrcp_conn *c, struct avrcp_values v) __asm__("FUN_08209d64");
int avrcp_connGetElementAttrs(struct avrcp_conn *c, struct avrcp_attrSel sel) __asm__("FUN_08209e24");
int avrcp_connGetPlayStatus(struct avrcp_conn *c) __asm__("FUN_08209ed0");
int avrcp_connInformBattery(struct avrcp_conn *c, unsigned int status) __asm__("FUN_08209f34");
int avrcp_connInformCharset(struct avrcp_conn *c, struct avrcp_charsets cs) __asm__("FUN_08209fd4");
int avrcp_connDisconnect(struct avrcp_conn *c) __asm__("FUN_0820a03c");
int avrcp_connGetAttrText(struct avrcp_conn *c, unsigned int n, int *ids) __asm__("FUN_0820a0d8");
int avrcp_connRegisterEvents(struct avrcp_conn *c) __asm__("FUN_0820a2ac");

int avrcpdev_write(struct bt_ioh *h, struct avrcp_wmsg *msg) __asm__("FUN_081db620");
void avrcp_keyPut(void *conn, int command, void *key);

static __inline__ int avrcp_writeConnect(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    int r = 0;
    struct avrcp_sconn *dev = 0;
    struct a2dp_slot *streams = 0;
    int found = 0;
    int typeOk = 0;
    void *items = 0;
    struct a2dp_slot *s;

    if (ref->type == 0) {
        streams = avrcp_tgStreams;
        items = avrcp_tgList;
    } else if (ref->type == 1) {
        streams = avrcp_ctStreams;
        items = avrcp_ctList;
    } else
        ret = -1;
    if (ret == 1) {
        if (StarRec_LL_getFirst(items, &dev) == 0) {
            do {
                if (dev->type == *msg->uuid) {
                    typeOk = 1;
                    if (dev->busy == 0) {
                        found = 1;
                        break;
                    }
                }
            } while (StarRec_LL_getNext(items, &dev) == 0);
        }
        if (found != 1)
            dev = 0;
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.type = 3;
            if (typeOk == 0)
                ev.reason = 7;
            else
                ev.reason = 6;
            ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            {
                unsigned int n = StarRec_PAL_strlen(msg->str);
                if (n >= sizeof(dev->addr))
                    n = sizeof(dev->addr) - 1;
                StarRec_PAL_memcpy(dev->addr, msg->str, n);
                dev->addr[n] = 0;
            }
            r = avrcp_connConnect(dev->conn, msg->str);
            if (r != 0) {
                dev->addr[0] = 0;
                ev.type = 3;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 9:
                    ev.reason = 3;
                    break;
                case 14:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeChanOpen(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    void *items = 0;
    struct avrcp_sconn *dev;
    struct a2dp_slot *s;
    int r;

    if (ref->type == 0) {
        streams = avrcp_tgStreams;
        items = avrcp_tgList;
    } else if (ref->type == 1) {
        streams = avrcp_ctStreams;
        items = avrcp_ctList;
    } else
        ret = -1;
    if (ret == 1) {
        dev = avrcp_findAddr(msg->str, items);
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.reason = 5;
            ev.type = 4;
            ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            r = avrcp_connChanOpen(dev->conn);
            if (r != 0) {
                ev.type = 4;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 5;
                    break;
                case 14:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeChanClose(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    void *items = 0;
    struct avrcp_sconn *dev;
    struct a2dp_slot *s;
    int r;

    if (ref == 0)
        ret = -1;
    else if (ref->type == 0) {
        streams = avrcp_tgStreams;
        items = avrcp_tgList;
    } else if (ref->type == 1) {
        streams = avrcp_ctStreams;
        items = avrcp_ctList;
    } else
        ret = -1;
    if (ret == 1) {
        dev = avrcp_findAddr(msg->str, items);
        if (dev == 0) {
            ev.resp = msg->resp;
            ev.status = 1;
            ev.reason = 5;
            ev.type = 5;
            ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
            ret = 0;
        } else {
            s = &streams[ref->idx];
            dev->resp = msg->resp;
            s->active = dev;
            dev->slot = s;
            r = avrcp_connChanClose(dev->conn);
            if (r != 0) {
                ev.type = 5;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 12:
                    ev.reason = 5;
                    break;
                case 14:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeDisconnect(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else if (ref->type == 1)
        streams = avrcp_ctStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connDisconnect(dev->conn);
            if (r != 0) {
                ev.type = 6;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 14:
                    ev.reason = 7;
                    break;
                case 1:
                    ev.reason = 12;
                    break;
                case 12:
                    ev.reason = r;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ void avrcp_keyFromName(const char *name, unsigned short *key)
{
    if (key != 0)
        if (name != 0) {
            if (StarRec_PAL_strcmp(name, kn_0) == 0)
                *key = kc_0;
            else if (StarRec_PAL_strcmp(name, kn_1) == 0)
                *key = kc_1;
            else if (StarRec_PAL_strcmp(name, kn_2) == 0)
                *key = kc_2;
            else if (StarRec_PAL_strcmp(name, kn_3) == 0)
                *key = kc_3;
            else if (StarRec_PAL_strcmp(name, kn_4) == 0)
                *key = kc_4;
            else if (StarRec_PAL_strcmp(name, kn_5) == 0)
                *key = kc_5;
            else if (StarRec_PAL_strcmp(name, kn_6) == 0)
                *key = kc_6;
            else if (StarRec_PAL_strcmp(name, kn_7) == 0)
                *key = kc_7;
            else if (StarRec_PAL_strcmp(name, kn_8) == 0)
                *key = kc_8;
            else if (StarRec_PAL_strcmp(name, kn_9) == 0)
                *key = kc_9;
            else if (StarRec_PAL_strcmp(name, kn_DOT) == 0)
                *key = kc_DOT;
            else if (StarRec_PAL_strcmp(name, kn_ENTER) == 0)
                *key = kc_ENTER;
            else if (StarRec_PAL_strcmp(name, kn_CLEAR) == 0)
                *key = kc_CLEAR;
            else if (StarRec_PAL_strcmp(name, kn_SOUND_SELECT) == 0)
                *key = kc_SOUND_SELECT;
            else if (StarRec_PAL_strcmp(name, kn_INPUT_SELECT) == 0)
                *key = kc_INPUT_SELECT;
            else if (StarRec_PAL_strcmp(name, kn_DISPLAY_INFORMATION) == 0)
                *key = kc_DISPLAY_INFORMATION;
            else if (StarRec_PAL_strcmp(name, kn_HELP) == 0)
                *key = kc_HELP;
            else if (StarRec_PAL_strcmp(name, kn_POWER) == 0)
                *key = kc_POWER;
            else if (StarRec_PAL_strcmp(name, kn_PLAY) == 0)
                *key = kc_PLAY;
            else if (StarRec_PAL_strcmp(name, kn_STOP) == 0)
                *key = kc_STOP;
            else if (StarRec_PAL_strcmp(name, kn_PAUSE) == 0)
                *key = kc_PAUSE;
            else if (StarRec_PAL_strcmp(name, kn_RECORD) == 0)
                *key = kc_RECORD;
            else if (StarRec_PAL_strcmp(name, kn_REWIND) == 0)
                *key = kc_REWIND;
            else if (StarRec_PAL_strcmp(name, kn_FAST_FORWARD) == 0)
                *key = kc_FAST_FORWARD;
            else if (StarRec_PAL_strcmp(name, kn_EJECT) == 0)
                *key = kc_EJECT;
            else if (StarRec_PAL_strcmp(name, kn_FORWARD) == 0)
                *key = kc_FORWARD;
            else if (StarRec_PAL_strcmp(name, kn_BACKWARD) == 0)
                *key = kc_BACKWARD;
            else if (StarRec_PAL_strcmp(name, kn_ANGLE) == 0)
                *key = kc_FORWARD;
            else if (StarRec_PAL_strcmp(name, kn_SUBPICTURE) == 0)
                *key = kc_SUBPICTURE;
            else if (StarRec_PAL_strcmp(name, kn_F1) == 0)
                *key = kc_F1;
            else if (StarRec_PAL_strcmp(name, kn_F2) == 0)
                *key = kc_F2;
            else if (StarRec_PAL_strcmp(name, kn_F3) == 0)
                *key = kc_F3;
            else if (StarRec_PAL_strcmp(name, kn_F4) == 0)
                *key = kc_F4;
            else if (StarRec_PAL_strcmp(name, kn_F5) == 0)
                *key = kc_F5;
            else if (StarRec_PAL_strcmp(name, kn_NEXT_GROUP) == 0)
                *key = kc_NEXT_GROUP;
            else if (StarRec_PAL_strcmp(name, kn_PREV_GROUP) == 0)
                *key = kc_PREV_GROUP;
            else if (StarRec_PAL_strcmp(name, kn_SELECT) == 0)
                *key = kc_SELECT;
            else if (StarRec_PAL_strcmp(name, kn_UP) == 0)
                *key = kc_UP;
            else if (StarRec_PAL_strcmp(name, kn_DOWN) == 0)
                *key = kc_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_LEFT) == 0)
                *key = kc_LEFT;
            else if (StarRec_PAL_strcmp(name, kn_RIGHT) == 0)
                *key = kc_RIGHT;
            else if (StarRec_PAL_strcmp(name, kn_RIGHT_UP) == 0)
                *key = kc_RIGHT_UP;
            else if (StarRec_PAL_strcmp(name, kn_RIGHT_DOWN) == 0)
                *key = kc_RIGHT_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_LEFT_UP) == 0)
                *key = kc_LEFT_UP;
            else if (StarRec_PAL_strcmp(name, kn_LEFT_DOWN) == 0)
                *key = kc_LEFT_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_ROOT_MENU) == 0)
                *key = kc_ROOT_MENU;
            else if (StarRec_PAL_strcmp(name, kn_SETUP_MENU) == 0)
                *key = kc_SETUP_MENU;
            else if (StarRec_PAL_strcmp(name, kn_CONTENTS_MENU) == 0)
                *key = kc_CONTENTS_MENU;
            else if (StarRec_PAL_strcmp(name, kn_FAVORITE_MENU) == 0)
                *key = kc_FAVORITE_MENU;
            else if (StarRec_PAL_strcmp(name, kn_EXIT) == 0)
                *key = kc_EXIT;
            else if (StarRec_PAL_strcmp(name, kn_CHANNEL_UP) == 0)
                *key = kc_CHANNEL_UP;
            else if (StarRec_PAL_strcmp(name, kn_CHANNEL_DOWN) == 0)
                *key = kc_CHANNEL_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_PREVIOUS_CHANNEL) == 0)
                *key = kc_PREVIOUS_CHANNEL;
            else if (StarRec_PAL_strcmp(name, kn_PAGE_UP) == 0)
                *key = kc_PAGE_UP;
            else if (StarRec_PAL_strcmp(name, kn_PAGE_DOWN) == 0)
                *key = kc_PAGE_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_VOLUME_UP) == 0)
                *key = kc_VOLUME_UP;
            else if (StarRec_PAL_strcmp(name, kn_VOLUME_DOWN) == 0)
                *key = kc_VOLUME_DOWN;
            else if (StarRec_PAL_strcmp(name, kn_MUTE) == 0)
                *key = kc_MUTE;
    }
}

static __inline__ int avrcp_writeSendKey(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    int r = 0;
    int press = 0;
    unsigned short key = 0;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    const char *p;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else if (ref->type == 1)
        streams = avrcp_ctStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            p = msg->press;
            if (StarRec_PAL_strcmp(p, str_press) == 0)
                press = 1;
            else if (StarRec_PAL_strcmp(p, str_release) == 0)
                press = ret == 0;
            avrcp_keyFromName(msg->str, &key);
            r = avrcp_connSendKey(dev->conn, &key, press);
            if (r == 0)
                ret = 1;
            else {
                ev.type = 7;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 13:
                    ev.reason = 6;
                    break;
                case 1:
                    ev.reason = 12;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeGetCompanyIds(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connGetCompanyIds(dev->conn);
            if (r != 0) {
                ev.type = -96;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeGetEvents(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connGetEvents(dev->conn);
            if (r != 0) {
                ev.type = -95;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeListAttrs(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connListAttrs(dev->conn);
            if (r != 0) {
                ev.type = -94;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeListValues(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connListValues(dev->conn, msg->attr);
            if (r != 0) {
                ev.type = -93;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeGetAttrText(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connGetAttrText(dev->conn, msg->n, msg->ids);
            if (r != 0) {
                ev.type = -92;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeSetValues(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connSetValues(dev->conn, msg->values);
            if (r != 0) {
                ev.type = -91;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                case 13:
                    ev.reason = 6;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeGetElementAttrs(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connGetElementAttrs(dev->conn, msg->sel);
            if (r != 0) {
                ev.type = -90;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeGetPlayStatus(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connGetPlayStatus(dev->conn);
            if (r != 0) {
                ev.type = -89;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeInformBattery(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    const char *name;
    unsigned int status;
    int ok;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            name = msg->str;
            ok = 1;
            if (name == 0)
                ok = 0;
            else if (StarRec_PAL_strcmp(name, bs_normal) == 0)
                status = 0;
            else if (StarRec_PAL_strcmp(name, bs_warning) == 0)
                status = 1;
            else if (StarRec_PAL_strcmp(name, bs_critical) == 0)
                status = 2;
            else if (StarRec_PAL_strcmp(name, bs_external) == 0)
                status = 3;
            else if (StarRec_PAL_strcmp(name, bs_fullCharge) == 0)
                status = 4;
            else {
                status = 2;
                ok = 0;
            }
            if (ok != 1) {
                ev.type = -88;
                ev.status = 1;
                ev.resp = msg->resp;
                ev.reason = 9;
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            } else {
                r = avrcp_connInformBattery(dev->conn, status);
                if (r == 0)
                    ret = 1;
                else {
                    ev.type = -88;
                    ev.status = 1;
                    ev.resp = msg->resp;
                    switch (r) {
                    case 3:
                        ev.reason = 3;
                        break;
                    case 15:
                        ev.reason = 7;
                        break;
                    default:
                        ev.reason = -1;
                        break;
                    }
                    ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeInformCharset(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct avrcp_wev ev;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;
    int r;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            r = avrcp_connInformCharset(dev->conn, msg->cs);
            if (r != 0) {
                ev.type = -87;
                ev.status = 1;
                ev.resp = msg->resp;
                switch (r) {
                case 3:
                    ev.reason = 3;
                    break;
                case 15:
                    ev.reason = 7;
                    break;
                default:
                    ev.reason = -1;
                    break;
                }
                ((avrcp_slotFn)streams[ref->idx].fn)(&ev, streams[ref->idx].ctx);
                ret = 0;
            }
        }
    }
    return ret;
}

static __inline__ int avrcp_writeRegisterEvents(struct avrcp_wmsg *msg, struct a2dp_ref *ref)
{
    int ret = 1;
    struct a2dp_slot *streams = 0;
    struct avrcp_sconn *dev;

    if (ref->type == 0)
        streams = avrcp_tgStreams;
    else
        ret = -1;
    if (ret == 1) {
        dev = streams[ref->idx].active;
        if (dev == 0)
            ret = -1;
        else {
            dev->resp = msg->resp;
            if (avrcp_connRegisterEvents(dev->conn) != 0)
                ret = -1;
        }
    }
    return ret;
}

int avrcpdev_write(struct bt_ioh *h, struct avrcp_wmsg *msg)
{
    struct a2dp_ref *ref;
    int ret = -1;

    if (h == 0)
        return -1;
    if (msg == 0)
        return -1;
    if (avrcp_ctActive == 0 && avrcp_tgActive == 0)
        return -1;
    ref = h->handler;
    switch (msg->type) {
    case 0:
        ret = avrcp_writeConnect(msg, ref);
        break;
    case 1:
        ret = avrcp_writeChanOpen(msg, ref);
        break;
    case 2:
        ret = avrcp_writeChanClose(msg, ref);
        break;
    case 3:
        ret = avrcp_writeDisconnect(msg, ref);
        break;
    case 4:
        ret = avrcp_writeSendKey(msg, ref);
        break;
    case 5:
        ret = avrcp_writeGetCompanyIds(msg, ref);
        break;
    case 6:
        ret = avrcp_writeGetEvents(msg, ref);
        break;
    case 7:
        ret = avrcp_writeListAttrs(msg, ref);
        break;
    case 8:
        ret = avrcp_writeListValues(msg, ref);
        break;
    case 9:
        ret = avrcp_writeGetAttrText(msg, ref);
        break;
    case 10:
        ret = avrcp_writeSetValues(msg, ref);
        break;
    case 11:
        ret = avrcp_writeGetElementAttrs(msg, ref);
        break;
    case 12:
        ret = avrcp_writeGetPlayStatus(msg, ref);
        break;
    case 13:
        ret = avrcp_writeInformBattery(msg, ref);
        break;
    case 14:
        ret = avrcp_writeInformCharset(msg, ref);
        break;
    case 15:
        ret = avrcp_writeRegisterEvents(msg, ref);
        break;
    default:
        ret = -1;
        break;
    }
    if (ret == 1) {
        if (ref->type == 0)
            avrcp_keyPut(avrcp_tgStreams[ref->idx].active, msg->type, msg->resp);
        else if (ref->type == 1)
            avrcp_keyPut(avrcp_ctStreams[ref->idx].active, msg->type, msg->resp);
    }
    return ret;
}
