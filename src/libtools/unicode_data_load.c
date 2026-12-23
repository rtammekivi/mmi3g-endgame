typedef struct UDRec {
    unsigned int code;
    unsigned int lower;
    unsigned int upper;
    unsigned int flags;
} UDRec;

typedef struct UDTable {
    int n;
    UDRec *recs;
} UDTable;

typedef struct UDNames {
    void *w0;
    void *w4;
    const unsigned char **names;
    int n;
} UDNames;

extern const char s_rb[] __asm__("s_00077e2c") __attribute__((visibility("hidden")));
extern const char s_first[] __asm__("s_00077e30") __attribute__((visibility("hidden")));
extern const char s_last[] __asm__("s_00077e38") __attribute__((visibility("hidden")));
extern const char s_lu[] __asm__("s_00077e40") __attribute__((visibility("hidden")));
extern const char s_ll[] __asm__("s_00077e44") __attribute__((visibility("hidden")));
extern const char s_zs[] __asm__("s_00077e48") __attribute__((visibility("hidden")));
extern void *StarRec_PAL_fopen(const char *path, const char *mode);
extern int StarRec_PAL_fclose(void *f);
extern void *internStarRec_PAL_malloc(unsigned int n);
extern void internStarRec_PAL_free(void *p);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strstr(const char *s, const char *t);
extern int TF_Read_Line_Malloc(void *f, char **out);
extern int TE_Realloc(void *buf, int *cap, int need);
extern int TE_Realloc_Final(void *buf, unsigned int size);
extern int Hex_CS_To_Long(const char *s, unsigned int *out);
extern void CS_Trim(char *s);
extern void *memcpy(void *d, const void *s, unsigned int n);
extern int str_dup(const char *src, char **out) __asm__("FUN_00021efc");
extern unsigned int ud_name_code(UDNames *h, int i) __asm__("FUN_00021f64");

static inline unsigned short cs_split(const char *s, int sep, int first, char **a, char **b)
{
    int n = 0;
    int pos = -17;
    int i;

    if (s == 0)
        return 0x501;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == sep && (!first || n == 0)) {
            n++;
            pos = i;
        }
    }
    if (n != 1)
        return 0x583;
    str_dup(s + pos + 1, b);
    str_dup(s, a);
    if (*a == 0 || *b == 0) {
        internStarRec_PAL_free(*a);
        *a = 0;
        internStarRec_PAL_free(*b);
        *b = 0;
        return 0x510;
    }
    (*a)[pos] = 0;
    CS_Trim(*a);
    CS_Trim(*b);
    return 0;
}

int Unicode_Data_Load(const char *path, UDTable **out, UDNames *filter)
{
    UDRec last;
    UDRec cur;
    UDTable tab;
    char *line = 0;
    char *field = 0;
    char *rest = 0;
    unsigned int val;
    int cap;
    void *f;
    int i = 0;
    int j = 0;
    int no;
    int found;
    int range;
    int rc;

    tab.recs = 0;
    tab.n = 0;
    last.flags = 0;
    if (path == 0 || out == 0)
        return 0x501;
    f = StarRec_PAL_fopen(path, s_rb);
    if (f == 0)
        return 0x506;
    while (1) {
        for (;;) {
            internStarRec_PAL_free(line);
            line = 0;
            rc = TF_Read_Line_Malloc(f, &line);
            if (rc != 0) {
                line = 0;
                goto fail;
            }
            if (*line == 0)
                break;
            found = 0;
            range = 0;
            cur.code = 0;
            cur.flags = 0;
            cur.upper = 0;
            cur.lower = 0;
            for (no = 0; no <= 13; no++) {
                internStarRec_PAL_free(field);
                field = 0;
                internStarRec_PAL_free(rest);
                rest = 0;
                rc = cs_split(line, ';', 1, &field, &rest);
                if (rc != 0) {
                    field = 0;
                    rest = 0;
                    goto fail;
                }
                StarRec_PAL_strcpy(line, rest);
                switch (no) {
                case 0:
                    rc = Hex_CS_To_Long(field, &val);
                    if (rc != 0)
                        goto fail;
                    cur.code = val;
                    break;
                case 1:
                    if (StarRec_PAL_strstr(field, s_first) != 0)
                        cur.flags += 1;
                    else if (StarRec_PAL_strstr(field, s_last) != 0)
                        cur.flags += 2;
                    break;
                case 2:
                    if (StarRec_PAL_strstr(field, s_lu) != 0)
                        cur.flags += 4;
                    else if (StarRec_PAL_strstr(field, s_ll) != 0)
                        cur.flags += 8;
                    else if (StarRec_PAL_strstr(field, s_zs) != 0)
                        cur.flags += 16;
                    if (*field == 'L')
                        cur.flags += 128;
                    if (*field == 'N')
                        cur.flags += 64;
                    break;
                case 12:
                case 13:
                    if (*field != 0) {
                        rc = Hex_CS_To_Long(field, &val);
                        if (rc != 0)
                            goto fail;
                        if (no == 12)
                            cur.lower = val;
                        else
                            cur.upper = val;
                    }
                    break;
                }
            }
            if (filter != 0) {
                if (*out != 0) {
                    while (j >= 0 && (*out)->recs[j].code < cur.code) {
                        j++;
                        if (j >= (*out)->n)
                            j = -1;
                    }
                    if (j >= 0 && (*out)->recs[j].code == cur.code)
                        found = 1;
                }
                if (i >= 0) {
                    unsigned int c = ud_name_code(filter, i);

                    if (c == cur.code)
                        found = 1;
                    if (c < cur.code && (cur.flags & 2)) {
                        found = 1;
                        if (last.flags & 1)
                            range = 1;
                    }
                    while (i >= 0 && c <= cur.code) {
                        i++;
                        if (i >= filter->n)
                            i = -1;
                        else
                            c = ud_name_code(filter, i);
                    }
                }
            } else
                found = 1;
            while (found != 0) {
                UDRec *p;

                tab.n++;
                rc = TE_Realloc(&tab.recs, &cap, tab.n * sizeof(*tab.recs));
                if (rc != 0)
                    goto fail;
                p = (UDRec *)(tab.n * sizeof(*p) + (int)tab.recs) - 1;
                if (range != 0)
                    memcpy(p, &last, sizeof(last));
                else
                    memcpy(p, &cur, sizeof(cur));
                if (range != 0)
                    range = 0;
                else {
                    found = 0;
                    cur.flags &= ~1;
                }
            }
            memcpy(&last, &cur, sizeof(last));
        }
        rc = TE_Realloc_Final(&tab.recs, tab.n * sizeof(*tab.recs));
        if (rc != 0)
            goto fail;
        if (*out != 0) {
            internStarRec_PAL_free((*out)->recs);
            (*out)->recs = 0;
        } else {
            UDTable *t = internStarRec_PAL_malloc(sizeof(*t));

            if (t == 0) {
                rc = 0x510;
                goto fail;
            }
            *out = t;
        }
        **out = tab;
        goto done;
    }
fail:
    internStarRec_PAL_free(tab.recs);
    tab.recs = 0;
done:
    internStarRec_PAL_free(line);
    line = 0;
    internStarRec_PAL_free(field);
    field = 0;
    internStarRec_PAL_free(rest);
    rest = 0;
    StarRec_PAL_fclose(f);
    return rc;
}
