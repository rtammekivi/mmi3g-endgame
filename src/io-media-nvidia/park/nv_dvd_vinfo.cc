/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef const unsigned short *W;
typedef unsigned fo_mode_t;

int v_format(W p) __asm__("FUN_0812c5c0");
int v_aspect(W p) __asm__("FUN_0812c5e0");
int v_size(W p) __asm__("FUN_0812c680");
int v_letterbox(W p) __asm__("FUN_0812c6a0");
int v_film(W p) __asm__("FUN_0812c6c0");
int m_12(W p) __asm__("FUN_0812cbe0");
int m_10(W p) __asm__("FUN_0812cc00");
int m_3(W p) __asm__("FUN_0812cc40");
int a_coding(W p) __asm__("FUN_0812c820");

struct fo_vinfo {
    int pad[3];
    int width;
    int height;
    float aspect;
    float fps;
    int letterbox;
    int film;
};

struct fo_out {
    int pad;
    long mode;
    char pad2[0x43c - 8];
    fo_vinfo v;
};

int fo_vattr(void *self, W attr, fo_mode_t mode, fo_out *out) __asm__("FUN_0818bac0");
int fo_vattr(void *self, W attr, fo_mode_t mode, fo_out *out)
{
    fo_vinfo *v;
    int h;
    switch (v_size(attr)) {
    case 0:
        __asm__ volatile ("" : "=r" (v));
        v = &out->v;
        v->width = 720;
        break;
    case 1:
        v = &out->v;
        __asm__ volatile ("" : : "r" (mode));
        v->width = 704;
        break;
    case 2:
        v = &out->v;
        v->width = 352;
        break;
    case 3:
        v = &out->v;
        v->width = 352;
        h = v_format(attr);
        if (h == 0)
            v->height = 240;
        else if (h == 1)
            v->height = 288;
        else
            return 0;
        goto aspect;
    default:
        return 0;
    }
    switch (v_format(attr)) {
    case 0:
        v->height = 480;
        break;
    case 1:
        v->height = 576;
        break;
    default:
        return 0;
    }
aspect:
    switch (v_aspect(attr)) {
    case 0:
        out->v.aspect = 4.0f / 3.0f;
        break;
    case 3:
        out->v.aspect = 16.0f / 9.0f;
        break;
    default:
        return 0;
    }
    switch (v_format(attr)) {
    case 0:
        out->v.fps = 29.97f;
        break;
    case 1:
        out->v.fps = 25.0f;
        break;
    default:
        return 0;
    }
    switch (mode) {
    case 0:
        out->mode = 0;
        break;
    case 1:
        out->mode = 2;
        break;
    case 2:
        out->mode = 1;
        break;
    case 3:
        out->mode = 0;
        break;
    default:
        return 0;
    }
    fo_vinfo *w = &out->v;
    w->letterbox = v_letterbox(attr);
    w->film = v_film(attr);
    return 1;
}

int fo_mattr(void *self, W attr, unsigned mode, fo_out *out) __asm__("FUN_0818bce0");
int fo_mattr(void *self, W attr, unsigned mode, fo_out *out)
{
    __typeof__(&m_12) pf_m_12 = &m_12;
    register fo_vinfo *v __asm__("r5") = &out->v;
    __asm__ volatile ("" : : "r" (out));
    switch (m_3(attr)) {
    case 0:
        { register int k_l __asm__("r5") = 720;
        v->width = k_l;
        }
        __asm__ volatile ("" : : "r" (v));
        break;
    case 1:
        v->width = 704;
        __asm__ volatile ("" : : "r" (v));
        break;
    case 2:
        v->width = 352;
        break;
    case 3:
        { register int k_l __asm__("r2") = 352;
        v->width = k_l;
        }
        switch (pf_m_12(attr)) {
        case 0:
            { register int k_l __asm__("r5") = 240;
            v->height = k_l;
            }
            break;
        case 1:
            v->height = 288;
            break;
        default:
            return 0;
        }
        goto aspect;
    default:
        return 0;
    }
    switch (pf_m_12(attr)) {
    case 0:
        v->height = 480;
        break;
    case 1:
        v->height = 576;
        break;
    default:
        return 0;
    }
aspect:
    switch (m_10(attr)) {
    case 0:
        v->aspect = 4.0f / 3.0f;
        break;
    case 3:
        v->aspect = 16.0f / 9.0f;
        break;
    default:
        return 0;
    }
    switch (pf_m_12(attr)) {
    case 0:
        v->fps = 29.97f;
        break;
    case 1:
        v->fps = 25.0f;
        break;
    default:
        return 0;
    }
    switch (mode) {
    case 0:
        out->mode = 0;
        break;
    case 1:
        out->mode = 2;
        break;
    case 2:
        out->mode = 1;
        break;
    case 3:
        out->mode = 0;
        break;
    default:
        return 0;
    }
    v->letterbox = 0;
    v->film = 0;
    return 1;
}

int fo_acoding(void *self, W attr)
{
    switch (a_coding(attr)) {
    case 0:
        return 28;
    case 2:
    case 3:
        return 29;
    case 4:
        return 31;
    case 6:
        return 30;
    }
    return 0;
}
