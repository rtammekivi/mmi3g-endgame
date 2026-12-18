struct ident_rec {
    int key;
    int n;
    void *data;
};

struct fixtypes {
    const char *name[5];
};

extern struct ident_rec ident_tab[] __asm__("d_0009247c") __attribute__((visibility("hidden")));
extern const struct fixtypes fixtypes __asm__("d_00081dcc") __attribute__((visibility("hidden")));
extern const char s_LEX[] __asm__("s_00078d50") __attribute__((visibility("hidden")));
extern const char s_MOD[] __asm__("s_00078d54") __attribute__((visibility("hidden")));
extern const char s_RUL[] __asm__("s_00078d58") __attribute__((visibility("hidden")));
extern const char s_SDF[] __asm__("s_00078d5c") __attribute__((visibility("hidden")));

extern char *StarRec_PAL_strncpy(char *d, const char *s, int n);
extern int ident_str2key(const char *s, int ext);
extern int ident_get(int id, const char *name, int *val, int *ext);
extern int ident_write(int h, void *buf, int n);
extern int write_i4(int h, int *p);

int write_lex_header(int h, int val, int id)
{
    int rec[4][2];
    char name[8];
    int a;
    int ext;
    int v;
    int n = 1;
    int rc;

    StarRec_PAL_strncpy(name, s_LEX, 5);
    rec[0][0] = ident_str2key(name, 0);
    rec[0][1] = val;
    StarRec_PAL_strncpy(name, s_MOD, 5);
    if (ident_get(id, name, &a, &ext) == 0) {
        rec[n][0] = ident_str2key(name, ext);
        rec[n][1] = a;
        n++;
    }
    StarRec_PAL_strncpy(name, s_RUL, 5);
    if (ident_get(id, name, &a, &ext) == 0) {
        rec[n][0] = ident_str2key(name, ext);
        rec[n][1] = a;
        n++;
    }
    StarRec_PAL_strncpy(name, s_SDF, 5);
    rc = ident_get(id, name, &a, &ext);
    if (rc != 0)
        return -1;
    rec[n][0] = ident_str2key(name, ext);
    rec[n][1] = a;
    n++;
    if (n > 4)
        return -1;
    if (ident_write(h, rec, n) < 0)
        return -1;
    v = 0;
    if (write_i4(h, &v) != 1)
        return -1;
    return 0;
}

int write_lmd_header(int h, int val)
{
    char name[8];
    int rec[2];
    int v;

    StarRec_PAL_strncpy(name, s_LEX, 5);
    rec[0] = ident_str2key(name, 0);
    rec[1] = val;
    if (ident_write(h, rec, 1) < 0)
        return -1;
    v = 0;
    if (write_i4(h, &v) != 1)
        return -1;
    return 0;
}

int write_sdf_header(int h, int val, int id, int *found)
{
    int rec[3][2];
    char name[8];
    int a;
    int ext;
    int v;
    int n;

    StarRec_PAL_strncpy(name, s_SDF, 5);
    rec[0][0] = ident_str2key(name, 0);
    rec[0][1] = val;
    StarRec_PAL_strncpy(name, s_RUL, 5);
    n = 1;
    if (ident_get(id, name, &a, &ext) == 0) {
        rec[n][0] = ident_str2key(name, ext);
        rec[n][1] = a;
        n++;
        *found = 1;
    } else
        *found = 0;
    if (ident_write(h, rec, n) < 0)
        return -1;
    v = 0;
    if (write_i4(h, &v) != 1)
        return -1;
    return 0;
}

int write_fix_header(int h, int id)
{
    struct fixtypes t = fixtypes;
    int rec[5][2];
    int ext;
    int v;
    int n = 0;
    const char **p;

    for (p = t.name; *p != 0; p++) {
        if (ident_get(id, *p, &rec[n][1], &ext) == 0) {
            rec[n][0] = ident_str2key(*p, ext);
            n++;
        }
    }
    if (ident_write(h, rec, n) < 0)
        return -1;
    v = 0;
    if (write_i4(h, &v) != 1)
        return -1;
    return 0;
}

int write_var_header(int h, int id)
{
    struct ident_rec *base = ident_tab;
    struct ident_rec *r = &base[id];
    int v;

    if (ident_write(h, r->data, r->n) < 0)
        return -1;
    v = 0;
    if (write_i4(h, &v) != 1)
        return -1;
    return 0;
}
