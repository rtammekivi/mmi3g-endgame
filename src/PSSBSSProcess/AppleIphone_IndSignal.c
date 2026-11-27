/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x938 - 0x94];
    char csq[4];
};

int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void AppleIphone_IndSignal(struct AppleIphone *h, unsigned int n, int a, int v) __asm__("FUN_0819c3e0");

void AppleIphone_IndSignal(struct AppleIphone *h, unsigned int n, int a, int v)
{
    int rssi = -1;

    FUN_081a3788(h->csq);
    if (GPhoneFlags_TestBit(h->flags, 22) == 0) {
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
}
