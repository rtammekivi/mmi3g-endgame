/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

#define LEX_MAX_LANGS 13
#define LEX_ROWS(bits) (((bits) + 6) / 7)
#define LEX_MASK(bits) (0x7fffffffu >> (31 - (bits)))

char *StarRec_PAL_strncpy(char *dst, const char *src, int size);
int LexFile_Open(const char *name, struct LexLayer *layer, const char *dir, int old, int nwidths) __asm__("FUN_08106280");
void LexTab_FillMasks(unsigned short *masks, int right, int nlangs, const unsigned char **langs, const char *names,
    int nameSize, const unsigned char *codes, int count) __asm__("FUN_08105f20");

static __inline__ int addLanguages(const unsigned char **langs, struct LexFile *file)
{
    int count = file->tab.f60;
    const unsigned char *lang = file->tab.f68;
    int i;
    int k;

    for (i = 0; i < count; i++) {
        for (k = 0;; k++) {
            if (k == LEX_MAX_LANGS)
                return 1;
            if (langs[k] == 0 || Lex_SameLanguage(lang, langs[k])) {
                if (langs[k] == 0 || (unsigned int)StarRec_PAL_strlen(lang) > (unsigned int)StarRec_PAL_strlen(langs[k]))
                    langs[k] = lang;
                break;
            }
        }
        lang += StarRec_PAL_strlen(lang) + 1;
    }
    return 0;
}

int LexFind_Open(struct LexFind *find, const char *dir, char *message, int messageSize, int old, int len, const char *names,
    int nameSize, int *nlangs)
{
    const unsigned char *langs[LEX_MAX_LANGS];
    struct LexLayer *layers;
    int nlayers;
    int size;
    unsigned short *buf;
    int used;
    unsigned short *p;
    int err;
    int count;
    int i;

    count = 0;
    layers = 0;
    err = 0;
    nlayers = 0;
    size = 0;
    buf = 0;

    if (find == 0 || len > 13 || len < 0 || (len != 0 && (names == 0 || nameSize <= 0 || nameSize > 99)) || nlangs == 0)
        return 20737;
    for (i = 0; i < 32; i++) {
        const char *text = (const char *)find->slots[i];

        if (text != 0 && *text != 0) {
            count++;
            do {
                if (*text++ == '|')
                    count++;
            } while (*text != 0);
        }
    }
    if (count != 0) {
        layers = internStarRec_PAL_malloc(count * sizeof(*layers));
        if (layers == 0)
            goto nomem;
    }
    for (i = 0; i < 32; i++) {
        char *end = (char *)find->slots[i];

        char *text = end;

        if (end != 0 && *end != 0) {
            for (;; end++) {
                unsigned char sep = *end;
                int last = sep == 0;

                if (sep == '|' || last) {
                    *end = 0;
                    err = LexFile_Open(text, &layers[nlayers], dir, old, len);
                    if (err != 0)
                        goto fail;
                    layers[nlayers].f12 = i;
                    nlayers++;
                    if ((last ^ 1) == 0)
                        break;
                    *end = sep;
                    text = end + 1;
                }
            }
        }
    }
    for (i = 0; i < nlayers; i++)
        size += LEX_ROWS(layers[i].file->tab.f60) + LEX_ROWS(layers[i].file->tab.f48);
    if (size != 0) {
        buf = internStarRec_PAL_malloc(size * 256);
        if (buf == 0)
            goto nomem;
    }
    for (i = 0; i < LEX_MAX_LANGS; i++)
        langs[i] = 0;
    for (i = 0; i < nlayers; i++) {
        if (addLanguages(langs, layers[i].file)) {
            err = 20875;
            goto fail;
        }
    }
    for (used = 0; used < LEX_MAX_LANGS && langs[used] != 0; used++)
        ;
    find->defaultRight = used == 0 ? 1 : LEX_MASK(used);
    find->defaultLeft = LEX_MASK(len);
    find->f250 = 1 << len;
    find->extraLeft = 1 << (len + 1);
    *nlangs = used;
    p = buf;
    for (i = 0; i < nlayers; i++) {
        LexTab_FillMasks(p, 0, len + 2, 0, names, nameSize, layers[i].file->tab.f56, layers[i].file->tab.f48);
        layers[i].left = p;
        p += LEX_ROWS(layers[i].file->tab.f48) * 128;
        LexTab_FillMasks(p, 1, used, langs, 0, 0, layers[i].file->tab.f68, layers[i].file->tab.f60);
        layers[i].right = p;
        p += LEX_ROWS(layers[i].file->tab.f60) * 128;
    }
    for (i = 0; i < find->f4; i++) {
        if (LexFile_Release(find->layers[i].file) != 0) {
            err = 53638;
            goto fail;
        }
    }
    LEX_FREE(find->layers);
    internStarRec_PAL_free(find->f136);
    find->f4 = nlayers;
    find->layers = layers;
    find->f136 = buf;
    find->len = len;
    find->prefix[0] = 0;
    if (len != 0) {
        find->prefix[nameSize] = 0;
        StarRec_PAL_strncpy(find->prefix, names + len * nameSize, nameSize);
    }
    find->prefixLen = StarRec_PAL_strlen(find->prefix);
    return 0;
nomem:
    err = 20752;
fail:
    internStarRec_PAL_free(buf);
    for (i = 0; i < nlayers; i++) {
        if (LexFile_Release(layers[i].file) != 0)
            err = 53638;
    }
    internStarRec_PAL_free(layers);
    return err;
}
