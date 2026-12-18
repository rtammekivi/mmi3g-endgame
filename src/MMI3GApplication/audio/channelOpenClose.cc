/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */

extern char d_09cdbf90[] __asm__("d_09cdbf90");
extern char *d_09cf5b20 __asm__("d_09cf5b20");
extern int d_095d00bc __asm__("d_095d00bc");
extern const char d_095148b0[] __asm__("d_095148b0");
extern const char d_095148e0[] __asm__("d_095148e0");
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void printf(const char *fmt, ...) __asm__("FUN_08079c54");
};
int open08430da8(char *, char *, int) __asm__("FUN_0807ff70");
void err08430da8(int, int, const char *) __asm__("FUN_08082e60");
int code08430da8(char *) __asm__("FUN_08082e10");
int f08430da8(char *self, int quiet) __asm__("FUN_08430da8");
int f08430da8(char *self, int quiet)
{
    int ret = 1;
    Log log(d_09cdbf90);
    if (!*(int *)(self + 40)) {
        ret = open08430da8(self, d_09cf5b20 + 17, 3);
        if (d_095d00bc)
            ret = 1;
        if (ret) {
            *(int *)(self + 40) = 1;
        } else {
            *(int *)(self + 40) = 0;
            if (!quiet) {
                err08430da8(0, 1, d_095148b0);
                log.printf(d_095148e0, code08430da8(self));
            }
        }
    }
    return ret;
}

extern int d_095d00b4 __asm__("d_095d00b4");
int close08431730(char *) __asm__("FUN_0808001c");
void set08431730(char *, int, char *) __asm__("FUN_08066840");
void fin08431730(char *) __asm__("FUN_0808588c");
void free08431730(char *) __asm__("FUN_0807ff4c");
void f08431730(char *self) __asm__("FUN_08431730");
void f08431730(char *self)
{
    {
        Log log(d_09cdbf90);
        if (*(int *)(self + 40))
            close08431730(self);
        if (d_095d00b4 && *(int *)(self + 44))
            close08431730(self + 12);
        char flag = 0;
        set08431730(self + 24, 0, &flag);
    }
    fin08431730(self + 24);
    free08431730(self + 12);
    free08431730(self);
}

extern char *d_09cf5b1c __asm__("d_09cf5b1c");
extern const char d_095147cc[] __asm__("d_095147cc");
extern const char d_095147fc[] __asm__("d_095147fc");
extern const char d_09514858[] __asm__("d_09514858");
int f08430cd4(char *self, int quiet) __asm__("FUN_08430cd4");
int f08430cd4(char *self, int quiet)
{
    int ret = 0;
    Log log(d_09cdbf90);
    if (d_095d00b4) {
        ret = 1;
        if (!*(int *)(self + 44)) {
            ret = open08430da8(self + 12, d_09cf5b1c + 17, 3);
            if (d_095d00bc)
                ret = 1;
            if (ret) {
                *(int *)(self + 44) = 1;
            } else {
                *(int *)(self + 44) = 0;
                if (!quiet) {
                    err08430da8(0, 1, d_095147cc);
                    log.printf(d_095147fc, code08430da8(self + 12));
                }
            }
        }
    } else {
        *(int *)(self + 44) = 0;
        log.printf(d_09514858);
    }
    return ret;
}
