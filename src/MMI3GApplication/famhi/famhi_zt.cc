/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void *hashFind(char *, int) __asm__("FUN_08c7c230");
void *hashInsert(char *, int, void *) __asm__("FUN_08c7c1bc");
void *hashValue(char *, void *) __asm__("FUN_08c7c438");
int key08e67f64(void *) __asm__("FUN_08e67f04");
void *alloc08e67f64(char *) __asm__("FUN_08e67f54");
void *f08e67f64(char *table, void *k) __asm__("FUN_08e67f64");
void *f08e67f64(char *table, void *k)
{
    void *n = hashFind(table, key08e67f64(k));
    if (!n) {
        void *e = alloc08e67f64(table + 44);
        n = hashInsert(table, key08e67f64(k), e);
    }
    return hashValue(table, n);
}

int key08e6e5ec(void *) __asm__("FUN_08e6e430");
void *alloc08e6e5ec(char *) __asm__("FUN_08e6e5dc");
void *f08e6e5ec(char *table, void *k) __asm__("FUN_08e6e5ec");
void *f08e6e5ec(char *table, void *k)
{
    void *n = hashFind(table, key08e6e5ec(k));
    if (!n) {
        void *e = alloc08e6e5ec(table + 44);
        n = hashInsert(table, key08e6e5ec(k), e);
    }
    return hashValue(table, n);
}

int key08e71668(void *) __asm__("FUN_087f2ea4");
void *alloc08e71668(char *) __asm__("FUN_08e71658");
void *f08e71668(char *table, void *k) __asm__("FUN_08e71668");
void *f08e71668(char *table, void *k)
{
    void *n = hashFind(table, key08e71668(k));
    if (!n) {
        void *e = alloc08e71668(table + 44);
        n = hashInsert(table, key08e71668(k), e);
    }
    return hashValue(table, n);
}

int key08e76058(void *) __asm__("FUN_08e76018");
void *alloc08e76058(char *) __asm__("FUN_08e71658");
void *f08e76058(char *table, void *k) __asm__("FUN_08e76058");
void *f08e76058(char *table, void *k)
{
    void *n = hashFind(table, key08e76058(k));
    if (!n) {
        void *e = alloc08e76058(table + 44);
        n = hashInsert(table, key08e76058(k), e);
    }
    return hashValue(table, n);
}
