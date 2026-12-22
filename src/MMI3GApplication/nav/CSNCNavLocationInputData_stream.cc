/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CNavValue81d7c70C1Ev=0x081d7c70 _ZN12CProxyHandleC1Ev=0x08defd08 _ZN16CNavValue8e3b37cC1Ei=0x08e3b37c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN13CHBStringListC1Ev=0x080642b0 _ZN11CHBByteListC1Ev=0x08085636 _ZN16CNavValue8e3a194C1Ev=0x08e3a194 _ZN24CSNCNavLocationInputDataC1ER14CHBInputStream=0x081d99a4 */
#include "CSNCNavLocationInputData.h"

CSNCNavLocationInputData::CSNCNavLocationInputData(CHBInputStream &stream)
{
    stream >> *this;
}
