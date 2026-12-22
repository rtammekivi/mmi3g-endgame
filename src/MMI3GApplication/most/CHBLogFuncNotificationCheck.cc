/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN14CHBFunctionIdsC1Ev=0x0806244c _ZN14CHBFunctionIdsD1Ev=0x080624a4 _ZN14CHBFunctionIdsC1ERKS_=0x0808aadc _ZN27CHBLogFuncNotificationCheck16readERRORMessageEP16CHBMessageStream=0x08c81018 */
#pragma interface
#include "CHBLogFuncBase.h"

class CHBFunctionIds {
public:
    CHBFunctionIds();
    CHBFunctionIds(const CHBFunctionIds &other);
    ~CHBFunctionIds();

    int m_0[4];
};

void setFunctionIds(CHBLogDevBase *device, const CHBFunctionIds &ids) __asm__("FUN_08c6ebcc");

class CHBLogFuncNotificationCheck : public CHBLogFuncProperty {
public:
    CHBLogFuncNotificationCheck();
    virtual void readERRORMessage(CHBMessageStream *stream);
};

void CHBLogFuncNotificationCheck::readERRORMessage(CHBMessageStream *)
{
    CHBFunctionIds ids;
    if (device())
        setFunctionIds(device(), CHBFunctionIds(ids));
}
