/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char key_address[] __asm__("s_08383120");
extern const char msg_parsing_address[] __asm__("s_0838325c");
extern const char msg_no_free_instance[] __asm__("s_08383280");
extern const char msg_invalid_type[] __asm__("s_08383298");
extern const char key_handle[] __asm__("s_0838305c");
extern const char msg_get_handle_failed[] __asm__("s_083832cc");
extern const char msg_handle_out_of_range[] __asm__("s_08383310");
extern const char msg_not_connected[] __asm__("s_08383344");
extern const char key_command[] __asm__("s_08383368");
extern const char msg_get_command_failed[] __asm__("s_08383370");
extern const char key_data[] __asm__("s_08382d80");
extern const char msg_get_data_failed[] __asm__("s_08383390");

static inline struct dun *dun_Alloc(struct dun_module *m)
{
    struct dun *d = m->instances;
    int i;

    for (i = m->count - 1; i != -1; i--) {
        if (d->state == 0) {
            d->state = 1;
            dun_Reset(d);
            return d;
        }
        d++;
    }
    return 0;
}

static inline int dun_GcfHeaderCheckHandle(int *req, struct dun_module *m, int **handle)
{
    int ret = 0;

    if (*req != 1) {
        CDispatcher_SendError2Router(m->owner, msg_invalid_type);
        ret = 1;
    } else if (GCFStruct_GetInteger(req, key_handle, handle) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_get_handle_failed);
        ret = 1;
    } else if (**handle <= 0 || **handle > m->count) {
        CDispatcher_SendError2Router(m->owner, msg_handle_out_of_range);
        ret = 1;
    }
    return ret;
}

struct dun *dun_GetInstance(unsigned flags, struct dun_module *m, int *req)
{
    const char *addr;
    int *handle = 0;
    struct dun *d;
    int bad;

    if (m == 0)
        bad = 1;
    else
        bad = req == 0;
    if (bad)
        return 0;
    if (flags & 8) {
        d = dun_Alloc(m);
        if (d != 0) {
            if (GCFStruct_GetString(req, key_address, &addr) != 0) {
                dun_SendError(m->owner, msg_parsing_address);
                d->state = 0;
                return 0;
            }
            StarRec_PAL_strcpy((char *)d->ch.pad, addr);
        } else {
            dun_SendError(m->owner, msg_no_free_instance);
        }
        return d;
    }
    if (dun_GcfHeaderCheckHandle(req, m, &handle) != 0)
        return 0;
    d = &m->instances[*handle - 1];
    if (d->state != 1) {
        dun_SendError(m->owner, msg_not_connected);
        return 0;
    }
    if (flags & 2) {
        if (GCFStruct_GetIdentifier(req, key_command, (void **)&d->rcodec) != 0) {
            dun_SendError(m->owner, msg_get_command_failed);
            return 0;
        }
    }
    if (flags & 4) {
        if (GCFStruct_GetIdentifier(req, key_command, (void **)&d->wcodec) != 0) {
            dun_SendError(m->owner, msg_get_command_failed);
            return 0;
        }
    }
    if (flags & 1) {
        if (GCFStruct_GetString(req, key_data, (const char **)&d->ch.answer) != 0) {
            dun_SendError(m->owner, msg_get_data_failed);
            return 0;
        }
    }
    return d;
}
