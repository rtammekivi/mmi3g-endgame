/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gq_sub {
    char pad0[48];
    int state;
};

struct gq_r {
    char pad0[36];
    int abort;
    char pad28[124 - 40];
    gq_sub sub;
    char pad80[0xbc - 0xb0];
    unsigned char *data;
    int dirty;
    char padc4[0xe4 - 0xc4];
    int mode;
    int slot;
    int start;
    int end;
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    unsigned short w;
    unsigned short h;
    unsigned char col[4];
    unsigned char con[4];
    char pad108[0x34408 - 0x108];
    unsigned short need;
    unsigned short ctl;
    char pad3440c[0x34410 - 0x3440c];
    unsigned short xa;
    unsigned short xb;
    char pad34414[0x3448c - 0x34414];
    int t;
    char pad34490[0x344d0 - 0x34490];
    int off;
    int size;
    char pad344d8[0x344e0 - 0x344d8];
    unsigned short cur;
    unsigned short next;
    unsigned short date;
    unsigned short pos;
    int show;
    int first;
};

int gq_pts(gq_r *r, unsigned v) __asm__("FUN_081f0fc0");
void gq_show(gq_r *r) __asm__("FUN_0825a4c0");

int gq_decode(gq_r *r) __asm__("FUN_081f05c0");
int gq_decode(gq_r *r)
{
    int changed = 0;
    if (r->abort)
        goto out;
    {
        int resume = 1;
        __asm__ ("" : "+r" (resume));
        if (r->sub.state == 2) {
            resume = 0;
            r->dirty = 1;
            r->size = 0;
            r->show = 0;
            r->first = 1;
            r->cur = 0;
            r->next = r->ctl;
            r->sub.state = 3;
        }
        while (r->cur != r->next) {
            if (!resume) {
                r->cur = r->next;
                r->pos = r->next;
                if (r->pos + 4 >= r->need)
                    goto bad;
                r->date = r->data[r->pos++] << 8;
                r->date |= r->data[r->pos++];
                r->next = r->data[r->pos++] << 8;
                r->next |= r->data[r->pos++];
            }
            resume = 0;
            unsigned char cmd;
            while ((cmd = r->data[r->pos++]) != 0xff) {
                unsigned char b;
                switch (cmd) {
                case 0:
                    r->mode = 1;
                    r->start = gq_pts(r, r->date);
                    r->end = -1;
                    r->show = 1;
                    break;
                case 1:
                    r->mode = 2;
                    r->start = gq_pts(r, r->date);
                    r->end = -1;
                    r->show = 1;
                    break;
                case 2:
                    r->end = gq_pts(r, r->date);
                    if (r->show) {
                        gq_show(r);
                        r->show = 0;
                        changed = 1;
                    }
                    break;
                case 3:
                    if (r->pos + 1 >= r->need)
                        goto bad;
                    b = r->data[r->pos++];
                    r->col[2] = b & 15;
                    r->col[3] = b >> 4;
                    b = r->data[r->pos++];
                    r->col[0] = b & 15;
                    r->col[1] = b >> 4;
                    break;
                case 4:
                    if (!r->first) {
                        r->end = gq_pts(r, r->date);
                        if (r->show) {
                            gq_show(r);
                            changed = 1;
                        }
                        r->start = gq_pts(r, r->date);
                        r->end = -1;
                        r->show = 1;
                    }
                    if (r->pos + 1 >= r->need)
                        goto bad;
                    b = r->data[r->pos++];
                    r->con[2] = b & 15;
                    r->con[3] = b >> 4;
                    b = r->data[r->pos++];
                    r->con[0] = b & 15;
                    r->con[1] = b >> 4;
                    break;
                case 5:
                    if (r->pos + 5 >= r->need)
                        goto bad;
                    b = r->data[r->pos++];
                    r->x0 = (b << 4) & 0x3f0;
                    b = r->data[r->pos++];
                    r->x0 |= b >> 4;
                    r->x1 = (b & 3) << 8;
                    r->x1 |= r->data[r->pos++];
                    b = r->data[r->pos++];
                    r->y0 = (b << 4) & 0x3f0;
                    b = r->data[r->pos++];
                    r->y0 |= b >> 4;
                    r->y1 = (b & 3) << 8;
                    r->y1 |= r->data[r->pos++];
                    r->w = r->x1 - r->x0 + 1;
                    r->h = r->y1 - r->y0 + 1;
                    break;
                case 6:
                    if (!r->first) {
                        r->end = gq_pts(r, r->date);
                        r->dirty = 1;
                        if (r->show) {
                            gq_show(r);
                            changed = 1;
                        }
                        r->start = gq_pts(r, r->date);
                        r->end = -1;
                        r->show = 1;
                    }
                    if (r->pos + 3 >= r->need)
                        goto bad;
                    r->xa = r->data[r->pos++] << 8;
                    r->xa |= r->data[r->pos++];
                    r->xb = r->data[r->pos++] << 8;
                    r->xb |= r->data[r->pos++];
                    break;
                case 7:
                    if (!r->first) {
                        r->end = gq_pts(r, r->date);
                        if (r->show) {
                            gq_show(r);
                            changed = 1;
                        }
                        r->start = gq_pts(r, r->date);
                        r->t = r->start;
                        r->end = -1;
                        r->show = 1;
                    }
                    r->size = r->data[r->pos] << 8;
                    r->size |= r->data[r->pos + 1];
                    r->off = r->pos + 2;
                    r->pos += r->size;
                    r->size -= 2;
                    if (r->pos >= r->need)
                        goto bad;
                    break;
                default:
                    goto bad;
                }
                if (r->abort)
                    goto out;
                if (r->pos >= r->need)
                    goto bad;
                if (changed)
                    return 2;
            }
            r->first = 0;
        }
        if (r->show)
            gq_show(r);
    }
out:
    r->sub.state = 0;
    return 0;
bad:
    r->sub.state = 4;
    return 1;
}
