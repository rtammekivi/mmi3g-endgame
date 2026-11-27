/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_08380afc");
extern const char msg_invalid_instance[] __asm__("s_08380b40");
extern const char key_mediaAttribIdList[] __asm__("s_08380b70");
extern const char msg_parse_failed[] __asm__("s_08380b84");
extern const char msg_not_a_list[] __asm__("s_08380bc8");
extern const char BSS_AVRCP_MEDIA_ATTR_TITLE[] __asm__("s_08380c10");
extern const char BSS_AVRCP_MEDIA_ATTR_ARTIST[] __asm__("s_08380c2c");
extern const char BSS_AVRCP_MEDIA_ATTR_ALBUM[] __asm__("s_08380c48");
extern const char BSS_AVRCP_MEDIA_ATTR_TRACK[] __asm__("s_08380c64");
extern const char BSS_AVRCP_MEDIA_ATTR_NUM_TRACKS[] __asm__("s_08380c80");
extern const char BSS_AVRCP_MEDIA_ATTR_GENRE[] __asm__("s_08380ca0");
extern const char BSS_AVRCP_MEDIA_ATTR_DURATION[] __asm__("s_08380cbc");
extern const char msg_io_write_failed[] __asm__("s_08380cdc");

struct msg {
    int type;
    void *resp;
    int title;
    int artist;
    int album;
    int track;
    int num_tracks;
    int genre;
    int duration;
};

int callAvrcpGetMdaMediaInfo(struct avrcp *self, struct gcf *req) __asm__("FUN_081ce24c");

int callAvrcpGetMdaMediaInfo(struct avrcp *self, struct gcf *req)
{
    struct msg msg;
    int ret = 0;
    void *resp = 0;
    const char *error = 0;
    const char *reason = 0;
    int *handle = 0;
    struct gcf_node *node = 0;
    _Bool fail = 1;
    struct avrcp_stream *s;
    struct gcf_node *e;
    const char *name;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        ret = 1;
        fail = 0;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        avrcp_SendError(self, msg_resp_header_failed);
        ret = 1;
        fail = 0;
    } else if (bss_stack_state() != 2) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_STACK_NOT_INITALIZED;
    } else if (avrcp_GcfHeaderCheckHandle((int *)req, self, &handle) != 0) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INSTANCE_NOT_USED;
    } else if (GCFStruct_GetNextFV4Name(req->root, key_mediaAttribIdList, &node) != 0) {
        avrcp_SendError(self, msg_parse_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (node->type != 5) {
        avrcp_SendError(self, msg_not_a_list);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else {
        msg.type = 11;
        msg.title = 0;
        msg.resp = resp;
        msg.artist = 0;
        msg.album = 0;
        msg.track = 0;
        msg.num_tracks = 0;
        msg.genre = 0;
        msg.duration = 0;
        e = (struct gcf_node *)node->value;
        for (;;) {
            if (e == 0)
                break;
                name = (const char *)e->value;
                if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_TITLE) == 0)
                    msg.title = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_ARTIST) == 0)
                    msg.artist = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_ALBUM) == 0)
                    msg.album = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_TRACK) == 0)
                    msg.track = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_NUM_TRACKS) == 0)
                    msg.num_tracks = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_GENRE) == 0)
                    msg.genre = 1;
                else if (StarRec_PAL_strcmp(name, BSS_AVRCP_MEDIA_ATTR_DURATION) == 0)
                    msg.duration = 1;
            e = e->next;
        }
        StarRec_LL_addFirst(s->pending, resp);
        if (_io_write(s->io, &msg, 0) < 0) {
            CDispatcher_SendInfo2Router(*s->owner, msg_io_write_failed);
            StarRec_LL_removeFirst(s->pending);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INTERNAL_ERROR;
        } else {
            fail = 0;
        }
    }
    if (resp != 0 && fail == 1) {
        if (!error)
            error = BSS_AVRCP_ERROR;
        if (!reason)
            reason = BSS_AVRCP_REASON_DEFAULT;
        ret = 0;
        if (avrcp_SendErrorResponse(self, resp, error, reason) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
