/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATNode;
typedef int (*AT_ParseFn)(struct ATNode *node, const char *buf, int len, void *arg, int depth);

struct ATNode {
    unsigned int type;
    struct ATNode *next;
    struct ATNode **sub;
};

int AT_SelectParser(struct ATNode *node, int len, AT_ParseFn *out) __asm__("FUN_08157874");

int AT_ParseOptional(struct ATNode *node, const char *buf, int len, void *arg, int depth) __asm__("FUN_08157da0");

int AT_ParseOptional(struct ATNode *node, const char *buf, int len, void *arg, int depth)
{
    int ret = 0;
    AT_ParseFn fn = 0;

    depth--;
    if (depth == -1)
        ret = 7;
    else if (node == 0)
        ret = 1;
    else {
        ret = AT_SelectParser(*node->sub, len, &fn);
        if (fn != 0)
            ret = fn(*node->sub, buf, len, arg, depth);
        if (ret == 3) {
            ret = AT_SelectParser(node->next, len, &fn);
            if (fn != 0)
                ret = fn(node->next, buf, len, arg, depth);
        }
    }
    return ret;
}
