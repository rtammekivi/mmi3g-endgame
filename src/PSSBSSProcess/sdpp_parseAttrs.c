/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");

struct sdpp_uuid;

struct sdpp_ptrs {
    unsigned short n;
    struct sdpp_uuid *p[15];
};

struct btraw_peer {
    struct sdpp_uuid *uuid;
    unsigned short version;
};

struct sdpp_peers {
    unsigned int n;
    struct btraw_peer *p[15];
};

struct sdpp_cnt {
    unsigned int n;
    struct sdpp_uuid **p;
};

struct sdpp_val {
    unsigned short type;
    int f4;
    union {
        void *p;
        struct sdpp_uuid *uuid;
        struct sdpp_ptrs *ptrs;
        struct sdpp_cnt *cnt;
        struct sdpp_peers *peers;
    } v;
    unsigned int len;
};

struct sdpp_vals {
    unsigned int n;
    struct sdpp_val *p[2];
};

unsigned int sdpp_deSize(const unsigned char *buf, int *pos) __asm__("FUN_08210b38");
int sdpp_uuid(const unsigned char *buf, int *pos, struct sdpp_uuid **out) __asm__("FUN_08210bd8");
void sdpp_ptrsFree(struct sdpp_ptrs **pp) __asm__("FUN_08210ccc");
void sdpp_peersFree(struct sdpp_peers **pp) __asm__("FUN_08210d18");
void sdpp_valFree(struct sdpp_val **pp) __asm__("FUN_08210d64");
void sdpp_valsFree(struct sdpp_vals **pp) __asm__("FUN_08210e04");
int sdpp_parseAttrs(const unsigned char *buf, int len, struct sdpp_vals **out) __asm__("FUN_08210e70");

static inline int sdpp_uuidList(const unsigned char *buf, int *idx, struct sdpp_ptrs **out)
{
    int ret = 0;
    unsigned int end;

    if ((buf[*idx] & 0xf8) != 0x30)
        ret = 5;
    else {
        *out = internStarRec_PAL_calloc(1, sizeof(struct sdpp_ptrs));
        if (*out == 0)
            ret = 4;
        else {
            end = sdpp_deSize(buf, idx) + *idx;
            do {
                if ((*out)->n < 15) {
                    ret = sdpp_uuid(buf, idx, &(*out)->p[(*out)->n]);
                    if (ret == 0)
                        (*out)->n++;
                }
            } while (*idx < end && ret == 0);
            if (ret != 0)
                sdpp_ptrsFree(out);
        }
    }
    return ret;
}

