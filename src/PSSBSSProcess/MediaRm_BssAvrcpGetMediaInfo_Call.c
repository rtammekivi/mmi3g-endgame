/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm_mediaInfo {
    char pad0[0xc];
    char *title;
    char *artist;
    char *album;
    char *genre;
    int trackNumber;
    int numTracks;
    int duration;
    char pad28[0x2c - 0x28];
    int valid;
    int handle;
};

struct MediaRm {
    void *owner;
    int f4;
    void *sysCallMgr;
    char padc[0x18 - 0xc];
    char router[0x23c - 0x18];
    struct MediaRm_mediaInfo info;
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

struct GCFStruct {
    char pad0[0x18];
    void *fields;
};

struct GCFNode {
    struct GCFNode *next;
    char pad4[0x14 - 4];
    char *value;
};

struct SysCallResp {
    char data[0x18];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_InitSysCallRespData(struct SysCallResp *r, void *router, const char *name, void *req,
                                   void *composeFunc, void *resp, void *decompFunc) __asm__("FUN_08047fac");
int SysCallMgr_Send(void *mgr, struct SysCallResp *r, int timeout) __asm__("FUN_0804894c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GCFNode **node) __asm__("FUN_08047660");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int MediaRm_GetBssAvrcpResultID(const char *s, int *out) __asm__("FUN_08231114");
int MediaRm_GetBssAvrcpMediaAttrID(const char *s, unsigned int *out) __asm__("FUN_0823114c");
int MediaRm_BssAvrcpGetMediaInfo_Call(struct MediaRm *m) __asm__("FUN_08230664");
int sMediaRm_BssAvrcpGetMediaInfo_callDataCompFunc(void *gcf, struct GetMediaInfo_req *req) __asm__("FUN_082307b0");
int sMediaRm_BssAvrcpGetMediaInfo_respDataDecompFunc(void *gcf, struct GetMediaInfo_resp *resp) __asm__("FUN_08230924");

extern const char str_getMediaInfo[] __asm__("s_0839a730");
extern const char msg_initFailed[] __asm__("s_0839a748");
extern const char msg_callFailed[] __asm__("s_0839a7a4");
extern const char msg_timeout[] __asm__("s_0839a7f4");
extern const char msg_sendFailed[] __asm__("s_0839a848");
extern const char msg_composeBadGcf[] __asm__("s_0839a898");
extern const char id_handle[] __asm__("s_0839a8f0");
extern const char msg_handleFailed[] __asm__("s_0839a8f8");
extern const char id_mediaAttribIdList[] __asm__("s_0839a950");
extern const char msg_initListFailed[] __asm__("s_0839a964");
extern const char id_attrTitle[] __asm__("s_0839a9c4");
extern const char msg_attrTitleFailed[] __asm__("s_0839a9e0");
extern const char id_attrArtist[] __asm__("s_0839aa54");
extern const char msg_attrArtistFailed[] __asm__("s_0839aa70");
extern const char id_attrAlbum[] __asm__("s_0839aae4");
extern const char msg_attrAlbumFailed[] __asm__("s_0839ab00");
extern const char id_attrTrack[] __asm__("s_0839ab74");
extern const char msg_attrTrackFailed[] __asm__("s_0839ab90");
extern const char id_attrNumTracks[] __asm__("s_0839ac04");
extern const char msg_attrNumTracksFailed[] __asm__("s_0839ac24");
extern const char id_attrGenre[] __asm__("s_0839ac9c");
extern const char msg_attrGenreFailed[] __asm__("s_0839acb8");
extern const char id_attrDuration[] __asm__("s_0839ad2c");
extern const char msg_attrDurationFailed[] __asm__("s_0839ad4c");
extern const char msg_appendFailed[] __asm__("s_0839adc4");
extern const char id_result[] __asm__("s_0839a2a8");
extern const char msg_decompBadGcf[] __asm__("s_0839ae14");
extern const char msg_resultFailed[] __asm__("s_0839ae6c");
extern const char msg_resultIdFailed[] __asm__("s_0839aed8");
extern const char msg_attribListFailed[] __asm__("s_0839af40");
extern const char id_mediaValueList[] __asm__("s_0839afb8");
extern const char msg_valueListFailed[] __asm__("s_0839afc8");
extern const char msg_attrIdFailed[] __asm__("s_0839b03c");
extern const char msg_mallocFailed[] __asm__("s_0839b0a8");
extern const char msg_illegalAttr[] __asm__("s_0839b0ec");

int MediaRm_BssAvrcpGetMediaInfo_Call(struct MediaRm *m)
{
    int ret = 0;
    int failed = 0;
    struct GetMediaInfo_resp resp;
    struct SysCallResp sc = {0};
    struct GetMediaInfo_req req;
    struct MediaRm_mediaInfo *info;

    if (m != 0) {
        info = &m->info;
        req.owner = m->owner;
        req.handle = info->handle;
        if (info->title != 0) {
            internStarRec_PAL_free(info->title);
            info->title = 0;
        }
        if (info->artist != 0) {
            internStarRec_PAL_free(info->artist);
            info->artist = 0;
        }
        if (info->album != 0) {
            internStarRec_PAL_free(info->album);
            info->album = 0;
        }
        if (info->genre != 0) {
            internStarRec_PAL_free(info->genre);
            info->genre = 0;
        }
        resp.owner = m->owner;
        resp.result = 1;
        ret = SysCallMgr_InitSysCallRespData(&sc, m->router, str_getMediaInfo, &req,
                                             sMediaRm_BssAvrcpGetMediaInfo_callDataCompFunc, &resp,
                                             sMediaRm_BssAvrcpGetMediaInfo_respDataDecompFunc);
        if (ret != 0)
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        else {
            ret = SysCallMgr_Send(m->sysCallMgr, &sc, 60);
            switch (ret) {
            case 0:
                if (resp.result != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                } else {
                    info->title = resp.title;
                    info->artist = resp.artist;
                    info->album = resp.album;
                    info->genre = resp.genre;
                    info->trackNumber = resp.trackNumber;
                    info->numTracks = resp.numTracks;
                    info->duration = resp.duration;
                    info->valid = 1;
                }
                break;
            case 4:
                CDispatcher_SendError2Router(m->owner, msg_timeout);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    if (ret != 0)
        failed = 1;
    return failed;
}

int sMediaRm_BssAvrcpGetMediaInfo_callDataCompFunc(void *gcf, struct GetMediaInfo_req *req)
{
    int ret = 0;
    void *list = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    } else if (GCFStruct_InitListFV(&list, id_mediaAttribIdList) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_initListFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrTitle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrTitleFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrArtist) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrArtistFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrAlbum) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrAlbumFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrTrack) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrTrackFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrNumTracks) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrNumTracksFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrGenre) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrGenreFailed);
    }
    if (GCFStruct_AppendIdentListFV(list, id_attrDuration) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_attrDurationFailed);
    } else if (GCFStruct_AppendFV(gcf, list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_appendFailed);
    }
    return ret;
}

