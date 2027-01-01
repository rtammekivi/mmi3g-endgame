#ifndef H264BPDEC_H
#define H264BPDEC_H

#include "video_codec.h"

typedef struct {
    Codec codec;
    VideoHandle *handle;
    unsigned unknown_508;
    unsigned short unknown_512;
    unsigned short width;
    unsigned short height;
    VideoParams params;
    void *input_buffers[3];
    int input_sizes[3];
    void *output_buffers[3];
    int output_sizes[3];
    XDM_BufDesc input;
    XDM_BufDesc output;
    unsigned unknown_840[3];
    unsigned unknown_852;
    unsigned frame_needed;
    unsigned unknown_860;
#ifdef IMPROVED
    struct AvcHigh *high;
    unsigned high_state;
    long long pts;
#endif
} H264BpDecoder;

#endif
