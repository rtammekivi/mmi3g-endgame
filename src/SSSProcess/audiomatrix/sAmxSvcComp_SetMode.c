/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f184[], s_0813f2a4[], s_0813f2dc[], s_0813f314[], s_0813f350[], s_0813f38c[], s_0813f390[],
    s_0813f3d0[], s_0813f410[], s_0813f44c[], s_0813f48c[], s_0813f4c0[], s_0813f50c[], s_0813f554[], s_0813f59c[],
    s_0813f5d8[], s_0813f618[], s_0813f648[], s_0813f684[];

static inline int sAmxSvcComp_SetMultiMode(struct AmxSvcComp *comp, struct AmxMultiMode *mode, unsigned int option)
{
    int ret = 0;
    struct AmxModeName *entry;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f3d0, s_0813f184, 1129, 1, 1);
        ret = 1;
    } else if (mode == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f410, s_0813f184, 1135, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f44c, s_0813f184, 1141, 1, 1);
        ret = 1;
    } else if (option == 1 && mode->f8 == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f48c, s_0813f184, 1150, 0, 0);
    } else {
        if (option == 0) {
            entry = mode->modes;
            while (entry != 0 && ret == 0) {
                ret = AudioMatrix_CheckMatrixModeOverlap(comp->matrix, entry->name);
                if (ret != 0) {
                    if (ret == 8)
                        ;
                    else if (ret == 3)
                        ;
                    else
                        CDC_ThrowMsg(comp->cdispatcher, s_0813f4c0, s_0813f184, 1179, 1, 1);
                } else
                    entry = entry->next;
            }
        }
        if (ret == 0) {
            entry = mode->modes;
            while (entry != 0 && ret == 0) {
                ret = AudioMatrix_SetMatrixMode(comp->matrix, entry->name, option);
                if (ret != 0)
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f390, s_0813f184, 1215, 1, 1);
                else
                    entry = entry->next;
            }
            if (ret == 0) {
                if (option == 0)
                    mode->f8++;
                else
                    mode->f8--;
            }
        }
    }
    return ret;
}

int sAmxSvcComp_SetMode(struct AmxSvcComp *comp, const char *name, unsigned int option)
{
    int ret = 0;
    struct AmxMultiMode *mode = 0;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_0813f2a4, s_0813f184, 894, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f2dc, s_0813f184, 900, 1, 1);
        ret = 1;
    } else if (*(const unsigned char *)name == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f314, s_0813f184, 906, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(comp->cdispatcher, s_0813f350, s_0813f184, 912, 1, 1);
        ret = 1;
    } else if (option == 1 && *(const unsigned char *)name == '*') {
        ret = AudioMatrix_SetMatrixMode(comp->matrix, s_0813f38c, 1);
        if (ret != 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_0813f390, s_0813f184, 935, 1, 1);
        } else {
            struct AmxMultiMode *m;

            for (m = comp->multiModes; m != 0; m = m->next) {
                if (m->f8 != 0)
                    m->f8 = 0;
            }
        }
    } else {
        ret = sAmxSvcComp_GetMultiMode(comp, name, &mode);
        switch (ret) {
        case 0:
            ret = sAmxSvcComp_SetMultiMode(comp, mode, option);
            if (ret != 0) {
                if (ret == 8)
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f50c, s_0813f184, 991, 1, 1);
                else if (ret == 3)
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f554, s_0813f184, 995, 1, 1);
                else
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f59c, s_0813f184, 999, 1, 1);
            }
            break;
        case 3:
            ret = AudioMatrix_SetMatrixMode(comp->matrix, name, option);
            if (ret != 0) {
                if (ret == 8)
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f5d8, s_0813f184, 1038, 1, 1);
                else if (ret == 3)
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f618, s_0813f184, 1042, 1, 1);
                else
                    CDC_ThrowMsg(comp->cdispatcher, s_0813f648, s_0813f184, 1046, 1, 1);
            }
            break;
        default:
            CDC_ThrowMsg(comp->cdispatcher, s_0813f684, s_0813f184, 1067, 1, 1);
        }
    }
    return ret;
}
