/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
/* asmtree-syms: pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c AoLog=0x080453f0 */
#include <stdint.h>
#include <pthread.h>

struct srn_vt {
    char pad[0xc];
    int64_t (*read)(void *, char *, int64_t);
};

struct srn_src {
    int pad;
    struct srn_vt *vt;
    void *ctrl;
    void *cookie;
};

struct srn_buf {
    int f0;
    char *data;
    unsigned size;
};

struct srn_iface {
    char pad[0xc];
    void (*get)(int, struct srn_buf **, int);
    char pad2[8];
    void (*put)(struct srn_buf *);
};

struct srn_entry {
    int whence;
    int off;
    int64_t t;
    int len;
    int f14;
};

struct srn_list {
    int handle;
    int f4;
    unsigned count;
    int fc;
    struct srn_entry *e;
};

struct srn_ops {
    struct srn_src *src;
    int f4;
    void *pool;
    int fc;
    struct srn_iface *iface;
    struct srn_list *list;
    pthread_mutex_t m18;
    pthread_mutex_t m20;
    int mode;
    int f2c;
    int f30;
    int f34;
    int f38;
    int f3c;
    int64_t f40;
    int f48;
    int pad4c;
    int64_t f50;
};

struct srn_pad {
    char pad[0x480];
    struct srn_ops *ops;
};

struct srn_mra {
    unsigned count;
};

struct srn_status {
    int type;
    int f4;
    struct { int64_t v; } pos;
};

struct srn_info {
    int type;
    int f4;
    int f8;
    int fc;
    struct { int64_t v; } pos;
};

int MmfAcquireMra(void *pool, struct srn_mra **out, int nowait) __asm__("FUN_080960a0");
int MmfReleaseMra(struct srn_mra *mra, void *iface) __asm__("FUN_08096160");
int MmfSetMraBufferElement(struct srn_mra *mra, int index, void *iface, struct srn_buf *buf, char *ptr, int len)
    __asm__("FUN_08096240");
int MmfSetMraPropertyElement(struct srn_mra *mra, int index, unsigned type, unsigned value, short extra)
    __asm__("FUN_08096380");
int MmfGetNextReadList(int handle, struct srn_list *list) __asm__("FUN_08095e00");
void AoLog(int level, const char *fmt, ...);
extern const char s_082a3a24[] __asm__("s_082a3a24");
extern const char s_082a3a70[] __asm__("s_082a3a70");
extern const char s_082a3ab8[] __asm__("s_082a3ab8");
extern const char s_082a3b08[] __asm__("s_082a3b08");
extern const char s_082a3b58[] __asm__("s_082a3b58");
extern const char s_082a3b9c[] __asm__("s_082a3b9c");
int reader_seek(struct srn_pad *p, int64_t t, int whence, int64_t off) __asm__("FUN_0808dea0");
void reader_get_info(struct srn_pad *p, struct srn_info *info) __asm__("FUN_0808dcc0");
void reader_get_status(struct srn_pad *p, struct srn_status *st) __asm__("FUN_0808dd00");
void reader_set_a(struct srn_pad *p, void *pos) __asm__("FUN_0808dd40");
void reader_set_b(struct srn_pad *p, void *pos) __asm__("FUN_0808dd80");

