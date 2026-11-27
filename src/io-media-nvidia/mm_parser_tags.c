/* asmtree-cflags: -gcc=2.95 -O1 */
struct mm_info;
struct mm_tags;

typedef int (*mm_tag_get)(void *ctx, const char *key, int idx, void **data, unsigned *fcc, int *len);

struct ao_metaparser {
    int (*open)(void *src, void **ctx);
    void (*close)(void *ctx);
    mm_tag_get get;
};

void mm_get_tags(mm_tag_get get, void *ctx, struct mm_info *info, struct mm_tags *t) __asm__("FUN_08082680");

int mm_parser_tags(const struct ao_metaparser *mp, void *src, struct mm_info *info, struct mm_tags *tags) __asm__("FUN_08082c00");

int mm_parser_tags(const struct ao_metaparser *mp, void *src, struct mm_info *info, struct mm_tags *tags)
{
    void *ctx;
    int r;

    if (mp == 0 || src == 0 || info == 0 || tags == 0)
        return -1;
    r = mp->open(src, &ctx);
    if (r != 0xfcc) {
        mm_get_tags(mp->get, ctx, info, tags);
        mp->close(ctx);
    }
    return r;
}
