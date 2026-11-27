/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int avdt_chSend(void *ch, struct avdt_buf *b) __asm__("FUN_08222ee0");

int avdt_cmdSend(struct avdt_conn *c) __asm__("FUN_0821d1d0");
int avdt_connSend(struct avdt_conn *c, unsigned char op, struct avdt_sep *s, unsigned char seid) __asm__("FUN_0821d230");
int avdt_reconfigRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err, unsigned char cat) __asm__("FUN_0821d2dc");
int avdt_startRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err) __asm__("FUN_0821d3e8");

int avdt_cmdSend(struct avdt_conn *c)
{
    int ret;

    if (c->busy == 0 || c->cmd->sig == 10) {
        c->busy = 1;
        c->cmd->label = c->label;
        ret = avdt_chSend(c->ch, c->cmd);
        if (ret == 2)
            c->label = (c->label + 1) & 15;
    } else
        ret = 11;
    return ret;
}

int avdt_connSend(struct avdt_conn *c, unsigned char op, struct avdt_sep *s, unsigned char seid)
{
    int ret = 12;

    if (avdt_free.next != &avdt_free) {
        c->cmd = (struct avdt_buf *)dl_removeHead(&avdt_free);
        if (op != 1) {
            c->cmd->p[0] = seid << 2;
            c->cmd->len = 1;
        } else
            c->cmd->len = 0;
        c->cmd->type = 0;
        c->cmd->fa = 0;
        c->cmd->f15 = 1;
        c->sep = s;
        c->cmd->sig = op;
        ret = avdt_cmdSend(c);
        if (ret != 2)
            dl_insertTail(&avdt_free, &c->cmd->link);
    }
    return ret;
}

int avdt_reconfigRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err, unsigned char cat)
{
    int ret = 12;

    if (avdt_free.next != &avdt_free) {
        c->rsp = (struct avdt_buf *)dl_removeHead(&avdt_free);
        c->rsp->fa = 0;
        c->rsp->f15 = 1;
        c->rsp->sig = 5;
        if (err == 0) {
            s->d1.id = s->d4.id;
            s->d1.len = s->d4.len;
            bt_memcpy(s->d1.p, s->d4.p, s->d1.len);
            s->d2.type = s->d3.type;
            s->d2.len = s->d3.len;
            bt_memcpy(s->d2.p, s->d3.p, s->d2.len);
            c->rsp->type = 2;
            c->rsp->len = err;
        } else {
            c->rsp->type = 3;
            c->rsp->p[0] = cat;
            c->rsp->p[1] = err;
            c->rsp->len = 2;
        }
        c->sep = s;
        c->rsp->label = c->rlabel;
        ret = avdt_chSend(c->ch, c->rsp);
        if (ret != 2)
            dl_insertTail(&avdt_free, &c->rsp->link);
    }
    return ret;
}

int avdt_startRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err)
{
    int ret = 2;

    if (c->pend != 0) {
      if (avdt_free.next != &avdt_free) {
        if (c->held != 1)
            c->rsp = (struct avdt_buf *)dl_removeHead(&avdt_free);
        c->rsp->fa = 0;
        c->rsp->f15 = 1;
        c->rsp->sig = 7;
        if (err == 0) {
            if (c->rsp->type != 3) {
                c->rsp->type = ret;
                c->rsp->len = err;
            }
        } else {
            c->rsp->type = 3;
            c->rsp->p[0] = s->seid;
            c->rsp->p[1] = err;
            c->rsp->len = 2;
        }
        if (c->pend == 1) {
            c->pend--;
            c->sep = s;
            c->rsp->label = c->rlabel;
            ret = avdt_chSend(c->ch, c->rsp);
            if (ret != 2)
                dl_insertTail(&avdt_free, &c->rsp->link);
            c->held = 0;
        }
      } else
        ret = 12;
    } else
        ret = 1;
    return ret;
}
