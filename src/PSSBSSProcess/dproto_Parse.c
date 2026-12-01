/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_node {
    int f0;
    int f4;
    int type;
    const char *name;
    int nameLen;
    char pad20[12];
    struct dproto_node *next;
};

struct dproto_tag {
    int id;
    const char *str;
    int len;
    void (*fn)(void);
};

extern struct dproto_tag dproto_tags[] __asm__("d_0839f4d8");

int dproto_ParseNode(const char *data, int len, struct dproto_node **node, const char **rest, int *restLen) __asm__("FUN_080af39c");
int dproto_FreeList(struct dproto_node **head) __asm__("FUN_080aec34");
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");

int dproto_Parse(const char *data, int len, struct dproto_node **list, const char **rest, int *restLen) __asm__("FUN_080afaf8");

int dproto_Parse(const char *src, int srcLen, struct dproto_node **head, const char **rest, int *restLen)
{
    const char *data;
    int len;
    register struct dproto_node **list __asm__ ("r11");
    int n;
    int i;

    if (head == 0 || rest == 0)
        goto fail;
    if (restLen == 0)
        goto fail;
    if (src == 0) {
        { register int z __asm__ ("r0") = 0; *rest = (const char *)z; *restLen = z; }
        return -1;
    }
    if (0) {
fail:
        return -2;
    }
    data = src;
    len = srcLen;
    list = head;
    for (;;) {
        n = dproto_ParseNode(data, len, list, rest, restLen);
        if (n < 0) {
            *rest = data;
            *restLen = len;
            if (dproto_FreeList(list) != 0)
                return -2;
            return n;
        }
        (*list)->type = -1;
        for (i = 0; dproto_tags[i].id != -1; i++) {
            if (dproto_MemCompare(dproto_tags[i].str, dproto_tags[i].len, (*list)->name, (*list)->nameLen) == 0) {
                (*list)->type = dproto_tags[i].id;
                break;
            }
        }
        switch ((*list)->type) {
        case 0:
        case 4:
        case 6:
        case 8:
        case 12:
        case 21:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 3:
        case 5:
        case 10:
        case 19:
        case 22:
        case 35:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            break;
        case 1:
            if (dproto_tags[i].fn)
                dproto_tags[i].fn();
            return 0;
        }
        list = &(*list)->next;
        data = *rest;
        len = *restLen;
    }
}
