/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoaderCmd {
    char pad00[0x08];
    char *at;
};

struct GPhoneLoader {
    unsigned int flags;
    char pad04[0x1c - 0x04];
    char timer[0x60 - 0x1c];
    char sem[0x64 - 0x60];
    char mutex[0x188 - 0x64];
};

extern const char s_ATCLCC[] __asm__("s_08351f4c");

void FUN_08167560(void *s, const char *line) __asm__("FUN_08167560");
void FUN_081675a4(void *s, const char *line) __asm__("FUN_081675a4");
void FUN_08167898(void *m, const char *line) __asm__("FUN_08167898");
void FUN_0816798c(void *m, const char *line) __asm__("FUN_0816798c");
int FUN_081674ac(void *s, int n, int v) __asm__("FUN_081674ac");
int FUN_08163820(void *t, struct GPhoneLoaderCmd **cmd) __asm__("FUN_08163820");
int FUN_08167340(struct GPhoneLoaderCmd *cmd, int a, int b) __asm__("FUN_08167340");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

void GPhoneLoader_OnBRSF(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162ab8");
void GPhoneLoader_OnCHLD(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162ad0");
void GPhoneLoader_OnCIEV(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162ae8");
void GPhoneLoader_OnCIND(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162b00");
void GPhoneLoader_OnCLCC(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162b18");
void GPhoneLoader_OnOK(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162b34");
void GPhoneLoader_OnError(struct GPhoneLoader *l, const char *line) __asm__("FUN_08162b90");

void GPhoneLoader_OnBRSF(struct GPhoneLoader *l, const char *line)
{
    FUN_08167560(l->sem, line);
}

void GPhoneLoader_OnCHLD(struct GPhoneLoader *l, const char *line)
{
    FUN_081675a4(l->sem, line);
}

void GPhoneLoader_OnCIEV(struct GPhoneLoader *l, const char *line)
{
    FUN_08167898(l->mutex, line);
}

void GPhoneLoader_OnCIND(struct GPhoneLoader *l, const char *line)
{
    FUN_0816798c(l->mutex, line);
}

void GPhoneLoader_OnCLCC(struct GPhoneLoader *l, const char *line)
{
    FUN_081674ac(l->sem, 19, 1);
}

void GPhoneLoader_OnOK(struct GPhoneLoader *l, const char *line)
{
    struct GPhoneLoaderCmd *cmd;

    FUN_08163820(l->timer, &cmd);
    if (cmd != 0) {
        if (StarRec_PAL_strcmp(cmd->at, s_ATCLCC) == 0)
            FUN_081674ac(l->sem, 19, 1);
        FUN_08167340(cmd, 0, 100);
    }
}

void GPhoneLoader_OnError(struct GPhoneLoader *l, const char *line)
{
    struct GPhoneLoaderCmd *cmd;

    FUN_08163820(l->timer, &cmd);
    if (cmd != 0)
        FUN_08167340(cmd, 1, 100);
}
