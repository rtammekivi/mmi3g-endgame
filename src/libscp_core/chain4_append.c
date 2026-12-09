#include "scp.h"

typedef struct Chain4Node {
    int x;
    void *a;
    void *b;
    struct Chain4Node *next;
} Chain4Node;

typedef struct Chain4 {
    int a;
    Chain4Node *head;
} Chain4;

int sChain4_Append(Chain4 *c, void *a, void *b, Chain4Node **out) __asm__("FUN_0000e3a0");

int sChain4_Append(Chain4 *c, void *a, void *b, Chain4Node **out)
{
    int ret = 0;
    Chain4Node *n;
    Chain4Node *p;
    Chain4Node *head;

    if (c == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else {
        n = internStarRec_PAL_calloc(1, 16);
        if (n == NULL) {
            ret = 4;
        } else {
            *out = n;
            n->next = (Chain4Node *)ret;
            head = c->head;
            n->a = a;
            n->b = b;
            n->x = ret;
            if (head == NULL) {
                c->head = n;
            } else {
                p = head;
                while (p->next != NULL) {
                    p = p->next;
                }
                p->next = n;
            }
        }
    }
    return ret;
}
