/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_resp_header_failed[] __asm__("s_083806c0");
extern const char msg_invalid_instance[] __asm__("s_08380704");
extern const char key_charSetList[] __asm__("s_08380738");
extern const char msg_parse_failed[] __asm__("s_08380744");
extern const char msg_not_a_list[] __asm__("s_08380784");
extern const char msg_extract_failed[] __asm__("s_083807ec");
extern const char msg_too_many_charsets[] __asm__("s_08380838");
extern const char fmt_value_out_of_range[] __asm__("s_08380874");
extern const char msg_io_write_failed[] __asm__("s_083808a4");

struct msg {
    enum { MSG_INFORM_CHARACTER_SET = 14 } type;
    struct gcf *resp;
    union {
        struct {
            unsigned char count;
            unsigned short *charsets;
        } cs;
        int pad[7];
    } u;
};

int callAvrcpInformCharacterSet(struct avrcp *self, struct gcf *req) __asm__("FUN_081cdb64");

int callAvrcpInformCharacterSet(struct avrcp *self, struct gcf *req)
{
    struct msg msg;
    char text[256];
    int ret = 0;
    void *resp = 0;
    const char *error = 0;
    const char *reason = 0;
    int *handle = 0;
    int fail = 1;
    struct gcf_node *node = 0;
    int count;
    signed char valid;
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
    } else if (GCFStruct_GetNextFV4Name(req->root, key_charSetList, &node) != 0) {
        avrcp_SendError(self, msg_parse_failed);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else if (node->type != 5) {
        avrcp_SendError(self, msg_not_a_list);
        error = BSS_AVRCP_ERROR;
        reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
    } else {
        count = 0;
        msg.type = MSG_INFORM_CHARACTER_SET;
        msg.resp = resp;
        msg.u.cs.charsets = 0;
        msg.u.cs.count = 0;
        if (GCFStruct_CountListElements(node, (unsigned *)&count) != 0) {
            avrcp_SendError(self, msg_extract_failed);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
        } else if (count > 256) {
            avrcp_SendError(self, msg_too_many_charsets);
            error = BSS_AVRCP_ERROR;
            reason = BSS_AVRCP_REASON_INVALID_PARAMETER;
        } else {
            msg.u.cs.count = count;
            valid = 0;
            e = (struct gcf_node *)node->value;
            msg.u.cs.charsets = internStarRec_PAL_calloc(msg.u.cs.count, 2);
            for (i = 0; i < msg.u.cs.count; i++) {
                if (e) {
                    if (e->value <= 0xffff) {
                        msg.u.cs.charsets[valid++] = e->value;
                    } else {
                        StarRec_PAL_sprintf(text, fmt_value_out_of_range, i + 1);
                        avrcp_SendError(self, text);
                    }
                    e = e->next;
                }
            }
            if (valid != msg.u.cs.count)
                msg.u.cs.count = valid;
            if (msg.u.cs.count != 0) {
                StarRec_LL_addFirst(s->pending, resp);
                if (_io_write(s->io, &msg, 0) < 0) {
                    CDispatcher_SendInfo2Router(*s->owner, msg_io_write_failed);
                    StarRec_LL_removeFirst(s->pending);
                    error = BSS_AVRCP_ERROR;
                    reason = BSS_AVRCP_REASON_INTERNAL_ERROR;
                } else {
                    fail = 0;
                }
                if (msg.u.cs.charsets) {
                    internStarRec_PAL_free(msg.u.cs.charsets);
                    msg.u.cs.charsets = 0;
                }
            } else {
                error = BSS_AVRCP_ERROR;
                reason = BSS_AVRCP_REASON_INTERNAL_ERROR;
            }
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
