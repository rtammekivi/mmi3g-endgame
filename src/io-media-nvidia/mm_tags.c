/* asmtree-cflags: -gcc=2.95 -O1 */
struct mm_text {
    unsigned fcc;
    char text[256];
};

struct mm_tags {
    struct mm_text name;
    struct mm_text artist;
    struct mm_text composer;
    struct mm_text album;
    struct mm_text genre;
    struct mm_text comment;
};

struct mm_info {
    char pad[64];
    short year;
    short pad2;
    short track;
    short disc;
};

typedef int (*mm_tag_get)(void *ctx, const char *key, int idx, void **data, unsigned *fcc, int *len);

extern const char str_name[] __asm__("s_082a1b2c");
extern const char str_genre[] __asm__("s_082a1b34");
extern const char str_comment[] __asm__("s_082a1b3c");
extern const char str_album[] __asm__("s_082a1b44");
extern const char str_artist[] __asm__("s_082a1b4c");
extern const char str_composer[] __asm__("s_082a1b54");
extern const char str_year[] __asm__("s_082a1b60");
extern const char str_track[] __asm__("s_082a1b68");
extern const char str_disc[] __asm__("s_082a1b70");

int mm_text_normalize(char *dst, const void *src, int len, unsigned *fcc) __asm__("FUN_08082060");
int mm_value_convert(unsigned sfcc, const void *src, int len, unsigned dfcc, void *out, int size) __asm__("FUN_080822a0");

void mm_get_tags(mm_tag_get get, void *ctx, struct mm_info *info, struct mm_tags *t) __asm__("FUN_08082680");

void mm_get_tags(mm_tag_get get, void *ctx, struct mm_info *info, struct mm_tags *t)
{
    void *data;
    int len;
    unsigned fcc;

    if (get(ctx, str_name, 0, &data, &t->name.fcc, &len))
        mm_text_normalize(t->name.text, data, len, &t->name.fcc);
    if (get(ctx, str_genre, 0, &data, &t->genre.fcc, &len))
        mm_text_normalize(t->genre.text, data, len, &t->genre.fcc);
    if (get(ctx, str_comment, 0, &data, &t->comment.fcc, &len))
        mm_text_normalize(t->comment.text, data, len, &t->comment.fcc);
    if (get(ctx, str_album, 0, &data, &t->album.fcc, &len))
        mm_text_normalize(t->album.text, data, len, &t->album.fcc);
    if (get(ctx, str_artist, 0, &data, &t->artist.fcc, &len))
        mm_text_normalize(t->artist.text, data, len, &t->artist.fcc);
    if (get(ctx, str_composer, 0, &data, &t->composer.fcc, &len))
        mm_text_normalize(t->composer.text, data, len, &t->composer.fcc);
    if (get(ctx, str_year, 0, &data, &fcc, &len))
        mm_value_convert(fcc, data, len, 0x4e554d32, &info->year, 2);
    if (get(ctx, str_track, 0, &data, &fcc, &len))
        mm_value_convert(fcc, data, len, 0x4e554d32, &info->track, 2);
    if (get(ctx, str_disc, 0, &data, &fcc, &len))
        mm_value_convert(fcc, data, len, 0x4e554d32, &info->disc, 2);
}
