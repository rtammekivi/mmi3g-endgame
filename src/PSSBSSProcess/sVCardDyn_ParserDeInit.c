/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PdiParserInfo {
    int f00;
    int (*deInit)(void **parser);
    char pad08[0x2c - 0x08];
    void *parser;
};

struct VCardDyn {
    void *owner;
    char pad04[0x20 - 0x04];
    struct PdiParserInfo *pdi;
};

extern const char msg_info[] __asm__("s_082b4a00");
extern const char msg_parser[] __asm__("s_082b4a4c");
extern const char msg_deinit[] __asm__("s_082b4aa4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int sVCardDyn_ParserDeInit(struct VCardDyn *vc) __asm__("FUN_0809bb4c");

int sVCardDyn_ParserDeInit(struct VCardDyn *vc)
{
    int ret = 1;
    struct PdiParserInfo *pdi;

    if (vc == 0)
        ret = 4;
    else {
        pdi = vc->pdi;
        if (pdi == 0) {
            ret = 4;
            CDispatcher_SendError2Router(vc->owner, msg_info);
        } else if (pdi->parser == 0) {
            ret = 4;
            CDispatcher_SendError2Router(vc->owner, msg_parser);
        } else {
            if (pdi->deInit(&pdi->parser) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_deinit);
            }
            if (vc->pdi != 0) {
                StarRec_PAL_free(vc->pdi);
                vc->pdi = 0;
            }
        }
    }
    return ret;
}
