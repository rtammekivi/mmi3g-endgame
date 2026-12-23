extern int split_path(const char *path, char *drive, char *dir, char *name, char *ext) __asm__("FUN_00011e38");
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern char *StarRec_PAL_strcat(char *a, const char *b);
extern int Files_CheckFile(const char *p);
extern int Files_CheckDir(const char *p);

int files_check_ext(const char *path, const char *ext) __asm__("FUN_00012164");

int files_check_ext(const char *path, const char *ext)
{
    char drive[4];
    char d[256];
    char name[256];
    char e[256];
    char dir[772];
    int rc = 0;

    dir[0] = 0;
    split_path(path, drive, d, name, e);
    if (StarRec_PAL_strcmp(e, ext) != 0)
        return 1;
    rc = Files_CheckFile(path);
    if (rc == 0) {
        StarRec_PAL_strcat(dir, drive);
        StarRec_PAL_strcat(dir, d);
        rc = Files_CheckDir(dir);
        if (rc == 0)
            return 1;
    }
    return (rc & 2) ? 0 : 1;
}
