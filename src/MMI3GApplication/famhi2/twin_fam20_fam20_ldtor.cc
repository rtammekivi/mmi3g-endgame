/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c _ZN9E08e3b2d4D1Ev=0x08e3b6a0 _ZN9L08e3b2d4D1Ev=0x08e3b2d4 */

struct E08e3b2d4 {
    virtual ~E08e3b2d4();
    char pad[12];
};
struct L08e3b2d4 {
    int count;
    int cap;
    E08e3b2d4 *data;
    E08e3b2d4 dflt;
    ~L08e3b2d4();
};
L08e3b2d4::~L08e3b2d4()
{
    delete[] data;
    data = 0;
}
