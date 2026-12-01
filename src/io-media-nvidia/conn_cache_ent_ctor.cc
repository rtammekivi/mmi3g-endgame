/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct cr_obj;

struct cr_ent {
    cr_obj *p;
    unsigned short key;
    int v;
    cr_ent();
};

cr_ent::cr_ent() : p(0), key(0), v(0)
{
}
