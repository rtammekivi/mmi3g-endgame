/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_calloc_component_failed[] __asm__("s_08380058");
extern const char BSS_AVRCP[] __asm__("s_0838009c");
extern const char key_MaxControllerConnections[] __asm__("s_083800a8");
extern const char key_MaxTargetConnections[] __asm__("s_083800c4");
extern const char msg_config_failed[] __asm__("s_083800dc");
extern const char path_avrcpconf[] __asm__("s_0838011c");
extern const char msg_io_open_failed[] __asm__("s_08380130");
extern const char msg_calloc_instance_failed[] __asm__("s_08380158");
extern const char msg_add_listener_failed[] __asm__("s_0838019c");
extern const char msg_register_callbacks_failed[] __asm__("s_083801dc");

struct callback {
    int msg;
    int a;
    int b;
    int c;
};

extern struct callback avrcp_callbacks[] __asm__("d_083b6370");

static inline int registerCallbacks(struct avrcp *self)
{
    int fail = 0;
    int i;

    for (i = 0; avrcp_callbacks[i].msg != 0 && fail == 0; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, avrcp_callbacks[i].msg, avrcp_callbacks[i].a,
                                           avrcp_callbacks[i].b, avrcp_callbacks[i].c, self) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_add_listener_failed);
            fail = 1;
        }
    }
    return fail;
}

int AVRCP_GcfInit(struct avrcp **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081cd324");
int a2dp_absvol_gcfInit(struct avrcp *self);
void avctp_idleInit(void);

int AVRCP_GcfInit(struct avrcp **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct avrcp *self;
    void *io;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    self = internStarRec_PAL_calloc(1, sizeof(struct avrcp));
    if (self == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_component_failed);
        ret = 1;
        goto done;
    }
    self->dispatcher = dispatcher;
    self->owner = owner;
    self->config = config;
    if (ConfigMgr_GetValueIntegerElemDef(config, BSS_AVRCP, key_MaxControllerConnections, 0, 0, 4, 0,
                                         &self->max_controllers) != 0) {
        CDispatcher_SendError2Router(owner, msg_config_failed);
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (ConfigMgr_GetValueIntegerElemDef(config, BSS_AVRCP, key_MaxTargetConnections, 0, 0, 4, 0,
                                         &self->max_targets) != 0) {
        CDispatcher_SendError2Router(owner, msg_config_failed);
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (self->max_controllers + self->max_targets <= 0) {
        *out = self;
        goto done;
    }
    io = _io_open(path_avrcpconf, config);
    if (io == 0)
        avrcp_SendError(self, msg_io_open_failed);
    else
        _io_close(io);
    self->stream_count = self->max_controllers + self->max_targets;
    self->instance = internStarRec_PAL_calloc(1, sizeof(struct avrcp_instance));
    if (self->instance == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_instance_failed);
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        ret = 1;
        goto done;
    }
    self->instance->self = self;
    self->instance->list = 0;
    self->instance->active = 0;
    if (StarRec_LL_init(&self->instance->list) != 0) {
        ret = 1;
        goto done;
    }
    self->streams = internStarRec_PAL_calloc(self->stream_count, sizeof(struct avrcp_stream));
    if (self->streams == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_instance_failed);
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        ret = 1;
        goto done;
    }
    for (i = 0; i < self->stream_count; i++)
        self->streams[i].pending = 0;
    for (i = 0; i < self->stream_count; i++) {
        self->streams[i].id = i + 1;
        self->streams[i].owner = (void **)self;
        self->streams[i].dest = 0;
        self->streams[i].connected = 0;
        if (StarRec_LL_init(&self->streams[i].pending) != 0) {
            ret = 1;
            break;
        }
    }
    if (ret) {
        for (i = 0; i < self->stream_count; i++) {
            StarRec_LL_deInit(&self->streams[i].pending);
            self->streams[i].pending = 0;
        }
        internStarRec_PAL_free(self->streams);
        self->streams = 0;
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        goto done;
    }
    if (registerCallbacks(self) != 0) {
        CDispatcher_SendError2Router(owner, msg_register_callbacks_failed);
        for (i = 0; i < self->stream_count; i++) {
            StarRec_LL_deInit(&self->streams[i].pending);
            self->streams[i].pending = 0;
        }
        internStarRec_PAL_free(self->streams);
        self->streams = 0;
        internStarRec_PAL_free(self);
        ret = 1;
        goto done;
    }
    a2dp_absvol_gcfInit(self);
    avctp_idleInit();
    *out = self;
done:
    return ret;
}
