/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void MotV3Hfp_IndSignal(struct MotV3Hfp *h, unsigned int n, int a, int v) __asm__("FUN_0818e298");

void MotV3Hfp_IndSignal(struct MotV3Hfp *h, unsigned int n, int a, int v)
{
    int rssi = 99;

    switch (v) {
    case 0: rssi = 0; break;
    case 1: rssi = 5; break;
    case 2: rssi = 9; break;
    case 3: rssi = 16; break;
    case 4: rssi = 21; break;
    case 5: rssi = 31; break;
    }
    GPhoneSrv_SetParam14(h->srv, rssi, -1);
}
