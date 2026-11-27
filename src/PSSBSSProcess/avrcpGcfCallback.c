/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

struct avrcp_iostream {
    struct avrcp *self;
    int id;
    int active;
    void *io;
    char *src;
    char *dest;
    void *pending;
    int connected;
};

struct avrcp_ioitem {
    unsigned int id;
    unsigned short charset;
    unsigned short len;
    char *text;
};

struct avrcp_iopair {
    int id;
    int value;
};

struct avrcp_ioev {
    unsigned char type;
    unsigned char status;
    unsigned char reason;
    char pad3;
    int key;
    union {
        int v[3];
        int flags[8];
        struct {
            unsigned int n;
            int *ids;
        } ids;
        struct {
            unsigned int n;
            struct avrcp_iopair *list;
        } pairs;
        struct {
            unsigned char n;
            struct avrcp_ioitem *list;
        } texts;
        struct {
            unsigned char n;
            struct avrcp_ioitem elem[7];
        } elems;
    } u;
};

extern const char str_empty[] __asm__("d_08382977+1");
extern const char str_key[] __asm__("d_083816fb+1");
extern const char str_result[] __asm__("s_0838020c");
extern const char str_handle[] __asm__("s_08380398");
extern const char str_reason[] __asm__("s_08380478");
extern const char str_charSetList[] __asm__("s_08380738");
extern const char str_batteryStatus[] __asm__("s_08380940");
extern const char str_playStatus[] __asm__("s_08380a9c");
extern const char str_mediaAttribIdList[] __asm__("s_08380b70");
extern const char str_playerAttribIdList[] __asm__("s_08380d8c");
extern const char str_playerValueIdList[] __asm__("s_08380dec");
extern const char str_eventIdList[] __asm__("s_08381564");
extern const char str_companyIdList[] __asm__("s_08381668");
extern const char str_action[] __asm__("s_08381730");
extern const char str_trackId[] __asm__("s_08381ff4");
extern const char str_position[] __asm__("s_08382088");
extern const char str_systemStatus[] __asm__("s_08382234");
extern const char str_mediaValueList[] __asm__("s_08382410");
extern const char str_songLength[] __asm__("s_08382760");
extern const char str_songPosition[] __asm__("s_083827a4");
extern const char str_playerValueTextList[] __asm__("s_08382828");
extern const char str_playerAttribTextList[] __asm__("s_08382924");

