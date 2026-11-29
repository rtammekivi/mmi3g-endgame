/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    void **dispatcher;
    void *sysCallMgr;
    void *gcfMsgMgr;
    int f10;
    void *eventMgr;
    char name[0xf0 - 0x18];
    int playStatus;
    int f0f4;
    int connected;
    char padfc[0x104 - 0xfc];
    int streamHandle;
    int rcHandle;
    char device[0x80];
    char eventDest[0x80];
    int codecType;
    int output;
};

struct MediaPlayer_cb {
    const char *msg;
    const char *params;
    const char *results;
    int (*call)();
    void (*abrt)(void);
};

struct MediaPlayer_query {
    struct MediaPlayer *m;
    void *resp;
    int attr;
    int value;
};

struct GetMediaInfo_req {
    void *owner;
    int handle;
};

struct GetMediaInfo_resp {
    void *owner;
    int result;
    char *title;
    char *artist;
    char *album;
    char *genre;
    int trackNumber;
    int numTracks;
    int duration;
};

struct GetPlayerSetting_req {
    void *owner;
    int handle;
    int attr;
};

struct GetPlayerSetting_resp {
    void *owner;
    int result;
    int value;
};

struct SetPlayerSetting_req {
    void *owner;
    int handle;
    int attr;
    int value;
};

struct SetPlayerSetting_resp {
    void *owner;
    int result;
};

struct GCFStruct {
    char pad0[0x18];
    void *fields;
};

struct GCFNode {
    struct GCFNode *next;
    char pad4[0x14 - 4];
    void *value;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GCFNode **node) __asm__("FUN_08047660");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void *, int)) __asm__("FUN_080472a8");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

int MediaPlayer_Common_SysCallResp(struct MediaPlayer *m, void *resp, const char *name, const char *value) __asm__("FUN_081fd524");
int MediaPlayer_MediaPlayerStateString(int v, const char **out) __asm__("FUN_081fd1ac");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int sMediaRm_BssAvrcpGetMediaInfo_callDataCompFunc(void *gcf, struct GetMediaInfo_req *req) __asm__("FUN_082307b0");
int sMediaRm_BssAvrcpGetMediaInfo_respDataDecompFunc(void *gcf, struct GetMediaInfo_resp *resp) __asm__("FUN_08230924");
int sMediaRm_BssAvrcpGetPlayerSetting_callDataCompFunc(void *gcf, struct GetPlayerSetting_req *req) __asm__("FUN_08230bec");
int sMediaRm_BssAvrcpSetPlayerSetting_callDataCompFunc(void *gcf, struct SetPlayerSetting_req *req) __asm__("FUN_08230e60");
int sMediaRm_BssAvrcpSetPlayerSetting_respDataDecompFunc(void *gcf, struct SetPlayerSetting_resp *resp) __asm__("FUN_08230f6c");

int sMediaPlayer_Open_SysCallCB() __asm__("FUN_081fd5c0");
int sMediaPlayer_Update_SysCallCB() __asm__("FUN_081fd7f4");
int sMediaPlayer_Close_SysCallCB() __asm__("FUN_081fdb94");
int sMediaPlayer_SetEventDest_SysCallCB() __asm__("FUN_081fdef8");
int sMediaPlayer_SendCommand_SysCallCB() __asm__("FUN_081fda28");
void sMediaPlayer_Common_AbortCB(void) __asm__("FUN_081fde80");
int sMCtrl_SysCallMediaCtrlCallback() __asm__("FUN_081fbd64");
int sMCtrl_SysCallGetMediaPlayersCallback() __asm__("FUN_081fbc60");
int sMCtrl_SysCallSendDataCallback() __asm__("FUN_081fc16c");
int sMCtrl_SysCallSetEventDestinationCallback() __asm__("FUN_081fc96c");
void sMCtrl_AbortSysCallCommonCallback(void) __asm__("FUN_081fcb38");

