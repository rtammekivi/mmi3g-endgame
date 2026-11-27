#include "mmeint.h"

char dvdvideo_devicefid_create = 1;
char dvdaudio_devicefid_create = 1;

int none_getRating(void)
{
    return 1;
}

int none_init(void)
{
    void *e;

    if (verbose > 1)
        mme_log(5, "none_init", 32, 2, "Initializing MDS 'none'.");
    if ((e = conf_get_element("Database/Synchronization/MDS/dvdifo")) == 0)
        return 0;
    if (conf_get_bool_from_element_attr(e, "dvdaudio/devicefid", "create", &dvdaudio_devicefid_create, 1) == -1) {
        if (verbose > 0)
            mme_log(3, "none_init", 43, 1, "Unable to get DVD-A device/navigator file ID insertion setting.");
        return -1;
    }
    if (!dvdaudio_devicefid_create && verbose > 0)
        mme_log(5, "none_init", 47, 1, "DVD-A device/navigator file ID insertion disabled.");
    if (conf_get_bool_from_element_attr(e, "dvdvideo/devicefid", "create", &dvdvideo_devicefid_create, 1) == -1) {
        if (verbose > 0)
            mme_log(3, "none_init", 53, 1, "Unable to get DVD-V device/navigator file ID insertion setting.");
        return -1;
    }
    if (!dvdvideo_devicefid_create && verbose > 0)
        mme_log(5, "none_init", 57, 1, "DVD-V device/navigator file ID insertion disabled.");
    return 0;
}