int sMediaRm_BssAvrcpGetMediaInfo_respDataDecompFunc(void *gcf, struct GetMediaInfo_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    struct GCFNode *ids = 0;
    struct GCFNode *values = 0;
    unsigned int attr = 0;
    char *value;
    char *s;

    if (resp == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (MediaRm_GetBssAvrcpResultID(ident, &resp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    } else if (GCFStruct_GetNextFV4Name(((struct GCFStruct *)gcf)->fields, id_mediaAttribIdList, &ids) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_attribListFailed);
    } else if (GCFStruct_GetNextFV4Name(((struct GCFStruct *)gcf)->fields, id_mediaValueList, &values) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_valueListFailed);
    } else {
        struct GCFNode *id = (struct GCFNode *)ids->value;
        struct GCFNode *val = (struct GCFNode *)values->value;

        while (id != 0 && val != 0) {
            value = val->value;
            if (MediaRm_GetBssAvrcpMediaAttrID(id->value, &attr) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(resp->owner, msg_attrIdFailed);
            } else
                switch (attr) {
                case 0:
                    resp->title = s = internStarRec_PAL_malloc(StarRec_PAL_strlen(value) + 1);
                    if (s == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(resp->owner, msg_mallocFailed);
                    } else
                        StarRec_PAL_strcpy(s, value);
                    break;
                case 1:
                    resp->artist = s = internStarRec_PAL_malloc(StarRec_PAL_strlen(value) + 1);
                    if (s == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(resp->owner, msg_mallocFailed);
                    } else
                        StarRec_PAL_strcpy(s, value);
                    break;
                case 2:
                    resp->album = s = internStarRec_PAL_malloc(StarRec_PAL_strlen(value) + 1);
                    if (s == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(resp->owner, msg_mallocFailed);
                    } else
                        StarRec_PAL_strcpy(s, value);
                    break;
                case 5:
                    resp->genre = s = internStarRec_PAL_malloc(StarRec_PAL_strlen(value) + 1);
                    if (s == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(resp->owner, msg_mallocFailed);
                    } else
                        StarRec_PAL_strcpy(s, value);
                    break;
                case 3:
                    resp->trackNumber = StarRec_PAL_atoi32(value);
                    break;
                case 4:
                    resp->numTracks = StarRec_PAL_atoi32(value);
                    break;
                case 6:
                    resp->duration = StarRec_PAL_atoi32(value);
                    break;
                default:
                    ret = 1;
                    CDispatcher_SendError2Router(resp->owner, msg_illegalAttr);
                }
            id = id->next;
            val = val->next;
        }
    }
    return ret;
}
