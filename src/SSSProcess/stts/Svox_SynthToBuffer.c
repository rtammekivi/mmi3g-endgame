/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165318[];

int SVOX_NewChannel(void *engine, const char *voice, void **channel, void *data);
int SVOX_SetOutputType(void *engine, void *channel, int type);
int SVOX_SetOutputFile(void *engine, void *channel, const char *name);
int Svox_PrepareText(struct Svox *svox, int kind, const char *text, void *buffer, int size) __asm__("FUN_080e1524");

static __inline__ int Svox_SetMemOutput(struct Svox *svox)
{
    int err = 0;

    if (svox == 0) {
        err = 4;
    } else if (svox->item == 0) {
        svox->item = internStarRec_PAL_calloc(svox->itemSize + 4, 1);
        if (svox->item == 0)
            err = 11;
        else if (dynstring_init(&svox->memName) != 0
                 || dynstring_append(svox->memName, s_08165318, svox->item + 4, svox->itemSize, &svox->itemLen) != 0)
            err = 1;
        else if (SVOX_SetOutputFile(svox->engine, svox->decoder, svox->memName->text) != 0)
            err = 9;
        else
            svox->itemLen = 0;
    } else if (SVOX_SetOutputFile(svox->engine, svox->decoder, svox->memName->text) != 0) {
        err = 9;
    }
    return err;
}

int Svox_SynthToBuffer(struct Svox *svox, const char *text, void *buffer, int size)
{
    int ret = 0;
    void *data = 0;
    int err;
    int rc;

    if ((svox == 0 || text == 0) || (buffer == 0 || size == 0)) {
        ret = 1;
    } else {
        ret = 9;
        if (SVOX_NewChannel(svox->engine, svox->voiceFile, &svox->decoder, &data) == 0
            && (rc = SVOX_SetOutputType(svox->engine, svox->decoder, 1)) == 0) {
            err = Svox_SetMemOutput(svox);
            if (err != 0) {
                ret = 1;
            } else {
                if (svox->text != 0) {
                    internStarRec_PAL_free(svox->text);
                    svox->text = 0;
                    svox->textSize = 0;
                }
                ret = 9;
                if (SVOX_SynthString(svox->engine, svox->decoder, text, 0) == 0) {
                    ret = Svox_CloseDecoder(svox);
                    if (ret == 0) {
                        if (svox->itemLen == 0) {
                            ret = 1;
                        } else {
                            if (svox->itemLen == svox->itemSize)
                                rc = Svox_PrepareText(svox, 2, text, buffer, size);
                            else
                                rc = Svox_PrepareText(svox, 1, text, buffer, size);
                            if (rc != 0)
                                ret = 1;
                        }
                    }
                }
            }
        }
    }
    if (svox != 0 && ret != 0)
        Svox_CloseDecoder(svox);
    return ret;
}
