/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATNode;
typedef int (*AT_ParseFn)(struct ATNode *node, const char *buf, int len, void *arg, int depth);

struct ATParam {
    unsigned int type;
    const char *set;
};

struct ATNode {
    unsigned int type;
    struct ATNode *next;
    struct ATParam *param;
};

char *StarRec_PAL_strrchr(const char *s, int c) __asm__("FUN_080491d4");
int AT_SelectParser(struct ATNode *node, int len, AT_ParseFn *out) __asm__("FUN_08157874");
int AT_ArgsAppendInt(void *a, unsigned int v) __asm__("FUN_08158454");
int AT_ArgsAppendType(void *a, unsigned int v) __asm__("FUN_08158708");
int AT_ArgsAppendString(void *a, const char *s, unsigned int n) __asm__("FUN_08158244");

int AT_ParseParam(struct ATNode *node, const char *buf, int len, void *arg, int depth) __asm__("FUN_08157e34");

int AT_ParseParam(struct ATNode *node, const char *buf, int len, void *arg, int depth)
{
    int ret = 0;
    unsigned int val = 0;
    unsigned int i = 0;
    int more = 1;
    AT_ParseFn fn = 0;
    int r;
    unsigned int p, n;

    depth--;
    if (depth == -1)
        ret = 7;
    else if (node == 0)
        ret = 1;
    else if (buf == 0)
        ret = 1;
    else switch (node->param->type) {
    case 1:
        while (more == 1) {
            if (i != len && (unsigned char)(buf[i] - '0') <= 9) {
                if (val == 0)
                    val = buf[i] - '0';
                else {
                    n = val + val;
                    if (val < n) {
                        p = n;
                        n = val;
                        n <<= 2;
                        if (p < n) {
                            p = n;
                            n = n + n;
                            if (p < n) {
                                p = n;
                                n = n + (val << 1);
                                if (p < n) {
                                    p = n;
                                    n = n + (unsigned char)buf[i] - '0';
                                    if (p <= n)
                                        val = n;
                                    else {
                                        val = 0;
                                        ret = 8;
                                        more = 0;
                                    }
                                } else {
                                    val = 0;
                                    ret = 8;
                                    more = 0;
                                }
                            } else {
                                val = 0;
                                ret = 8;
                                more = 0;
                            }
                        } else {
                            val = 0;
                            ret = 8;
                            more = 0;
                        }
                    } else {
                        val = 0;
                        ret = 8;
                        more = 0;
                    }
                }
                i++;
            } else
                more = 0;
        }
        if (ret != 0)
            break;
        ret = AT_SelectParser(node->next, len - i, &fn);
        if (fn != 0)
            ret = fn(node->next, buf + i, len - i, arg, depth);
        if (ret != 0)
            break;
        if (i != 0)
            r = AT_ArgsAppendInt(arg, val);
        else
            r = AT_ArgsAppendType(arg, 2);
        if (r != 0) {
            if (r == 4)
                ret = 4;
            else
                ret = 1;
        }
        break;
    case 0:
        while (more == 1) {
            if (i == len) {
                if (ret == 0) {
                    ret = AT_SelectParser(node->next, 0, &fn);
                    if (fn != 0)
                        ret = fn(node->next, buf + i, 0, arg, depth);
                }
                more = 0;
            } else if (i == 0) {
                if (buf[0] == '"') {
                    i = 1;
                    ret = 3;
                } else {
                    ret = AT_SelectParser(node->next, len, &fn);
                    if (fn != 0)
                        ret = fn(node->next, buf, len, arg, depth);
                    more = 0;
                }
            } else if (buf[i] == '"') {
                i++;
                ret = AT_SelectParser(node->next, len - i, &fn);
                if (fn != 0)
                    ret = fn(node->next, buf + i, len - i, arg, depth);
                if (ret == 0)
                    more = 0;
                else if (ret != 3)
                    more = 0;
            } else
                i++;
        }
        if (ret != 0)
            break;
        if (i == 0)
            r = AT_ArgsAppendType(arg, 1);
        else
            r = AT_ArgsAppendString(arg, buf + 1, i - 2);
        if (r != 0) {
            if (r == 4)
                ret = 4;
            else
                ret = 1;
        }
        break;
    case 2:
        while (more == 1) {
            if (i == len)
                more = 0;
            else if (StarRec_PAL_strrchr(node->param->set, buf[i]) != 0)
                i++;
            else
                more = 0;
        }
        ret = AT_SelectParser(node->next, len - i, &fn);
        if (fn != 0)
            ret = fn(node->next, buf + i, len - i, arg, depth);
        if (ret != 0)
            break;
        if (i == 0)
            r = AT_ArgsAppendType(arg, 1);
        else
            r = AT_ArgsAppendString(arg, buf, i);
        if (r != 0) {
            if (r == 4)
                ret = 4;
            else
                ret = 1;
        }
        break;
    case 3:
        while (more == 1) {
            if (i == len) {
                ret = 3;
                more = 0;
            } else {
                if (StarRec_PAL_strrchr(node->param->set, buf[i]) != 0) {
                    more = 0;
                    i++;
                } else
                    i++;
            }
        }
        if (ret != 0)
            break;
        ret = AT_SelectParser(node->next, len - i, &fn);
        if (fn != 0)
            ret = fn(node->next, buf + i, len - i, arg, depth);
        if (ret != 0)
            break;
        if (i <= 1)
            r = AT_ArgsAppendType(arg, 1);
        else
            r = AT_ArgsAppendString(arg, buf, i - 1);
        if (r != 0) {
            if (r == 4)
                ret = 4;
            else
                ret = 1;
        }
        break;
    default:
        ret = 3;
        break;
    }
    return ret;
}
