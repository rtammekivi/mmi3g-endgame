/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct a2dp_codecInfo {
    unsigned char type;
    unsigned char *cfg;
};

int a2dp_codecParams(struct a2dp_codecInfo *info, int *channels, int *rate) __asm__("FUN_08204fd8");

int a2dp_codecParams(struct a2dp_codecInfo *info, int *channels, int *rate)
{
    int ret = 0;

    if (info == 0)
        goto done;
    if (info->cfg == 0)
        goto done;
    if (channels == 0)
        goto done;
    if (rate == 0)
        goto done;
    if (info->type == 0) {
        if (info->cfg[0] & 8)
            *channels = 1;
        else if (info->cfg[0] & 7)
            *channels = 2;
        else
            *channels = 0;
        if (*channels != 0) {
            if (info->cfg[0] & 0x10)
                *rate = 48000;
            else if (info->cfg[0] & 0x20)
                *rate = 44100;
            else if (info->cfg[0] & 0x40)
                *rate = 32000;
            else if (info->cfg[0] & 0x80)
                *rate = 16000;
            else
                *rate = 0;
        }
    } else if (info->type == 1) {
        if (info->cfg[0] & 8)
            *channels = 1;
        else if (info->cfg[0] & 7)
            *channels = 2;
        else
            *channels = 0;
        if (*channels != 0) {
            if (info->cfg[1] & 1)
                *rate = 48000;
            else if (info->cfg[1] & 2)
                *rate = 44100;
            else if (info->cfg[1] & 4)
                *rate = 32000;
            else if (info->cfg[1] & 8)
                *rate = 24000;
            else if (info->cfg[1] & 0x10)
                *rate = 22050;
            else if (info->cfg[1] & 0x20)
                *rate = 16000;
            else
                *rate = 0;
        }
    } else if (info->type == 2) {
        if (info->cfg[2] & 8)
            *channels = 1;
        else if (info->cfg[2] & 4)
            *channels = 2;
        else
            *channels = 0;
        if (*channels != 0) {
            if (info->cfg[2] & 0x10)
                *rate = 96000;
            else if (info->cfg[2] & 0x20)
                *rate = 88200;
            else if (info->cfg[2] & 0x40)
                *rate = 64000;
            else if (info->cfg[2] & 0x80)
                *rate = 48000;
            else if (info->cfg[1] & 1)
                *rate = 44100;
            else if (info->cfg[1] & 2)
                *rate = 32000;
            else if (info->cfg[1] & 4)
                *rate = 24000;
            else if (info->cfg[1] & 8)
                *rate = 22050;
            else if (info->cfg[1] & 0x10)
                *rate = 16000;
            else if (info->cfg[1] & 0x20)
                *rate = 12000;
            else if (info->cfg[1] & 0x40)
                *rate = 11025;
            else if (info->cfg[1] & 0x80)
                *rate = 8000;
            else
                *rate = 0;
        }
    } else if (info->type == 4) {
        if (info->cfg[0] & 0x10)
            *channels = 1;
        else if (info->cfg[0] & 0x0c)
            *channels = 2;
        else
            *channels = 0;
        if (*channels != 0) {
            if (info->cfg[1] & 0x10)
                *rate = 48000;
            else if (info->cfg[1] & 0x20)
                *rate = 44100;
            else
                *rate = 0;
        }
    } else {
        *channels = 0;
        *rate = 0;
        goto done;
    }
    if (*channels != 0 && *rate != 0)
        ret = 1;
    else {
        ret = 0;
        *channels = 0;
        *rate = 0;
    }
done:
    return ret;
}
