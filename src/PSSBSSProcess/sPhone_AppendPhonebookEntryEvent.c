/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhonePbEntryEvent {
    char pad00[0x14];
    int valid;
    int pbType;
    char name[0x44 - 0x1c];
    int state;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendPhonebookEntryEvent(void *gcf, struct sPhonePbEntryEvent *ev) __asm__("FUN_0813c6e4");

extern const char pb_typeSM[] __asm__("s_08325154");
extern const char pb_typeME[] __asm__("s_08325160");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char d_083326ef[] __asm__("d_083326ef");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char pbe_inserted[] __asm__("s_083326f4");
extern const char pbe_deleted[] __asm__("s_0833270c");
extern const char pbe_changed[] __asm__("s_08332724");
extern const char pbe_unknown[] __asm__("s_0833273c");
extern const char id_state[] __asm__("s_0831cefc");

int sPhone_AppendPhonebookEntryEvent(void *gcf, struct sPhonePbEntryEvent *ev)
{
    int err = 0;
    const char *s;

    if (gcf == 0)
        err = 2;
    else if (ev == 0)
        err = 2;
    else if (ev->valid == 1) {
        if (ev->pbType == 0)
            s = pb_typeSM;
        else if (ev->pbType == 1)
            s = pb_typeME;
        else
            s = d_0830d8e2 + 2;
        if (GCFStruct_AppendIdentFV(gcf, d_083326ef + 1, s) != 0)
            err = 1;
        if (GCFStruct_AppendStringFV(gcf, id_name, ev->name) != 0)
            err = 1;
        switch (ev->state) {
        case 0: s = pbe_deleted; break;
        case 1: s = pbe_inserted; break;
        case 2: s = pbe_changed; break;
        default: s = pbe_unknown; break;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_state, s) != 0)
            err = 1;
    }
    return err;
}
