/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9F08438f44C1ERKS_=0x08438f34 _ZN9F0843972cC1ERKS_=0x08439654 _ZN9F08439910C1ERKS_=0x0843981c _ZN9F0843fc74C1ERKS_=0x0843fc64 _ZN9F0843fd74C1ERKS_=0x0843fd64 */

struct F08438f44 {
    F08438f44(const F08438f44 &o);
};
char *at08438f44(char *, int) __asm__("FUN_0843813c");
int lb08438f44(char *base, int n, const void *key, F08438f44 *cmp) __asm__("FUN_08438ec0");
int f08438f44(char *self, const void *key) __asm__("FUN_08438f44");
int f08438f44(char *self, const void *key)
{
    F08438f44 cmp(*(F08438f44 *)(self + 24));
    int n = *(int *)self;
    return lb08438f44(n > 0 ? at08438f44(self, 0) : 0, n, key, &cmp);
}

struct F0843972c {
    F0843972c(const F0843972c &o);
};
char *at0843972c(char *, int) __asm__("FUN_084383b8");
int lb0843972c(char *base, int n, const void *key, F0843972c *cmp) __asm__("FUN_084396b4");
int f0843972c(char *self, const void *key) __asm__("FUN_0843972c");
int f0843972c(char *self, const void *key)
{
    F0843972c cmp(*(F0843972c *)(self + 28));
    int n = *(int *)self;
    return lb0843972c(n > 0 ? at0843972c(self, 0) : 0, n, key, &cmp);
}

struct F08439910 {
    F08439910(const F08439910 &o);
};
char *at08439910(char *, int) __asm__("FUN_08438188");
int lb08439910(char *base, int n, const void *key, F08439910 *cmp) __asm__("FUN_0843989c");
int f08439910(char *self, const void *key) __asm__("FUN_08439910");
int f08439910(char *self, const void *key)
{
    F08439910 cmp(*(F08439910 *)(self + 24));
    int n = *(int *)self;
    return lb08439910(n > 0 ? at08439910(self, 0) : 0, n, key, &cmp);
}

struct F0843fc74 {
    F0843fc74(const F0843fc74 &o);
};
char *at0843fc74(char *, int) __asm__("FUN_0843f8f8");
int lb0843fc74(char *base, int n, const void *key, F0843fc74 *cmp) __asm__("FUN_0843fb60");
int f0843fc74(char *self, const void *key) __asm__("FUN_0843fc74");
int f0843fc74(char *self, const void *key)
{
    F0843fc74 cmp(*(F0843fc74 *)(self + 24));
    int n = *(int *)self;
    return lb0843fc74(n > 0 ? at0843fc74(self, 0) : 0, n, key, &cmp);
}

struct F0843fd74 {
    F0843fd74(const F0843fd74 &o);
};
char *at0843fd74(char *, int) __asm__("FUN_0843f944");
int lb0843fd74(char *base, int n, const void *key, F0843fd74 *cmp) __asm__("FUN_0843fbf0");
int f0843fd74(char *self, const void *key) __asm__("FUN_0843fd74");
int f0843fd74(char *self, const void *key)
{
    F0843fd74 cmp(*(F0843fd74 *)(self + 24));
    int n = *(int *)self;
    return lb0843fd74(n > 0 ? at0843fd74(self, 0) : 0, n, key, &cmp);
}
