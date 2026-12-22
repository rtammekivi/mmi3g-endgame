/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN17CHBLogFuncVersionC1Ev=0x08c7d7f0 _ZN21CHBLogFuncDynArrayInsC1Ev=0x08c6991c _ZN21CHBLogFuncDynArrayDelC1Ev=0x08c6aca4 _ZN12CHBLogFunc90C1Ev=0x08c828c8 _ZN12CHBLogFunc91C1Ev=0x08c8157c _ZN25CHBLogFuncMoveArrayWindowC1Ev=0x08c7f930 _ZN27CHBLogFuncSearchArrayWindowC1Ev=0x08c7df40 _ZN12CHBLogFunc94C1Ev=0x08c80824 _ZN27CHBLogFuncCreateDataChannelC1Ev=0x08c6c78c _ZN27CHBLogFuncRemoveDataChannelC1Ev=0x08c59ef8 _ZN25CHBLogFuncDataChannelListC1Ev=0x08c6baa0 _ZN13CHBLogDevBase14createFunctionEi=0x08c6e4d0 */
#include "CHBLogDevFunctionFactory.h"

CHBLogFuncBase *CHBLogDevBase::createFunction(int functionId)
{
    CHBLogFuncBase *function = 0;
    switch (functionId) {
    case 0x10:
        function = new CHBLogFuncVersion;
        break;
    case 0x80:
        function = new CHBLogFuncDynArrayIns;
        break;
    case 0x81:
        function = new CHBLogFuncDynArrayDel;
        break;
    case 0x90:
        function = new CHBLogFunc90;
        break;
    case 0x91:
        function = new CHBLogFunc91;
        break;
    case 0x92:
        function = new CHBLogFuncMoveArrayWindow;
        break;
    case 0x93:
        function = new CHBLogFuncSearchArrayWindow;
        break;
    case 0x94:
        function = new CHBLogFunc94;
        break;
    case 0x800:
        function = new CHBLogFuncCreateDataChannel;
        break;
    case 0x801:
        function = new CHBLogFuncRemoveDataChannel;
        break;
    case 0x805: {
        CHBLogFuncDataChannelList *list = new CHBLogFuncDataChannelList;
        list->createEndRecord();
        function = list;
        break;
    }
    default:
        return function;
    }
    if (function)
        function->setDevice(this);
    return function;
}
