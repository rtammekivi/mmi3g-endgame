/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_08381124");
extern const char msg_invalid_instance[] __asm__("s_0838116c");
extern const char key_playerAttribIdList[] __asm__("s_08380d8c");
extern const char msg_parse_failed[] __asm__("s_083811a4");
extern const char msg_not_a_list[] __asm__("s_083811f0");
extern const char msg_extract_failed[] __asm__("s_08381240");
extern const char msg_io_write_failed[] __asm__("s_08381298");

struct msg {
    int type;
    struct gcf *resp;
    union {
        struct {
            unsigned count;
            int *list;
        } values;
        int pad[7];
    } u;
};

int callAvrcpGetPlayerSettingValues(struct avrcp *self, struct gcf *req) __asm__("FUN_081ce7ec");

int callAvrcpGetPlayerSettingValues(struct avrcp *self, struct gcf *req)
{
    int fail = 1;
    struct msg msg;
    const char *error = 0;
    int ret = 0;
    const char *reason = 0;
    void *resp = 0;
    int *handle = 0;
    struct gcf_node *node = 0;
    struct avrcp_stream *s;
    struct gcf_node *e;
    unsigned i;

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
    } else if (GCFStruct_GetNextFV4Name(req->root, key_playerAttribIdList, &node) != 0) {
        avrcp_SendError(self, msg_parse_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (node->type != 5) {
        avrcp_SendError(self, msg_not_a_list);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else {
        msg.type = 9;
        msg.u.values.count = 0;
        msg.resp = resp;
        msg.u.values.list = 0;
        if (GCFStruct_CountListElements(node, &msg.u.values.count) != 0) {
            avrcp_SendError(self, msg_extract_failed);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
        } else {
            e = (struct gcf_node *)node->value;
            msg.u.values.list = internStarRec_PAL_calloc(msg.u.values.count, 4);
            for (i = 0; i < msg.u.values.count; i++) {
                if (e) {
                    msg.u.values.list[i] = e->value;
                    e = e->next;
                }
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
            if (msg.u.values.list) {
                internStarRec_PAL_free(msg.u.values.list);
                msg.u.values.list = 0;
            }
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
