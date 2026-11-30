/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "da_vcexport.h"

struct DA_vcItem {
    char pad0[0xc];
    unsigned int type;
};

int DA_vcExport_Key_VERSION(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be390");
int DA_vcExport_Key_NAME(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080c0048");
int DA_vcExport_Key_FNAME(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bfef0");
int DA_vcExport_Key_TEL(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bfdc4");
int DA_vcExport_Key_SOUND(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bfa88");
int DA_vcExport_Key_CLASS(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be294");
int DA_vcExport_Key_EMAIL(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf3c4");
int DA_vcExport_Key_ADR(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf674");
int DA_vcExport_Key_LABEL(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf51c");
int DA_vcExport_Key_ORG(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bef64");
int DA_vcExport_Key_PHOTO(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf920");
int DA_vcExport_Key_LUID(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be1ac");
int DA_vcExport_Key_GEO(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bded8");
int DA_vcExport_Key_BDAY(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be0a8");
int DA_vcExport_Key_NICKNAME(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be8c8");
int DA_vcExport_Key_MAILER(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bdd08");
int DA_vcExport_Key_TZ(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bddf0");
int DA_vcExport_Key_TITLE(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bee0c");
int DA_vcExport_Key_ROLE(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080becb4");
int DA_vcExport_Key_LOGO(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080beb4c");
int DA_vcExport_Key_AGENT(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bea20");
int DA_vcExport_Key_NOTE(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bdb38");
int DA_vcExport_Key_REV(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bdc20");
int DA_vcExport_Key_URL(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bf26c");
int DA_vcExport_Key_UID(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080bdfc0");
int DA_vcExport_Key_KEY(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject)
    __asm__("FUN_080be760");

extern const char msg_invalid_data[] __asm__("s_082e118c");
extern const char msg_invalid_parser[] __asm__("s_082e11c0");
extern const char msg_invalid_request[] __asm__("s_082e11fc");
extern const char msg_version[] __asm__("s_082e1238");
extern const char msg_name[] __asm__("s_082e1290");
extern const char msg_fname[] __asm__("s_082e12e4");
extern const char msg_tel[] __asm__("s_082e1338");
extern const char msg_sound[] __asm__("s_082e138c");
extern const char msg_class[] __asm__("s_082e13e0");
extern const char msg_email[] __asm__("s_082e1434");
extern const char msg_adr[] __asm__("s_082e1488");
extern const char msg_label[] __asm__("s_082e14dc");
extern const char msg_org[] __asm__("s_082e1530");
extern const char msg_photo[] __asm__("s_082e1584");
extern const char msg_luid[] __asm__("s_082e15d8");
extern const char msg_geo[] __asm__("s_082e162c");
extern const char msg_bday[] __asm__("s_082e1680");
extern const char msg_nickname[] __asm__("s_082e16d4");
extern const char msg_mailer[] __asm__("s_082e172c");
extern const char msg_tz[] __asm__("s_082e1780");
extern const char msg_title[] __asm__("s_082e17d0");
extern const char msg_role[] __asm__("s_082e1824");
extern const char msg_logo[] __asm__("s_082e1878");
extern const char msg_agent[] __asm__("s_082e18cc");
extern const char msg_note[] __asm__("s_082e1920");
extern const char msg_rev[] __asm__("s_082e1974");
extern const char msg_url[] __asm__("s_082e19c8");
extern const char msg_uid[] __asm__("s_082e1a1c");
extern const char msg_key[] __asm__("s_082e1a70");

int DA_vcExport_Type_PROPERTY(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                              int *pSendRequest)
    __asm__("FUN_080c0290");

int DA_vcExport_Type_PROPERTY(struct DA_Instance *self, struct DA_vcItem *pData, struct DA_vcParser *pParserObject,
                              int *pSendRequest)
{
    int ret = 0;

    if (self == 0 || self->owner == 0) {
        ret = 1;
    } else if (pData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_data);
    } else if (pParserObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_parser);
    } else if (pSendRequest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_request);
    } else {
        StarRec_PAL_memset(pParserObject->buf, 0, 0x801);
        switch (pData->type) {
        case 2:
            ret = DA_vcExport_Key_VERSION(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_version);
            break;
        case 3:
            ret = DA_vcExport_Key_NAME(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_name);
            break;
        case 4:
            ret = DA_vcExport_Key_FNAME(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_fname);
            break;
        case 5:
            ret = DA_vcExport_Key_TEL(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_tel);
            break;
        case 6:
            ret = DA_vcExport_Key_SOUND(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_sound);
            break;
        case 7:
        case 8:
            ret = DA_vcExport_Key_CLASS(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_class);
            break;
        case 9:
            ret = DA_vcExport_Key_EMAIL(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_email);
            break;
        case 10:
            ret = DA_vcExport_Key_ADR(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_adr);
            break;
        case 11:
            ret = DA_vcExport_Key_LABEL(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_label);
            break;
        case 12:
            ret = DA_vcExport_Key_ORG(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_org);
            break;
        case 13:
            ret = DA_vcExport_Key_PHOTO(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_photo);
            else
                *pSendRequest = 1;
            break;
        case 14:
            ret = DA_vcExport_Key_LUID(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_luid);
            break;
        case 15:
            ret = DA_vcExport_Key_GEO(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_geo);
            break;
        case 16:
            ret = DA_vcExport_Key_BDAY(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_bday);
            break;
        case 17:
            ret = DA_vcExport_Key_NICKNAME(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_nickname);
            break;
        case 18:
            ret = DA_vcExport_Key_MAILER(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_mailer);
            break;
        case 19:
            ret = DA_vcExport_Key_TZ(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_tz);
            break;
        case 20:
            ret = DA_vcExport_Key_TITLE(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_title);
            break;
        case 21:
            ret = DA_vcExport_Key_ROLE(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_role);
            break;
        case 22:
            ret = DA_vcExport_Key_LOGO(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_logo);
            else
                *pSendRequest = 1;
            break;
        case 35:
            ret = DA_vcExport_Key_AGENT(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_agent);
            break;
        case 23:
            ret = DA_vcExport_Key_NOTE(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_note);
            break;
        case 24:
            ret = DA_vcExport_Key_REV(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_rev);
            break;
        case 25:
            ret = DA_vcExport_Key_URL(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_url);
            break;
        case 26:
            ret = DA_vcExport_Key_UID(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_uid);
            break;
        case 27:
            ret = DA_vcExport_Key_KEY(self, pData, pParserObject);
            if (ret != 0)
                CDispatcher_SendError2Router(self->owner, msg_key);
            else
                *pSendRequest = 1;
            break;
        }
    }
    return ret;
}
