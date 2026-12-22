/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int TtsData_RemoveVoice(struct TtsData *data, int id)
{
    struct Voice *first = data->voices;
    struct Voice *voice;
    struct Voice *prev;

    if (first == 0)
        return 0;
    if (first->id == id) {
        data->voices = first->next;
        Voice_Free(&first);
        return 0;
    }
    prev = first;
    while ((voice = prev->next) != 0) {
        if (voice->id == id) {
            prev->next = voice->next;
            Voice_Free(&voice);
            return 0;
        }
        prev = voice;
    }
    return 0;
}

