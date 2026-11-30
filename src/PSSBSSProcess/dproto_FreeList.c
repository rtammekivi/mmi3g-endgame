/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_attr {
    char pad0[20];
    struct dproto_attr *next;
};

struct dproto_node {
    char pad0[20];
    struct dproto_attr *attrs;
    char pad24[8];
    struct dproto_node *next;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int dproto_FreeList(struct dproto_node **head) __asm__("FUN_080aec34");

int dproto_FreeList(struct dproto_node **head)
{
    struct dproto_node *n;
    struct dproto_attr *a;

    if (!head)
        return -1;
    while (*head) {
        n = *head;
        while (n->attrs) {
            a = n->attrs->next;
            internStarRec_PAL_free(n->attrs);
            n->attrs = a;
        }
        n = (*head)->next;
        internStarRec_PAL_free(*head);
        *head = n;
    }
    return 0;
}
