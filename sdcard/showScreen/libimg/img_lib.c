#include <stdlib.h>
#include "img.h"

__SRCVERSION("$IQ$");

int img_lib_attach(img_lib_t *ilib)
{
    const char *cfgfile;

    if ((*ilib = calloc(1, sizeof **ilib)) != NULL) {
        if ((cfgfile = getenv("LIBIMG_CFGFILE")) == NULL)
            cfgfile = "/etc/system/config/img.conf";
        return img_cfg_read(*ilib, cfgfile);
    }
    return 6;
}

void img_lib_detach(img_lib_t ilib)
{
    struct codec *c;

    if (ilib != NULL) {
        while ((c = ilib->codecs) != NULL) {
            ilib->codecs = c->next;
            codec_release(c);
        }
        free(ilib);
    }
}
