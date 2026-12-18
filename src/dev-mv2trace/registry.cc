/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV9N080463dc=0x0804e8c4 _ZN9N080463dcC1Ev=0x080463dc _ZN9N080463dcD2Ev=0x0804643c _ZN9N080463dcD1Ev=0x08046488 _ZN9N080463dcD0Ev=0x080464d4 _ZdlPv=0x08045790 */

struct N080463dc {
    N080463dc *next;
    N080463dc *prev;
    int id;
    N080463dc();
    virtual ~N080463dc();
};

extern int disabled080463dc __asm__("d_080504b4");
extern int counter080463dc __asm__("d_080504b8");
extern N080463dc *head080463dc __asm__("d_080504bc");
extern N080463dc *tail080463dc __asm__("d_080504c0");

N080463dc::N080463dc()
{
    next = 0;
    prev = 0;
    id = -1;
    if (disabled080463dc == 0) {
        id = counter080463dc++;
        next = head080463dc;
        if (tail080463dc == 0)
            tail080463dc = this;
        if (head080463dc)
            head080463dc->prev = this;
        head080463dc = this;
    }
}

N080463dc::~N080463dc()
{
    if (id >= 0) {
        if (next)
            next->prev = prev;
        else
            tail080463dc = prev;
        if (prev)
            prev->next = next;
        else
            head080463dc = next;
    }
    prev = 0;
    next = 0;
}
