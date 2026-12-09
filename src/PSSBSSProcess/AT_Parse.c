/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATNode;
struct ATArgs;
typedef int (*AT_ParseFn)(struct ATNode *node, const char *buf, int len, struct ATArgs *arg, int depth);

struct ATCmd {
    int id;
    const char *name;
    struct ATNode *node;
};

struct ATCmdSet {
    struct ATCmd **list;
    int depth;
    unsigned int f8;
};

struct ATCtx {
    struct ATCmdSet *cmds;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int AT_SelectParser(struct ATNode *node, int len, AT_ParseFn *out) __asm__("FUN_08157874");

int AT_Parse(struct ATCtx *at, const char *s, unsigned int len, int *cmd, struct ATArgs *args) __asm__("FUN_08157908");

int AT_Parse(struct ATCtx *at, const char *s, unsigned int len, int *cmd, struct ATArgs *const args)
{
    int ret = 5;
    AT_ParseFn fn = 0;
    int depth;
    int id = -1;
    unsigned int k;
    unsigned int n;
    int more;

    if (cmd != 0)
        *cmd = -1;
    if (at == 0)
        ret = 2;
    else if (s == 0)
        ret = 2;
    else if (len == 0)
        ret = 2;
    else if (cmd == 0)
        ret = 2;
    else if (args == 0)
        ret = 2;
    else {
        k = 0;
        more = at->cmds->list[0] != 0;
        while (more == 1) {
            n = StarRec_PAL_strlen(at->cmds->list[k]->name);
            if (StarRec_PAL_strncmp(at->cmds->list[k]->name, s, n) == 0) {
                id = at->cmds->list[k]->id;
                if (*cmd == -1)
                    *cmd = id;
                if (at->cmds->list[k]->node != 0) {
                    depth = at->cmds->depth;
                    ret = AT_SelectParser(at->cmds->list[k]->node, len - n, &fn);
                    if (fn != 0)
                        ret = fn(at->cmds->list[k]->node, s + n, len - n, args, depth);
                } else if (len != n)
                    ret = 3;
                else
                    ret = 0;
                if (ret == 3 && at->cmds->f8 == 0) {
                    k++;
                    more = at->cmds->list[k] != 0;
                } else {
                    more = 0;
                    if (ret == 0)
                        *cmd = id;
                }
            } else {
                k++;
                more = at->cmds->list[k] != 0;
            }
        }
    }
    return ret;
}
