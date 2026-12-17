/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_prop {
    int id;
    int f4;
    int f8;
    const char *s;
    int len;
    struct smlp_prop *next;
};

struct smlp_node {
    int f0;
    int f4;
    int type;
    char pad0c[8];
    struct smlp_prop *props;
    const char *data;
    int len;
    struct smlp_node *next;
};

struct smlp_msg {
    int type;
    unsigned int a;
    unsigned int b;
    int c;
    int d;
    unsigned int e;
};

struct smlp_dev {
    int mfr;
    int model;
    int crc;
};

struct smlp_ev {
    int type;
    int ctx;
    union {
        struct smlp_dev dev;
        struct {
            int idx;
            int seq;
            int f2;
        } pb;
    } u;
};

struct smlp_req {
    long op;
    int val;
};

struct dproto_field {
    const char *p;
    int len;
};

struct dproto_fields5 {
    struct dproto_field f0;
    struct dproto_field f1;
    struct dproto_field f2;
    struct dproto_field f3;
    struct dproto_field f4;
};

struct smlp_tab {
    const char *name;
    int val;
};

struct smlp_num {
    char str[0x44];
    int type;
};

struct smlp_entry {
    char name[0x104];
    struct smlp_num nums[5];
};

struct smlp {
    struct smlp *self;
    unsigned int mode;
    char pad08[0x18];
    int len;
    int kind;
    int busy;
    int started;
    char pad30[0x0c];
    struct smlp_entry *entries;
    int total;
    int idx;
    int seq;
    int have;
    int more;
    char buf[0x14d8];
    int pending;
    const char *ptr;
    int ptrLen;
    struct smlp_node *list;
    struct smlp_dev dev;
    int fd;
    char q[1];
};

extern struct smlp_tab tab_mfr[] __asm__("d_0839fb78");
extern struct smlp_tab tab_mod1[] __asm__("d_0839fb50");
extern struct smlp_tab tab_mod2[] __asm__("d_0839fb48");
extern struct smlp_tab tab_mod3[] __asm__("d_0839fb40");
extern struct smlp_tab tab_mod4[] __asm__("d_0839fb10");

extern const char str_empty[] __asm__("s_082d2e3c");
extern const char str_utf8[] __asm__("s_082d2ed4");
extern const char str_space[] __asm__("s_082d2edc");
extern const char key_manu[] __asm__("s_082d2eb8");
extern const char key_mod[] __asm__("s_082d2ec0");
extern const char key_sw[] __asm__("s_082d2ec8");

