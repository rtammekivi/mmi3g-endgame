/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -finline-limit=800 -nopad -linkonce=_ZN32CNvNetDirectoryCreateTreeRequestD1Ev=FUN_08279aa0,_ZN32CNvNetDirectoryCreateTreeRequestD0Ev=FUN_08279c20,_ZN32CNvNetDirectoryDeleteTreeRequestD1Ev=FUN_08279da0,_ZN32CNvNetDirectoryDeleteTreeRequestD0Ev=FUN_08279f20,_ZN31CNvNetDirectoryCleanPathRequestD1Ev=FUN_0827a0a0,_ZN31CNvNetDirectoryCleanPathRequestD0Ev=FUN_0827a220,_ZN28CNvNetDirectoryExistsRequestD1Ev=FUN_0827a3a0,_ZN28CNvNetDirectoryExistsRequestD0Ev=FUN_0827a520,_ZN27CNvNetDirectoryBoolResponseD1Ev=FUN_0827a6a0,_ZN27CNvNetDirectoryBoolResponseD0Ev=FUN_0827a6c0,_ZN28CNvNetDirectoryIsFileRequestD1Ev=FUN_0827a6e0,_ZN28CNvNetDirectoryIsFileRequestD0Ev=FUN_0827a860,_ZN33CNvNetDirectoryIsDirectoryRequestD1Ev=FUN_0827a9e0,_ZN33CNvNetDirectoryIsDirectoryRequestD0Ev=FUN_0827ab60 -lsda=FUN_08279aa0=d_0837f988,FUN_08279c20=d_0837f98e,FUN_08279da0=d_0837f994,FUN_08279f20=d_0837f99a,FUN_0827a0a0=d_0837f9a0,FUN_0827a220=d_0837f9a6,FUN_0827a3a0=d_0837f9ac,FUN_0827a520=d_0837f9b2,FUN_0827a6e0=d_0837f9b8,FUN_0827a860=d_0837f9be,FUN_0827a9e0=d_0837f9c4,FUN_0827ab60=d_0837f9ca -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZN9__gnu_cxx17_Atomic_add_mutexE=0x083806c8 pthread_create=0x08045090 */
#include "nv_netdir_packets.h"

struct CNvNetDirectoryCreateTreeRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryDeleteTreeRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryCleanPathRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryExistsRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryBoolResponse : nd_packet {
    int r;
    int v;
    CNvBinarySerializer ser;
};
struct CNvNetDirectoryIsFileRequest : CNvNetDirectoryBasicCommand {
};
struct CNvNetDirectoryIsDirectoryRequest : CNvNetDirectoryBasicCommand {
};

template void nd_mk<CNvNetDirectoryCreateTreeRequest>(void *);
template void nd_mk<CNvNetDirectoryDeleteTreeRequest>(void *);
template void nd_mk<CNvNetDirectoryCleanPathRequest>(void *);
template void nd_mk<CNvNetDirectoryExistsRequest>(void *);
template void nd_mk<CNvNetDirectoryBoolResponse>(void *);
template void nd_mk<CNvNetDirectoryIsFileRequest>(void *);
template void nd_mk<CNvNetDirectoryIsDirectoryRequest>(void *);
