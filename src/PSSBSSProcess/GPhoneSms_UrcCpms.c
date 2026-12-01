/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSmsCmd {
    int f0;
    int id;
};

struct GPhoneSms {
    int f0;
    int err;
    int f8;
    int ok;
    int f10;
    int f14;
    char pad18[0x3c - 0x18];
    void *job;
    void *job2;
    char pad44[0x134 - 0x44];
    struct GPhoneSmsCmd *cmd;
    int masks[3];
    char pad144[0x2a0 - 0x144];
    unsigned int mem[3];
    char pad2ac[0x2bc - 0x2ac];
    int alt[2];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSms_MemFromName(const char *name, unsigned int *mem) __asm__("FUN_081a87b4");

void GPhoneSms_UrcCpms(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a885c");

void GPhoneSms_UrcCpms(struct GPhoneSms *s, char **line, int *status)
{
    char name[12];
    int used = 0;
    int *masks = s->masks;
    int total = 0;
    unsigned int mem;
    int bad;
    int alt = 0;
    int *cnt;
    unsigned int *mp;
    int i;
    int k; int i2;
    int done;

    if (GPhoneJob_GetState(s->job) != 3) {
        if (s->job2 != 0 && GPhoneJob_GetState(s->job2) == 3) {
            if (s->cmd->id == 53)
                alt = 1;
        } else {
            s->f10 = 1;
            s->mem[0] = 12;
            s->mem[1] = 12;
            s->mem[2] = 12;
            return;
        }
    }
    if (**line == '"') {
        bad = 0;
        cnt = alt ? s->alt : masks;
        for (i = 0; i < 3; i++) {
            GPhoneParse_QuotedString(line, status, name, 10, ',');
            GPhoneParse_UInt(line, status, &used, ',');
            GPhoneParse_UInt(line, status, &total, ',');
            if (*status != 1 || GPhoneSms_MemFromName(name, &mem) != 0) {
                mem = 6;
                { register int one __asm__("r0") = 1; bad = one; }
                total = 0;
                used = 0;
            }
            if (i == 0 && s->f14 != 0) {
                cnt[1] = total;
                cnt[0] = used;
            } else {
                switch (i) {
                case 0:
                    mp = &s->mem[0];
                    break;
                case 1:
                    mp = &s->mem[1];
                    break;
                case 2:
                    mp = &s->mem[2];
                    break;
                default:
                    mp = 0;
                }
                if (GPhoneSms_MemFromName(name, mp) != 0)
                    *mp = 6;
            }
            if (bad)
                s->err = 1;
            else
                s->ok = 1;
        }
    } else if (**line == '(') {
        i2 = 0;
        ++*line;
        done = 0;
        do {
            do {
                GPhoneParse_QuotedString(line, status, name, 10, 0);
                if (GPhoneSms_MemFromName(name, &mem) == 0) {
                    k = 0;
                    if (i2 == 0)
                        k = 0;
                    else if (i2 == 1)
                        k = 1;
                    else if (i2 == 2)
                        k = 2;
                    masks[k] |= 1 << mem;
                }
                if (**line != ',')
                    done = 1;
                else
                    ++*line;
            } while (*status == 1 && !done);
            while (*status == 1 && GPhoneParse_Char(line, status, '(') == 0 && **line != 0)
                ++*line;
            __asm__ ("" : : "r"(i2)); i2++;
            done = 0;
        } while (i2 < 3);
        __asm__ ("" : : "r"(s)); __asm__ ("" : : "r"(line)); __asm__ ("" : : "r"(line)); if (*status != 1)
            s->err = 1;
    }
}
