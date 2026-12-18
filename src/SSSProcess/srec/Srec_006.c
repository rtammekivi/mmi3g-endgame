/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1220_l { char p[1220]; int f; };
struct o48_l { char p[48]; int f; };
struct o600_l { char p[600]; int f; };
struct o64_l { char p[64]; int f; };
int FUN_08049454();
int FUN_0804956c();
int FUN_0804ab4c();
int FUN_080b24dc();
int FUN_080cbca8();
int FUN_080fe730();
int FUN_0810b150();
int FUN_0810b4dc();
int FUN_0810c528();
int FUN_0810c694();
int FUN_0810d094();
int FUN_0810d688();
int FUN_0810e440();
int FUN_0810e6a4();
int FUN_0810f050();
extern char d_0816110c[];
int FUN_0804adec();
struct o1084_l { char p[1084]; int f; };
struct o244_l { char p[244]; int f; };
int FUN_080b38d4();
int FUN_080c5c78();
int FUN_080cbc64();
int FUN_080fefe8();
int FUN_08105518();
int FUN_08106cbc();
unsigned short FUN_08107d98();
int FUN_081102a8();

void Srec_006(int v0) __asm__("FUN_080b3718");

void Srec_006(int v0)
{
    FUN_08049454(((struct o48_l *)v0)->f);
    ((struct o48_l *)v0)->f = 0;
    FUN_08049454(((struct o64_l *)v0)->f);
    ((struct o64_l *)v0)->f = 0;
    FUN_0804ab4c((v0 + 184), (v0 + 188));
    FUN_0810d094((v0 + 196), (v0 + 200));
    FUN_080b24dc((v0 + 216));
    FUN_0810e440((v0 + 204), (v0 + 208));
    FUN_0810e6a4((v0 + 212));
    FUN_0810b150((v0 + 220), (v0 + 224));
    FUN_0810c694((v0 + 228), (v0 + 232));
    FUN_0810d688((v0 + 236), (v0 + 240));
    FUN_080cbca8((v0 + 244));
    FUN_0810f050((v0 + 656));
    FUN_0810f050((v0 + 660));
    FUN_0810b4dc((v0 + 592));
    FUN_0810c528((v0 + 588));
    FUN_080fe730(v0);
    FUN_0804956c(((struct o600_l *)v0)->f);
    ((struct o1220_l *)v0)->f = 0;
}

void Srec_007(int v0) __asm__("FUN_080b38d4");

void Srec_007(int v0)
{
    FUN_0804adec(v0, (int)d_0816110c);
    FUN_0804adec(v0, 135663888);
    FUN_0804adec(v0, 135663892);
    FUN_0804adec(v0, 135663896);
    FUN_0804adec(v0, 135663900);
    FUN_0804adec(v0, 135663904);
}

int Srec_008(int v0) __asm__("FUN_080b3950");

int Srec_008(int v0)
{
    int v4;
    unsigned short v8;
    v4 = 0;
    if (FUN_08106cbc(((struct o1084_l *)v0)->f) != 0) {
        v4 = 21;
    }
    v8 = FUN_08107d98((v0 + 264));
    if (v8 != 0) {
        v4 = 21;
    }
    FUN_080fefe8((v0 + 4));
    FUN_081102a8((v0 + 528));
    FUN_080b38d4(((struct o600_l *)v0)->f);
    FUN_080c5c78((v0 + 248));
    FUN_08105518((v0 + 252));
    FUN_080cbc64(((struct o244_l *)v0)->f);
    return v4;
}
