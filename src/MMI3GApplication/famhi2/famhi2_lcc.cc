/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN7CHBListI9E0869c368EC1ERKS1_=0x0869c368 _Z10hbListCopyI9E0869c368EvPT_PKS1_i=0x0869c308 _Znaj=0x0807e760 _ZN7CHBListI9E09058368EC1ERKS1_=0x09058368 _Z10hbListCopyI9E09058368EvPT_PKS1_i=0x08566658 _Znaj=0x0807e760 _ZN7CHBListI9E091d12fcEC1ERKS1_=0x091d12fc _Z10hbListCopyI9E091d12fcEvPT_PKS1_i=0x08896ec0 _Znaj=0x0807e760 _ZN7CHBListI9E09356010EC1ERKS1_=0x09356010 _Z10hbListCopyI9E09356010EvPT_PKS1_i=0x09355fb0 _Znaj=0x0807e760 _ZN7CHBListI9E0936b620EC1ERKS1_=0x0936b620 _Z10hbListCopyI9E0936b620EvPT_PKS1_i=0x0936b5c0 _Znaj=0x0807e760 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBList.h"
struct E0869c368 {
    int a, b;
};
template CHBList<E0869c368>::CHBList(const CHBList<E0869c368> &);

struct E09058368 {
    int a, b;
};
template CHBList<E09058368>::CHBList(const CHBList<E09058368> &);

struct E091d12fc {
    int a, b;
};
template CHBList<E091d12fc>::CHBList(const CHBList<E091d12fc> &);

struct E09356010 {
    int a, b;
};
template CHBList<E09356010>::CHBList(const CHBList<E09356010> &);

struct E0936b620 {
    int a, b;
};
template CHBList<E0936b620>::CHBList(const CHBList<E0936b620> &);
