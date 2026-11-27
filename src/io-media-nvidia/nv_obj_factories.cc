/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvBlk132 {
    int w[33];
};

void nv_blk132_copy(NvBlk132 *d, const NvBlk132 *s) __asm__("FUN_081135a0");
void nv_blk132_copy(NvBlk132 *d, const NvBlk132 *s)
{
    *d = *s;
}

struct nv_sdev;
struct NvVdevObj;
struct NvEncObj;

template <class T> struct NvFactoryEntry {
    int type;
    int (*ctor)(T **out);
};

extern NvFactoryEntry<nv_sdev> nv_sdev_types[41] __asm__("d_08381bf0");
extern NvFactoryEntry<NvVdevObj> nv_vdev_types[41] __asm__("d_08381d38");
extern NvFactoryEntry<NvEncObj> nv_enc_types[41] __asm__("d_08381e80");

int nv_sdev_register(const NvFactoryEntry<nv_sdev> *e, unsigned n) __asm__("FUN_081135c0");
int nv_sdev_register(const NvFactoryEntry<nv_sdev> *e, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        if (e[i].type > 40)
            return 0x8000000f;
    for (unsigned i = 0; i < n; i++)
        nv_sdev_types[e[i].type] = e[i];
    return 0;
}

int nv_sdev_create(int type, nv_sdev **out) __asm__("FUN_08113620");
int nv_sdev_create(int type, nv_sdev **out)
{
    if (type > 40)
        return 0x8000000f;
    if (__builtin_expect(!nv_sdev_types[type].ctor, 0))
        return 0x80000018;
    return nv_sdev_types[type].ctor(out);
}

int nv_vdev_obj_register(const NvFactoryEntry<NvVdevObj> *e, unsigned n) __asm__("FUN_08113660");
int nv_vdev_obj_register(const NvFactoryEntry<NvVdevObj> *e, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        if (e[i].type > 40)
            return 0x8000000f;
    for (unsigned i = 0; i < n; i++)
        nv_vdev_types[e[i].type] = e[i];
    return 0;
}

int nv_vdev_obj_create(int type, NvVdevObj **out) __asm__("FUN_081136c0");
int nv_vdev_obj_create(int type, NvVdevObj **out)
{
    if (type > 40)
        return 0x8000000f;
    if (__builtin_expect(!nv_vdev_types[type].ctor, 0))
        return 0x80000018;
    return nv_vdev_types[type].ctor(out);
}

int nv_enc_register(const NvFactoryEntry<NvEncObj> *e, unsigned n) __asm__("FUN_08113700");
int nv_enc_register(const NvFactoryEntry<NvEncObj> *e, unsigned n)
{
    for (unsigned i = 0; i < n; i++)
        if (e[i].type > 40)
            return 0x8000000f;
    for (unsigned i = 0; i < n; i++)
        nv_enc_types[e[i].type] = e[i];
    return 0;
}

int nv_enc_create(int type, NvEncObj **out) __asm__("FUN_08113760");
int nv_enc_create(int type, NvEncObj **out)
{
    if (type > 40)
        return 0x8000000f;
    if (__builtin_expect(!nv_enc_types[type].ctor, 0))
        return 0x80000018;
    return nv_enc_types[type].ctor(out);
}
