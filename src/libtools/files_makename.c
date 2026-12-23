extern int StarRec_PAL_strlen(const char *s);
extern char *StarRec_PAL_strcpy(char *d, const char *s);
extern char *StarRec_PAL_strcat(char *d, const char *s);
extern void *internStarRec_PAL_malloc(unsigned int size);
extern const char slash[] __asm__("s_0003dccc") __attribute__((visibility("hidden")));

char *Files_MakeFileName(const char *dir, const char *name)
{
    int n = 0;
    char *p;

    if (dir != 0)
        n = StarRec_PAL_strlen(dir);
    p = internStarRec_PAL_malloc(n + StarRec_PAL_strlen(name) + 2);
    if (p != 0) {
        if (n == 0) {
            StarRec_PAL_strcpy(p, name);
        } else {
            StarRec_PAL_strcpy(p, dir);
            n--;
            if (p[n] != '\\' && p[n] != '/')
                StarRec_PAL_strcat(p, slash);
            StarRec_PAL_strcat(p, *name == '\\' || *name == '/' ? name + 1 : name);
        }
    }
    return p;
}
