/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUpProcList;

struct DialUpConnParams {
    char *device;
    char *number;
    char *username;
    char *password;
};

extern const char s_csdChat[] __asm__("s_08351e14");
extern const char s_pppdCmd[] __asm__("s_08351ca4");

int DialUp_ProcListContains(struct DialUpProcList *l, const char *name) __asm__("FUN_0816169c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *DialUp_FormatAlloc(const char *fmt, int extra, ...) __asm__("FUN_0816180c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int DialUp_Spawn(const char *cmd, struct DialUpProcList *l, const char *name) __asm__("FUN_08161b3c");
int DialUp_StartCSD(struct DialUpConnParams *p, struct DialUpProcList **pl) __asm__("FUN_08161d0c");

int DialUp_StartCSD(struct DialUpConnParams *p, struct DialUpProcList **pl)
{
    struct DialUpProcList *l = *pl;
    char *chat;
    char *cmd;
    int ret;

    if (DialUp_ProcListContains(l, p->device) == 1)
        return 4;
    chat = DialUp_FormatAlloc(s_csdChat, StarRec_PAL_strlen(p->number), p->number);
    if (chat == 0)
        return 5;
    cmd = internStarRec_PAL_malloc(StarRec_PAL_strlen(p->device) + StarRec_PAL_strlen(chat)
                                   + StarRec_PAL_strlen(p->username) + StarRec_PAL_strlen(p->password) + 0xda);
    if (cmd == 0) {
        internStarRec_PAL_free(chat);
        return 5;
    }
    if (sprintf(cmd, s_pppdCmd, p->device, chat, p->username, p->password) < 0) {
        internStarRec_PAL_free(cmd);
        internStarRec_PAL_free(chat);
        return 5;
    }
    internStarRec_PAL_free(chat);
    ret = DialUp_Spawn(cmd, l, p->device);
    internStarRec_PAL_free(cmd);
    return ret;
}
