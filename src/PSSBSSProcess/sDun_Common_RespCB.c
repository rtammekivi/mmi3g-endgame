/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DunChannel {
    char name[0x90];
    int pending;
    int open;
    char pad98[4];
};

struct Dun {
    void *owner;
    char pad4[0x50];
    struct DunChannel ch[2];
    char pad18c[4];
    int waiting;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int get_resp_data(void *resp, struct Dun *m, struct DunChannel *c) __asm__("FUN_08166ab0");
int check_write_answer(void *resp, struct Dun *m, struct DunChannel *c) __asm__("FUN_081669f0");
int put_data(struct Dun *m, struct DunChannel *c) __asm__("FUN_08166fe8");
int send_driver_rx_request(struct Dun *m, struct DunChannel *c) __asm__("FUN_08166c34");

extern const char msg_noResp[] __asm__("s_08354f40");

int sDun_Common_RespCB(struct Dun *m, void *resp) __asm__("FUN_081671bc");

int sDun_Common_RespCB(struct Dun *m, void *resp)
{
    int ret = 0;
    struct Dun *d = m;
    struct DunChannel *c0;
    struct DunChannel *c1;

    if (m == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noResp);
    } else {
        c0 = &d->ch[0];
        c1 = &d->ch[1];
        if (d->waiting != 0) {
            if (get_resp_data(resp, d, c0) < 0
                && get_resp_data(resp, d, c1) < 0
                && check_write_answer(resp, d, c0) == 0
                && check_write_answer(resp, d, c1) == 0)
                d->waiting = ret;
        }
        if (c0->open != 0 && c0->pending != 0) {
            put_data(d, c0);
            send_driver_rx_request(d, c0);
        }
        if (c1->open != 0 && c1->pending != 0) {
            put_data(d, c1);
            send_driver_rx_request(d, c1);
        }
    }
    return ret;
}
