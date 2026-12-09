/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct PscStep;

struct PscJob {
    void *list;
    char pad4[8];
    int f12;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x58 - 0x8];
    unsigned char info[0x1cc - 0x58];
    char tasks[0x38c - 0x1cc];
    unsigned int f38c;
    char pad390[0x39c - 0x390];
    char stepJob[0x1010 - 0x39c];
    unsigned char f1010;
    unsigned char f1011;
    unsigned char f1012;
    char pad1013;
    int f1014;
    char pad1018[0x1034 - 0x1018];
    int state;
    char pad1038[0x103c - 0x1038];
    unsigned int f103c;
    int f1040;
    char pad1044[0x104c - 0x1044];
    unsigned char f104c;
    unsigned char f104d;
    unsigned char f104e;
    unsigned char f104f;
    unsigned char f1050;
    unsigned char f1051;
    unsigned char f1052;
    unsigned char f1053;
    unsigned char f1054;
    unsigned char f1055;
    char pad1056[0x10c0 - 0x1056];
    unsigned char f10c0[6];
    char pad10c6[0x10d0 - 0x10c6];
    unsigned char f10d0;
    unsigned char f10d1;
};

extern const struct PscStep Psc_InitSteps[] __asm__("d_083b38a8");

unsigned short Psc_FrameType(unsigned char *f) __asm__("FUN_08185ea8");
unsigned short Psc_StartJob(struct Psc *d, void *job, const struct PscStep *step) __asm__("FUN_08181a64");
void Psc_ResetState(struct Psc *d, unsigned char sim) __asm__("FUN_08185c84");
void Psc_SetParam3(struct Psc *d, int v) __asm__("FUN_08180bd0");
void Psc_SetParam9(struct Psc *d, int v) __asm__("FUN_08180c00");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
void Psc_InitSeqStep(struct Psc *d, unsigned int status) __asm__("FUN_08181b10");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int GPhoneTask_Restart(void *l, struct PscJob *j) __asm__("FUN_081635b0");
int PscJob_GetCb(struct PscJob *job, void (**cb)(struct Psc *d, unsigned int status)) __asm__("FUN_081a19a8");

int Psc_HandleFrame(struct Psc *d, unsigned char *f) __asm__("FUN_08185ec8");

