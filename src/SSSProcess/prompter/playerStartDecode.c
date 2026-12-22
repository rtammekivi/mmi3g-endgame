/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_PAL_GetEndianess(void);
int StarRec_DecoderMgr_SetParam(void *mgr, const char *decoder, const char *name,
                                const char *value) __asm__("FUN_0809e9a0");
int StarRec_DecoderMgr_Open(void *mgr, const char *decoder, void *io, void *cb, void *cbData) __asm__("FUN_0809e800");
int StarRec_DecoderMgr_Decode(void *mgr, const char *decoder, void *in) __asm__("FUN_0809e850");
int StarRec_DecoderMgr_CheckHeader(void *mgr, const char *decoder) __asm__("FUN_0809e898");
int StarRec_DecoderMgr_Stop(void *mgr, const char *decoder) __asm__("FUN_0809e920");
int StarRec_DecoderMgr_Close(void *mgr, const char *decoder) __asm__("FUN_0809e960");
void playerDecoderCb(void *arg, void *io, int event) __asm__("FUN_08062438");

extern char s_081327b8[], s_081327c0[], s_081327d0[], s_081327d4[];

static inline int playerCheckWaveHeader(void *mgr, const char *decoder)
{
    int ret = 0;

    if (mgr == 0) {
        ret = 1;
    } else if (decoder == 0) {
        ret = 1;
    } else if (StarRec_PAL_strcmp(decoder, s_081327d0) == 0) {
        if (StarRec_DecoderMgr_CheckHeader(mgr, decoder) != 0)
            ret = 4;
    } else if (StarRec_PAL_strcmp(decoder, s_081327d4) == 0) {
        if (StarRec_DecoderMgr_CheckHeader(mgr, decoder) != 0)
            ret = 4;
    }
    return ret;
}

int playerStartDecode(void *in, void *amx, struct PlayDec *dec)
{
    int ret = 0;

    if (in == 0) {
        ret = 1;
    } else if (amx == 0) {
        ret = 1;
    } else if (dec == 0 || dec->decoderMgr == 0 || dec->f4 == 0) {
        ret = 1;
    } else if (dec->aoWindowSema == 0) {
        ret = 1;
    } else if (dec->inst == 0) {
        ret = 1;
    } else {
        if (dec->f32 != 0 || dec->f36 != 0) {
            if (StarRec_PAL_GetEndianess() == 1) {
                if (StarRec_DecoderMgr_SetParam(dec->decoderMgr, dec->f4, s_081327b8, s_081327c0) != 0)
                    ret = 4;
            }
        }
        if (StarRec_DecoderMgr_Open(dec->decoderMgr, dec->f4, amx, playerDecoderCb, dec) != 0) {
            ret = 4;
            StarRec_PAL_SemaWait(dec->aoWindowSema);
            playerReleaseAmxBuffer(&amx, dec);
            if (dec->f40 == 1) {
                playerRemoveLastSetMarkerLL(dec->inst);
                dec->f40 = 0;
            }
        } else if (dec->f44 == 1) {
            ret = 0;
        } else {
            if (dec->f32 == 0 && dec->f36 == 0) {
                if (playerCheckWaveHeader(dec->decoderMgr, dec->f4) != 0)
                    ret = 4;
            }
            if (StarRec_DecoderMgr_Decode(dec->decoderMgr, dec->f4, in) != 0) {
                if (dec->f44 == 1)
                    ret = 4;
            } else if (dec->f44 != 1) {
                if (StarRec_DecoderMgr_Close(dec->decoderMgr, dec->f4) != 0)
                    ret = 4;
            } else {
                ret = 0;
            }
            if (ret != 0) {
                if (dec->f44 != 1)
                    StarRec_DecoderMgr_Stop(dec->decoderMgr, dec->f4);
                else
                    ret = 0;
            }
        }
    }
    return ret;
}
