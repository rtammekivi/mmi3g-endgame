/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CVideoLayoutC1Ev=0x08f76090 */
#include "CPDVDPlayerPresCtrl.h"

extern const CHBTraceInfo traceRequestSetVideoFormat __asm__("d_09cf8db4");
extern const char msgIllegalVideoStandard[] __asm__("s_095f7094");
extern const char msgVideoFormatMode[] __asm__("s_095f70e0");
extern const char msgVideoFormatSource[] __asm__("s_095f7114");
extern const char msgVideoFormatDest[] __asm__("s_095f715c");
extern const char msgVideoFormatFrame[] __asm__("s_095f71a0");

void CPDVDPlayerPresCtrl::requestSetVideoFormat(const int &format)
{
    CHBTrace trace(&traceRequestSetVideoFormat);
    int mode = 5;
    CVideoLayout layout;
    layout.m_srcTop = 0;
    layout.m_srcBottom = 575;
    layout.m_srcLeft = 0;
    layout.m_srcRight = 719;
    layout.m_dstTop = 0;
    layout.m_dstBottom = 479;
    layout.m_dstLeft = 0;
    layout.m_dstRight = 799;
    layout.m_width = 800;
    layout.m_height = 480;
    switch (m_video.standard) {
    case 1:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 2:
            layout.m_srcTop = 72;
            layout.m_srcBottom = 503;
            break;
        case 3:
            layout.m_srcTop = 41;
            layout.m_srcBottom = 534;
            break;
        case 4:
            layout.m_srcTop = 125;
            layout.m_srcBottom = 450;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 2:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 2:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 3:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 575;
            break;
        case 4:
            layout.m_srcTop = 70;
            layout.m_srcBottom = 505;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 3:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 2:
            layout.m_srcTop = 60;
            layout.m_srcBottom = 419;
            break;
        case 3:
            layout.m_srcTop = 34;
            layout.m_srcBottom = 445;
            break;
        case 4:
            layout.m_srcTop = 104;
            layout.m_srcBottom = 375;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 4:
        switch (format) {
        case 1:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 2:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 3:
            layout.m_srcTop = 0;
            layout.m_srcBottom = 479;
            break;
        case 4:
            layout.m_srcTop = 58;
            layout.m_srcBottom = 421;
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        break;
    case 0: {
        unsigned short height = 0;
        unsigned short width = 0;
        switch (format) {
        case 1:
        {
            unsigned x = m_video.info.m_width * 3 / 4;
            if (x > m_video.info.m_height)
                x = m_video.info.m_height;
            height = x;
            x = m_video.info.m_height * 4 / 3;
            if (x > m_video.info.m_width)
                x = m_video.info.m_width;
            width = x;
        }
            break;
        case 2:
        {
            unsigned x = m_video.info.m_width * 9 / 16;
            if (x > m_video.info.m_height)
                x = m_video.info.m_height;
            height = x;
            x = m_video.info.m_height * 16 / 9;
            if (x > m_video.info.m_width)
                x = m_video.info.m_width;
            width = x;
        }
            break;
        case 3:
        {
            unsigned x = m_video.info.m_width * 9 / 15;
            if (x > m_video.info.m_height)
                x = m_video.info.m_height;
            height = x;
            x = m_video.info.m_height * 15 / 9;
            if (x > m_video.info.m_width)
                x = m_video.info.m_width;
            width = x;
        }
            break;
        case 4:
        {
            unsigned x = m_video.info.m_width * 20 / 47;
            if (x > m_video.info.m_height)
                x = m_video.info.m_height;
            height = x;
            x = m_video.info.m_height * 47 / 20;
            if (x > m_video.info.m_width)
                x = m_video.info.m_width;
            width = x;
        }
            break;
        case 0:
        case 5:
            mode = 4;
            break;
        }
        unsigned short top = (m_video.info.m_height - height) / 2;
        unsigned short left = (m_video.info.m_width - width) / 2;
        layout.m_srcTop = top;
        layout.m_srcBottom = m_video.info.m_height - top - 1;
        layout.m_srcLeft = left;
        layout.m_srcRight = m_video.info.m_width - left - 1;
        break;
    }
    default:
        trace.error(msgIllegalVideoStandard);
        break;
    }
    switch (format) {
    case 1:
        layout.m_dstTop = 0;
        layout.m_dstBottom = 479;
        layout.m_dstLeft = 80;
        layout.m_dstRight = 720;
        break;
    case 2:
        layout.m_dstTop = 15;
        layout.m_dstBottom = 465;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 3:
        layout.m_dstTop = 0;
        layout.m_dstBottom = 479;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 4:
        layout.m_dstTop = 70;
        layout.m_dstBottom = 410;
        layout.m_dstLeft = 0;
        layout.m_dstRight = 799;
        break;
    case 0:
    case 5:
        mode = 4;
        break;
    }
    trace.info(msgVideoFormatMode, mode);
    trace.info(msgVideoFormatSource, layout.m_srcLeft, layout.m_srcRight, layout.m_srcTop, layout.m_srcBottom);
    trace.info(msgVideoFormatDest, layout.m_dstLeft, layout.m_dstRight, layout.m_dstTop, layout.m_dstBottom);
    trace.info(msgVideoFormatFrame, layout.m_width, layout.m_height);
    m_player->setVideoFormat(mode, layout);
    m_model->setVideoFormat(format);
}