int Psc_HandleFrame(struct Psc *d, unsigned char *f)
{
    unsigned int ret = 4;
    int res = 0;
    unsigned int type = Psc_FrameType(f);
    unsigned int i = 0;
    unsigned char *p = f;
    unsigned char *info = d->info;
    unsigned int j;
    int state;
    unsigned short v;
    char c;
    struct PscJob *job;
    void (*cb)(struct Psc *d, unsigned int status);

    if (d->f104c != 0)
        if (type != 0x180) {
            d->f104c = 0;
            d->f1040 = 8;
        }
    state = d->state;
    if (state != 0) {
        switch ((unsigned int)p[2]) {
        case 1:
            ret = 0;
            if (state == 2) {
                Psc_StartJob(d, d->stepJob, Psc_InitSteps);
                d->state = 3;
                ret = 4;
            }
            break;
        case 3:
            for (j = 0; j < 10; j++)
                info[j] = p[3 + i++];
            for (j = 0; j < 2; j++)
                info[10 + j] = p[3 + i++];
            for (j = 0; j < 2; j++)
                info[12 + j] = p[3 + i++];
            info[14] = p[3 + i++];
            for (j = 0; j < 3; j++)
                info[15 + j] = p[3 + i++];
            for (j = 0; j < 4; j++)
                info[18 + j] = p[3 + i++];
            ret = 0;
            break;
        case 5:
            for (j = 0; j < 6; j++)
                info[j] = p[3 + i++];
            for (j = 0; j < 20; j++)
                info[6 + j] = p[3 + i++];
            ret = 0;
            break;
        case 9:
            info[0] = p[3 + i];
            ret = 0;
            break;
        case 0xff:
            ret = 0;
            break;
        }
    } else {
        switch (type) {
        case 0x000:
        case 0x002:
            ret = 5;
            res = 1;
            break;
        case 0x001:
        case 0x003:
        case 0x110:
        case 0x113:
        case 0x116:
        case 0x120:
        case 0x123:
        case 0x126:
        case 0x132:
        case 0x140:
        case 0x142:
        case 0x144:
        case 0x148:
        case 0x14c:
        case 0x150:
        case 0x15a:
        case 0x170:
        case 0x172:
        case 0x174:
        case 0x176:
        case 0x178:
        case 0x17a:
        case 0x17c:
        case 0x17e:
        case 0x200:
        case 0x202:
        case 0x204:
        case 0x20a:
        case 0x20c:
        case 0x20e:
        case 0x210:
        case 0x212:
        case 0x216:
        case 0x218:
        case 0x21a:
        case 0x300:
            break;
        case 0x111:
            d->f104f = 1;
            ret = 0;
            break;
        case 0x112:
            d->f104f = 1;
            ret = 4;
            break;
        case 0x114:
            d->f104f = 0;
            ret = 0;
            break;
        case 0x115:
            d->f104f = 0;
            ret = 4;
            break;
        case 0x117:
            d->f104f = f[7];
            ret = 0;
            break;
        case 0x121:
            d->f1051 = 1;
            d->f1055 = 1;
            GPhoneSrv_SetSimState(d->srv, 5);
            ret = 0;
            break;
        case 0x122:
            d->f1051 = 1;
            d->f1055 = 1;
            GPhoneSrv_SetSimState(d->srv, 5);
            d->f10d1 = 0;
            ret = 4;
            break;
        case 0x124:
            d->f1051 = 0;
            GPhoneSrv_SetSimState(d->srv, 3);
            Psc_ResetState(d, 0);
            ret = 0;
            break;
        case 0x125:
            d->f1051 = 0;
            d->f1052 = 0;
            d->f1053 = 0;
            d->f1054 = 0;
            GPhoneSrv_SetSimState(d->srv, 3);
            Psc_ResetState(d, 0);
            ret = 4;
            break;
        case 0x127:
            d->f1051 = f[7];
            if (f[7] == 1) {
                d->f1055 = 1;
                GPhoneSrv_SetSimState(d->srv, 5);
            } else {
                d->f1052 = 0;
                d->f1053 = 0;
                d->f1054 = 0;
                GPhoneSrv_SetSimState(d->srv, 3);
                Psc_ResetState(d, 0);
            }
            ret = 0;
            break;
        case 0x130:
            d->f1050 = 1;
            Psc_SetParam3(d, 3);
            ret = 4;
            break;
        case 0x131:
            d->f1050 = 0;
            d->f1051 = 0;
            d->f1055 = 0;
            d->f1052 = 0;
            d->f1053 = 0;
            d->f1054 = 0;
            Psc_SetParam3(d, 2);
            Psc_ResetState(d, 1);
            ret = 4;
            break;
        case 0x133:
            d->f1050 = f[7];
            if (f[7] == 1)
                Psc_SetParam3(d, 3);
            else
                Psc_SetParam3(d, 2);
            ret = 0;
            break;
        case 0x145:
            d->f104d = 1;
            ret = 0;
            break;
        case 0x149:
            d->f10c0[0] = f[22];
            d->f10c0[1] = f[21];
            d->f10c0[2] = f[20];
            d->f10c0[3] = f[19];
            d->f10c0[4] = f[18];
            d->f10c0[5] = f[17];
            Psc_SetParam9(d, ((d->f10c0[1] >> 5) ^ 1) & 1);
            ret = 0;
            break;
        case 0x151:
            d->f104e = 1;
            ret = 0;
            break;
        case 0x158:
            ret = 4;
            break;
        case 0x159:
            ret = 4;
            break;
        case 0x160:
            d->f10d0 = f[7];
            GPhoneSrv_SetParam14(d->srv, f[7] * 6, 0);
            ret = 4;
            break;
        case 0x180:
            d->f104c = 1;
            d->f104d = 0;
            d->f104e = 0;
            d->f1050 = 0;
            d->f1051 = 0;
            d->f1052 = 0;
            d->f1053 = 0;
            d->f1054 = 0;
            Psc_SetParam3(d, 0);
            ret = 4;
            break;
        case 0x190:
            v = f[7] << 8;
            v += f[8];
            if (f[9] == 1)
                if (v == 0x120 || v == 0x123 || v == 0x110 || v == 0x113)
                    d->f1050 = 0;
            ret = 1;
            break;
        case 0x191:
            ret = 3;
            break;
        case 0x192:
            ret = 2;
            break;
        case 0x203:
            ret = 0;
            info[1] = f[7];
            break;
        case 0x20b:
            ret = 0;
            info[2] = f[7];
            break;
        case 0x20f:
            ret = 0;
            info[3] = f[7];
            break;
        case 0x213:
            c = f[7];
            info[0] = c;
            ret = 0;
            if ((unsigned char)(c - 2) <= 1)
                if (d->f38c > 0xfd)
                    Psc_InitSeqStep(d, 0);
            break;
        case 0x217:
            info[0] = f[7];
            info[1] = f[8];
            ret = 0;
            for (j = 0; j < 5; j++)
                info[2 + j] = f[9 + j];
            for (j = 0; j < 2; j++)
                info[7 + j] = f[14 + j];
            for (j = 0; j < 2; j++)
                info[9 + j] = f[16 + j];
            info[11] = f[18];
            for (j = 0; j < 3; j++)
                info[12 + j] = f[19 + j];
            break;
        case 0x219:
            ret = 0;
            for (j = 0; j < 4; j++) {
                unsigned char *s = f - j;
                s += 10;
                info[15 + j] = *s;
            }
            break;
        case 0x141:
            ret = 0;
            break;
        case 0x143:
            ret = 0;
            break;
        case 0x14d:
            ret = 0;
            break;
        case 0x15b:
            ret = 0;
            break;
        case 0x171:
            ret = 0;
            break;
        case 0x173:
            ret = 0;
            break;
        case 0x175:
            ret = 0;
            break;
        case 0x177:
            ret = 0;
            break;
        case 0x179:
            ret = 0;
            break;
        case 0x17b:
            ret = 0;
            break;
        case 0x17d:
            ret = 0;
            break;
        case 0x17f:
            ret = 0;
            break;
        case 0x201:
            ret = 0;
            break;
        case 0x205:
            ret = 0;
            break;
        case 0x20d:
            ret = 0;
            break;
        case 0x211:
            ret = 0;
            break;
        case 0x21b:
            ret = 0;
            break;
        case 0x400:
            d->f1010 = 0;
            d->f1011 = 0;
            d->f1012 = 0;
            d->f1014 = 0;
            ret = 6;
            break;
        case 0x401:
            d->f1010 = 0;
            d->f1011 = 1;
            ret = 6;
            break;
        case 0x402:
            ret = 6;
            break;
        case 0x403:
            ret = 6;
            break;
        default:
            ret = 6;
            break;
        }
    }
    switch (ret) {
    case 0:
    case 1:
    case 2:
        GPhoneTask_GetCurrent(d->tasks, &job);
        if (job != 0) {
            GPhoneTask_Remove(d->tasks, job, 0);
            job->list = 0;
            job->f12 = 0;
            PscJob_GetCb(job, &cb);
            if (cb != 0)
                cb(d, ret);
        }
        break;
    case 3:
        GPhoneTask_GetCurrent(d->tasks, &job);
        if (job != 0)
            GPhoneTask_Restart(d->tasks, job);
        break;
    case 4:
        d->f103c = StarRec_PAL_GetTickCount() + 50;
        break;
    }
    d->f104d = 1;
    return res;
}
