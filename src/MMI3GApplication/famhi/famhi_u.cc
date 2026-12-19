/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct X08e5c728 {
    int a;
    int ref;
};
void release08e5c728(X08e5c728 *) __asm__("FUN_08e5a5f4");
struct P08e5c728 {
    X08e5c728 *p;
    P08e5c728 &operator=(X08e5c728 *q) __asm__("FUN_08e5c728");
};
P08e5c728 &P08e5c728::operator=(X08e5c728 *q)
{
    if (p != q) {
        if (p)
            release08e5c728(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}

struct X08e62ff0 {
    int a;
    int ref;
};
void release08e62ff0(X08e62ff0 *) __asm__("FUN_08e5a5f4");
struct P08e62ff0 {
    X08e62ff0 *p;
    P08e62ff0 &operator=(X08e62ff0 *q) __asm__("FUN_08e62ff0");
};
P08e62ff0 &P08e62ff0::operator=(X08e62ff0 *q)
{
    if (p != q) {
        if (p)
            release08e62ff0(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}

struct X08e65604 {
    int a;
    int ref;
};
void release08e65604(X08e65604 *) __asm__("FUN_08e5a5f4");
struct P08e65604 {
    X08e65604 *p;
    P08e65604 &operator=(X08e65604 *q) __asm__("FUN_08e65604");
};
P08e65604 &P08e65604::operator=(X08e65604 *q)
{
    if (p != q) {
        if (p)
            release08e65604(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}

struct X08e66de0 {
    int a;
    int ref;
};
void release08e66de0(X08e66de0 *) __asm__("FUN_08e5a5f4");
struct P08e66de0 {
    X08e66de0 *p;
    P08e66de0 &operator=(X08e66de0 *q) __asm__("FUN_08e66de0");
};
P08e66de0 &P08e66de0::operator=(X08e66de0 *q)
{
    if (p != q) {
        if (p)
            release08e66de0(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}

struct X08e676e0 {
    int a;
    int ref;
};
void release08e676e0(X08e676e0 *) __asm__("FUN_08e5a5f4");
struct P08e676e0 {
    X08e676e0 *p;
    P08e676e0 &operator=(X08e676e0 *q) __asm__("FUN_08e676e0");
};
P08e676e0 &P08e676e0::operator=(X08e676e0 *q)
{
    if (p != q) {
        if (p)
            release08e676e0(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}

struct X08e68214 {
    int a;
    int ref;
};
void release08e68214(X08e68214 *) __asm__("FUN_08e5a5f4");
struct P08e68214 {
    X08e68214 *p;
    P08e68214 &operator=(X08e68214 *q) __asm__("FUN_08e68214");
};
P08e68214 &P08e68214::operator=(X08e68214 *q)
{
    if (p != q) {
        if (p)
            release08e68214(p);
        p = q;
        if (q)
            q->ref++;
    }
    return *this;
}