int MsgQ_Get(void *q, struct smlp_msg *m) __asm__("FUN_081595b4");
int Sms_Crc16(const char *s) __asm__("FUN_0815aa48");
int Sms_StrToUpper(char *s) __asm__("FUN_0815aa8c");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strncmp(const char *a, const char *b, int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int StarRec_UTF8_strlen(const char *s) __asm__("FUN_08106a3c");
char *StarRec_UTF8_strncpy(char *d, const char *s, int n) __asm__("FUN_08106ab0");
char *StarRec_UTF8_strncat(char *d, const char *s, int n) __asm__("FUN_08106c54");
int _dss_io_ctl(int a, int fd, struct smlp_req *r, int n) __asm__("FUN_080bd1a8");
int dproto_FreeList(struct smlp_node **head) __asm__("FUN_080aec34");
int dproto_GetEncoding(struct smlp_node *n) __asm__("FUN_080aef84");
int dproto_Parse(const char *data, int len, struct smlp_node **list, const char **rest, int *restLen) __asm__("FUN_080afaf8");
int dproto_SplitName(const char *s, int len, struct dproto_fields5 *out) __asm__("FUN_080aecb8");
void smlp_ConvertValue(char *dst, int dstSize, const char *src, int len, unsigned int encoding, int charset) __asm__("FUN_080b2084");
void smlp_Forward(struct smlp *p, struct smlp_ev *ev) __asm__("FUN_080b1f8c");
int smlp_GetField(const char *buf, const char *key, const char **val, int *len) __asm__("FUN_080b2174");
int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");
int smlp_Start(struct smlp *p) __asm__("FUN_080b1dcc");
void smlp_Stop(struct smlp *p) __asm__("FUN_080b1fa8");

int smlp_Process(void *handle) __asm__("FUN_080b2200");

static __inline__ void smlp_HandleMsg(struct smlp *p, struct smlp_msg *msg)
{
    struct smlp_ev ev;

    switch (msg->type) {
    case 1:
        smlp_SetMode(p, 0x10);
        ev.type = 1;
        smlp_Forward(p, &ev);
        break;
    case 2:
        smlp_SetMode(p, 4);
        switch (msg->a) {
        case 0:
            ev.type = 10;
            smlp_Forward(p, &ev);
            break;
        case 1:
            ev.type = 12;
            smlp_Forward(p, &ev);
            break;
        case 2:
            ev.type = 12;
            smlp_Forward(p, &ev);
            break;
        default:
            ev.type = 12;
            smlp_Forward(p, &ev);
            break;
        }
        break;
    case 3:
        switch (msg->b) {
        case 0:
            smlp_SetMode(p, 0x400);
            ev.type = 12;
            smlp_Forward(p, &ev);
            break;
        case 1:
            smlp_SetMode(p, 0x400);
            ev.type = 9;
            smlp_Forward(p, &ev);
            break;
        case 2:
            smlp_SetMode(p, 4);
            if (p->started == 1) {
                p->started = 0;
                ev.type = 9;
            } else
                ev.type = 2;
            smlp_Forward(p, &ev);
            break;
        default:
            ev.type = 12;
            smlp_SetMode(p, 0x400);
            smlp_Forward(p, &ev);
            break;
        }
        break;
    case 4:
        break;
    case 5:
        p->ptr = p->buf;
        p->ptrLen = p->pending;
        smlp_SetMode(p, 0x40);
        break;
    case 6:
        p->more = 1;
        smlp_SetMode(p, 0x40);
        break;
    case 7:
        smlp_SetMode(p, 0x10);
        switch (msg->e) {
        case 0x40:
        case 0x61:
            p->started = 1;
            smlp_Start(p);
            break;
        case 0:
        case 0x43:
            {
                int busy = p->busy;
                ev.type = 6;
                if (busy == 1) {
                    p->busy = 0;
                    ev.type = 7;
                }
            }
            smlp_Forward(p, &ev);
            break;
        default:
            {
                int busy = p->busy;
                ev.type = 6;
                if (busy == 1) {
                    p->busy = 0;
                    ev.type = 7;
                }
            }
            smlp_Forward(p, &ev);
            break;
        }
        break;
    case 8:
        smlp_SetMode(p, 0x10);
        if (p->busy == 1) {
            p->busy = 0;
            ev.type = 7;
            smlp_Forward(p, &ev);
        }
        break;
    default:
        break;
    }
}

static __inline__ int smlp_HandleDevInf(struct smlp *p)
{
    struct smlp_ev ev;
    const char *fld = 0;
    int flen = 0;
    int i;
    char save;

    {
        int z = 0;
        p->dev.mfr = z == 1;
        p->dev.model = z == 1;
        p->dev.crc = z == 1;
    }
    if (p->pending == 0) {
        ev.type = 5;
        ev.u.dev = p->dev;
        smlp_Forward(p, &ev);
    } else if (p->pending + 1 > 0x14d8) {
        i = 0;
    } else {
        p->buf[p->pending] = 0;
        p->pending++;
        if (smlp_GetField(p->buf, key_manu, &fld, &flen) > 0) {
            save = fld[flen];
            ((char *)fld)[flen] = 0;
            Sms_StrToUpper((char *)fld);
            ((char *)fld)[flen] = save;
            for (i = 0; tab_mfr[i].val != 0; i++) {
                if (StarRec_PAL_strncmp(fld, tab_mfr[i].name, flen) == 0) {
                    p->dev.mfr = tab_mfr[i].val;
                    break;
                }
            }
        }
        if (smlp_GetField(p->buf, key_mod, &fld, &flen) > 0) {
            save = fld[flen];
            ((char *)fld)[flen] = 0;
            Sms_StrToUpper((char *)fld);
            ((char *)fld)[flen] = save;
            switch (p->dev.mfr) {
            case 1:
                for (i = 0; tab_mod1[i].val != 0; i++) {
                    if (StarRec_PAL_strncmp(fld, tab_mod1[i].name, flen) == 0) {
                        p->dev.model = tab_mod1[i].val;
                        break;
                    }
                }
                break;
            case 2:
                for (i = 0; tab_mod2[i].val != 0; i++) {
                    if (StarRec_PAL_strncmp(fld, tab_mod2[i].name, flen) == 0) {
                        p->dev.model = tab_mod2[i].val;
                        break;
                    }
                }
                break;
            case 3:
                for (i = 0; tab_mod3[i].val != 0; i++) {
                    if (StarRec_PAL_strncmp(fld, tab_mod3[i].name, flen) == 0) {
                        p->dev.model = tab_mod3[i].val;
                        break;
                    }
                }
                break;
            case 4:
                for (i = 0; tab_mod4[i].val != 0; i++) {
                    if (StarRec_PAL_strncmp(fld, tab_mod4[i].name, flen) == 0) {
                        p->dev.model = tab_mod4[i].val;
                        break;
                    }
                }
                break;
            default:
                break;
            }
        }
        if (smlp_GetField(p->buf, key_sw, &fld, &flen) > 0 && p->dev.mfr != 0) {
            ((char *)fld)[flen] = 0;
            p->dev.crc = Sms_Crc16(fld);
        }
        p->pending = 0;
        p->more = 0;
        smlp_SetMode(p, 0x10);
        ev.type = 5;
        ev.u.dev = p->dev;
        smlp_Forward(p, &ev);
    }
    return 0;
}

static __inline__ void smlp_ParseVCard(struct smlp_node *node, struct smlp_entry *ent)
{
    struct dproto_fields5 sp;
    char uc[0x104];
    char lc[0x104];
    struct smlp_node *cur;
    struct smlp_prop *pr;
    int i;
    int n;
    int enc;
    int val;
    int r;

    if (node == 0)
        return;
    if (ent == 0)
        return;
    StarRec_PAL_strcpy(ent->name, str_empty);
    for (i = 0; i < 5; i++) {
        ent->nums[i].str[0] = 0;
        ent->nums[i].type = 7;
    }
    n = 0;
    cur = node;
    while (cur != 0) {
        if (cur->type == 3) {
            if (dproto_SplitName(cur->data, cur->len, &sp) != 0)
                break;
            val = 0;
            enc = dproto_GetEncoding(cur);
            for (pr = cur->props; pr != 0; pr = pr->next) {
                if (pr->id == 2 && StarRec_PAL_strncmp(pr->s, str_utf8, pr->len) == 0) {
                    val = 1;
                    break;
                }
            }
            if (sp.f0.len > 0) {
                smlp_ConvertValue(uc, 0x101, sp.f0.p, sp.f0.len, enc, val);
                StarRec_UTF8_strncpy(ent->name, uc, 0x40);
            }
            if (sp.f1.len > 0) {
                smlp_ConvertValue(lc, 0x101, sp.f1.p, sp.f1.len, enc, val);
                if (StarRec_UTF8_strlen(ent->name) < 0x3f) {
                    if (sp.f0.len > 0)
                        StarRec_PAL_strcat(ent->name, str_space);
                    StarRec_UTF8_strncat(ent->name, lc, 0x40 - StarRec_UTF8_strlen(ent->name));
                }
            }
        } else if (cur->type == 5 && n < 5) {
            if (cur->len > 0x40) {
                StarRec_PAL_strncpy(ent->nums[n].str, cur->data, 0x40);
                r = 0x40;
            } else {
                StarRec_PAL_strncpy(ent->nums[n].str, cur->data, cur->len);
                r = cur->len;
            }
            ent->nums[n].str[r] = 0;
            for (pr = cur->props; pr != 0; pr = pr->next) {
                switch (pr->id) {
                case 0x3d:
                    ent->nums[n].type = 0;
                    break;
                case 0x3e:
                    ent->nums[n].type = 1;
                    break;
                case 0x3f:
                    break;
                case 0x40:
                    ent->nums[n].type = 4;
                    break;
                case 0x42:
                    ent->nums[n].type = 3;
                    break;
                case 0x43:
                    ent->nums[n].type = 5;
                    break;
                case 0x46:
                    ent->nums[n].type = 6;
                    break;
                default:
                    ent->nums[n].type = 7;
                    break;
                }
                if (pr->id == 0x42)
                    break;
            }
            n++;
        }
        cur = cur->next;
    }
}

static __inline__ int smlp_HandlePb(struct smlp *p)
{
    struct smlp_ev ev;
    struct smlp_req rq;
    const char *rest = 0;
    int restLen;
    int r;

    if (p->have == 1) {
        if (p->total == p->idx) {
            p->total = 0;
            smlp_SetMode(p, 0x80);
            ev.type = 4;
            smlp_Forward(p, &ev);
        } else {
            p->have = 0;
            smlp_ParseVCard(p->list, &p->entries[p->idx]);
            dproto_FreeList(&p->list);
            ev.u.pb.seq = p->seq;
            ev.type = 3;
            ev.u.pb.idx = p->idx;
            smlp_Forward(p, &ev);
            p->idx++;
            p->seq++;
            if (p->more == 1 && p->ptrLen == 0) {
                smlp_SetMode(p, 0x10);
                ev.type = 5;
                smlp_Forward(p, &ev);
            }
        }
    } else if (p->pending > 0) {
        rest = p->ptr;
        restLen = p->ptrLen;
        r = dproto_Parse(rest, restLen, &p->list, &p->ptr, &p->ptrLen);
        if (r == 0) {
            p->have = 1;
        } else if (r == -1) {
            dproto_FreeList(&p->list);
            if (p->more == 1) {
                smlp_SetMode(p, 0x10);
                ev.type = 5;
                smlp_Forward(p, &ev);
            } else {
                if (restLen > 0 && rest != 0)
                    StarRec_PAL_memcpy(p->buf, rest, restLen);
                p->pending = restLen;
                smlp_SetMode(p, 0x20);
                rq.op = 2;
                _dss_io_ctl(p->len, p->fd, &rq, 0);
            }
        }
    } else if (p->more == 1) {
        smlp_SetMode(p, 0x10);
        ev.type = 5;
        smlp_Forward(p, &ev);
    }
    return 0;
}

int smlp_Process(void *handle)
{
    struct smlp *p;
    struct smlp_msg msg;
    int ret = 0;

    if (handle == 0)
        return 4;
    p = (struct smlp *)handle;
    if (p != p->self)
        return 3;
    if (MsgQ_Get(p->q, &msg) > 0)
        smlp_HandleMsg(p, &msg);
    switch (p->mode) {
    case 2:
        ret = 3;
        break;
    case 0x40:
        if (p->busy == 1)
            smlp_Stop(p);
        else {
            switch (p->kind) {
            case 2:
                ret = smlp_HandleDevInf(p);
                break;
            case 4:
                ret = smlp_HandlePb(p);
                break;
            default:
                ret = 0;
                break;
            }
        }
        break;
    case 0x80:
        if (p->busy == 1)
            smlp_Stop(p);
        break;
    case 0x400:
        if (p->list != 0)
            dproto_FreeList(&p->list);
        smlp_SetMode(p, 4);
        break;
    default:
        break;
    }
    return ret;
}
