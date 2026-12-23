/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SttsMap {
    int count;
    char **keys;
    char **values;
    char *text;
};

extern char s_08164b6c[], s_08164b74[];

int SttsText_Load(const char *path, struct SttsMap *map) __asm__("FUN_080dd7f0");

int SttsText_Load(const char *path, struct SttsMap *map)
{
    char key[100];
    char value[100];
    char line[300];
    int n;
    char *p;
    char *out;
    int lines;
    int i;
    int fields;

    map->count = -1;
    map->keys = 0;
    map->values = 0;
    map->text = 0;
    if (path == 0 || *path == 0)
        return 0;
    map->text = Text_LoadFile(path);
    if (map->text == 0)
        return 1;
    lines = 1;
    for (p = map->text; *p != 0; p++)
        lines += *p == '\n';
    map->keys = internStarRec_PAL_calloc(lines, 4);
    map->values = internStarRec_PAL_calloc(lines, 4);
    if (map->keys == 0 || map->values == 0) {
        SttsText_Free(map);
        return 1;
    }
    p = map->text;
    n = 0;
    out = p;
    while (*p != 0) {
        for (i = 0; *p != 0 && *p != '\n'; i++) {
            if (i < 300)
                line[i] = *p++;
            if (line[i] == '#')
                line[i] = 0;
        }
        line[i] = 0;
        p += *p == '\n';
        key[0] = 0;
        value[0] = 0;
        fields = StarRec_PAL_sscanf(line, s_08164b6c, key, value);
        if (fields > 0) {
            map->keys[n] = out;
            out += StarRec_PAL_sprintf(out, s_08164b74, key, 0);
            if (fields == 2) {
                map->values[n] = out;
                out += StarRec_PAL_sprintf(out, s_08164b74, value, 0);
            } else {
                map->values[n] = out - 1;
            }
            n++;
        }
    }
    map->count = n;
    return 0;
}
