/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct avrcp_stream {
    void **owner;
    int id;
    int active;
    void *io;
    char *dest;
    char *dest2;
    void *pending;
    int connected;
};

struct avrcp {
    void *owner;
    void *config;
    void **dispatcher;
    int stream_count;
    int max_controllers;
    int max_targets;
    struct avrcp_stream *streams;
};

struct avrcp_req {
    int pad[3];
    char **addr;
};

struct avrcp_io_config {
    void (*callback)(void *event);
    int target;
    struct avrcp_stream *stream;
};

extern const char msg_no_free_instance[] __asm__("s_083802b0");
extern const char msg_calloc_failed[] __asm__("s_083802e8");
extern const char path_avrcpdev[] __asm__("s_08380324");
extern const char msg_io_open_failed[] __asm__("s_08380338");

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void avrcp_SendError(struct avrcp *self, const char *msg) __asm__("FUN_081cd2fc");
void *_io_open(const char *path, struct avrcp_io_config *config) __asm__("FUN_081d8018");
void avrcp_ioCallback(void *event) __asm__("FUN_081cfb24");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);

struct avrcp_stream *openAvrcpDevice(struct avrcp *self, struct avrcp_req *req, int target) __asm__("FUN_081cd72c");

struct avrcp_stream *openAvrcpDevice(struct avrcp *self, struct avrcp_req *req, int target)
{
    int i;
    struct avrcp_stream *s = 0;
    char *addr;
    unsigned int len;
    struct avrcp_io_config config;

    for (i = 0; i < self->stream_count && self->streams[i].active == 1; i++)
        ;
    a2dp_dbg_conn("avrcpopen", i, i >= self->stream_count, self->stream_count);
    if (i >= self->stream_count) {
        CDispatcher_SendInfo2Router(self->owner, msg_no_free_instance);
        goto out;
    }
    s = &self->streams[i];
    addr = *req->addr;
    len = StarRec_PAL_strlen(addr);
    s->dest = internStarRec_PAL_calloc(len + 1, 1);
    if (s->dest == 0) {
        avrcp_SendError(self, msg_calloc_failed);
        s = 0;
    } else {
        StarRec_PAL_strncpy(s->dest, addr, len);
        config.callback = avrcp_ioCallback;
        config.stream = s;
        config.target = target;
        s->io = _io_open(path_avrcpdev, &config);
        if (s->io == 0) {
            avrcp_SendError(self, msg_io_open_failed);
            internStarRec_PAL_free(s->dest);
            s->dest = 0;
            s = 0;
        } else
            s->active = 1;
    }
out:
    return s;
}
