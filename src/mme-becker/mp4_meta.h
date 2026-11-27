#ifndef MP4_META_H
#define MP4_META_H

#define META_TAGS_MAX 251

struct meta_tags {
    int a0[META_TAGS_MAX];
    int a1[META_TAGS_MAX];
    char *name[META_TAGS_MAX];
    char *value[META_TAGS_MAX];
    int owned[META_TAGS_MAX];
    int count;
    void *src;
    int posted;
    int f13a8[2];
};

char *meta_trans_sybmol(char *key);
void *meta_strndup(void *src, int n);
void meta_tags_free(struct meta_tags *t);
void meta_lang_unpack(short code, char *lang);

#endif
