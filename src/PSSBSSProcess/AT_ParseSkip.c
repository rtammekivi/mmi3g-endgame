/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATNode;
typedef int (*AT_ParseFn)(struct ATNode *node, const char *buf, int len, void *arg, int depth);

struct ATNode {
    unsigned int type;
    struct ATNode *next;
    const char **data;
};

char *StarRec_PAL_strrchr(const char *s, int c) __asm__("FUN_080491d4");
int AT_SelectParser(struct ATNode *node, int len, AT_ParseFn *out) __asm__("FUN_08157874");

int AT_ParseSkip(struct ATNode *node, const char *buf, int len, void *arg, int depth) __asm__("FUN_08158134");

int AT_ParseSkip(struct ATNode *node, const char *buf, int len, void *arg, int depth)
{
    int ret = 0;
    AT_ParseFn fn = 0;
    int more = 1;
    int i = 0;
    int rest;

    depth--;
    if (depth == -1)
        ret = 7;
    else if (node == 0)
        ret = 1;
    else if (buf == 0)
        ret = 1;
    else {
        while (more == 1) {
            if (i == len)
                more = 0;
            else if (StarRec_PAL_strrchr(*node->data, buf[i]) != 0)
                i++;
            else
                more = 0;
        }
        rest = len - i;
        ret = AT_SelectParser(node->next, rest, &fn);
        if (fn != 0)
            ret = fn(node->next, buf + i, rest, arg, depth);
    }
    return ret;
}
