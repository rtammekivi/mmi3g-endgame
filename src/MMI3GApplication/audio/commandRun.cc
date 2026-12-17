/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9T08429d88C1Eiii=0x08430628 _ZN9T08429d88D1Ev=0x084306a0 */

class T08429d88 {
public:
    T08429d88(int a, int b, int c);
    ~T08429d88();
    char m[68];
};
class O08429d88 {
public:
    void run(T08429d88 &t) __asm__("FUN_08083618");
};
struct P08429d88 {
    int *a, *b, *c;
};
void f08429d88(const P08429d88 *p, O08429d88 *o) __asm__("FUN_08429d88");
void f08429d88(const P08429d88 *p, O08429d88 *o)
{
    T08429d88 t(*p->a, *p->b, *p->c);
    o->run(t);
}