extern const char BSS_AVRCP_REASON_NOT_SUPPORTED_CODEC_ROLE[] __asm__("s_08381934");
extern const char BSS_AVRCP_REASON_NOT_REGISTERED[] __asm__("s_08381d5c");
extern const char BSS_AVRCP_REASON_IN_USE[] __asm__("s_08381d7c");
extern const char BSS_AVRCP_REASON_ALREADY_DEFINED[] __asm__("s_08381d94");
extern const char BSS_AVRCP_REASON_ADDRESS_ERROR[] __asm__("s_08381db8");
extern const char BSS_AVRCP_REASON_NO_INCOMING_CONNECTION[] __asm__("s_08381dd8");
extern const char BSS_AVRCP_REASON_UNSUPPORTED_ROLE[] __asm__("s_08381e00");
extern const char BSS_AVRCP_REASON_NOT_SUPPORTED_STATUS[] __asm__("s_08381e24");
extern const char BSS_AVRCP_REASON_UNSUPPORTED_KEY[] __asm__("s_08381e4c");
extern const char BSS_AVRCP_REASON_WRONG_STATE[] __asm__("s_08381e70");
extern const char BSS_AVRCP_REASON_UNKNOWN[] __asm__("s_08381e90");
extern const char BSS_AVRCP_APP_EVENT_KEY_INDICATION[] __asm__("s_08381ee0");
extern const char BSS_AVRCP_DISCONNECTED[] __asm__("s_08381f6c");
extern const char BSS_AVRCP_PLAY_STATUS_CHANGED[] __asm__("s_08381f84");
extern const char BSS_AVRCP_TRACK_CHANGED[] __asm__("s_08381fdc");
extern const char BSS_AVRCP_TRACK_REACHED_END[] __asm__("s_08382030");
extern const char BSS_AVRCP_TRACK_REACHED_START[] __asm__("s_0838204c");
extern const char BSS_AVRCP_PLAY_POS_CHANGED[] __asm__("s_0838206c");
extern const char BSS_AVRCP_BATT_STATUS_CHANGED[] __asm__("s_083820c8");
extern const char BSS_AVRCP_BATT_STATUS_NORMAL[] __asm__("s_083820e8");
extern const char BSS_AVRCP_BATT_STATUS_WARNING[] __asm__("s_08382108");
extern const char BSS_AVRCP_BATT_STATUS_CRITICAL[] __asm__("s_08382128");
extern const char BSS_AVRCP_BATT_STATUS_EXTERNAL[] __asm__("s_08382148");
extern const char BSS_AVRCP_BATT_STATUS_FULL_CHARGE[] __asm__("s_08382168");
extern const char BSS_AVRCP_SYSTEM_STATUS_CHANGED[] __asm__("s_083821c4");
extern const char BSS_AVRCP_SYS_POWER_OFF[] __asm__("s_083821e4");
extern const char BSS_AVRCP_SYS_POWER_ON[] __asm__("s_083821fc");
extern const char BSS_AVRCP_SYS_POWER_UNPLUGGED[] __asm__("s_08382214");
extern const char BSS_AVRCP_PLAYER_SETTING_CHANGED[] __asm__("s_0838227c");
extern const char BSS_AVRCP_MEDIA_ATTR_TITLE[] __asm__("s_08380c10");
extern const char BSS_AVRCP_MEDIA_ATTR_ARTIST[] __asm__("s_08380c2c");
extern const char BSS_AVRCP_MEDIA_ATTR_ALBUM[] __asm__("s_08380c48");
extern const char BSS_AVRCP_MEDIA_ATTR_TRACK[] __asm__("s_08380c64");
extern const char BSS_AVRCP_MEDIA_ATTR_NUM_TRACKS[] __asm__("s_08380c80");
extern const char BSS_AVRCP_MEDIA_ATTR_GENRE[] __asm__("s_08380ca0");
extern const char BSS_AVRCP_MEDIA_ATTR_DURATION[] __asm__("s_08380cbc");

extern const char msg_notOpened[] __asm__("s_08381cfc");
extern const char msg_result[] __asm__("s_08381d28");
extern const char msg_reason[] __asm__("s_08381eac");
extern const char msg_key[] __asm__("s_08381f04");
extern const char msg_action[] __asm__("s_08381f38");
extern const char msg_playStatus[] __asm__("s_08381fa4");
extern const char msg_trackId[] __asm__("s_08381ffc");
extern const char msg_position[] __asm__("s_08382094");
extern const char msg_batteryStatus[] __asm__("s_0838218c");
extern const char msg_systemStatus[] __asm__("s_08382244");
extern const char msg_handle[] __asm__("s_083822a0");
extern const char msg_initPlayerAttribIdList[] __asm__("s_083822d4");
extern const char msg_initPlayerValueIdList[] __asm__("s_08382310");
extern const char msg_attribId[] __asm__("s_08382348");
extern const char msg_valueId[] __asm__("s_0838237c");
extern const char msg_unknown[] __asm__("s_083823b0");
extern const char msg_initCharSetList[] __asm__("s_083823dc");
extern const char msg_initMediaValueList[] __asm__("s_08382420");
extern const char msg_mediaAttribIdList[] __asm__("s_08382458");
extern const char msg_charSetList[] __asm__("s_083824a0");
extern const char msg_mediaValueList[] __asm__("s_083824e0");
extern const char msg_initMediaAttribIdList[] __asm__("s_08382524");
extern const char msg_defMediaAttribIdList[] __asm__("s_0838255c");
extern const char msg_defCharSetList[] __asm__("s_083825ac");
extern const char msg_defMediaValueList[] __asm__("s_083825f4");
extern const char msg_companyIdList[] __asm__("s_08382640");
extern const char msg_initCompanyIdList[] __asm__("s_08382678");
extern const char msg_defIdentifier[] __asm__("s_083826ac");
extern const char msg_attribIdentifier[] __asm__("s_083826ec");
extern const char msg_initEventIdList[] __asm__("s_0838272c");
extern const char msg_songLength[] __asm__("s_0838276c");
extern const char msg_songPosition[] __asm__("s_083827b4");
extern const char msg_attribValue[] __asm__("s_083827ec");
extern const char msg_initPlayerValueTextList[] __asm__("s_0838283c");
extern const char msg_stringValue[] __asm__("s_08382878");
extern const char msg_charSetValue[] __asm__("s_083828b0");
extern const char msg_valueIdentifier[] __asm__("s_083828e8");
extern const char msg_initPlayerAttribTextList[] __asm__("s_0838293c");

