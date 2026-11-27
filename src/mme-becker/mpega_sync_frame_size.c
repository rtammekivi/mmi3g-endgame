struct mpega_b2 {
    unsigned char priv : 1;
    unsigned char padding : 1;
};

int mpega_count_frames(char *h, int len, int size, int pad);

int mpega_sync_frame_size(char *h, int len)
{
    int start = 24;
    int pad = 1;
    int found, j;
    int bit;

    if ((h[1] & 6) == 6)
        pad = 4;
    bit = ((struct mpega_b2 *)&h[2])->padding;
    while (start <= 0xb43) {
        found = 0;
        for (j = start; j < len; j++) {
            if (h[0] == h[j] && h[1] == h[j + 1]) {
                found = j;
                break;
            }
        }
        start = found + 1;
        found -= bit;
        if (found <= 0)
            return 0;
        if (mpega_count_frames(h, len, found, pad) <= 1)
            continue;
        return found;
    }
    return 0;
}