extern const char str_open[] __asm__("s_0838b770");
extern const char sig_open[] __asm__("s_0838b778");
extern const char sig_result[] __asm__("s_0838b7a8");
extern const char str_update[] __asm__("s_0838b858");
extern const char str_close[] __asm__("s_0838b860");
extern const char str_empty[] __asm__("s_0838b868");
extern const char str_setEventDestination[] __asm__("s_0838b86c");
extern const char sig_destination[] __asm__("s_0838b884");
extern const char str_sendCommand[] __asm__("s_0838b89c");
extern const char sig_mediaCommand[] __asm__("s_0838b8ac");
extern const char str_mediaCtrl[] __asm__("s_083887b8");
extern const char str_mctrlEmpty[] __asm__("s_083887c4");
extern const char str_getMediaPlayers[] __asm__("s_083887c8");
extern const char sig_mediaPlayers[] __asm__("s_083887e4");
extern const char str_sendData[] __asm__("s_0838889c");
extern const char sig_data[] __asm__("s_083888b0");
extern const char sig_error[] __asm__("s_083888c8");
extern const char str_mctrlSetEventDestination[] __asm__("s_08388918");
extern const char sig_mctrlDestination[] __asm__("s_08388938");
extern const char sig_mctrlResult[] __asm__("s_08388950");
extern const char id_result[] __asm__("s_0838c17c");
extern const char str_getMediaInfo[] __asm__("s_0839a730");
extern const char str_getPlayerSettingValues[] __asm__("s_0839b134");
extern const char str_setPlayerSettingValues[] __asm__("s_0839b674");
extern const char id_playerValueIdList[] __asm__("s_0839b5e4");

static const char res_ok[] = "MEDIA_RESULT_OK";
static const char res_notSupported[] = "MEDIA_RESULT_NOT_SUPPORTED";
static const char res_notOpen[] = "MEDIA_RESULT_NOT_OPEN";
static const char res_parameterError[] = "MEDIA_RESULT_PARAMETER_ERROR";
static const char res_systemError[] = "MEDIA_RESULT_SYSTEM_ERROR";
static const char res_timeout[] = "MEDIA_RESULT_TIMEOUT";
static const char res_aborted[] = "MEDIA_RESULT_ABORTED";

static int query_begin(struct MediaPlayer *m, int *call, void **resp)
{
    if (m == 0)
        return 1;
    if (call == 0 || *call != 1) {
        CDispatcher_SendError2Router(m->owner, "MediaPlayer query call, invalid call message.");
        return 1;
    }
    if (GCFStruct_CreateRespHeader(call, resp) != 0) {
        CDispatcher_SendError2Router(m->owner, "MediaPlayer query call, function call GCFStruct_CreateRespHeader() failed.");
        return 1;
    }
    return 0;
}

static int query_reply(struct MediaPlayer *m, void *resp, const char *result)
{
    if (MediaPlayer_Common_SysCallResp(m, resp, id_result, result) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(m->owner, "MediaPlayer query call, function call MediaPlayer_Common_SysCallResp() failed.");
        return 1;
    }
    return 0;
}

static int query_defer(struct MediaPlayer *m, int *call, void *resp, int attr, int value, void (*done)(void *, int))
{
    struct MediaPlayer_query *q = internStarRec_PAL_malloc(sizeof(*q));

    if (q != 0) {
        q->m = m;
        q->resp = resp;
        q->attr = attr;
        q->value = value;
        if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], q, done) == 0)
            return 0;
        internStarRec_PAL_free(q);
    }
    CDispatcher_SendError2Router(m->owner, "MediaPlayer query call, system call could not be queued.");
    query_reply(m, resp, res_systemError);
    return 1;
}

static void query_end(struct MediaPlayer_query *q, int status, const char *result)
{
    if (q->m != 0 && q->resp != 0) {
        if (status == 2)
            result = res_aborted;
        if (status == 1 || status == 2) {
            if (MediaPlayer_Common_SysCallResp(q->m, q->resp, id_result, result) == 0)
                q->resp = 0;
            else
                CDispatcher_SendError2Router(q->m->owner, "MediaPlayer query call, function call MediaPlayer_Common_SysCallResp() failed.");
        }
    }
    if (q->resp != 0)
        GCFStruct_FreeGCFStruct(q->resp);
    internStarRec_PAL_free(q);
}

static const char *query_callResult(int ret, int bssResult)
{
    if (ret == 4)
        return res_timeout;
    if (bssResult != 0)
        return res_notSupported;
    if (ret != 0)
        return res_systemError;
    return res_ok;
}

