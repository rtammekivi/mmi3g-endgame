/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    int f4;
    int f8;
    void *gcfMsgMgr;
    int f10;
    void *eventMgr;
    char pad18[0xf0 - 0x18];
    int playStatus;
    int f0f4;
    int connected;
    char padfc[0x108 - 0xfc];
    int handle;
    char device[0x80];
    char pad18c[0x20c - 0x18c];
    int codecType;
    int output;
};

struct ConnectionState_evt {
    void *owner;
    int state;
    char *deviceName;
    int output;
    int codecType;
    int rcHandle;
};

struct MediaState_evt {
    void *owner;
    int state;
    char *deviceName;
};

struct Command_evt {
    int owner;
    int command;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int MediaPlayer_ConnectionStateString(int v, const char **out) __asm__("FUN_081fd200");
int MediaPlayer_GetOutputTypeString(int v, const char **out) __asm__("FUN_081fd304");
int MediaPlayer_MediaPlayerStateString(int v, const char **out) __asm__("FUN_081fd1ac");
int MediaPlayer_MediaPlayerCommandString(int v, const char **out) __asm__("FUN_081fd1e4");
int sMediaPlayer_MediaConnectionState_eventDataComposeFunc(void *gcf, struct ConnectionState_evt *evt) __asm__("FUN_0822f2e8");
int sMediaPlayer_MediaMediaState_eventDataComposeFunc(void *gcf, struct MediaState_evt *evt) __asm__("FUN_0822f454");
int sMediaPlayer_MediaCommand_eventDataComposeFunc(void *gcf, struct Command_evt *evt) __asm__("FUN_0822f520");
int sMediaPlayer_SendConnectionState(struct MediaPlayer *mp) __asm__("FUN_0822f284");
int sMediaPlayer_SendMediaState(struct MediaPlayer *mp) __asm__("FUN_0822f404");
int sMediaPlayer_SendCommand_Event(struct MediaPlayer *mp, int command) __asm__("FUN_0822f4dc");

extern const char str_connectionState[] __asm__("s_08399474");
extern const char msg_connStateStrFailed[] __asm__("s_08399494");
extern const char id_connection_state[] __asm__("s_083994fc");
extern const char id_device_name[] __asm__("s_08399510");
extern const char msg_deviceNameFailed[] __asm__("s_0839951c");
extern const char id_codecType[] __asm__("s_08399584");
extern const char msg_codecTypeFailed[] __asm__("s_08399590");
extern const char msg_outputStrFailed[] __asm__("s_083995f8");
extern const char id_output[] __asm__("s_0839965c");
extern const char msg_identFailed[] __asm__("s_08399664");
extern const char id_rc_handle[] __asm__("s_083996d0");
extern const char msg_rcHandleFailed[] __asm__("s_083996dc");
extern const char str_mediaState[] __asm__("s_08399740");
extern const char msg_mediaStateStrFailed[] __asm__("s_0839975c");
extern const char id_media_state[] __asm__("s_083997c0");
extern const char msg_mediaStateFailed[] __asm__("s_083997cc");
extern const char str_command[] __asm__("s_08399830");
extern const char msg_commandStrFailed[] __asm__("s_08399844");
extern const char id_command[] __asm__("s_083998a8");
extern const char msg_commandFailed[] __asm__("s_083998b0");

int sMediaPlayer_SendConnectionState(struct MediaPlayer *mp)
{
    int ret = 0;
    struct ConnectionState_evt evt;
    int output;
    int codecType;

    if (mp == 0)
        ret = 1;
    else {
        evt.owner = (int)mp->owner;
        evt.state = mp->connected;
        evt.deviceName = mp->device;
        output = mp->output;
        codecType = mp->codecType;
        evt.output = output;
        evt.codecType = codecType;
        evt.rcHandle = mp->handle;
        if (EventMgr_Send(mp->eventMgr, str_connectionState, &evt,
                          sMediaPlayer_MediaConnectionState_eventDataComposeFunc) != 0)
            ret = 1;
    }
    return ret;
}

int sMediaPlayer_MediaConnectionState_eventDataComposeFunc(void *gcf, struct ConnectionState_evt *evt)
{
    int ret = 1;
    const char *state = 0;
    const char *output = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (evt->owner != 0) {
        if (MediaPlayer_ConnectionStateString(evt->state, &state) == 1)
            CDispatcher_SendError2Router(evt->owner, msg_connStateStrFailed);
        else if (GCFStruct_AppendIdentFV(gcf, id_connection_state, state) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_identFailed);
        else if (GCFStruct_AppendStringFV(gcf, id_device_name, evt->deviceName) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_deviceNameFailed);
        else if (GCFStruct_AppendIntFV(gcf, id_codecType, evt->codecType) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_codecTypeFailed);
        else if (MediaPlayer_GetOutputTypeString(evt->output, &output) == 1)
            CDispatcher_SendError2Router(evt->owner, msg_outputStrFailed);
        else if (GCFStruct_AppendIdentFV(gcf, id_output, output) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_identFailed);
        else if (GCFStruct_AppendIntFV(gcf, id_rc_handle, evt->rcHandle) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_rcHandleFailed);
        else
            ret = 0;
    }
    return ret;
}

int sMediaPlayer_SendMediaState(struct MediaPlayer *mp)
{
    int ret = 0;
    struct MediaState_evt evt;

    if (mp == 0)
        ret = 1;
    else {
        evt.owner = (int)mp->owner;
        evt.state = mp->playStatus;
        evt.deviceName = mp->device;
        if (EventMgr_Send(mp->eventMgr, str_mediaState, &evt,
                          sMediaPlayer_MediaMediaState_eventDataComposeFunc) != 0)
            ret = 1;
    }
    return ret;
}

int sMediaPlayer_MediaMediaState_eventDataComposeFunc(void *gcf, struct MediaState_evt *evt)
{
    int ret = 1;
    const char *state = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (evt->owner != 0) {
        if (MediaPlayer_MediaPlayerStateString(evt->state, &state) == 1)
            CDispatcher_SendError2Router(evt->owner, msg_mediaStateStrFailed);
        else if (GCFStruct_AppendIdentFV(gcf, id_media_state, state) != 0)
            CDispatcher_SendError2Router(evt->owner, msg_mediaStateFailed);
        else
            ret = 0;
    }
    return ret;
}

int sMediaPlayer_SendCommand_Event(struct MediaPlayer *mp, int command)
{
    int ret = 0;
    struct Command_evt evt;

    if (mp == 0)
        ret = 1;
    else {
        evt.command = command;
        evt.owner = (int)mp->owner;
        if (EventMgr_Send(mp->eventMgr, str_command, &evt,
                          sMediaPlayer_MediaCommand_eventDataComposeFunc) != 0)
            ret = 1;
    }
    return ret;
}

int sMediaPlayer_MediaCommand_eventDataComposeFunc(void *gcf, struct Command_evt *evt)
{
    int ret = 1;
    const char *command = 0;

    if (gcf == 0)
        ret = 2;
    else if (evt == 0)
        ret = 2;
    else if (evt->owner != 0) {
        if (MediaPlayer_MediaPlayerCommandString(evt->command, &command) == 1)
            CDispatcher_SendError2Router((void *)evt->owner, msg_commandStrFailed);
        else if (GCFStruct_AppendIdentFV(gcf, id_command, command) != 0)
            CDispatcher_SendError2Router((void *)evt->owner, msg_commandFailed);
        else
            ret = 0;
    }
    return ret;
}
