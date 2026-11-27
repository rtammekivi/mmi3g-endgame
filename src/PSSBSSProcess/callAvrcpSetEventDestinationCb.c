/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

#define EMPTY ((const char *)0x08382978)
extern const char msg_resp_header_failed[] __asm__("s_083804f8");
extern const char key_destination[] __asm__("s_08380598");
extern const char msg_parse_failed[] __asm__("s_083805a4");
extern const char msg_invalid_instance[] __asm__("s_083805ec");
extern const char msg_register_failed[] __asm__("s_08380674");

struct msg {
    int type;
    struct gcf *resp;
    int pad[7];
};

int callAvrcpSetEventDestinationCb(struct avrcp *self, void *req) __asm__("FUN_081cd960");

int callAvrcpSetEventDestinationCb(struct avrcp *self, void *req)
{
    struct msg msg;
    int len;
    const char *error = 0;
    const char *reason = 0;
    int ret = 0;
    void *resp = 0;
    const char *dest = 0;
    int *handle = 0;
    struct avrcp_stream *s = 0;

    bss_lock();
    if (avrcp_CheckInstance(self, req) != 0) {
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        avrcp_SendError(self, msg_resp_header_failed);
        ret = 1;
    } else if (bss_stack_state() != 2) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_STACK_NOT_INITALIZED;
    } else if (avrcp_GcfHeaderCheckHandle(req, self, &handle) != 0) {
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_HANDLE;
    } else if (GCFStruct_GetString(req, key_destination, &dest) != 0) {
        avrcp_SendError(self, msg_parse_failed);
    } else if (!(s = &self->streams[*handle - 1])->active) {
        avrcp_SendError(self, msg_invalid_instance);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INSTANCE_NOT_USED;
    } else {
        len = StarRec_PAL_strlen(dest);
        if (len == 0) {
            if (s->dest) {
                internStarRec_PAL_free(s->dest);
                s->dest = 0;
            }
            error = BSS_AVRCP_OK;
            reason = EMPTY;
        } else {
            if (s->dest) {
                internStarRec_PAL_free(s->dest);
                s->dest = 0;
            }
            s->dest = internStarRec_PAL_calloc(len + 1, 1);
            if (s->dest == 0) {
                error = BSS_AVRCP_ERROR;
                reason = BSS_AVRCP_REASON_NO_RESOURCES;
            } else {
                StarRec_PAL_strncpy(s->dest, dest, len);
                s->dest[len] = 0;
                error = BSS_AVRCP_OK;
                reason = EMPTY;
            }
        }
    }
    if (resp != 0) {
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
    if (s != 0 && s->connected == 0 && s->active == 1) {
        msg.type = 15;
        msg.resp = 0;
        if (_io_write(s->io, &msg, 0) < 0)
            CDispatcher_SendInfo2Router(*s->owner, msg_register_failed);
        s->connected = 1;
    }
    bss_unlock();
    return ret;
}