int sMediaPlayer_GetConnectionState_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;
    const char *state = "CONNECTION_STATE_DISCONNECTED";

    if (query_begin(m, call, &resp) != 0)
        return 1;
    if (m->connected == 1) {
        if (m->rcHandle == -1)
            state = "CONNECTION_STATE_CONNECTED_STREAM";
        else if (m->streamHandle == -1)
            state = "CONNECTION_STATE_CONNECTED_CTRL";
        else
            state = "CONNECTION_STATE_CONNECTED_STREAM_CTRL";
    }
    GCFStruct_AppendIdentFV(resp, "connection_state", state);
    return query_reply(m, resp, res_ok);
}

int sMediaPlayer_GetMediaState_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;
    const char *state = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    if (MediaPlayer_MediaPlayerStateString(m->playStatus, &state) == 1 || state == 0)
        state = "MEDIA_STATE_UNKNOWN";
    GCFStruct_AppendIdentFV(resp, "media_state", state);
    return query_reply(m, resp, res_ok);
}

int sMediaPlayer_GetRole_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    GCFStruct_AppendIdentFV(resp, "role", m->connected == 1 ? "MEDIA_ROLE_PLAYER" : "MEDIA_ROLE_UNKNOWN");
    return query_reply(m, resp, res_ok);
}

int sMediaPlayer_GetDeviceInfo_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    GCFStruct_AppendStringFV(resp, "address", str_empty);
    GCFStruct_AppendStringFV(resp, "name", m->device);
    GCFStruct_AppendIntFV(resp, "version", 0x103);
    return query_reply(m, resp, m->connected == 1 ? res_ok : res_notOpen);
}

int sMediaPlayer_NotSupported_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    return query_reply(m, resp, res_notSupported);
}

static void sMediaPlayer_GetItemAttributes_Done(void *arg, int status)
{
    struct MediaPlayer_query *q = arg;
    struct MediaPlayer *m;
    const char *result = res_notOpen;
    struct GetMediaInfo_req req;
    struct GetMediaInfo_resp info;
    struct SysCallResp sc;
    char track[16];
    char total[16];
    char duration[16];
    int ret;

    if (q == 0)
        return;
    m = q->m;
    StarRec_PAL_memset(&info, 0, sizeof(info));
    track[0] = 0;
    total[0] = 0;
    duration[0] = 0;
    if (m != 0 && q->resp != 0 && status == 1) {
        if (m->connected == 1 && m->rcHandle != -1) {
            StarRec_PAL_memset(&sc, 0, sizeof(sc));
            req.owner = m->owner;
            req.handle = m->rcHandle;
            info.owner = m->owner;
            info.result = 1;
            ret = SysCallMgr_InitSysCallRespData(&sc, m->name, str_getMediaInfo, &req,
                                                 sMediaRm_BssAvrcpGetMediaInfo_callDataCompFunc, &info,
                                                 sMediaRm_BssAvrcpGetMediaInfo_respDataDecompFunc);
            if (ret == 0)
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            result = query_callResult(ret, info.result);
            if (result == res_ok) {
                StarRec_PAL_sprintf(track, "%d", info.trackNumber);
                StarRec_PAL_sprintf(total, "%d", info.numTracks);
                StarRec_PAL_sprintf(duration, "%d", info.duration);
            }
        }
        GCFStruct_AppendStringFV(q->resp, "title", info.title != 0 ? info.title : str_empty);
        GCFStruct_AppendStringFV(q->resp, "artist", info.artist != 0 ? info.artist : str_empty);
        GCFStruct_AppendStringFV(q->resp, "album", info.album != 0 ? info.album : str_empty);
        GCFStruct_AppendStringFV(q->resp, "track_number", track);
        GCFStruct_AppendStringFV(q->resp, "total_number", total);
        GCFStruct_AppendStringFV(q->resp, "duration", duration);
        GCFStruct_AppendStringFV(q->resp, "genre", info.genre != 0 ? info.genre : str_empty);
    }
    if (info.title != 0)
        internStarRec_PAL_free(info.title);
    if (info.artist != 0)
        internStarRec_PAL_free(info.artist);
    if (info.album != 0)
        internStarRec_PAL_free(info.album);
    if (info.genre != 0)
        internStarRec_PAL_free(info.genre);
    query_end(q, status, result);
}

int sMediaPlayer_GetItemAttributes_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    return query_defer(m, call, resp, 0, 0, sMediaPlayer_GetItemAttributes_Done);
}

