/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhone;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneSrvInfo {
    int a;
    int b;
    int c;
};

struct GPhoneSrvCall {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct GPhoneSrv {
    struct GPhone *phone;
    int f4;
    unsigned b0 : 1;
    unsigned ready : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned active : 1;
    unsigned audio : 1;
    char padc[0x1bc4 - 0xc];
    struct GPhoneSrvInfo info;
    char pad1bd0[0x1bec - 0x1bd0];
    char f1bec[0x2c90 - 0x1bec];
    struct GPhoneSrvCall calls[7];
    struct GPhoneSrvCall lines[7];
    char pad4078[0x407c - 0x4078];
    unsigned int f407c;
    int f4080;
    char pad4084[0x40a4 - 0x4084];
    unsigned int f40a4;
    char pad40a8[0x40ac - 0x40a8];
    signed char f40ac;
    signed char f40ad;
    char pad40ae[0x40b0 - 0x40ae];
    int f40b0;
    unsigned int f40b4;
    unsigned int f40b8;
    char pad40bc[0x40f4 - 0x40bc];
    int f40f4;
    char pad40f8[0x40fc - 0x40f8];
    int f40fc;
    int f4100;
    char pad4104[0x4190 - 0x4104];
    int f4190;
    char pad4194[0x4250 - 0x4194];
    int f4250;
};

void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int GPhone_Dispatch(struct GPhone *g, struct GPhoneReq *req, int status, int arg) __asm__("FUN_08158dd4");
int GPhone_Complete(struct GPhone *g, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_08158e34");
void GPhoneSrv_ExecGetDevice(struct GPhoneSrv *s, struct GPhoneReq *req) __asm__("FUN_0815b200");

void GPhoneSrv_ExecGetDevice(struct GPhoneSrv *s, struct GPhoneReq *req)
{
    struct GPhoneParam p;

    if (!s->ready) {
        GPhone_Dispatch(s->phone, req, 3, 0);
    } else {
        StarRec_PAL_memcpy(req->arg, s->f1bec, 36);
        GPhone_Complete(s->phone, req, &p);
    }
}
