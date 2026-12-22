/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct IdName {
    int id;
    char *name;
    struct IdName *next;
};

struct IdNames {
    int f0[2];
    struct IdName *names;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int StarRec_PAL_sprintf(char *dst, const char *fmt, ...);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
int IdNames_Get(struct IdNames *names, int id, char **name) __asm__("FUN_080ada44");

extern char s_08160114[];

int IdNames_Get(struct IdNames *names, int id, char **name)
{
    char text[20];
    int ret = 0;
    int found = 0;
    int stop = 0;
    struct IdName *prev = 0;
    struct IdName *item;
    struct IdName *added;
    char *value = (char *)-1;
    char *copy;

    if (id != -1) {
        item = names->names;
        while (item != 0 && !stop) {
            if (item->id > id) {
                stop = 1;
            } else if (item->id < id) {
                prev = item;
                item = item->next;
            } else if (item->id == id) {
                value = item->name;
                found = 1;
                stop = 1;
            }
        }
        if (!found) {
            added = internStarRec_PAL_calloc(1, sizeof(*added));
            if (added == 0) {
                ret = 9;
            } else {
                added->id = id;
                added->next = item;
                if (prev == 0)
                    names->names = added;
                else
                    prev->next = added;
                StarRec_PAL_sprintf(text, s_08160114, id);
                copy = internStarRec_PAL_calloc(StarRec_PAL_strlen(text) + 1, 1);
                added->name = copy;
                if (copy == 0) {
                    ret = 9;
                } else {
                    StarRec_PAL_strncpy(copy, text, StarRec_PAL_strlen(text));
                    value = added->name;
                }
            }
        }
    }
    *name = value;
    return ret;
}