static int sMediaPlayer_GetPlayerSetting_respDataDecompFunc(void *gcf, struct GetPlayerSetting_resp *resp)
{
    const char *ident = 0;
    struct GCFNode *list = 0;
    struct GCFNode *first;

    if (resp == 0 || gcf == 0)
        return 2;
    if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0)
        return 1;
    if (MediaRm_GetBssAvrcpResultID(ident, &resp->result) == 1)
        return 1;
    if (GCFStruct_GetNextFV4Name(((struct GCFStruct *)gcf)->fields, id_playerValueIdList, &list) != 0 || list == 0)
        return 1;
    first = list->value;
    if (first == 0)
        return 1;
    resp->value = (int)first->value;
    return 0;
}

static void sMediaPlayer_GetMediaPlayerSettings_Done(void *arg, int status)
{
    struct MediaPlayer_query *q = arg;
    struct MediaPlayer *m;
    const char *result = res_notOpen;
    struct GetPlayerSetting_req req;
    struct GetPlayerSetting_resp setting;
    struct SysCallResp sc;
    int ret;

    if (q == 0)
        return;
    m = q->m;
    setting.value = 0;
    if (m != 0 && q->resp != 0 && status == 1) {
        if (m->connected == 1 && m->rcHandle != -1) {
            StarRec_PAL_memset(&sc, 0, sizeof(sc));
            req.owner = m->owner;
            req.handle = m->rcHandle;
            req.attr = q->attr;
            setting.owner = m->owner;
            setting.result = 1;
            ret = SysCallMgr_InitSysCallRespData(&sc, m->name, str_getPlayerSettingValues, &req,
                                                 sMediaRm_BssAvrcpGetPlayerSetting_callDataCompFunc, &setting,
                                                 sMediaPlayer_GetPlayerSetting_respDataDecompFunc);
            if (ret == 0)
                ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            result = query_callResult(ret, setting.result);
            if (result != res_ok)
                setting.value = 0;
        }
        GCFStruct_AppendIntFV(q->resp, "value", setting.value);
    }
    query_end(q, status, result);
}

int sMediaPlayer_GetMediaPlayerSettings_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;
    int *attr = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    if (GCFStruct_GetInteger(call, "attrib", &attr) != 0 || attr == 0) {
        query_reply(m, resp, res_parameterError);
        return 1;
    }
    return query_defer(m, call, resp, *attr, 0, sMediaPlayer_GetMediaPlayerSettings_Done);
}

static void sMediaPlayer_SetMediaPlayerSettings_Done(void *arg, int status)
{
    struct MediaPlayer_query *q = arg;
    struct MediaPlayer *m;
    const char *result = res_notOpen;
    struct SetPlayerSetting_req req;
    struct SetPlayerSetting_resp setting;
    struct SysCallResp sc;
    int ret;

    if (q == 0)
        return;
    m = q->m;
    if (m != 0 && q->resp != 0 && status == 1 && m->connected == 1 && m->rcHandle != -1) {
        StarRec_PAL_memset(&sc, 0, sizeof(sc));
        req.owner = m->owner;
        req.handle = m->rcHandle;
        req.attr = q->attr;
        req.value = q->value;
        setting.owner = m->owner;
        setting.result = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->name, str_setPlayerSettingValues, &req,
                                             sMediaRm_BssAvrcpSetPlayerSetting_callDataCompFunc, &setting,
                                             sMediaRm_BssAvrcpSetPlayerSetting_respDataDecompFunc);
        if (ret == 0)
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
        result = query_callResult(ret, setting.result);
    }
    query_end(q, status, result);
}

int sMediaPlayer_SetMediaPlayerSettings_SysCallCB(struct MediaPlayer *m, int *call)
{
    void *resp = 0;
    int *attr = 0;
    int *value = 0;

    if (query_begin(m, call, &resp) != 0)
        return 1;
    if (GCFStruct_GetInteger(call, "attrib", &attr) != 0 || attr == 0 ||
        GCFStruct_GetInteger(call, "value", &value) != 0 || value == 0) {
        query_reply(m, resp, res_parameterError);
        return 1;
    }
    return query_defer(m, call, resp, *attr, *value, sMediaPlayer_SetMediaPlayerSettings_Done);
}

#define RESULT_SET "result:[MEDIA_RESULT_TIMEOUT,MEDIA_RESULT_OK,MEDIA_RESULT_NOT_SUPPORTED,MEDIA_RESULT_NOT_ALLOWED," \
                   "MEDIA_RESULT_PARAMETER_ERROR,MEDIA_RESULT_SYSTEM_ERROR,MEDIA_RESULT_ABORTED,MEDIA_RESULT_NOT_OPEN]"

