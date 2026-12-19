/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9E08562ab4D1Ev=0x0855e2d8 _ZN9L08562ab4D1Ev=0x08562ab4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdaPv=0x0807e79c */

struct E08562ab4 {
    ~E08562ab4();
    char pad[136];
};
struct L08562ab4 {
    int count;
    int cap;
    E08562ab4 *data;
    E08562ab4 dflt;
    ~L08562ab4();
};
L08562ab4::~L08562ab4()
{
    delete[] data;
    data = 0;
}