static inline int sdpp_peer(const unsigned char *buf, int *idx, struct btraw_peer **out)
{
    int ret = 0;
    unsigned int end;

    if ((buf[*idx] & 0xf8) != 0x30)
        ret = 5;
    else {
        end = sdpp_deSize(buf, idx) + *idx;
        if (*idx >= end)
            ret = 5;
        else {
            *out = internStarRec_PAL_calloc(1, sizeof(struct btraw_peer));
            if (*out == 0)
                ret = 4;
            else {
                (*out)->uuid = 0;
                ret = sdpp_uuid(buf, idx, &(*out)->uuid);
                if (ret == 0) {
                    if (buf[*idx] != 9)
                        ret = 13;
                    else {
                        (*idx)++;
                        if (*idx + 2 == end) {
                            (*out)->version = buf[*idx] << 8 | buf[*idx + 1];
                            *idx += 2;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

static inline int sdpp_peerList(const unsigned char *buf, int *idx, struct sdpp_peers **out)
{
    int ret = 0;
    unsigned int end;

    if ((buf[*idx] & 0xf8) != 0x30)
        ret = 5;
    else {
        *out = internStarRec_PAL_calloc(1, sizeof(struct sdpp_peers));
        if (*out == 0)
            ret = 4;
        else {
            end = sdpp_deSize(buf, idx) + *idx;
            while (*idx < end && ret == 0) {
                if ((*out)->n < 15) {
                    ret = sdpp_peer(buf, idx, &(*out)->p[(*out)->n]);
                    if (ret == 0)
                        (*out)->n++;
                }
            }
            if (ret != 0)
                sdpp_peersFree(out);
        }
    }
    return ret;
}

static inline int sdpp_cntUuid(const unsigned char *buf, int *idx, struct sdpp_uuid ***out)
{
    int ret = 0;
    unsigned int end;

    if ((buf[*idx] & 0xf8) != 0x30)
        ret = 5;
    else {
        *out = internStarRec_PAL_calloc(1, 8);
        if (*out == 0)
            ret = 4;
        else {
            end = sdpp_deSize(buf, idx) + *idx;
            if (*idx < end)
                ret = sdpp_uuid(buf, idx, *out);
        }
    }
    return ret;
}

static inline int sdpp_cntParse(const unsigned char *buf, int *idx, struct sdpp_cnt **out)
{
    int ret = 0;

    switch (buf[*idx] & 0xf8) {
    case 0x30:
        *out = internStarRec_PAL_calloc(1, 64);
        if (*out == 0)
            ret = 4;
        else {
            (*out)->n = 0;
            ret = sdpp_cntUuid(buf, idx, &(*out)->p);
        }
        break;
    case 0x38:
        ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}

static inline int sdpp_attr(const unsigned char *buf, int *idx, struct sdpp_val **slot)
{
    int ret = 0;
    unsigned int end;
    struct sdpp_val *e;
    struct sdpp_cnt *c;

    if (buf[*idx] != 9)
        ret = 13;
    else {
        (*idx)++;
        *slot = internStarRec_PAL_calloc(1, sizeof(struct sdpp_val));
        if (*slot == 0)
            ret = 4;
        else {
            (*slot)->type = buf[*idx] << 8 | buf[*idx + 1];
            *idx += 2;
            (*slot)->f4 = 1;
            switch ((*slot)->type) {
            case 1:
                (*slot)->v.p = 0;
                ret = sdpp_uuidList(buf, idx, &(*slot)->v.ptrs);
                break;
            case 3:
                (*slot)->v.p = 0;
                ret = sdpp_uuid(buf, idx, &(*slot)->v.uuid);
                break;
            case 4:
                (*slot)->v.p = 0;
                ret = sdpp_cntParse(buf, idx, &(*slot)->v.cnt);
                break;
            case 9:
                (*slot)->v.p = 0;
                ret = sdpp_peerList(buf, idx, &(*slot)->v.peers);
                break;
            default:
                (*slot)->f4 = 0;
                (*slot)->len = sdpp_deSize(buf, idx++);
                (*slot)->v.p = internStarRec_PAL_calloc(1, (*slot)->len);
                if ((*slot)->v.p == 0) {
                    (*slot)->len = 0;
                    ret = 4;
                } else
                    StarRec_PAL_memcpy((*slot)->v.p, buf + *idx, (*slot)->len);
                break;
            }
            if (ret != 0)
                sdpp_valFree(slot);
        }
    }
    return ret;
}

static inline int sdpp_attrList(const unsigned char *buf, int *idx, struct sdpp_vals **out)
{
    int ret = 0;
    unsigned int end;

    if ((buf[*idx] & 0xf8) != 0x30)
        ret = 5;
    else {
        *out = internStarRec_PAL_calloc(1, sizeof(struct sdpp_vals));
        if (*out == 0)
            ret = 4;
        else {
            end = sdpp_deSize(buf, idx) + *idx;
            while (*idx < end && ret == 0) {
                if ((*out)->n < 2) {
                    ret = sdpp_attr(buf, idx, &(*out)->p[(*out)->n]);
                    if (ret == 0)
                        (*out)->n++;
                }
            }
            if (ret != 0)
                sdpp_valsFree(out);
        }
    }
    return ret;
}

int sdpp_parseAttrs(const unsigned char *buf, int len, struct sdpp_vals **out)
{
    int pos = 0;

    if (buf == 0)
        return 3;
    if (out == 0)
        return 3;
    if (*out != 0)
        return 3;
    return sdpp_attrList(buf, &pos, out);
}
