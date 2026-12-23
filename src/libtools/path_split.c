extern const char s_empty[] __asm__("s_0003dcac") __attribute__((visibility("hidden")));
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strncpy(char *d, const char *s, int n);
extern char *StarRec_PAL_strncat(char *d, const char *s, int n);
extern char *StarRec_PAL_strrchr(const char *s, int c);
extern int StarRec_PAL_strlen(const char *s);
extern char *str_ncopy(char *d, const char *s, int n);

void path_split(const char *path, char *drive, char *dir, char *name, char *ext) __asm__("FUN_00011e38");
void path_split(const char *path, char *drive, char *dir, char *name, char *ext)
{
    char buf[264];
    char *cur;
    char *p;

    if (dir != 0)
        StarRec_PAL_strcpy(dir, s_empty);
    if (drive != 0)
        StarRec_PAL_strcpy(drive, s_empty);
    if (name != 0)
        StarRec_PAL_strcpy(name, s_empty);
    if (ext != 0)
        StarRec_PAL_strcpy(ext, s_empty);
    if (path != 0) {
        str_ncopy(buf, path, 260);
        cur = buf;
        if (buf[0] != 0 && buf[1] == ':') {
            if (drive != 0) {
                StarRec_PAL_strncpy(drive, path, 2);
                drive[2] = 0;
            }
            cur = &buf[1];
            *cur++ = 0;
        }
        p = StarRec_PAL_strrchr(cur, '/');
        if (p != 0) {
            char sep[2];

            sep[0] = *p;
            sep[1] = 0;
            *p = 0;
            if (dir != 0) {
                str_ncopy(dir, cur, 256);
                StarRec_PAL_strncat(dir, sep, 255 - StarRec_PAL_strlen(dir));
            }
            cur = p + 1;
        }
        p = StarRec_PAL_strrchr(cur, '.');
        if (p != 0) {
            if (ext != 0)
                str_ncopy(ext, p, 256);
            *p = 0;
        }
        if (cur != 0) {
            if (name != 0)
                str_ncopy(name, cur, 256);
        }
    }
}
