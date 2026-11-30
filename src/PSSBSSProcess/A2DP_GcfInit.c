/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_calloc_component_failed[] __asm__("s_0837d214");
extern const char BSS_A2DP[] __asm__("s_0837d254");
extern const char key_MaxSinkConnections[] __asm__("s_0837d260");
extern const char key_MaxSourceConnections[] __asm__("s_0837d274");
extern const char msg_config_failed[] __asm__("s_0837d28c");
extern const char path_a2dpconf[] __asm__("s_0837d2c8");
extern const char msg_io_open_failed[] __asm__("s_0837d2dc");
extern const char msg_calloc_instance_failed[] __asm__("s_0837d304");
extern const char msg_add_listener_failed[] __asm__("s_0837d344");
extern const char msg_register_callbacks_failed[] __asm__("s_0837d384");

struct callback {
    int msg;
    int a;
    int b;
    int c;
};

extern struct callback a2dp_callbacks[] __asm__("d_083b6260");

static inline int registerCallbacks(struct a2dp *self)
{
    int fail = 0;
    int i;

    for (i = 0; a2dp_callbacks[i].msg != 0 && fail == 0; i++) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, a2dp_callbacks[i].msg, a2dp_callbacks[i].a,
                                           a2dp_callbacks[i].b, a2dp_callbacks[i].c, self) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_add_listener_failed);
            fail = 1;
        }
    }
    return fail;
}

int A2DP_GcfInit(struct a2dp **out, void *owner, void *config, void **dispatcher) __asm__("FUN_081ca904");

int A2DP_GcfInit(struct a2dp **out, void *owner, void *config, void **dispatcher)
{
    int ret = 0;
    struct a2dp *self;
    void *io;
    int i;

    if (out == 0 || owner == 0 || config == 0 || dispatcher == 0)
        return 1;
    self = internStarRec_PAL_calloc(1, sizeof(struct a2dp));
    if (self == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_component_failed);
        ret = 1;
        goto done;
    }
    self->dispatcher = dispatcher;
    self->owner = owner;
    self->config = config;
    if (ConfigMgr_GetValueIntegerElemDef(config, BSS_A2DP, key_MaxSinkConnections, 0, 0, 4, 0,
                                         &self->max_sinks) != 0) {
        CDispatcher_SendError2Router(owner, msg_config_failed);
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (ConfigMgr_GetValueIntegerElemDef(config, BSS_A2DP, key_MaxSourceConnections, 0, 0, 4, 0,
                                         &self->max_sources) != 0) {
        CDispatcher_SendError2Router(owner, msg_config_failed);
        internStarRec_PAL_free(self);
        *out = 0;
        ret = 1;
        goto done;
    }
    if (self->max_sinks + self->max_sources <= 0) {
        *out = self;
        goto done;
    }
    io = _io_open(path_a2dpconf, config);
    if (io == 0)
        a2dp_SendError(self, msg_io_open_failed);
    else
        _io_close(io);
    self->stream_count = self->max_sinks + self->max_sources;
    self->instance = internStarRec_PAL_calloc(1, sizeof(struct a2dp_stream));
    if (self->instance == 0) {
        CDispatcher_SendError2Router(owner, msg_calloc_instance_failed);
        internStarRec_PAL_free(self);
        self = 0;
        *out = self;
        ret = 1;
        goto done;
    }
    self->instance->owner = (void **)self;
    self->instance->pending = 0;
    self->instance->id = 0;
    if (StarRec_LL_init(&self->instance->pending) != 0) {
        ret = 1;
        goto done;
    }
    self->streams = internStarRec_PAL_calloc(self->stream_count, sizeof(struct a2dp_stream));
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
        if (StarRec_LL_init(&self->streams[i].pending) != 0) {
            ret = 1;
            break;
        }
    }
    if (ret) {
        for (i = 0; i < self->stream_count; i++) {
            StarRec_LL_deInit(&self->streams[i].pending);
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
        }
        internStarRec_PAL_free(self->streams);
        self->streams = 0;
        internStarRec_PAL_free(self);
        ret = 1;
        goto done;
    }
    *out = self;
done:
    return ret;
}
