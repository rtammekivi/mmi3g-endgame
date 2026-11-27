/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATCmd {
    int id;
};

struct ATCmdSet {
    struct ATCmd **list;
    int f4;
    unsigned int f8;
};

struct ATCtx {
    struct ATCmdSet *cmds;
};

int AT_Init(struct ATCtx *at, struct ATCmdSet *cmds) __asm__("FUN_081577c0");

int AT_Init(struct ATCtx *at, struct ATCmdSet *cmds)
{
    unsigned int n = 0;
    int ret = 0;
    unsigned int i;
    unsigned int j;

    if (at == 0)
        ret = 2;
    else {
        at->cmds = 0;
        if (cmds == 0)
            ret = 2;
        else if (cmds->list == 0)
            ret = 2;
        else if (cmds->f8 > 1)
            ret = 2;
        else {
            at->cmds = cmds;
            while (cmds->list[n] != 0)
                n++;
            for (i = 0; i < n; i++)
                for (j = i + 1; j < n; j++)
                    if (cmds->list[i]->id == cmds->list[j]->id) {
                        ret = 6;
                        j = n;
                        i = n;
                    }
        }
        if (ret != 0)
            at->cmds = 0;
    }
    return ret;
}
