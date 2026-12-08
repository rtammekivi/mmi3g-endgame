/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CBSSClientBaseC2Ev=0x08f72544 _ZN14CBSSDescriptorC1EPvii=0x08481edc _ZTV19CSGBluetoothApiBase=0x0951f24c _ZN19CSGBluetoothApiBaseC2EP10CBSSClientRK9CHBStringi=0x08481ef8 */
#include "CHBString.h"
#include "CSGBluetoothDeviceClass.h"

struct CBSSDescriptorInit {
    int a;
    int b;
};

extern const CBSSDescriptorInit init0 __asm__("d_0951f73c");
extern const CBSSDescriptorInit init1 __asm__("d_0951f75c");
extern const CBSSDescriptorInit init2 __asm__("d_0951f780");
extern const CBSSDescriptorInit init3 __asm__("d_0951f7a0");
extern const char name0[] __asm__("s_0951f744");
extern const char name1[] __asm__("s_0951f764");
extern const char name2[] __asm__("s_0951f788");
extern const char name3[] __asm__("s_0951f7a8");

CSGBluetoothApiBase::CSGBluetoothApiBase(CBSSClient *client, const CHBString &name, int flag)
{
    CBSSDescriptor d0(this, init0.a, init0.b);
    add(CHBString(name0), d0);
    CBSSDescriptor d1(this, init1.a, init1.b);
    add(CHBString(name1), d1);
    CBSSDescriptor d2(this, init2.a, init2.b);
    add(CHBString(name2), d2);
    CBSSDescriptor d3(this, init3.a, init3.b);
    add(CHBString(name3), d3);
}
