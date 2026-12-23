/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08164cbc[], s_08164ccc[], s_08164ecc[], s_08164ed0[], s_08164ed8[], s_08164ee0[], s_08164ee8[], s_08164ef4[];
extern char s_08164f00[], s_08164f0c[], s_08164f18[], s_08164f24[], s_08164f30[], s_08164f3c[], s_08164f44[];
extern char s_08164f54[], s_08164f5c[], s_08164f64[], s_08164f70[], s_08164f80[], s_08164f88[];

void *memset(void *p, int c, unsigned int size);
int SttsOption_Match(const char *name, const char **pos) __asm__("FUN_080ddaa4");
int STTS_GetSampleRate(struct Stts *stts, int *value) __asm__("FUN_080dde58");
int STTS_GetSampleSize(struct Stts *stts, int *value) __asm__("FUN_080dde72");
int STTS_FindVoiceName(struct SttsEngine *engine, const char **pos, char *voice, int size) __asm__("FUN_080dde8c");
int STTS_ListLanguages(struct SttsEngine *engine, char *langs, int size) __asm__("FUN_080ddf08");

int STTS_GetOptions(struct SttsEngine *engine, struct Stts *stts, char *text, int size)
{
    char joined[512];
    char result[512];
    char option[512];
    char langs[512];
    char voices[512];
    char *buf;
    char empty = s_08164ccc[0];
    joined[0] = empty;
    buf = joined;
    memset(buf + 1, 0, 511);
    buf = result;
    *buf = empty;
    memset(buf + 1, 0, 511);
    buf = option;
    *buf = empty;
    memset(buf + 1, 0, 511);
    int ret = 0;
    int speed = 0;
    int volume = 0;
    int pitch = 0;
    int minSpeed = 0;
    int minVolume = 0;
    int minPitch = 0;
    int maxSpeed = 0;
    int maxVolume = 0;
    int maxPitch = 0;
    int rate = 0;
    int bytes = 0;
    const char *pos = 0;
    const char *sep;
    const char *name;

    if (engine == 0 || text == 0 || size <= 0) {
        ret = 1;
    } else {
        if (STTS_CheckHandle(engine, stts) != 0)
            stts = 0;
        pos = text;
        sep = s_08164ecc;
        while (*pos != 0 && ret == 0) {
            if (SttsOption_Match(name = s_08164ed0, &pos) == 0) {
                ret = STTS_GetSpeed(stts, &speed);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, speed);
            } else if (SttsOption_Match(name = s_08164ed8, &pos) == 0) {
                ret = STTS_GetVolume(stts, &volume);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, volume);
            } else if (SttsOption_Match(name = s_08164ee0, &pos) == 0) {
                ret = STTS_GetPitch(stts, &pitch);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, pitch);
            } else if (SttsOption_Match(name = s_08164ee8, &pos) == 0) {
                ret = STTS_GetMinMaxSpeed(stts, &minSpeed, &maxSpeed);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, minSpeed);
            } else if (SttsOption_Match(name = s_08164ef4, &pos) == 0) {
                ret = STTS_GetMinMaxVolume(stts, &minVolume, &maxVolume);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, minVolume);
            } else if (SttsOption_Match(name = s_08164f00, &pos) == 0) {
                ret = STTS_GetMinMaxPitch(stts, &minPitch, &maxPitch);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, minPitch);
            } else if (SttsOption_Match(name = s_08164f0c, &pos) == 0) {
                ret = STTS_GetMinMaxSpeed(stts, &minSpeed, &maxSpeed);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, maxSpeed);
            } else if (SttsOption_Match(name = s_08164f18, &pos) == 0) {
                ret = STTS_GetMinMaxVolume(stts, &minVolume, &maxVolume);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, maxVolume);
            } else if (SttsOption_Match(name = s_08164f24, &pos) == 0) {
                ret = STTS_GetMinMaxPitch(stts, &minPitch, &maxPitch);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, maxPitch);
            } else if (SttsOption_Match(name = s_08164f30, &pos) == 0) {
                ret = STTS_GetSampleRate(stts, &rate);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, stts->f0[4]);
            } else if (SttsOption_Match(name = s_08164f44, &pos) == 0) {
                ret = STTS_GetSampleSize(stts, &bytes);
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f3c, name, bytes);
            } else if (SttsOption_Match(name = s_08164f54, &pos) == 0) {
                if (stts != 0)
                    StarRec_PAL_sprintf(option, s_08164f5c, name, stts->voice);
            } else if (SttsOption_Match(name = s_08164cbc, &pos) == 0) {
                if (stts != 0)
                    StarRec_PAL_sprintf(option, s_08164f5c, name, stts->lang);
            } else if (SttsOption_Match(name = s_08164f64, &pos) == 0) {
                ret = STTS_ListLanguages(engine, langs, 511 - StarRec_PAL_strlen(name));
                if (ret == 0)
                    StarRec_PAL_sprintf(option, s_08164f5c, name, langs);
            } else if (SttsOption_Match(name = s_08164f70, &pos) == 0) {
                int len = 511 - StarRec_PAL_strlen(name);
                if (len > 0) {
                    ret = STTS_FindVoiceName(engine, &pos, voices, len);
                    if (ret == 0)
                        StarRec_PAL_sprintf(option, s_08164f5c, name, voices);
                } else {
                    ret = 1;
                }
            } else {
                ret = 1;
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(joined, s_08164f80, result, sep, option);
                sep = s_08164f88;
                StarRec_PAL_strcpy(result, joined);
            }
        }
        if (ret == 0) {
            int len = StarRec_PAL_strlen(result);

            if (len > size || len == 0)
                ret = 1;
            else
                StarRec_PAL_strcpy(text, result);
        }
    }
    return ret;
}
