/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATNode;
typedef int (*AT_ParseFn)(struct ATNode *node, const char *buf, int len, void *arg, int depth);

struct ATNode {
    unsigned int type;
    struct ATNode *next;
    const char **data;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int AT_SelectParser(struct ATNode *node, int len, AT_ParseFn *out) __asm__("FUN_08157874");

int AT_ParseLiteral(struct ATNode *node, const char *buf, int len, void *arg, int depth) __asm__("FUN_08157cfc");

int AT_ParseLiteral(struct ATNode *node, const char *buf, int len, void *arg, int depth)
{
    int ret = 0;
    AT_ParseFn fn = 0;
    unsigned int n;

    depth--;
    if (depth == -1)
        ret = 7;
    else if (node == 0)
        ret = 1;
    else if (buf == 0)
        ret = 1;
    else if (*node->data == 0)
        ret = 1;
    else if ((n = StarRec_PAL_strlen(*node->data)) == 0)
        ret = 1;
    else if (StarRec_PAL_strncmp(buf, *node->data, n) != 0)
        ret = 3;
    else {
        len -= n;
        ret = AT_SelectParser(node->next, len, &fn);
        if (fn != 0)
            ret = fn(node->next, buf + n, len, arg, depth);
    }
    return ret;
}
