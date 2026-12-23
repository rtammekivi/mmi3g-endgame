/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct FrameEntry {
    char *data;
    int f4[4];
    short f20;
    short f22;
    int f24[4];
};

struct FrameStore {
    unsigned int count;
    unsigned int size;
    char *data;
    struct FrameEntry *entries;
    int f16[8];
    int param;
    int f52;
    int f56;
    int f60[4];
    int f76;
    int f80[4];
    int f96;
    int f100;
    int f104;
    int f108;
    int f112;
    int f116;
    int f120[9];
    int f156;
    int f160;
    int f164;
    int f168;
    int f172[2];
    int f180;
    short f184;
    short f186;
    int f188;
    short f192;
    short f194;
    short f196;
    short f198;
    short f200;
    short f202;
    short f204;
    short f206;
    short f208;
    short f210;
    short f212;
    short f214;
    int f216;
    int f220;
    int f224;
};

void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int FrameStore_Destroy(struct FrameStore **out) __asm__("FUN_080b24dc");
int FrameStore_Create(struct FrameStore **out, unsigned int count, unsigned int size, int param) __asm__("FUN_080b2520");

int FrameStore_Create(struct FrameStore **out, unsigned int count, unsigned int size, int param)
{
    struct FrameStore *store;
    struct FrameEntry *entry;
    char *data;
    unsigned int i;

    store = internStarRec_PAL_calloc(1, sizeof(*store));
    *out = store;
    if (store == 0)
        return 0xa310;
    store->data = internStarRec_PAL_calloc(count, size);
    data = store->data;
    if (data == 0) {
        FrameStore_Destroy(out);
        return 0xa310;
    }
    store->entries = internStarRec_PAL_calloc(count, sizeof(*entry));
    entry = store->entries;
    if (entry == 0) {
        FrameStore_Destroy(out);
        return 0xa310;
    }
    for (i = 0; i < count; i++) {
        entry[i].data = data;
        data += size;
    }
    store->count = count;
    store->size = size;
    store->param = param;
    store->f76 = 33;
    store->f108 = 100;
    store->f112 = 1;
    store->f116 = 2;
    store->f156 = 0;
    store->f160 = 0;
    store->f164 = 0;
    store->f168 = 0;
    store->f96 = 0;
    store->f100 = 0;
    store->f104 = 0;
    store->f180 = 1;
    store->f52 = 0;
    store->f56 = 0;
    store->f184 = 0;
    store->f186 = 0;
    store->f206 = 0;
    store->f208 = 1;
    store->f214 = 2;
    store->f212 = 1;
    store->f200 = 0x140;
    store->f202 = 100;
    store->f204 = 200;
    store->f196 = 0x15e;
    store->f198 = store->f204 + 2 * store->f200;
    for (i = 0; i < count; i++) {
        store->entries[i].f22 = 0x7fff;
        store->entries[i].f20 = 0x7fff;
    }
    store->f192 = 0;
    store->f194 = 0;
    store->f210 = 0;
    store->f220 = 1;
    store->f224 = 0;
    return 0;
}