int StarRec_LL_search(void *list, void *item, int key, int (*cmp)(int, int)) __asm__("FUN_08047fe4");
int StarRec_LL_remove(void *list, int key) __asm__("FUN_08046710");
int dun_differ(int a, int b) __asm__("FUN_081d0b04");
const char *avrcp_mediaStatusStr(unsigned int s) __asm__("FUN_081cfac0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");

void avrcpGcfCallback(struct avrcp_ioev *ev, struct avrcp_iostream *s) __asm__("FUN_081cfb24");

static __inline__ const char *avrcp_resultStr(unsigned char r)
{
    const char *p;

    switch (r) {
    case 0:
        p = BSS_AVRCP_OK;
        break;
    case 1:
        p = BSS_AVRCP_ERROR;
        break;
    default:
        p = BSS_AVRCP_ERROR;
        break;
    }
    return p;
}

static __inline__ const char *avrcp_reasonStr(unsigned char r)
{
    const char *p;

    switch (r) {
    case 0:
        p = BSS_AVRCP_REASON_ADDRESS_ERROR;
        break;
    case 1:
        p = BSS_AVRCP_REASON_ALREADY_DEFINED;
        break;
    case 2:
        p = BSS_AVRCP_REASON_DEFAULT;
        break;
    case 3:
        p = BSS_AVRCP_REASON_IN_USE;
        break;
    case 4:
        p = BSS_AVRCP_REASON_INVALID_HANDLE;
        break;
    case 5:
        p = BSS_AVRCP_REASON_NO_INCOMING_CONNECTION;
        break;
    case 6:
        p = BSS_AVRCP_REASON_NO_RESOURCES;
        break;
    case 7:
        p = BSS_AVRCP_REASON_NOT_REGISTERED;
        break;
    case 8:
        p = BSS_AVRCP_REASON_NOT_SUPPORTED_CODEC_ROLE;
        break;
    case 9:
        p = BSS_AVRCP_REASON_NOT_SUPPORTED_STATUS;
        break;
    case 10:
        p = BSS_AVRCP_REASON_UNSUPPORTED_KEY;
        break;
    case 11:
        p = BSS_AVRCP_REASON_UNSUPPORTED_ROLE;
        break;
    case 12:
        p = BSS_AVRCP_REASON_WRONG_STATE;
        break;
    case 254:
        p = str_empty;
        break;
    case 255:
        p = BSS_AVRCP_REASON_UNKNOWN;
        break;
    default:
        p = BSS_AVRCP_REASON_DEFAULT;
        break;
    }
    return p;
}

