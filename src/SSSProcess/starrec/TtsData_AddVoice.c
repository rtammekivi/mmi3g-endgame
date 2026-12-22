/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int TtsData_AddVoice(struct TtsData *data, struct Voice *voice)
{
    struct Voice *p = data->voices;
    struct Voice *prev;

    if (p == 0) {
        data->voices = voice;
    } else {
        while (p != voice) {
            prev = p;
            p = p->next;
            if (p == 0) {
                prev->next = voice;
                break;
            }
        }
    }
    return 0;
}

