/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN18CHBParameterRecordC1Ev=0x080a17bc _ZN18CHBParameterRecordD1Ev=0x080a17d8 _Z10hbListCopyI18CHBParameterRecordEvPT_PKS1_i=0x080a28a0 _ZN7CHBListI18CHBParameterRecordE7squeezeEv=0x080a291c */
#include "CHBList.h"

struct CHBParameterRecord {
    CHBParameterRecord();
    ~CHBParameterRecord();
    char m_data[20];
};

template void CHBList<CHBParameterRecord>::squeeze();
