/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciInqStep(int ev) __asm__("FUN_081ed074");
void bt_hciInqCancelStep(int ev) __asm__("FUN_081ed014");
void bt_hciScanStep(int ev) __asm__("FUN_081ed708");
void bt_hciCreateConnStep(int ev) __asm__("FUN_081eefe4");
void bt_hciAcceptConnStep(int ev) __asm__("FUN_081eef48");
void bt_hciDisconnStep(int ev) __asm__("FUN_081edbec");
void bt_hciPinStep(int ev) __asm__("FUN_081f29ac");
void bt_hciAuthReqStep(int ev) __asm__("FUN_081f35e0");
void bt_hciLinkKeyStep(int ev) __asm__("FUN_081f2a64");
void bt_hciSecDoneStep(int ev) __asm__("FUN_081f3680");
void bt_hciEncStep(int ev) __asm__("FUN_081f33f8");
void bt_hciAuthEnStep(int ev) __asm__("FUN_081f2ef8");
void bt_hciNameStep2(int ev) __asm__("FUN_081edd50");
void bt_hciNameStep(int ev) __asm__("FUN_081ecf34");
void bt_hciHoldStep(int ev) __asm__("FUN_081ee794");
void bt_hciSniffStep(int ev) __asm__("FUN_081ee6b0");
void bt_hciExitSniffStep(int ev) __asm__("FUN_081ee620");
void bt_hciParkStep(int ev) __asm__("FUN_081ee55c");
void bt_hciExitParkStep(int ev) __asm__("FUN_081ee4cc");
void bt_hciSwitchRoleStep(int ev) __asm__("FUN_081ee388");
void bt_hciCodStep(int ev) __asm__("FUN_081ece9c");
void bt_hciLinkPolicyStep(int ev) __asm__("FUN_081ece24");
void bt_hciReqStep(int ev) __asm__("FUN_081ecd48");
void bt_hciAcceptStep(int ev) __asm__("FUN_081eeecc");
void bt_hciLinkPolicySetStep(int ev) __asm__("FUN_081edcd4");
void bt_hciCancelConnStep(int ev) __asm__("FUN_081ede6c");
void bt_hciNameCancelStep(int ev) __asm__("FUN_081edef0");
void bt_hciInitStep(int ev) __asm__("FUN_081ecca4");
void bt_hciRoleDiscStep(int ev) __asm__("FUN_081eea70");
void bt_hciPolicyStep(int ev) __asm__("FUN_081edf4c");
void bt_hciScoAddStep(int ev) __asm__("FUN_081f1dc0");
void bt_hciScoSetupStep(int ev) __asm__("FUN_081f1ccc");
void bt_hciScoAcceptStep(int ev) __asm__("FUN_081f1b5c");
void bt_hciScoRejectStep(int ev) __asm__("FUN_081f1a98");
void bt_hciScoDiscStep(int ev) __asm__("FUN_081f2194");
void bt_hciC26Step(int ev) __asm__("FUN_081f16d0");
void bt_hciPktTypeStep(int ev) __asm__("FUN_081f1540");

void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciKick(void)
{
    struct bt_hciCmd *c;
    struct dl *q;
    struct dl *h;

    if (bt_glob.hciState != 1 || bt_glob.cur)
        return;
    q = &bt_glob.f58;
    if (q->next) {
        bt_glob.f50 |= 16;
        return;
    }
    h = &bt_glob.hq[1];
    if (h->next == h)
        return;
    c = (struct bt_hciCmd *)dl_removeHead(h);
    bt_glob.cur = c;
    c->dl.next = 0;
    c->dl.prev = 0;
    switch (c->op) {
    case 1:
        bt_glob.f164 = bt_hciInqStep;
        break;
    case 16:
        bt_glob.f164 = bt_hciInqCancelStep;
        break;
    case 15:
        bt_glob.f164 = bt_hciScanStep;
        break;
    case 5:
        bt_glob.f164 = bt_hciCreateConnStep;
        break;
    case 6:
        bt_glob.f164 = bt_hciAcceptConnStep;
        break;
    case 8:
        bt_glob.f164 = bt_hciDisconnStep;
        break;
    case 11:
        bt_glob.f164 = bt_hciPinStep;
        break;
    case 9:
        bt_glob.f164 = bt_hciAuthReqStep;
        break;
    case 10:
        bt_glob.f164 = bt_hciLinkKeyStep;
        break;
    case 12:
        bt_glob.f164 = bt_hciSecDoneStep;
        break;
    case 13:
        bt_glob.f164 = bt_hciEncStep;
        break;
    case 14:
        bt_glob.f164 = bt_hciAuthEnStep;
        break;
    case 41:
        bt_glob.f164 = bt_hciSecDoneStep;
        bt_glob.f164(4);
        return;
    case 17:
        bt_glob.f164 = bt_hciNameStep2;
        break;
    case 18:
        bt_glob.f164 = bt_hciNameStep;
        break;
    case 19:
        bt_glob.f164 = bt_hciHoldStep;
        break;
    case 20:
        bt_glob.f164 = bt_hciSniffStep;
        break;
    case 21:
        bt_glob.f164 = bt_hciExitSniffStep;
        break;
    case 22:
        bt_glob.f164 = bt_hciParkStep;
        break;
    case 23:
        bt_glob.f164 = bt_hciExitParkStep;
        break;
    case 24:
        bt_glob.f164 = bt_hciSwitchRoleStep;
        break;
    case 25:
        bt_glob.f164 = bt_hciCodStep;
        break;
    case 35:
        bt_glob.f164 = bt_hciLinkPolicyStep;
        break;
    case 26:
        bt_glob.f164 = bt_hciReqStep;
        break;
    case 7:
    case 31:
        bt_glob.f164 = bt_hciAcceptStep;
        break;
    case 33:
        bt_glob.f164 = bt_hciLinkPolicySetStep;
        break;
    case 37:
        bt_glob.f164 = bt_hciCancelConnStep;
        break;
    case 38:
        bt_glob.f164 = bt_hciNameCancelStep;
        break;
    case 39:
        bt_glob.f164 = bt_hciInitStep;
        break;
    case 40:
        bt_glob.f164 = bt_hciRoleDiscStep;
        break;
    case 42:
        bt_glob.f164 = bt_hciPolicyStep;
        break;
    case 27:
        bt_glob.f164 = bt_hciScoAddStep;
        break;
    case 36:
        bt_glob.f164 = bt_hciScoSetupStep;
        break;
    case 28:
        bt_glob.f164 = bt_hciScoAcceptStep;
        break;
    case 29:
        bt_glob.f164 = bt_hciScoRejectStep;
        break;
    case 30:
        bt_glob.f164 = bt_hciScoDiscStep;
        break;
    case 32:
        bt_glob.f164 = bt_hciC26Step;
        break;
    case 43:
        bt_glob.f164 = bt_hciPktTypeStep;
        break;
    }
    bt_glob.f164(1);
}
