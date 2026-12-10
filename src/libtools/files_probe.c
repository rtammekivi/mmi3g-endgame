typedef struct PalFile PalFile;

extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern int StarRec_PAL_sprintf(char *buf, const char *fmt, ...);
extern PalFile *StarRec_PAL_fopen(const char *name, const char *mode);
extern int StarRec_PAL_fclose(PalFile *f);
extern int StarRec_PAL_remove(const char *name);

static const char s_r[4] __attribute__((used, aligned(4))) = "r";
static const char s_a_plus[4] __attribute__((used, aligned(4))) = "a+";
static const char s_a[4] __attribute__((used, aligned(4))) = "a";
static const char s_tmp[16] __attribute__((used, aligned(4))) = "tmp_%03d.xyz";

int Files_CheckFile(const char *path)
{
    int rc = 0;
    PalFile *f;

    f = StarRec_PAL_fopen(path, s_r);
    if (f != 0) {
        rc = 1;
        StarRec_PAL_fclose(f);
        f = StarRec_PAL_fopen(path, s_a_plus);
        if (f != 0) {
            StarRec_PAL_fclose(f);
            rc = 3;
        }
    } else {
        f = StarRec_PAL_fopen(path, s_a_plus);
        if (f != 0) {
            StarRec_PAL_fclose(f);
            StarRec_PAL_remove(path);
            rc = 0;
        } else {
            f = StarRec_PAL_fopen(path, s_a);
            if (f != 0) {
                rc = 2;
                StarRec_PAL_fclose(f);
            }
        }
    }
    return rc;
}

int Files_CheckDir(const char *path)
{
    char num[20];
    char buf[256];
    int i = 0;
    PalFile *f;

    do {
        StarRec_PAL_strcpy(buf, path);
        StarRec_PAL_sprintf(num, s_tmp, i);
        StarRec_PAL_strcat(buf, num);
        f = StarRec_PAL_fopen(buf, s_r);
        i++;
    } while (f != 0);
    f = StarRec_PAL_fopen(buf, s_a);
    if (f == 0)
        return 0;
    i = 2;
    StarRec_PAL_fclose(f);
    f = StarRec_PAL_fopen(buf, s_a_plus);
    if (f != 0) {
        i = 3;
        StarRec_PAL_fclose(f);
    }
    StarRec_PAL_remove(buf);
    return i;
}
