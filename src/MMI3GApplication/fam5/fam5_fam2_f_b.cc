/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:           _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S { char b[16]; };
S get087059fc(char *) __asm__("FUN_0809313c");
void *alloc087059fc(int) __asm__("FUN_0807e738");
void ctor087059fc(void *, const S *, int) __asm__("FUN_08706654");
void dtor087059fc(S *) __asm__("FUN_0806b194");
void *f087059fc(char *a, int b) __asm__("FUN_087059fc");
void *f087059fc(char *a, int b)
{
    S t = get087059fc(a);
    void *p = alloc087059fc(68);
    if (p)
        ctor087059fc(p, &t, b);
    dtor087059fc(&t);
    return p;
}

S get08706970(char *) __asm__("FUN_0809313c");
void *alloc08706970(int) __asm__("FUN_0807e738");
void ctor08706970(void *, const S *, int) __asm__("FUN_087075c4");
void dtor08706970(S *) __asm__("FUN_0806b194");
void *f08706970(char *a, int b) __asm__("FUN_08706970");
void *f08706970(char *a, int b)
{
    S t = get08706970(a);
    void *p = alloc08706970(84);
    if (p)
        ctor08706970(p, &t, b);
    dtor08706970(&t);
    return p;
}

S get0871b8a8(char *) __asm__("FUN_0809313c");
void *alloc0871b8a8(int) __asm__("FUN_0807e738");
void ctor0871b8a8(void *, const S *, int) __asm__("FUN_0871d570");
void dtor0871b8a8(S *) __asm__("FUN_0806b194");
void *f0871b8a8(char *a, int b) __asm__("FUN_0871b8a8");
void *f0871b8a8(char *a, int b)
{
    S t = get0871b8a8(a);
    void *p = alloc0871b8a8(68);
    if (p)
        ctor0871b8a8(p, &t, b);
    dtor0871b8a8(&t);
    return p;
}

S get0871deb8(char *) __asm__("FUN_0809313c");
void *alloc0871deb8(int) __asm__("FUN_0807e738");
void ctor0871deb8(void *, const S *, int) __asm__("FUN_0871ecf4");
void dtor0871deb8(S *) __asm__("FUN_0806b194");
void *f0871deb8(char *a, int b) __asm__("FUN_0871deb8");
void *f0871deb8(char *a, int b)
{
    S t = get0871deb8(a);
    void *p = alloc0871deb8(64);
    if (p)
        ctor0871deb8(p, &t, b);
    dtor0871deb8(&t);
    return p;
}

S get08720cfc(char *) __asm__("FUN_0809313c");
void *alloc08720cfc(int) __asm__("FUN_0807e738");
void ctor08720cfc(void *, const S *, int) __asm__("FUN_0872275c");
void dtor08720cfc(S *) __asm__("FUN_0806b194");
void *f08720cfc(char *a, int b) __asm__("FUN_08720cfc");
void *f08720cfc(char *a, int b)
{
    S t = get08720cfc(a);
    void *p = alloc08720cfc(68);
    if (p)
        ctor08720cfc(p, &t, b);
    dtor08720cfc(&t);
    return p;
}

S get08723c44(char *) __asm__("FUN_0809313c");
void *alloc08723c44(int) __asm__("FUN_0807e738");
void ctor08723c44(void *, const S *, int) __asm__("FUN_08725124");
void dtor08723c44(S *) __asm__("FUN_0806b194");
void *f08723c44(char *a, int b) __asm__("FUN_08723c44");
void *f08723c44(char *a, int b)
{
    S t = get08723c44(a);
    void *p = alloc08723c44(64);
    if (p)
        ctor08723c44(p, &t, b);
    dtor08723c44(&t);
    return p;
}

S get08726a68(char *) __asm__("FUN_0809313c");
void *alloc08726a68(int) __asm__("FUN_0807e738");
void ctor08726a68(void *, const S *, int) __asm__("FUN_08727ea8");
void dtor08726a68(S *) __asm__("FUN_0806b194");
void *f08726a68(char *a, int b) __asm__("FUN_08726a68");
void *f08726a68(char *a, int b)
{
    S t = get08726a68(a);
    void *p = alloc08726a68(72);
    if (p)
        ctor08726a68(p, &t, b);
    dtor08726a68(&t);
    return p;
}

S get08737c34(char *) __asm__("FUN_0809313c");
void *alloc08737c34(int) __asm__("FUN_0807e738");
void ctor08737c34(void *, const S *, int) __asm__("FUN_0873919c");
void dtor08737c34(S *) __asm__("FUN_0806b194");
void *f08737c34(char *a, int b) __asm__("FUN_08737c34");
void *f08737c34(char *a, int b)
{
    S t = get08737c34(a);
    void *p = alloc08737c34(100);
    if (p)
        ctor08737c34(p, &t, b);
    dtor08737c34(&t);
    return p;
}

S get08768900(char *) __asm__("FUN_0809313c");
void *alloc08768900(int) __asm__("FUN_0807e738");
void ctor08768900(void *, const S *, int) __asm__("FUN_087698bc");
void dtor08768900(S *) __asm__("FUN_0806b194");
void *f08768900(char *a, int b) __asm__("FUN_08768900");
void *f08768900(char *a, int b)
{
    S t = get08768900(a);
    void *p = alloc08768900(80);
    if (p)
        ctor08768900(p, &t, b);
    dtor08768900(&t);
    return p;
}

S get0876b768(char *) __asm__("FUN_0809313c");
void *alloc0876b768(int) __asm__("FUN_0807e738");
void ctor0876b768(void *, const S *, int) __asm__("FUN_0876cd48");
void dtor0876b768(S *) __asm__("FUN_0806b194");
void *f0876b768(char *a, int b) __asm__("FUN_0876b768");
void *f0876b768(char *a, int b)
{
    S t = get0876b768(a);
    void *p = alloc0876b768(120);
    if (p)
        ctor0876b768(p, &t, b);
    dtor0876b768(&t);
    return p;
}
