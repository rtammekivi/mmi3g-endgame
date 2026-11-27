/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_08380d0c");
extern const char msg_invalid_instance[] __asm__("s_08380d54");
extern const char key_playerAttribIdList[] __asm__("s_08380d8c");
extern const char msg_parse_attribs_failed[] __asm__("s_08380da0");
extern const char key_playerValueIdList[] __asm__("s_08380dec");
extern const char msg_parse_values_failed[] __asm__("s_08380e00");
extern const char msg_attribs_not_a_list[] __asm__("s_08380e4c");
extern const char msg_values_not_a_list[] __asm__("s_08380e9c");
extern const char msg_count_attribs_failed[] __asm__("s_08380eec");
extern const char msg_count_values_failed[] __asm__("s_08380f48");
extern const char msg_count_mismatch[] __asm__("s_08380fa4");
extern const char msg_alloc_attribs_failed[] __asm__("s_08381028");
extern const char msg_alloc_values_failed[] __asm__("s_0838107c");
extern const char msg_io_write_failed[] __asm__("s_083810ec");

struct msg {
    int type;
    struct gcf *resp;
    union {
        struct {
            unsigned count;
            int *attribs;
            int *values;
        } set;
        int pad[7];
    } u;
};

int callAvrcpSetPlayerSettingValues(struct avrcp *self, struct gcf *req) __asm__("FUN_081ce4d8");

int callAvrcpSetPlayerSettingValues(struct avrcp *self, struct gcf *req)
{
    struct msg msg;
    int ret = 0;
    void *resp = 0;
    int *handle = 0;
    struct gcf_node *attribs = 0;
    struct gcf_node *values = 0;
    unsigned nattribs = 0;
    unsigned nvalues = 0;
    int fail = 1;
    const char *error = 0;
    const char *reason = 0;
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
    } else if (GCFStruct_GetNextFV4Name(req->root, key_playerAttribIdList, &attribs) != 0) {
        avrcp_SendError(self, msg_parse_attribs_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (GCFStruct_GetNextFV4Name(req->root, key_playerValueIdList, &values) != 0) {
        avrcp_SendError(self, msg_parse_values_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (attribs->type != 5) {
        avrcp_SendError(self, msg_attribs_not_a_list);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (values->type != 5) {
        avrcp_SendError(self, msg_values_not_a_list);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (GCFStruct_CountListElements(attribs, &nattribs) != 0) {
        avrcp_SendError(self, msg_count_attribs_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (GCFStruct_CountListElements(values, &nvalues) != 0) {
        avrcp_SendError(self, msg_count_values_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (nattribs != nvalues) {
        avrcp_SendError(self, msg_count_mismatch);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if ((msg.u.set.attribs = internStarRec_PAL_calloc(nattribs, 4)) == 0) {
        avrcp_SendError(self, msg_alloc_attribs_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_NO_MEMORY;
    } else if ((msg.u.set.values = internStarRec_PAL_calloc(nvalues, 4)) == 0) {
        internStarRec_PAL_free(msg.u.set.attribs);
        msg.u.set.attribs = 0;
        avrcp_SendError(self, msg_alloc_values_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_NO_MEMORY;
    } else {
        msg.type = 10;
        msg.resp = resp;
        msg.u.set.count = nattribs;
        e = (struct gcf_node *)attribs->value;
        for (i = 0; i < msg.u.set.count; i++) {
            if (e) {
                msg.u.set.attribs[i] = e->value;
                e = e->next;
            }
        }
        e = (struct gcf_node *)values->value;
        for (i = 0; i < msg.u.set.count; i++) {
            if (e) {
                msg.u.set.values[i] = e->value;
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
        if (msg.u.set.attribs) {
            internStarRec_PAL_free(msg.u.set.attribs);
            msg.u.set.attribs = 0;
        }
        if (msg.u.set.values) {
            internStarRec_PAL_free(msg.u.set.values);
            msg.u.set.values = 0;
        }
    }
    if (resp != 0 && fail == 1) {
        if (!error)
            error = BSS_AVRCP_ERROR;
        if (!reason)
            reason = BSS_AVRCP_REASON_DEFAULT;
        if (avrcp_SendErrorResponse(self, resp, error, reason) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        } else {
            ret = 0;
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
