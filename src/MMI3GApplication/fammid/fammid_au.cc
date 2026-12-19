/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct E08294336 { int a, b; };
struct L08294336 { int h; E08294336 e[1]; };
void f08294336(L08294336 *l, int i, int j) __asm__("FUN_08294336");
void f08294336(L08294336 *l, int i, int j)
{
    if (i != j) {
        E08294336 t = l->e[i];
        l->e[i] = l->e[j];
        l->e[j] = t;
    }
}

struct E082c27bc { int a, b; };
struct L082c27bc { int h; E082c27bc e[1]; };
void f082c27bc(L082c27bc *l, int i, int j) __asm__("FUN_082c27bc");
void f082c27bc(L082c27bc *l, int i, int j)
{
    if (i != j) {
        E082c27bc t = l->e[i];
        l->e[i] = l->e[j];
        l->e[j] = t;
    }
}
