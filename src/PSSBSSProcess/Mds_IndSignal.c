/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b4 - 0x8];
    unsigned char flags[0xb30 - 0x1b4];
    char fb30[4];
};

int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");

void Mds_IndSignal(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178994");

void Mds_IndSignal(struct Mds *h, unsigned int n, int a, int v)
{
    int rssi = -1;

    FUN_081a3788(h->fb30);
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