const struct MediaPlayer_cb MediaPlayer_callbacksExt[] = {
    { str_open, sig_open, sig_result, sMediaPlayer_Open_SysCallCB, sMediaPlayer_Common_AbortCB },
    { str_update, sig_open, sig_result, sMediaPlayer_Update_SysCallCB, sMediaPlayer_Common_AbortCB },
    { str_close, str_empty, sig_result, sMediaPlayer_Close_SysCallCB, sMediaPlayer_Common_AbortCB },
    { str_setEventDestination, sig_destination, sig_result, sMediaPlayer_SetEventDest_SysCallCB,
      sMediaPlayer_Common_AbortCB },
    { str_sendCommand, sig_mediaCommand, sig_result, sMediaPlayer_SendCommand_SysCallCB,
      sMediaPlayer_Common_AbortCB },
    { "_GetConnectionState", str_empty,
      RESULT_SET ", connection_state:[CONNECTION_STATE_DISCONNECTED,CONNECTION_STATE_CONNECTED_STREAM_CTRL,"
      "CONNECTION_STATE_CONNECTED_STREAM,CONNECTION_STATE_CONNECTED_CTRL]",
      sMediaPlayer_GetConnectionState_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetMediaState", str_empty,
      RESULT_SET ", media_state:[MEDIA_STATE_UNKNOWN,MEDIA_STATE_PLAYING,MEDIA_STATE_PAUSED,MEDIA_STATE_STOPPED,"
      "MEDIA_STATE_SEEKING]",
      sMediaPlayer_GetMediaState_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetRole", str_empty, RESULT_SET ", role:[MEDIA_ROLE_UNKNOWN,MEDIA_ROLE_PLAYER,MEDIA_ROLE_HEADPHONE]",
      sMediaPlayer_GetRole_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetDeviceInfo", str_empty, RESULT_SET ", address:STRING, name:STRING, version:INT",
      sMediaPlayer_GetDeviceInfo_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetItemAttributes",
      "uid:STRING, uid_counter:INT, scope:[MEDIA_SCOPE_FILESYSTEM,MEDIA_SCOPE_NOWPLAYING,MEDIA_SCOPE_PLAYERLIST,"
      "MEDIA_SCOPE_SEARCH]",
      RESULT_SET ", title:STRING, artist:STRING, album:STRING, total_number:STRING, track_number:STRING, "
      "duration:STRING, genre:STRING",
      sMediaPlayer_GetItemAttributes_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetMediaPlayerSettings", "attrib:INT", RESULT_SET ", value:INT",
      sMediaPlayer_GetMediaPlayerSettings_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_SetMediaPlayerSettings", "attrib:INT, value:INT", RESULT_SET,
      sMediaPlayer_SetMediaPlayerSettings_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetStreamInfo", str_empty, RESULT_SET, sMediaPlayer_NotSupported_SysCallCB, sMediaPlayer_Common_AbortCB },
    { "_GetStreamChannelInfo", str_empty, RESULT_SET, sMediaPlayer_NotSupported_SysCallCB,
      sMediaPlayer_Common_AbortCB },
    { 0, 0, 0, 0, 0 },
};

const struct MediaPlayer_cb MCtrl_callbacksExt[] = {
    { str_mediaCtrl, str_mctrlEmpty, str_mctrlEmpty, sMCtrl_SysCallMediaCtrlCallback,
      sMCtrl_AbortSysCallCommonCallback },
    { str_getMediaPlayers, str_mctrlEmpty, sig_mediaPlayers, sMCtrl_SysCallGetMediaPlayersCallback,
      sMCtrl_AbortSysCallCommonCallback },
    { str_sendData, sig_data, sig_error, sMCtrl_SysCallSendDataCallback, sMCtrl_AbortSysCallCommonCallback },
    { str_mctrlSetEventDestination, sig_mctrlDestination, sig_mctrlResult,
      sMCtrl_SysCallSetEventDestinationCallback, sMCtrl_AbortSysCallCommonCallback },
    { "MediaCtrl_GetMediaInstances", str_mctrlEmpty, sig_mediaPlayers, sMCtrl_SysCallGetMediaPlayersCallback,
      sMCtrl_AbortSysCallCommonCallback },
    { 0, 0, 0, 0, 0 },
};
