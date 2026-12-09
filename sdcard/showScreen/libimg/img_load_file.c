#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "img.h"

__SRCVERSION("$IQ: img_load_file.c,v 1.13 $");

int img_load_file(img_lib_t ilib, const char *path, const img_decode_callouts_t *callouts, img_t *img)
{
    int fd, rc;
    io_stream_t *input;
    img_codec_t *codecs, *more, codec;
    size_t ncodecs, n;
    unsigned index;
    uintptr_t data;

    if ((fd = open(path, O_RDONLY)) != -1) {
        if ((input = io_open(IO_FD, 1, fd)) != NULL) {
            ncodecs = img_codec_list(ilib, NULL, 0, NULL, 0);
            if ((codecs = malloc(ncodecs * sizeof *codecs)) != NULL) {
                n = img_codec_list_byext(ilib, path, codecs, ncodecs);
                data = 0;
                if ((rc = img_decode_validate(codecs, n, input, &index)) == 0) {
                    codec = codecs[index];
                    if ((rc = img_decode_begin(codec, input, &data)) == 0) {
                        if ((rc = img_decode_frame(codec, input, callouts, img, &data)) == 0)
                            rc = img_decode_finish(codec, input, &data);
                        else
                            img_decode_finish(codec, input, &data);
                    }
                } else {
                    ncodecs -= n;
                    if ((more = malloc(ncodecs * sizeof *more)) != NULL) {
                        n = img_codec_list(ilib, more, ncodecs, codecs, n);
                        if (img_decode_validate(more, n, input, &index) == 0) {
                            codec = more[index];
                            if ((rc = img_decode_begin(codec, input, &data)) == 0) {
                                if ((rc = img_decode_frame(codec, input, callouts, img, &data)) == 0)
                                    rc = img_decode_finish(codec, input, &data);
                                else
                                    img_decode_finish(codec, input, &data);
                            }
                        }
                        free(more);
                    }
                }
                free(codecs);
            } else {
                rc = 6;
            }
            io_close(input);
        } else {
            rc = 6;
        }
        close(fd);
    } else {
        rc = 9;
    }
    return rc;
}
