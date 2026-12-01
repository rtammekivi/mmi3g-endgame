/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_pbInfoArgs {
    void *model;
    int a;
    int b;
};

struct DAState {
    int opened;
    int protocol;
    int status;
    int f0c;
    struct DA_pbInfoArgs args;
    int f1c;
    int mode;
    int f24;
};

struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    struct DAState state;
};

int DataAccess_GetPhonebookInfo(struct DataAccess *m, struct DA_pbInfoArgs args, int d, int c, int **list,
                                int *count) __asm__("FUN_080bd3e8");

int sDataAccess_CheckPhonebookType(struct DataAccess *m, unsigned int type) __asm__("FUN_080bd738");

int sDataAccess_CheckPhonebookType(struct DataAccess *m, unsigned int type)
{
    int ret = 0;
    int *list = 0;
    unsigned int flags = 0;
    int ok;

    if (m != 0 && m->owner != 0) {
        if (DataAccess_GetPhonebookInfo(m, m->state.args, m->state.f24, m->state.mode, &list, (int *)&flags) != 0)
            ret = 1;
        else {
            ok = 0;
            switch (type) {
            case 0:
                if (flags & 0x1 || flags & 0x200000)
                    ok = 1;
                break;
            case 1:
                if (flags & 0x2 || flags & 0x10000)
                    ok = 1;
                break;
            case 2:
                if (flags & 0x4 || flags & 0x40000 || flags & 0x800000 || flags & 0x100000 || flags & 0x2000000)
                    ok = 1;
                break;
            case 3:
                if (flags & 0x8 || flags & 0x40000)
                    ok = 1;
                break;
            case 4:
                if (flags & 0x10 || flags & 0x80000 || flags & 0x1000000 || flags & 0x100000 || flags & 0x2000000)
                    ok = 1;
                break;
            case 5:
                if (flags & 0x20 || flags & 0x20000 || flags & 0x400000 || flags & 0x100000 || flags & 0x2000000)
                    ok = 1;
                break;
            case 6:
                if (flags & 0x80)
                    ok = 1;
                break;
            case 7:
                if (flags & 0x100)
                    ok = 1;
                break;
            case 8:
                if (flags & 0x200)
                    ok = 1;
                break;
            case 9:
                if (flags & 0x400)
                    ok = 1;
                break;
            case 10:
                if (flags & 0x800)
                    ok = 1;
                break;
            }
            if (ok != 1)
                ret = 1;
        }
    }
    return ret;
}
