/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int btraw_ptrFree(void **pp) __asm__("FUN_08210ab8");

struct sdpp_uuid {
    int type;
    union {
        unsigned short u16;
        unsigned int u32;
        unsigned char u128[16];
    } v;
};

struct sdpp_ptrs {
    unsigned short n;
    void *p[1];
};

struct btraw_peer;

struct sdpp_peers {
    unsigned int n;
    struct btraw_peer *p[1];
};

struct sdpp_cnt {
    unsigned int n;
};

struct sdpp_val {
    unsigned short type;
    int f4;
    union {
        void *p;
        struct sdpp_ptrs *ptrs;
        struct sdpp_cnt *cnt;
        struct sdpp_peers *peers;
    } v;
};

struct sdpp_vals {
    unsigned int n;
    struct sdpp_val *p[1];
};

void btraw_peerFree(struct btraw_peer **pp) __asm__("FUN_08210ae4");
unsigned int sdpp_deSize(const unsigned char *buf, int *pos) __asm__("FUN_08210b38");
int sdpp_uuid(const unsigned char *buf, int *pos, struct sdpp_uuid **out) __asm__("FUN_08210bd8");
void sdpp_ptrsFree(struct sdpp_ptrs **pp) __asm__("FUN_08210ccc");
void sdpp_peersFree(struct sdpp_peers **pp) __asm__("FUN_08210d18");
void sdpp_valFree(struct sdpp_val **pp) __asm__("FUN_08210d64");
void sdpp_valsFree(struct sdpp_vals **pp) __asm__("FUN_08210e04");
int sdpp_valsRelease(struct sdpp_vals **pp) __asm__("FUN_08210e50");

int sdpp_uuid(const unsigned char *buf, int *pos, struct sdpp_uuid **out)
{
    int ret = 0;
    int i;
    struct sdpp_uuid *u;

    if ((buf[*pos] & 0xf8) != 0x18)
        ret = 13;
    else {
        u = internStarRec_PAL_calloc(1, sizeof(struct sdpp_uuid));
        *out = u;
        if (u == 0)
            ret = 4;
        else {
            switch (sdpp_deSize(buf, pos)) {
            case 2:
                i = *pos;
                (*out)->type = 0;
                (*out)->v.u16 = buf[i] << 8 | buf[i + 1];
                *pos += 2;
                break;
            case 4:
                i = *pos;
                (*out)->type = 1;
                (*out)->v.u32 = buf[i] << 24 | buf[i + 2] << 16 | buf[i + 3] << 8 | buf[i + 4];
                *pos += 4;
                break;
            case 16:
                (*out)->type = 2;
                StarRec_PAL_memcpy((*out)->v.u128, buf + *pos, 16);
                *pos += 16;
                break;
            default:
                ret = 5;
                internStarRec_PAL_free(*out);
                *out = 0;
                break;
            }
        }
    }
    return ret;
}

void sdpp_ptrsFree(struct sdpp_ptrs **pp)
{
    unsigned int i;

    if (*pp != 0) {
        for (i = 0; i < (*pp)->n; i++)
            btraw_ptrFree(&(*pp)->p[i]);
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
}

void sdpp_peersFree(struct sdpp_peers **pp)
{
    unsigned int i;

    if (*pp != 0) {
        for (i = 0; i < (*pp)->n; i++)
            btraw_peerFree(&(*pp)->p[i]);
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
}

static inline void sdpp_cntFree(struct sdpp_cnt **cp)
{
    unsigned int i;

    if (*cp != 0) {
        for (i = 0; i < (*cp)->n; i++)
            ;
        internStarRec_PAL_free(*cp);
        *cp = 0;
    }
}

void sdpp_valFree(struct sdpp_val **pp)
{
    if (*pp != 0) {
        switch ((*pp)->type) {
        case 1:
            sdpp_ptrsFree(&(*pp)->v.ptrs);
            break;
        case 3:
            btraw_ptrFree(&(*pp)->v.p);
            break;
        case 4:
            sdpp_cntFree(&(*pp)->v.cnt);
            break;
        case 9:
            sdpp_peersFree(&(*pp)->v.peers);
            break;
        default:
            internStarRec_PAL_free((*pp)->v.p);
            break;
        }
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
}

void sdpp_valsFree(struct sdpp_vals **pp)
{
    unsigned int i;

    if (*pp != 0) {
        for (i = 0; i < (*pp)->n; i++)
            sdpp_valFree(&(*pp)->p[i]);
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
}

int sdpp_valsRelease(struct sdpp_vals **pp)
{
    if (pp == 0)
        return 3;
    sdpp_valsFree(pp);
    return 0;
}
