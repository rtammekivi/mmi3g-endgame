typedef struct {
    int f0, id;
} Node;

typedef struct {
    char pad[0x218];
    void *mem;
    char pad21c[0x2bc - 0x21c];
    int field2bc, count;
    Node **table;
} H;

extern int release_callback(H *, unsigned short);
extern void pool_free(void *, void *);

int sseDeRegisterCallback(H *const h, const int id)
{
    int i = 0;
    const int ret = release_callback(h, (unsigned short)id);

    if (ret == 0) {
        h->count--;
        if (h->table != 0)
            for (; i < 20; i++) {
                Node *const n = h->table[i];

                if (n != 0 && id == n->id) {
                    pool_free(h->mem, n);
                    h->table[i] = 0;
                    i = 20;
                }
            }
        if (h->count == 0) {
            pool_free(h->mem, h->table);
            h->table = 0;
        }
    }
    return ret;
}
