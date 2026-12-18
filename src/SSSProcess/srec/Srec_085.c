/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o204_l { char p[204]; int f; };
struct o248_l { char p[248]; int f; };
struct o44_l { char p[44]; int f; };

int Srec_085(int v0) __asm__("FUN_080bf6dc");

int Srec_085(int v0)
{
    return ((struct o204_l *)((struct o44_l *)((struct o248_l *)v0)->f)->f)->f;
}