int FUN_0808e460(struct srn_pad *p, struct srn_mra **out)
{
    struct srn_status st;
    struct srn_info info;
    struct srn_buf *buf;
    struct srn_mra *mra;
    struct { int64_t v; } pos;
    struct srn_ops *ops;
    int got;
    int idx;
    struct srn_iface *iface;
    struct srn_src *src;
    int mode;
    void *pool;
    int fc;
    int rc;
    int rc2;
    int f;
    int remain;
    char *cur;
    int len;

    got = 0;
    idx = 0;
    ops = p->ops;
    pool = ops->pool;
    fc = ops->fc;
    iface = ops->iface;
    src = ops->src;
    mode = ops->mode;
    iface->get(fc, &buf, 0);
    MmfAcquireMra(pool, &mra, 0);
    pthread_mutex_lock(&ops->m18);
    if (ops->f38) {
        ops->f38 = 0;
        ops->f2c = 0;
        ops->f30 = 0;
        MmfSetMraPropertyElement(mra, idx++, 3, ops->f50, ops->f50 >> 32);
    }
    if (ops->f2c) {
        ops->f30 = 0;
        ops->f34 = 0;
        MmfSetMraPropertyElement(mra, idx++, 4, mode, 0);
        if (mode == 0) {
            struct srn_entry *e = p->ops->list->e;
            pos.v = ops->f40;
            if ((rc = reader_seek(p, e->t, e->whence, e->off)) != 0) {
                MmfReleaseMra(mra, iface);
                iface->put(buf);
                pthread_mutex_unlock(&ops->m18);
                AoLog(2, s_082a3a24, e->off,
                      e->whence);
                info.pos.v = ops->f40;
                reader_get_info(p, &info);
                return 1;
            }
            MmfSetMraPropertyElement(mra, idx++, 3, ops->f50, ops->f50 >> 32);
            pthread_mutex_lock(&ops->m20);
            if (ops->f3c == 1)
                reader_set_b(p, &pos);
            pthread_mutex_unlock(&ops->m20);
        }
        ops->f2c = 0;
    }
    if (mode == 0) {
        while ((got = ({ register struct srn_src *s __asm__("r3") = src; s->vt->read(s->cookie, buf->data, buf->size); })) <= 0) {
            if (got == -2) {
                pthread_mutex_lock(&ops->m20);
                f = ops->f48;
                ops->f3c = 1;
                pthread_mutex_unlock(&ops->m20);
                reader_get_status(p, &st);
                if (f != 16)
                    continue;
            }
            MmfReleaseMra(mra, iface);
            iface->put(buf);
            pthread_mutex_unlock(&ops->m18);
            if (got == 0)
                goto eof;
            if (got == -2)
                return 16;
            pthread_mutex_lock(&ops->m20);
            ops->f3c = 1;
            pthread_mutex_unlock(&ops->m20);
            AoLog(2, s_082a3a70);
            info.pos.v = ops->f40;
            reader_get_info(p, &info);
            return 1;
        }
        pthread_mutex_lock(&ops->m20);
        if (ops->f3c) {
            pos.v = ops->f40;
            reader_set_a(p, &pos);
            ops->f3c = 0;
        }
        pthread_mutex_unlock(&ops->m20);
        MmfSetMraPropertyElement(mra, idx++, 9, ops->f40, ops->f40 >> 32);
        MmfSetMraBufferElement(mra, idx++, iface, buf, buf->data, got);
        ops->f40 += got;
    } else {
        remain = buf->size;
        cur = buf->data;
        if (ops->f30) {
            len = remain;
            if (len > ops->f30)
                len = ops->f30;
            while ((got = src->vt->read(src->cookie, cur, len)) <= 0) {
                if (got == -2) {
                    pthread_mutex_lock(&ops->m20);
                    f = ops->f48;
                    ops->f3c = 1;
                    pthread_mutex_unlock(&ops->m20);
                    reader_get_status(p, &st);
                    if (f != 16)
                        continue;
                }
                MmfReleaseMra(mra, iface);
                iface->put(buf);
                pthread_mutex_unlock(&ops->m18);
                if (got != 0) {
                    if (got == -2)
                        return 16;
                    AoLog(2, s_082a3ab8, len);
                    pthread_mutex_lock(&ops->m20);
                    ops->f3c = 1;
                    pthread_mutex_unlock(&ops->m20);
                    info.pos.v = ops->f40;
                    reader_get_info(p, &info);
                    return 1;
                }
            eof:
                pthread_mutex_lock(&ops->m20);
                ops->f3c = 4;
                pthread_mutex_unlock(&ops->m20);
                return 4;
            }
            pthread_mutex_lock(&ops->m20);
            if (ops->f3c) {
                pos.v = ops->f40;
                reader_set_a(p, &pos);
                ops->f3c = 0;
            }
            pthread_mutex_unlock(&ops->m20);
            MmfSetMraPropertyElement(mra, idx++, 9, ops->f40, ops->f40 >> 32);
            MmfSetMraBufferElement(mra, idx++, iface, buf, cur, got);
            ops->f40 += got;
            ops->f30 -= got;
            remain -= got;
            cur += got;
        }
        while (remain > 0) {
            struct srn_entry *e;
            if (ops->f34 >= ops->list->count) {
                pthread_mutex_unlock(&ops->m18);
                if ((rc = MmfGetNextReadList(ops->list->handle, ops->list)) != 0) {
                    MmfReleaseMra(mra, iface);
                    iface->put(buf);
                    AoLog(2, s_082a3b08, rc);
                    return 1;
                }
                ops->f34 = 0;
                pthread_mutex_lock(&ops->m18);
            }
            e = &ops->list->e[ops->f34];
            if ((rc2 = reader_seek(p, e->t, e->whence, e->off)) != 0) {
                MmfReleaseMra(mra, iface);
                iface->put(buf);
                pthread_mutex_unlock(&ops->m18);
                AoLog(2, s_082a3b58, e->off, e->whence);
                info.pos.v = ops->f40;
                reader_get_info(p, &info);
                return 1;
            }
            ops->f34++;
            MmfSetMraPropertyElement(mra, idx++, 3, ops->f50, ops->f50 >> 32);
            if (e->len <= 0) {
                if (remain == buf->size) {
                    MmfReleaseMra(mra, iface);
                    iface->put(buf);
                    ops->f30 = 0;
                    pthread_mutex_unlock(&ops->m18);
                    pthread_mutex_lock(&ops->m20);
                    ops->f3c = 4;
                    pthread_mutex_unlock(&ops->m20);
                    return 4;
                }
                ops->f34--;
                pthread_mutex_unlock(&ops->m18);
                *out = mra;
                return 0x100;
            }
            if (idx + 4 > mra->count) {
                ops->f30 = e->len;
                pthread_mutex_unlock(&ops->m18);
                *out = mra;
                return 0x100;
            }
            if (e->len > remain) {
                len = remain;
                ops->f30 = e->len - remain;
            } else
                len = e->len;
            while ((got = src->vt->read(src->cookie, cur, len)) <= 0) {
                if (got == -2) {
                    pthread_mutex_lock(&ops->m20);
                    f = ops->f48;
                    ops->f3c = 1;
                    pthread_mutex_unlock(&ops->m20);
                    reader_get_status(p, &st);
                    if (f != 16)
                        continue;
                }
                if (got == 0) {
                    if (remain == buf->size) {
                        MmfReleaseMra(mra, iface);
                        iface->put(buf);
                        ops->f30 += len;
                        pthread_mutex_unlock(&ops->m18);
                        pthread_mutex_lock(&ops->m20);
                        ops->f3c = 4;
                        pthread_mutex_unlock(&ops->m20);
                        return 4;
                    }
                    pthread_mutex_unlock(&ops->m18);
                    *out = mra;
                    return 0x100;
                }
                if (got == -2) {
                    MmfReleaseMra(mra, iface);
                    iface->put(buf);
                    return 16;
                }
                ops->f30 += len;
                info.pos.v = ops->f40;
                reader_get_info(p, &info);
                if (remain == buf->size) {
                    MmfReleaseMra(mra, iface);
                    iface->put(buf);
                    pthread_mutex_unlock(&ops->m18);
                    AoLog(2, s_082a3b9c, got);
                    pthread_mutex_lock(&ops->m20);
                    ops->f3c = 1;
                    pthread_mutex_unlock(&ops->m20);
                    return 1;
                }
                pthread_mutex_unlock(&ops->m18);
                *out = mra;
                return 0x100;
            }
            pthread_mutex_lock(&ops->m20);
            if (ops->f3c) {
                pos.v = ops->f40;
                reader_set_a(p, &pos);
                ops->f3c = 0;
            }
            pthread_mutex_unlock(&ops->m20);
            MmfSetMraPropertyElement(mra, idx++, 9, ops->f40, ops->f40 >> 32);
            MmfSetMraBufferElement(mra, idx++, iface, buf, cur, got);
            ops->f40 += got;
            remain -= got;
            cur += got;
        }
    }
    pthread_mutex_unlock(&ops->m18);
    *out = mra;
    return 0x100;
}
