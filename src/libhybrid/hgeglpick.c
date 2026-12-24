#include "hgegli.h"

extern int hgeglConfigBefore(EGLConfig a, EGLConfig b, const int *wanted, HGEGLState *s);

EGLConfig hgeglConfigPick(const int *wanted, EGLConfig *configs, int count, void *pixmap, HGEGLState *s, int n)
{
    int attrs[29];
    int total = hgeglConfigCount();
    int best = -1;
    int i;

    for (i = 1; i <= total; i++) {
        hgeglConfigGet(attrs, (EGLConfig)i, s);
        if (hgeglConfigValid((EGLConfig)i, s) && hgeglConfigMatches(attrs, wanted)
            && (pixmap == 0 || hgeglPixmapMatches((EGLConfig)i, pixmap))
            && (best < 0 || hgeglConfigBefore((EGLConfig)best, (EGLConfig)i, wanted, s))) {
            int seen = 0;

            if (configs == 0) {
                if (i == n)
                    return (EGLConfig)i;
                seen = 1;
            } else {
                int k;

                for (k = 0; k < count; k++) {
                    if ((EGLConfig)i == configs[k])
                        seen = 1;
                }
            }
            if (!seen)
                best = i;
        }
    }
    return (EGLConfig)best;
}
