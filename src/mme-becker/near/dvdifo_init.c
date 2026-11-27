#include "mmeint.h"

int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def);

extern char dvdifo_dvdvideo_devicefid __asm__("d_08228076");
extern char dvdifo_dvdaudio_devicefid __asm__("d_08228077");
extern char dvdifo_dvdvideo_enabled __asm__("d_08228078");
extern char dvdifo_dvdaudio_enabled __asm__("d_08228079");
extern char dvdifo_skipdurationzero __asm__("d_0822807a");

int dvdifo_init(void)
{
    void *e;

    if (verbose > 1)
        mme_log(5, "dvdifo_init", 360, 2, "Initializing MDS 'dvdifo'.");
    if ((e = conf_get_element("Database/Synchronization/MDS/dvdifo")) != NULL) {
        if (conf_get_bool_from_element_attr(e, "dvdaudio/devicefid", "create", &dvdifo_dvdaudio_devicefid, 1) == -1) {
            if (verbose > 0)
                mme_log(3, "dvdifo_init", 368, 1, "Unable to get DVD-A device/navigator file ID insertion setting.");
            return -1;
        }
        if (!dvdifo_dvdaudio_devicefid && verbose > 0)
            mme_log(5, "dvdifo_init", 372, 1, "DVD-A device/navigator file ID insertion disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdaudio/chapterfids", "create", &dvdifo_dvdaudio_enabled, 1) == -1) {
            if (verbose > 0)
                mme_log(3, "dvdifo_init", 377, 1, "Unable to get DVD-A IFO parser setting.");
            return -1;
        }
        if (!dvdifo_dvdaudio_enabled && verbose > 0)
            mme_log(5, "dvdifo_init", 381, 1, "DVD-A IFO parser disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdvideo/devicefid", "create", &dvdifo_dvdvideo_devicefid, 1) == -1) {
            if (verbose > 0)
                mme_log(3, "dvdifo_init", 387, 1, "Unable to get DVD-V device/navigator file ID insertion setting.");
            return -1;
        }
        if (!dvdifo_dvdvideo_devicefid && verbose > 0)
            mme_log(5, "dvdifo_init", 391, 1, "DVD-V device/navigator file ID insertion disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdvideo/chapterfids", "create", &dvdifo_dvdvideo_enabled, 1) == -1) {
            if (verbose > 0)
                mme_log(3, "dvdifo_init", 396, 1, "Unable to get DVD-V IFO parser setting.");
            return -1;
        }
        if (!dvdifo_dvdvideo_enabled && verbose > 0)
            mme_log(5, "dvdifo_init", 400, 1, "DVD-V IFO parser disabled.");
        if (conf_get_bool_from_attr("Database/Synchronization/MDS/dvdifo", "skipdurationzero", &dvdifo_skipdurationzero, 1) == -1 && verbose > 0)
            mme_log(3, "dvdifo_init", 406, 1, "Unable to get DVD zero duration setting.");
    }
    if (dvdifo_skipdurationzero) {
        if (verbose > 0)
            mme_log(5, "dvdifo_init", 412, 1, "DVD zero duration chapters/tracks will not be entered in DB.");
    } else if (verbose > 0)
        mme_log(5, "dvdifo_init", 414, 1, "DVD zero duration chapters/tracks will be entered in DB.");
    return 0;
}
