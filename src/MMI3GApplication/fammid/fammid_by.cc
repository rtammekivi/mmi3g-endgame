/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9L083299bcC1Ev=0x0832b3a0 _ZN9L083299bcD1Ev=0x08328cac _ZN9H083299bcC1EPv=0x08327a88 _ZN9H083299bcD1Ev=0x08327a98 _ZN9L0832a17cC1Ev=0x08328944 _ZN9L0832a17cD1Ev=0x083288a0 _ZN9H0832a17cC1EPv=0x08327244 _ZN9H0832a17cD1Ev=0x08327254 _ZN9L0832a680C1Ev=0x08328cc4 _ZN9L0832a680D1Ev=0x08305d40 _ZN9H0832a680C1EPv=0x083286bc _ZN9H0832a680D1Ev=0x083275a2 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L083299bc {
    L083299bc();
    ~L083299bc();
    int v[3];
};
struct H083299bc {
    H083299bc(void *p);
    ~H083299bc();
    int v[3];
};
void *mk083299bc(int a, int b) __asm__("FUN_0833391c");
int rd083299bc(L083299bc *t, void *o) __asm__("FUN_0832b3f8");
int add083299bc(void *p, L083299bc *t) __asm__("FUN_08334108");
void set083299bc(char *self, H083299bc *h) __asm__("FUN_08327c50");
int f083299bc(char *self, void **o) __asm__("FUN_083299bc");
int f083299bc(char *self, void **o)
{
    unsigned n;
    int r = (*(int (**)(void *, unsigned *))((char *)*o + 32))(o, &n);
    if (!r)
        goto out;
    {
        void *p = mk083299bc(1, 1);
        unsigned i = 0;
        if (i >= n)
            goto end;
top:
        {
            L083299bc t;
            r = rd083299bc(&t, o);
            if (r)
                add083299bc(p, &t);
        }
        i++;
        if (!r)
            goto out;
        if (i < n)
            goto top;
end:
        if (r) {
            H083299bc h(p);
            set083299bc(self, &h);
        }
    }
out:
    return r;
}

struct L0832a17c {
    L0832a17c();
    ~L0832a17c();
    int v[2];
};
struct H0832a17c {
    H0832a17c(void *p);
    ~H0832a17c();
    int v[2];
};
void *mk0832a17c(int a, int b) __asm__("FUN_083276b8");
int rd0832a17c(L0832a17c *t, void *o) __asm__("FUN_0832a680");
int add0832a17c(void *p, L0832a17c *t) __asm__("FUN_0832a160");
void set0832a17c(char *self, H0832a17c *h) __asm__("FUN_0832738c");
int f0832a17c(char *self, void **o) __asm__("FUN_0832a17c");
int f0832a17c(char *self, void **o)
{
    unsigned n;
    int r = (*(int (**)(void *, unsigned *))((char *)*o + 32))(o, &n);
    if (!r)
        goto out;
    {
        void *p = mk0832a17c(1, 1);
        unsigned i = 0;
        if (i >= n)
            goto end;
top:
        {
            L0832a17c t;
            r = rd0832a17c(&t, o);
            if (r)
                add0832a17c(p, &t);
        }
        i++;
        if (!r)
            goto out;
        if (i < n)
            goto top;
end:
        if (r) {
            H0832a17c h(p);
            set0832a17c(self, &h);
        }
    }
out:
    return r;
}

struct L0832a680 {
    L0832a680();
    ~L0832a680();
    int v[2];
};
struct H0832a680 {
    H0832a680(void *p);
    ~H0832a680();
    int v[2];
};
void *mk0832a680(int a, int b) __asm__("FUN_08328088");
int rd0832a680(L0832a680 *t, void *o) __asm__("FUN_0832a234");
int add0832a680(void *p, L0832a680 *t) __asm__("FUN_08328690");
void set0832a680(char *self, H0832a680 *h) __asm__("FUN_0831ceec");
int f0832a680(char *self, void **o) __asm__("FUN_0832a680");
int f0832a680(char *self, void **o)
{
    unsigned n;
    int r = (*(int (**)(void *, unsigned *))((char *)*o + 32))(o, &n);
    if (!r)
        goto out;
    {
        void *p = mk0832a680(1, 1);
        unsigned i = 0;
        if (i >= n)
            goto end;
top:
        {
            L0832a680 t;
            r = rd0832a680(&t, o);
            if (r)
                add0832a680(p, &t);
        }
        i++;
        if (!r)
            goto out;
        if (i < n)
            goto top;
end:
        if (r) {
            H0832a680 h(p);
            set0832a680(self, &h);
        }
    }
out:
    return r;
}
