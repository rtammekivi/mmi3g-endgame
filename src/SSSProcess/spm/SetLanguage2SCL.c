/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

int Spellm_GetParam(void *spellm, int param, int *value) __asm__("FUN_080d4cfc");
int Spellm_BiCompressLanguages(void *spellm, struct SPMText *languages, int count) __asm__("FUN_080d451c");
int StarRecSML_GetHeaderInformation(void *sml, int *f12, int *f16, int *f20, const char **language,
                                    const char **region);
int SetLanguage2SCL(struct SPMConverter *conv) __asm__("FUN_08075ac8");

extern char s_081480d8[], s_0814811c[], s_08148120[], s_08148124[];

int SetLanguage2SCL(struct SPMConverter *conv)
{
    int ret = 1;
    int r = 0;
    int entries = 0;
    int version = 0;
    const char *language = 0;
    const char *region = 0;
    int size = 0;
    int isFwi = 0;

    if (conv == 0) {
        ret = 0;
    } else if (conv->scl != 0) {
        r = Spellm_GetParam(conv->spellm, 29, &isFwi);
        if (r != 0) {
            CDispatcher_SendError2Router(conv->cdispatcher,
                                         s_081480d8);
            ret = 0;
        } else if (isFwi == 1) {
            if (StarRecSML_GetHeaderInformation(conv->sml, &version, &entries, &size, &language, &region) != 0)
                ret = 0;
            else if (dynstring_reset(conv->text) != 0)
                ret = 0;
            else if (dynstring_append(conv->text, s_0814811c, language) != 0)
                ret = 0;
            else if (region != 0 && *region != 0)
                ret = dynstring_append(conv->text, s_08148120, region) == 0;
            if (ret == 1 && Spellm_BiCompressLanguages(conv->spellm, conv->text, 1) != 0) {
                CDispatcher_SendError2Router(conv->cdispatcher,
                                             s_08148124);
                ret = 0;
            }
        }
    }
    return ret;
}
