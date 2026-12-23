/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN16CMostDeviceBlockC2EhjPvS0_S0_=0x0808fc4c _ZN21CPhonebookFunction093C1Ev=0x09008170 _ZN21CPhonebookFunction204C1Ev=0x09008e78 _ZN21CPhonebookFunction205C1Ev=0x09008dd8 _ZN21CPhonebookFunction400C1Ev=0x0900b648 _ZN21CPhonebookFunction410C1Ev=0x0900b4fc _ZN21CPhonebookFunction420C1Ev=0x0900b3b0 _ZN21CPhonebookFunction430C1Ev=0x0900b264 _ZN21CPhonebookFunction500C1Ev=0x0900b118 _ZN21CPhonebookFunction600C1Ev=0x0900afcc _ZN21CPhonebookFunction700C1Ev=0x0900ae80 _ZN21CPhonebookFunctiond00C1Ev=0x090089b8 _ZN21CPhonebookFunction080C1Ev=0x09240624 _ZN21CPhonebookFunction081C1Ev=0x09240da8 _ZN21CPhonebookFunction090C1Ev=0x09241b94 _ZN21CPhonebookFunction091C1Ev=0x092416c0 _ZN21CPhonebookFunction092C1Ev=0x0923f238 _ZN21CPhonebookFunction094C1Ev=0x08099274 _ZN25CPhonebookFunction093ListC1Ev=0x0923ae00 _ZTV21CPhonebookDeviceBlock=0x0997815c _ZN21CPhonebookDeviceBlockC1EhjPvS0_S0_=0x0900cacc */
#include "CPhonebookDeviceBlock.h"

CPhonebookDeviceBlock::CPhonebookDeviceBlock(unsigned char id, unsigned instance, void *device, void *client, void *existing)
    : CMostDeviceBlock(id, instance, device, client, existing)
{
    registerProperties(id, existing);
}
