struct sbc {
    unsigned char bitpool;
    unsigned char freq;
    unsigned char mode;
    unsigned char alloc;
    unsigned char blocks;
    unsigned char subbands;
    unsigned char channels;
    char pad7;
    unsigned short bitcount;
    unsigned char crcCheck;
    unsigned char crc;
    unsigned char join[8];
    unsigned char sf[2][8];
    int scale[2][8];
    unsigned short levels[2][8];
    signed char bitneed[2][8];
    unsigned char bits[2][8];
    int sb_sample[16][2][8];
    unsigned short frameLen;
    int V[2][160];
    unsigned char buf[0x200];
    unsigned short need;
    unsigned short have;
    unsigned char *in;
    char padbb0[2];
    unsigned char state;
    char padbb3;
};

struct sbc_enc {
    unsigned char bitpool;
    unsigned char freq;
    unsigned char mode;
    unsigned char alloc;
    unsigned char blocks;
    unsigned char subbands;
    unsigned char channels;
    char pad7;
    unsigned short bitcount;
    unsigned char crcCheck;
    unsigned char crc;
    unsigned char join[8];
    unsigned char sf[2][8];
    int scale[2][8];
    unsigned short levels[2][8];
    signed char bitneed[2][8];
    unsigned char bits[2][8];
    int sb_sample[16][2][8];
    unsigned char sfSum[8];
    unsigned char sfDiff[8];
    int joint[16][2];
    short X[2][160];
    unsigned short pos[2];
    int t[16];
};

struct sbc_buf {
    unsigned char freq;
    unsigned char channels;
    unsigned short len;
    unsigned char *data;
};

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void sbc_reset(struct sbc *s) __asm__("FUN_08215bc4");
