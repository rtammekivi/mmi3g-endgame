/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct GPhoneSrvLine {
    char pad0[0x164];
    int f164;
    char pad168[0x16c - 0x168];
};

struct GPhoneSrv {
    char pad0[0x3684];
    struct GPhoneSrvLine lines[7];
    char pad4078[0x4190 - 0x4078];
    int imsiSet;
    char pad4194[0x4218 - 0x4194];
    int strBSet;
    char pad421c[0x4250 - 0x421c];
    int strCSet;
};

extern const char s_empty[] __asm__("d_08350d12+10");

int GPhoneSrv_SetAudio(struct GPhoneSrv *s, int on) __asm__("FUN_0815ad48");
int GPhoneSrv_SetParam8(struct GPhoneSrv *s, int on) __asm__("FUN_0815adcc");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam18(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae58");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");
int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");
int GPhoneSrv_SetNumber(struct GPhoneSrv *s, const char *number, int a, int b, int c) __asm__("FUN_0815bb38");
int GPhoneSrv_SetParam23(struct GPhoneSrv *s, int v) __asm__("FUN_0815b05c");
int GPhoneSrv_SetParam5(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815b08c");
int GPhoneSrv_SetParam27(struct GPhoneSrv *s, int v) __asm__("FUN_0815b0d0");
int GPhoneSrv_SetImsi(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815bab0");
int GPhoneSrv_SetStrB(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815ba78");
int GPhoneSrv_SetStrC(struct GPhoneSrv *s, const char *str) __asm__("FUN_0815ba40");

void GPhoneSrv_Reset(struct GPhoneSrv *s) __asm__("FUN_0815c784");

void GPhoneSrv_Reset(struct GPhoneSrv *s)
{
    struct GPhoneSrvOperIn op;
    int i;

    op.mccMnc[0] = 0;
    op.longName[0] = 0;
    op.shortName[0] = 0;
    op.code = 4;
    GPhoneSrv_SetAudio(s, 0);
    GPhoneSrv_SetParam8(s, 0);
    GPhoneSrv_SetParam6(s, 0);
    GPhoneSrv_SetSimState(s, 0);
    GPhoneSrv_SetParam17(s, 0);
    GPhoneSrv_SetParam18(s, 0);
    GPhoneSrv_SetParam7(s, 0);
    for (i = 7; i != 0; i--) {
        GPhoneSrv_SetLineState(s, i, 0);
        s->lines[i].f164 = 0;
    }
    GPhoneSrv_SyncLines(s);
    GPhoneSrv_SetRegState(s, 4);
    GPhoneSrv_SetOperator(s, &op);
    GPhoneSrv_SetParam14(s, -1, -1);
    GPhoneSrv_SetParam15(s, -1);
    GPhoneSrv_SetNumber(s, s_empty, 0, 0, 0);
    GPhoneSrv_SetParam23(s, 0);
    GPhoneSrv_SetParam5(s, 0);
    GPhoneSrv_SetParam27(s, 0);
    GPhoneSrv_SetImsi(s, s_empty);
    GPhoneSrv_SetStrB(s, s_empty);
    GPhoneSrv_SetStrC(s, s_empty);
    s->imsiSet = 0;
    s->strBSet = 0;
    s->strCSet = 0;
}
