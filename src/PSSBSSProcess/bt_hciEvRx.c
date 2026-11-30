/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciOp {
    char pad0[0x2c];
    int f2c;
    unsigned char ev;
    unsigned char len;
    char pad32[2];
    unsigned char *p;
};

extern unsigned char bt_hciStatus __asm__("d_083d6d9d");
extern unsigned short bt_lastErr __asm__("d_083d8e58");

void bt_hciInqResult(unsigned char ev, unsigned char *p, int rssi) __asm__("FUN_081ec238");
void bt_hciScanOff(void) __asm__("FUN_081ec1d0");
void bt_hciConnRequest(unsigned char ev, unsigned char *p) __asm__("FUN_081ee1b4");
void bt_hciConnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081ef55c");
void bt_hciDisconnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081ef0c0");
void bt_hciScoConnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f1e6c");
void bt_hciScoChanged(int len, unsigned char *p) __asm__("FUN_081f15dc");
void bt_hciKeyReqEvent(int ev, unsigned char *addr) __asm__("FUN_081f2c0c");
void bt_pinReq(int ev, unsigned char *addr) __asm__("FUN_081f2b98");
void bt_hciAuthComplete(int len, unsigned char *p) __asm__("FUN_081f3590");
void bt_hciReturnKeys(int len, unsigned char *p) __asm__("FUN_081f2cdc");
void bt_hciKeyNotify(unsigned char len, unsigned char *p) __asm__("FUN_081f2d70");
void bt_hciEncChange(int len, unsigned char *p) __asm__("FUN_081f33a0");
void bt_hciNameDone(int len, unsigned char *p) __asm__("FUN_081ee858");
void bt_hciRoleChange(int len, unsigned char *p) __asm__("FUN_081ee9a8");
void bt_hciModeChange(int len, unsigned char *p) __asm__("FUN_081ee8dc");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
struct bt_hciOp *bt_hciFindOp(unsigned char ev, unsigned char *p) __asm__("FUN_081ec354");
void bt_hciReqDone(struct bt_hciOp *r) __asm__("FUN_081ec474");

int bt_hciEvRx(unsigned char code, unsigned char len, unsigned char *p) __asm__("FUN_081ec4e8");

int bt_hciEvRx(unsigned char code, unsigned char len, unsigned char *p)
{
    struct bt_hciOp *op;
    unsigned short opc;
    int ok;

    switch (code) {
    case 34:
        bt_hciInqResult(len, p, 1);
        break;
    case 2:
        bt_hciInqResult(len, p, 0);
        break;
    case 1:
        bt_hciStatus = *p;
        bt_hciScanOff();
        break;
    case 4:
        bt_hciConnRequest(len, p);
        break;
    case 3:
        bt_hciConnComplete(len, p);
        break;
    case 5:
        bt_hciDisconnComplete(len, p);
        break;
    case 44:
        bt_hciScoConnComplete(len, p);
        break;
    case 45:
        bt_hciScoChanged(len, p);
        break;
    case 22:
        bt_hciKeyReqEvent(len, p);
        break;
    case 23:
        bt_pinReq(len, p);
        break;
    case 6:
        bt_hciAuthComplete(len, p);
        break;
    case 21:
        bt_hciReturnKeys(len, p);
        break;
    case 24:
        bt_hciKeyNotify(len, p);
        break;
    case 8:
        bt_hciEncChange(len, p);
        break;
    case 7:
        bt_hciNameDone(len, p);
        break;
    case 18:
        bt_hciRoleChange(len, p);
        break;
    case 20:
        bt_hciModeChange(len, p);
        break;
    case 27:
    case 32:
        break;
    default:
        ok = 0;
        if (bt_glob.tmrCb != 0) {
            switch (code) {
            case 14:
                opc = le16_get(p + 1);
                break;
            case 15:
                opc = le16_get(p + 2);
                break;
            default:
                opc = 0;
                break;
            }
            if (opc != 0) {
                if (opc == bt_lastErr)
                    ok = 1;
            } else if (code == bt_glob.tmrEv)
                ok = 1;
        }
        if (ok == 1) {
            bt_glob.tmrCb(code, len, p);
            break;
        }
        op = bt_hciFindOp(code, p);
        if (op == 0)
            return 0;
        op->f2c = 0;
        op->ev = code;
        op->len = len;
        op->p = p;
        bt_hciReqDone(op);
        break;
    }
    return 1;
}
