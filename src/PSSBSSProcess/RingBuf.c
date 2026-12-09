/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RingBuf {
    unsigned char *buf;
    unsigned size;
    unsigned grow;
    unsigned head;
    unsigned count;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_realloc(void *p, unsigned n) __asm__("FUN_080488f8");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");

int RingBuf_Destroy(struct RingBuf **pp) __asm__("FUN_08051a00");
int RingBuf_Create(struct RingBuf **pp, unsigned size, unsigned grow) __asm__("FUN_08051a48");
int RingBuf_Read(struct RingBuf *r, unsigned char *dst, unsigned n) __asm__("FUN_08051adc");
int RingBuf_Reset(struct RingBuf *r) __asm__("FUN_08051b7c");
int RingBuf_GetCount(struct RingBuf *r, unsigned *count) __asm__("FUN_08051b98");
int RingBuf_Write(struct RingBuf *r, const unsigned char *src, unsigned n) __asm__("FUN_08051bb8");

int RingBuf_Destroy(struct RingBuf **pp)
{
    int ret = 0;

    if (pp == 0 || *pp == 0)
        ret = 3;
    else {
        if ((*pp)->buf != 0) {
            internStarRec_PAL_free((*pp)->buf);
            (*pp)->buf = 0;
        }
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}

int RingBuf_Create(struct RingBuf **pp, unsigned size, unsigned grow)
{
    int ret = 0;
    struct RingBuf *r;

    if (pp == 0)
        ret = 3;
    else if (*pp != 0)
        ret = 3;
    else if (size == 0)
        ret = 3;
    else if ((*pp = internStarRec_PAL_malloc(sizeof(struct RingBuf))) == 0)
        ret = 2;
    else {
        StarRec_PAL_memset(*pp, 0, sizeof(struct RingBuf));
        r = *pp;
        r->size = size;
        r->grow = grow;
        if ((r->buf = internStarRec_PAL_malloc(size)) == 0)
            ret = 2;
        else
            StarRec_PAL_memset((*pp)->buf, 0, size);
        if (ret != 0)
            RingBuf_Destroy(pp);
    }
    return ret;
}

int RingBuf_Read(struct RingBuf *r, unsigned char *dst, unsigned n)
{
    int ret = 0;
    unsigned tail;

    if (r == 0)
        ret = 3;
    else if (dst == 0)
        ret = 3;
    else if (n > r->count)
        ret = 3;
    else if (n != 0) {
        tail = r->size - r->head;
        if (n > tail) {
            StarRec_PAL_memcpy(dst, r->buf + r->head, tail);
            StarRec_PAL_memcpy(dst + tail, r->buf, n - tail);
        } else
            StarRec_PAL_memcpy(dst, r->buf + r->head, n);
        r->head = (r->head + n) % r->size;
        r->count -= n;
    }
    return ret;
}

int RingBuf_Reset(struct RingBuf *r)
{
    int ret = 0;

    if (r == 0)
        ret = 3;
    else {
        r->count = 0;
        r->head = 0;
    }
    return ret;
}

int RingBuf_GetCount(struct RingBuf *r, unsigned *count)
{
    int ret = 0;

    if (r == 0)
        ret = 3;
    else if (count == 0)
        ret = 3;
    else
        *count = r->count;
    return ret;
}

int RingBuf_Write(struct RingBuf *r, const unsigned char *src, unsigned n)
{
    int ret = 0;
    unsigned offset = 0;
    unsigned oldSize;
    register unsigned newSize __asm__("r8");
    unsigned need;
    unsigned blocks;
    unsigned wrapped;
    unsigned first;
    unsigned rest;
    unsigned char *newBuf;
    unsigned cnt;

    if (r == 0)
        ret = 3;
    else if (src == 0)
        ret = 3;
    else if (n != 0) {
        oldSize = r->size;
        if (n > oldSize - r->count) {
            if (r->grow == 0)
                ret = 4;
            else {
                need = n - (oldSize - r->count);
                blocks = need / r->grow + (need % r->grow != 0);
                newBuf = internStarRec_PAL_realloc(r->buf, oldSize + blocks * r->grow);
                r->buf = newBuf;
                if (newBuf == 0) {
                    r->size = 0;
                    r->count = 0;
                    r->head = 0;
                    ret = 2;
                } else {
                    cnt = r->count;
                    newSize = r->size + blocks * r->grow;
                    r->size = newSize;
                    if (cnt == 0) {
                        r->head = 0;
                        offset = 0;
                    } else if (r->head == 0)
                        offset = cnt % newSize;
                    else {
                        offset = (r->head + cnt) % oldSize;
                        if (offset <= r->head) {
                            if (offset != 0) {
                                cnt -= oldSize - r->head;
                                if (newSize >= oldSize + cnt)
                                    StarRec_PAL_memmove(newBuf + oldSize, newBuf, cnt);
                                else {
                                    newSize -= oldSize;
                                    wrapped = cnt - newSize;
                                    StarRec_PAL_memmove(newBuf + oldSize, newBuf, newSize);
                                    StarRec_PAL_memmove(newBuf, newBuf + newSize, wrapped);
                                }
                                ret = 0;
                            }
                            offset = (r->head + r->count) % r->size;
                        }
                    }
                }
            }
        } else
            offset = (r->head + r->count) % oldSize;
        if (ret == 0) {
            if (r->size >= offset + n)
            {
                StarRec_PAL_memcpy(r->buf + offset, src, n);
                r->count += n;
            } else {
                first = r->size - offset;
                rest = n - first;
                StarRec_PAL_memcpy(r->buf + offset, src, first);
                StarRec_PAL_memcpy(r->buf, src + first, rest);
                r->count += n;
            }
        }
    }
    return ret;
}
