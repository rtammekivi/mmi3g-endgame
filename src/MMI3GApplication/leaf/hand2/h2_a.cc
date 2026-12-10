/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
struct G { void (*fn)(void); int busy; };
extern G *d_09daa91c;
void FUN_093bc448(int);
void FUN_093b6fb0(int p)
{
    if (p) {
        FUN_093bc448(p);
        G *g = d_09daa91c;
        if (g->fn && g->busy) {
            g->busy = 0;
            d_09daa91c->fn();
        }
    }
}
}
