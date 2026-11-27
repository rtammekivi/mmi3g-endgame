#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "mp4_meta.h"
#include "mp4_parser.h"

extern char *supported_types[] __asm__("d_0822543c");
extern char s_mediatype[] __asm__("s_081ea508");
extern char s_m4ac[] __asm__("s_081ea150");
extern char s_m1a3[] __asm__("s_081ea148");

int meta_find_tag(struct meta_tags *t, char *name, int index, char **value, int *a1, int *a0)
{
    int i;
    unsigned int type;

    type = 0;
    for (i = 0; i < t->count; i++) {
        if (stricmp(t->name[i], s_mediatype) == 0)
            type = *(unsigned int *)t->value[i];
        if (stricmp(name, t->name[i]) == 0) {
            if (index == 0) {
                if ((stricmp(name, "width") == 0 || stricmp(name, "height") == 0) && !(type & 2))
                    return 0;
                *value = t->value[i];
                *a1 = t->a1[i];
                *a0 = t->a0[i];
                return 1;
            }
            index--;
        }
    }
    return 0;
}

int meta_next_tag(struct meta_tags *t, int *iter, char **name, char **value, int *a1, int *a0)
{
    if (*iter >= t->count)
        return 0;
    *name = t->name[*iter];
    *value = t->value[*iter];
    *a1 = t->a1[*iter];
    *a0 = t->a0[*iter];
    (*iter)++;
    return 1;
}

int supported_type(char *type)
{
    int i;

    i = 0;
    while (supported_types[i]) {
        if (stricmp(supported_types[i++], type) == 0)
            return 1;
    }
    return 0;
}

int count_supported_formats(MP4FileHandle file, int unused, int ntracks)
{
    int i;
    int j;
    int found;
    int count;
    const char *name;
    char type[8];
    char **list;
    int oti;

    count = 0;
    list = calloc(1, ntracks * sizeof(char *));
    for (i = 0; i < ntracks; i++)
        list[i] = calloc(1, 5);
    if (!list)
        return 0;
    i = 0;
    while (i < ntracks) {
        name = MP4GetTrackMediaDataName(file, MP4FindTrackId(file, i, 0, 0));
        strcpy(type, name);
        if (stricmp(type, "mp4a") == 0) {
            oti = MP4GetTrackEsdsObjectTypeId(file, MP4FindTrackId(file, i, 0, 0));
            switch (oti) {
            case 0x40:
                strcpy(type, s_m4ac);
                break;
            case 0x6b:
                strcpy(type, s_m1a3);
                break;
            default:
                strcpy(type, "----");
                break;
            }
        }
        found = 0;
        for (j = 0; j < count; j++) {
            if (strcmp(type, list[j]) == 0)
                found = 1;
        }
        if (!found && supported_type(type))
            strcpy(list[count++], type);
        i++;
    }
    i = 0;
    while (i < ntracks) {
        free(list[i]);
        i++;
    }
    free(list);
    return count;
}

int channel_from_fourcc(struct mp4_channel *ch, int n, int fourcc)
{
    int i;
    int ret = -1;

    for (i = 0; i < n; i++) {
        if (ch[i].fmt.fourcc == fourcc) {
            ret = i;
            break;
        }
    }
    return ret;
}

int is_channel_playing(struct mp4_channel *ch)
{
    if (ch->link->playing && (ch->flags & 1) && ch->link->track->f158)
        return 1;
    return 0;
}
