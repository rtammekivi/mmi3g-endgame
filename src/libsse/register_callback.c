#include "../../src/libsse/sse.h"

typedef struct {
    void *info;
    int id;
    void *func;
    int len, rate;
    void *arg, *user;
} Node;

typedef struct {
    int magic;
    char pad[0x114 - 4];
    char info_text[0x1fc - 0x114];
    char pad1fc[28];
    SseMem *mem;
    char pad21c[0x23c - 0x21c];
    char pad23c[16];
    int rate_value, len_value;
    char pad254[0x2bc - 0x254];
    int field2bc, count;
    Node **table;
} H;

extern int mem_ptrs(SseMem *, int, void *);
extern int cb_register(H *, unsigned short, void *, void *);
extern void pool_free(void *, void *);
extern const char cb_stub[] __asm__("FUN_000043d8") __attribute__((visibility("hidden")));

int sseRegisterCallback(H *const h, int id, void *const func, void *const arg, void *user)
{
    int ret = 0;
    Node *node = 0;

    if (h == 0 || arg == 0)
        ret = 0x101;
    else if (h->magic != 0xe6702f)
        ret = 0x105;
    else {
        int i = 0;
        int k;

        if (h->count == 0)
            ret = mem_ptrs(h->mem, 20, &h->table);
        if (ret == 0) {
            Node *slot;

            ret = mem_bytes(h->mem, 28, (void **)&slot);
            node = slot;
            if (ret == 0) {
                if (h->count == 20)
                    ret = 0x202;
                for (; ret == 0 && i < 20; i++)
                    if (h->table[i] != 0 && h->table[i]->id == id)
                        ret = 0x203;
                if (ret == 0) {
                    node->len = h->len_value;
                    node->info = h->info_text;
                    node->rate = h->rate_value;
                    node->user = user;
                    node->arg = arg;
                    node->id = id;
                    node->func = func;
                    k = id;
                    ret = cb_register(h, (unsigned short)k, (void *)cb_stub, node);
                    if (ret == 0) {
                        h->count++;
                        i = 0;
                        while (i < 20) {
                            Node **const s = &h->table[i++];

                            if (*s == 0) {
                                *s = node;
                                i = 20;
                            }
                        }
                    }
                }
            }
        }
    }
    if (ret != 0)
        if (h != 0) {
            pool_free(h->mem, node);
            if (h->count == 0) {
                pool_free(h->mem, h->table);
                h->table = 0;
            }
        }
    return ret;
}
