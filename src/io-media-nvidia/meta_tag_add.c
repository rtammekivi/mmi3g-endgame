/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strdup=0x080458d0 strlen=0x08045d20 calloc=0x08045510 */
struct meta_tags {
    char *keys[255];
    void *values[255];
    unsigned fcc[255];
    int lens[255];
    int flags[255];
    int count;
};

char *strdup(const char *s);
unsigned strlen(const char *s);
void *calloc(unsigned n, unsigned size);

void meta_tag_add_text(struct meta_tags *t, const char *key, const char *value) __asm__("FUN_08088be0");
void meta_tag_add_int(struct meta_tags *t, const char *key, int value) __asm__("FUN_08088c80");

void meta_tag_add_text(struct meta_tags *t, const char *key, const char *value)
{
    if (t) {
        t->fcc[t->count] = 0x55544638;
        t->keys[t->count] = strdup(key);
        t->values[t->count] = strdup(value);
        t->lens[t->count] = strlen(t->values[t->count]);
        t->flags[t->count] = 1;
        t->count++;
    }
}

void meta_tag_add_int(struct meta_tags *t, const char *key, int value)
{
    if (t) {
        t->fcc[t->count] = 0x4e554d34;
        t->keys[t->count] = strdup(key);
        if ((t->values[t->count] = calloc(1, 4)) != 0) {
            t->lens[t->count] = 4;
            *(int *)t->values[t->count] = value;
            t->flags[t->count] = 1;
            t->count++;
        }
    }
}