void avrcpGcfCallback(struct avrcp_ioev *ev, struct avrcp_iostream *s)
{
    struct avrcp *self = 0;
    void *resp = 0;
    int key;
    const char *name;
    const char *dest;

    if (s == 0 || (self = s->self) == 0)
        return;
    if (s->active == 0) {
        CDispatcher_SendError2Router(self->owner, msg_notOpened);
        return;
    }
    if ((key = ev->key) != 0) {
        if (StarRec_LL_search(s->pending, &resp, key, dun_differ) != 0)
            resp = 0;
        StarRec_LL_remove(s->pending, key);
    }
    switch (ev->type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 160:
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
        if (GCFStruct_AppendIdentFV(resp, str_result, avrcp_resultStr(ev->status)) != 0)
            avrcp_SendError(self, msg_result);
        if (GCFStruct_AppendStringFV(resp, str_reason, avrcp_reasonStr(ev->reason)) != 0)
            avrcp_SendError(self, msg_reason);
        break;
    case 48:
        if (ev->status == 0) {
            if (s->dest != 0)
                dest = s->dest;
            else
                dest = s->src;
            if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_APP_EVENT_KEY_INDICATION, &resp) != 0)
                resp = 0;
            else if (GCFStruct_AppendIdentFV(resp, str_key, (const char *)ev->u.v[0]) != 0)
                avrcp_SendError(self, msg_key);
            else if (GCFStruct_AppendIdentFV(resp, str_action, (const char *)ev->u.v[1]) != 0)
                avrcp_SendError(self, msg_action);
        }
        break;
    case 50:
        if (GCFStruct_CreateEvnt(s->src, BSS_AVRCP_DISCONNECTED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 51:
        CDispatcher_SendInfo2Router(self->owner, (const char *)ev->u.v[0]);
        break;
    case 80:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_PLAY_STATUS_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else {
            const char *st = avrcp_mediaStatusStr(ev->u.v[0]);

            if (GCFStruct_AppendIdentFV(resp, str_playStatus, st) != 0)
                avrcp_SendError(self, msg_playStatus);
        }
        break;
    case 81:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_TRACK_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else if (GCFStruct_AppendIntFV(resp, str_trackId, ev->u.v[0]) != 0)
            avrcp_SendError(self, msg_trackId);
        break;
    case 82:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_TRACK_REACHED_END, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 83:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_TRACK_REACHED_START, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 84:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_PLAY_POS_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else if (GCFStruct_AppendIntFV(resp, str_position, ev->u.v[0]) != 0)
            avrcp_SendError(self, msg_position);
        break;
    case 85:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_BATT_STATUS_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else {
            name = str_empty;
            switch (ev->u.v[0]) {
            case 0:
                name = BSS_AVRCP_BATT_STATUS_NORMAL;
                break;
            case 1:
                name = BSS_AVRCP_BATT_STATUS_WARNING;
                break;
            case 2:
                name = BSS_AVRCP_BATT_STATUS_CRITICAL;
                break;
            case 3:
                name = BSS_AVRCP_BATT_STATUS_EXTERNAL;
                break;
            case 4:
                name = BSS_AVRCP_BATT_STATUS_FULL_CHARGE;
                break;
            }
            if (GCFStruct_AppendIdentFV(resp, str_batteryStatus, name) != 0)
                avrcp_SendError(self, msg_batteryStatus);
        }
        break;
    case 86:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_SYSTEM_STATUS_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else {
            switch (ev->u.v[0]) {
            case 0:
                name = BSS_AVRCP_SYS_POWER_ON;
                break;
            case 1:
                name = BSS_AVRCP_SYS_POWER_OFF;
                break;
            case 2:
                name = BSS_AVRCP_SYS_POWER_UNPLUGGED;
                break;
            default:
                name = str_empty;
                break;
            }
            if (GCFStruct_AppendIdentFV(resp, str_systemStatus, name) != 0)
                avrcp_SendError(self, msg_systemStatus);
        }
        break;
    case 87:
        if (s->dest != 0)
            dest = s->dest;
        else
            dest = s->src;
        if (GCFStruct_CreateEvnt(dest, BSS_AVRCP_PLAYER_SETTING_CHANGED, &resp) != 0)
            resp = 0;
        else if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
            avrcp_SendError(self, msg_handle);
        else {
            void *attrs = 0;
            void *values = 0;
            unsigned int i;

            if (GCFStruct_InitListFV(&attrs, str_playerAttribIdList) != 0)
                avrcp_SendError(self, msg_initPlayerAttribIdList);
            else if (GCFStruct_InitListFV(&values, str_playerValueIdList) != 0) {
                avrcp_SendError(self, msg_initPlayerValueIdList);
                GCFStruct_FreeFV(attrs);
            } else {
                for (i = 0; i < ev->u.pairs.n; i++) {
                    if (GCFStruct_AppendIntListFV(attrs, ev->u.pairs.list[i].id) != 0)
                        avrcp_SendError(self, msg_attribId);
                    else if (GCFStruct_AppendIntListFV(values, ev->u.pairs.list[i].value) != 0)
                        avrcp_SendError(self, msg_valueId);
                }
                GCFStruct_AppendFV(resp, attrs);
                GCFStruct_AppendFV(resp, values);
            }
        }
        break;
    default:
        avrcp_SendError(self, msg_unknown);
        break;
    }
    switch (ev->type) {
    case 3:
        if (ev->status == 0) {
            if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                avrcp_SendError(self, msg_handle);
        } else if (GCFStruct_AppendIntFV(resp, str_handle, -1) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 4:
        if (ev->status == 0) {
            if (GCFStruct_AppendIntFV(resp, str_handle, s->id) != 0)
                avrcp_SendError(self, msg_handle);
        } else if (GCFStruct_AppendIntFV(resp, str_handle, -1) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 166:
        if (ev->status == 0) {
            void *ids = 0;
            void *charsets = 0;
            void *values = 0;
            int i;

            if (GCFStruct_InitListFV(&ids, str_mediaAttribIdList) != 0)
                avrcp_SendError(self, msg_initMediaAttribIdList);
            else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_InitListFV(&values, str_mediaValueList) != 0) {
                avrcp_SendError(self, msg_initMediaValueList);
                GCFStruct_FreeFV(charsets);
                GCFStruct_FreeFV(ids);
            } else {
                for (i = 0; i < ev->u.elems.n; i++) {
                    const char *attr = str_empty;

                    switch (ev->u.elems.elem[i].id) {
                    case 1:
                        attr = BSS_AVRCP_MEDIA_ATTR_TITLE;
                        break;
                    case 2:
                        attr = BSS_AVRCP_MEDIA_ATTR_ARTIST;
                        break;
                    case 3:
                        attr = BSS_AVRCP_MEDIA_ATTR_ALBUM;
                        break;
                    case 4:
                        attr = BSS_AVRCP_MEDIA_ATTR_TRACK;
                        break;
                    case 5:
                        attr = BSS_AVRCP_MEDIA_ATTR_NUM_TRACKS;
                        break;
                    case 6:
                        attr = BSS_AVRCP_MEDIA_ATTR_GENRE;
                        break;
                    case 7:
                        attr = BSS_AVRCP_MEDIA_ATTR_DURATION;
                        break;
                    }
                    if (GCFStruct_AppendIdentListFV(ids, attr) != 0)
                        avrcp_SendError(self, msg_mediaAttribIdList);
                    else if (GCFStruct_AppendIntListFV(charsets, ev->u.elems.elem[i].charset) != 0)
                        avrcp_SendError(self, msg_charSetList);
                    else if (GCFStruct_AppendStringListFV(values, ev->u.elems.elem[i].text) != 0)
                        avrcp_SendError(self, msg_mediaValueList);
                }
                GCFStruct_AppendFV(resp, ids);
                GCFStruct_AppendFV(resp, charsets);
                GCFStruct_AppendFV(resp, values);
            }
        } else {
            void *ids = 0;
            void *charsets = 0;
            void *values = 0;

            if (GCFStruct_InitListFV(&ids, str_mediaAttribIdList) != 0)
                avrcp_SendError(self, msg_initMediaAttribIdList);
            else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_InitListFV(&values, str_mediaValueList) != 0) {
                avrcp_SendError(self, msg_initMediaValueList);
                GCFStruct_FreeFV(charsets);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_AppendIdentListFV(ids, str_empty) != 0)
                avrcp_SendError(self, msg_defMediaAttribIdList);
            else if (GCFStruct_AppendIntListFV(charsets, 0) != 0)
                avrcp_SendError(self, msg_defCharSetList);
            else if (GCFStruct_AppendStringListFV(values, str_empty) != 0)
                avrcp_SendError(self, msg_defMediaValueList);
        }
        break;
    case 160:
        if (ev->status == 0) {
            void *list = 0;
            unsigned int i;

            if (GCFStruct_InitListFV(&list, str_companyIdList) != 0)
                avrcp_SendError(self, msg_initCompanyIdList);
            else {
                for (i = 0; i < ev->u.ids.n; i++)
                    if (GCFStruct_AppendIntListFV(list, ev->u.ids.ids[i]) != 0)
                        avrcp_SendError(self, msg_companyIdList);
                GCFStruct_AppendFV(resp, list);
            }
        } else {
            void *list = 0;

            if (GCFStruct_InitListFV(&list, str_companyIdList) != 0)
                avrcp_SendError(self, msg_initCompanyIdList);
            else {
                if (GCFStruct_AppendIntListFV(list, 0) != 0)
                    avrcp_SendError(self, msg_defIdentifier);
                GCFStruct_AppendFV(resp, list);
            }
        }
        break;
    case 161:
        if (ev->status == 0) {
            void *list = 0;

            if (GCFStruct_InitListFV(&list, str_eventIdList) != 0)
                avrcp_SendError(self, msg_initEventIdList);
            else {
                if (ev->u.flags[0] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_PLAY_STATUS_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[1] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_TRACK_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[2] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_TRACK_REACHED_END) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[3] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_TRACK_REACHED_START) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[4] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_PLAY_POS_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[5] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_BATT_STATUS_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[6] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_SYSTEM_STATUS_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                if (ev->u.flags[7] == 1)
                    if (GCFStruct_AppendIdentListFV(list, BSS_AVRCP_PLAYER_SETTING_CHANGED) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                GCFStruct_AppendFV(resp, list);
            }
        } else {
            void *list = 0;

            if (GCFStruct_InitListFV(&list, str_eventIdList) != 0)
                avrcp_SendError(self, msg_initEventIdList);
            else {
                if (GCFStruct_AppendIdentListFV(list, str_empty) != 0)
                    avrcp_SendError(self, msg_defIdentifier);
                GCFStruct_AppendFV(resp, list);
            }
        }
        break;
    case 167:
        if (ev->status == 0) {
            const char *st = avrcp_mediaStatusStr(ev->u.v[0]);

            if (GCFStruct_AppendIdentFV(resp, str_playStatus, st) != 0)
                avrcp_SendError(self, msg_playStatus);
            else if (GCFStruct_AppendIntFV(resp, str_songLength, ev->u.v[1]) != 0)
                avrcp_SendError(self, msg_songLength);
            else if (GCFStruct_AppendIntFV(resp, str_songPosition, ev->u.v[2]) != 0)
                avrcp_SendError(self, msg_songPosition);
        } else if (GCFStruct_AppendIntFV(resp, str_handle, -1) != 0)
            avrcp_SendError(self, msg_handle);
        break;
    case 164:
        if (ev->status == 0) {
            void *attrs = 0;
            void *values = 0;
            unsigned int i;

            if (GCFStruct_InitListFV(&attrs, str_playerAttribIdList) != 0)
                avrcp_SendError(self, msg_initPlayerAttribIdList);
            else if (GCFStruct_InitListFV(&values, str_playerValueIdList) != 0) {
                avrcp_SendError(self, msg_initPlayerValueIdList);
                GCFStruct_FreeFV(values);
            } else {
                for (i = 0; i < ev->u.pairs.n; i++) {
                    if (GCFStruct_AppendIntListFV(attrs, ev->u.pairs.list[i].id) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                    else if (GCFStruct_AppendIntListFV(values, ev->u.pairs.list[i].value) != 0)
                        avrcp_SendError(self, msg_attribValue);
                }
                GCFStruct_AppendFV(resp, attrs);
                GCFStruct_AppendFV(resp, values);
            }
        } else {
            void *attrs = 0;
            void *values = 0;

            if (GCFStruct_InitListFV(&attrs, str_playerAttribIdList) != 0)
                avrcp_SendError(self, msg_initPlayerAttribIdList);
            else if (GCFStruct_InitListFV(&values, str_playerValueIdList) != 0) {
                avrcp_SendError(self, msg_initPlayerValueIdList);
                GCFStruct_FreeFV(attrs);
            } else if (GCFStruct_AppendIdentListFV(attrs, str_empty) != 0)
                avrcp_SendError(self, msg_attribIdentifier);
            else if (GCFStruct_AppendIntListFV(values, 0) != 0)
                avrcp_SendError(self, msg_valueIdentifier);
        }
        break;
    case 163:
        if (ev->status == 0) {
            void *ids = 0;
            void *texts = 0;
            void *charsets = 0;
            int i;

            if (GCFStruct_InitListFV(&ids, str_playerValueIdList) != 0)
                avrcp_SendError(self, msg_initPlayerValueIdList);
            else if (GCFStruct_InitListFV(&texts, str_playerValueTextList) != 0) {
                avrcp_SendError(self, msg_initPlayerValueTextList);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(ids);
                GCFStruct_FreeFV(texts);
            } else {
                for (i = 0; i < ev->u.texts.n; i++) {
                    if (GCFStruct_AppendIntListFV(ids, ev->u.texts.list[i].id) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                    else if (GCFStruct_AppendStringListFV(texts, ev->u.texts.list[i].text) != 0)
                        avrcp_SendError(self, msg_stringValue);
                    else if (GCFStruct_AppendIntListFV(charsets, ev->u.texts.list[i].charset) != 0)
                        avrcp_SendError(self, msg_charSetValue);
                }
                GCFStruct_AppendFV(resp, ids);
                GCFStruct_AppendFV(resp, texts);
                GCFStruct_AppendFV(resp, charsets);
            }
        } else {
            void *ids = 0;
            void *texts = 0;
            void *charsets = 0;

            if (GCFStruct_InitListFV(&ids, str_playerValueIdList) != 0)
                avrcp_SendError(self, msg_initPlayerValueIdList);
            else if (GCFStruct_InitListFV(&texts, str_playerValueTextList) != 0) {
                avrcp_SendError(self, msg_initPlayerValueTextList);
                GCFStruct_FreeFV(texts);
            } else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(ids);
                GCFStruct_FreeFV(texts);
            } else if (GCFStruct_AppendIdentListFV(ids, str_empty) != 0)
                avrcp_SendError(self, msg_valueIdentifier);
            else if (GCFStruct_AppendStringListFV(texts, str_empty) != 0)
                avrcp_SendError(self, msg_stringValue);
            else if (GCFStruct_AppendIntListFV(charsets, 0) != 0)
                avrcp_SendError(self, msg_charSetValue);
        }
        break;
    case 162:
        if (ev->status == 0) {
            void *ids = 0;
            void *texts = 0;
            void *charsets = 0;
            int i;

            if (GCFStruct_InitListFV(&ids, str_playerAttribIdList) != 0)
                avrcp_SendError(self, msg_initPlayerAttribIdList);
            else if (GCFStruct_InitListFV(&texts, str_playerAttribTextList) != 0) {
                avrcp_SendError(self, msg_initPlayerAttribTextList);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(ids);
                GCFStruct_FreeFV(texts);
            } else {
                for (i = 0; i < ev->u.texts.n; i++) {
                    if (GCFStruct_AppendIntListFV(ids, ev->u.texts.list[i].id) != 0)
                        avrcp_SendError(self, msg_attribIdentifier);
                    else if (GCFStruct_AppendStringListFV(texts, ev->u.texts.list[i].text) != 0)
                        avrcp_SendError(self, msg_stringValue);
                    else if (GCFStruct_AppendIntListFV(charsets, ev->u.texts.list[i].charset) != 0)
                        avrcp_SendError(self, msg_charSetValue);
                }
                GCFStruct_AppendFV(resp, ids);
                GCFStruct_AppendFV(resp, texts);
                GCFStruct_AppendFV(resp, charsets);
            }
        } else {
            void *ids = 0;
            void *texts = 0;
            void *charsets = 0;

            if (GCFStruct_InitListFV(&ids, str_playerAttribIdList) != 0)
                avrcp_SendError(self, msg_initPlayerAttribIdList);
            else if (GCFStruct_InitListFV(&texts, str_playerAttribTextList) != 0) {
                avrcp_SendError(self, msg_initPlayerAttribTextList);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_InitListFV(&charsets, str_charSetList) != 0) {
                avrcp_SendError(self, msg_initCharSetList);
                GCFStruct_FreeFV(texts);
                GCFStruct_FreeFV(ids);
            } else if (GCFStruct_AppendIdentListFV(ids, str_empty) != 0)
                avrcp_SendError(self, msg_attribIdentifier);
            else if (GCFStruct_AppendStringListFV(texts, str_empty) != 0)
                avrcp_SendError(self, msg_stringValue);
            else if (GCFStruct_AppendIntListFV(charsets, 0) != 0)
                avrcp_SendError(self, msg_charSetValue);
        }
        break;
    }
    switch (ev->type) {
    case 3:
        if (ev->status != 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
            s->connected = 0;
        }
        break;
    case 4:
        if (ev->status != 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
            s->connected = 0;
        }
        break;
    case 5:
        if (ev->status == 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
            s->connected = 0;
        }
        break;
    case 6:
        if (ev->status == 0 && s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
            s->connected = 0;
        }
        break;
    case 50:
        if (s->io != 0) {
            _io_close(s->io);
            s->io = 0;
            s->active = 0;
            s->connected = 0;
        }
        break;
    }
    if (resp != 0 && CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0)
        GCFStruct_FreeGCFStruct(resp);
}
