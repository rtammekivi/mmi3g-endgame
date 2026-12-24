/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern const char s_08179f5c[], s_08179fa0[], s_0817a1d8[], s_0817a1f0[], s_0817a230[], s_0817a244[], s_0817a24c[];
extern const char s_0817a254[];

void *memset(void *p, int c, unsigned int size);
char *uint2dezstr(unsigned int value, char *dest);
void Rps_Concat(struct Rps *rps, const char *text, ...) __asm__("FUN_081047b4");
int Rps_DeclareParameter(struct Rps *rps, const char *name, int id, unsigned int type, void *value)
    __asm__("FUN_08105054");

int Rps_DeclareParameter(struct Rps *rps, const char *name, int id, unsigned int type, void *value)
{
    char caller[21];
    int ret;
    int hasName;
    int valid;
    int unique;

    memcpy(caller, s_0817a1d8, 21);
    ret = 0;
    for (;;) {
        hasName = Rps_SameName(name, name);
        if (!hasName)
            name = s_08179f5c;
        valid = 0;
        if (Rps_IsId(id) || hasName)
            valid = 1;
        unique = Rps_Find(rps, name, id) == 0;
        if (!valid) {
            Rps_Concat(rps, s_0817a1f0, 0);
            ret = -6;
        } else if (!unique) {
            char number[8];

            if (name == 0)
                name = s_08179f5c;
            number[0] = s_08179fa0[0];
            memset(number + 1, 0, 7);
            Rps_Concat(rps, s_0817a244, name, s_0817a24c, uint2dezstr(id, number), s_0817a230, 0);
            ret = -3;
        } else {
            struct RpsItem *item;
            char *text;
            unsigned int flags;

            if (rps->items != 0 || rps->count == rps->f8) {
                int size = rps->f8 + 8;
                void *items = internStarRec_PAL_realloc(rps->items, size * sizeof(struct RpsItem));

                if (items != 0) {
                    rps->items = items;
                    rps->f8 = size;
                } else {
                    Rps_Concat(rps, s_0817a254, 0);
                    ret = -5;
                    break;
                }
            }
            text = 0;
            if (hasName) {
                text = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
                if (text != 0) {
                    StarRec_PAL_strcpy(text, name);
                } else {
                    Rps_Concat(rps, s_0817a254, 0);
                    ret = -5;
                    break;
                }
            }
            item = &rps->items[rps->count++];
            flags = type;
            if (flags & 0x100)
                flags |= 0x10000000;
            item->type = flags;
            item->value = value;
            item->id = id;
            item->name = text;
        }
        break;
    }
    return ret;
}
