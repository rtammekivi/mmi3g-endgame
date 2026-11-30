/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strlen=0x08045d20 memcmp=0x08045828 free=0x08045e64 realloc=0x080457d4 memcpy=0x0804524c strcpy=0x08044fb8 */
struct graph {
    char pad[0x60];
    char **strings;
};

unsigned strlen(const char *s);
int memcmp(const void *a, const void *b, unsigned n);
void free(void *p);
void *realloc(void *p, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
char *strcpy(char *d, const char *s);

int MmSetGraphString(struct graph *g, const char *name, const char *value)
{
    char **list = g->strings;
    char *s;
    int len;
    int i;

    if (g == 0 || name == 0 || (len = strlen(name)) == 0)
        return 22;
    len++;
    if (list == 0) {
        if (value == 0)
            return 0;
        i = 0;
        s = 0;
    } else {
        for (i = 0; (s = list[i]) != 0; i++) {
            if (memcmp(s, name, len) == 0) {
                if (value == 0) {
                    free(s);
                    list += i;
                    while ((list[0] = list[1]) != 0)
                        list++;
                    return 0;
                }
                break;
            }
        }
    }
    if (s == 0) {
        if ((list = realloc(list, (i + 2) * sizeof *list)) == 0)
            return 12;
        g->strings = list;
        list[i + 1] = s;
    }
    if ((s = realloc(s, strlen(value) + len + 1)) == 0)
        return 12;
    list[i] = s;
    memcpy(s, name, len);
    strcpy(s + len, value);
    return 0;
}
