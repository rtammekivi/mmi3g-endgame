/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSendKindTo __asm__("d_09cfd99c");

struct SSeatTarget {
    int set1a8(int v) __asm__("FUN_08841dcc");
    int set1c0(int v) __asm__("FUN_08841e10");
    int set1d8(int v) __asm__("FUN_08841e54");
    int set1f0(int v) __asm__("FUN_08841e98");
    int set208(int v) __asm__("FUN_08841edc");
    int set220(int v) __asm__("FUN_08841f1c");
    int set238(int v) __asm__("FUN_08841f5c");
    int set264(int v) __asm__("FUN_08841f9c");
    int send(int v) __asm__("FUN_08c5ae20");
};

SSeatTarget *resolveSitzHeizung(int handle) __asm__("FUN_091f3608");
int propByte(void *prop) __asm__("FUN_0809d03c");

class CCarClimateCDEFHandler {
public:
    void sendKindTo(int kind, const int &a, const int &b, const int &c, const int &d) __asm__("FUN_08845368");

private:
    char m_0[52];
    int m_handle;
    int m_ready;
    int m_active;
    char m_64[56];
    int m_skip;
};

void CCarClimateCDEFHandler::sendKindTo(int kind, const int &a, const int &b, const int &c, const int &d)
{
    CHBTrace trace(&traceSendKindTo);
    if (m_ready == 1 && m_active == 1) {
        SSeatTarget *target = resolveSitzHeizung(m_handle);
        unsigned char bits = propByte((char *)target + 0x264);
        int lb, la, lc, ld;
        switch (a) {
        case 0:
            la = 0;
            break;
        case 1:
            la = 1;
            break;
        case 2:
            la = 2;
            break;
        case 3:
            la = 3;
            break;
        case 4:
            la = 4;
            break;
        case 5:
            la = 5;
            break;
        case 6:
            la = 6;
            break;
        case 7:
            la = 7;
            break;
        default:
            la = 0;
            break;
        }
        switch (b) {
        case 0:
            lb = 0;
            break;
        case 1:
            lb = 1;
            break;
        case 2:
            lb = 2;
            break;
        case 3:
            lb = 3;
            break;
        case 4:
            lb = 4;
            break;
        case 5:
            lb = 5;
            break;
        case 6:
            lb = 6;
            break;
        case 7:
            lb = 7;
            break;
        default:
            lb = 0;
            break;
        }
        switch (c) {
        case 0:
            lc = 0;
            break;
        case 1:
            lc = 1;
            break;
        case 2:
            lc = 2;
            break;
        case 3:
            lc = 3;
            break;
        case 4:
            lc = 4;
            break;
        case 5:
            lc = 5;
            break;
        case 6:
            lc = 6;
            break;
        case 7:
            lc = 7;
            break;
        default:
            lc = 0;
            break;
        }
        switch (d) {
        case 0:
            ld = 0;
            break;
        case 1:
            ld = 1;
            break;
        case 2:
            ld = 2;
            break;
        case 3:
            ld = 3;
            break;
        case 4:
            ld = 4;
            break;
        case 5:
            ld = 5;
            break;
        case 6:
            ld = 6;
            break;
        case 7:
            ld = 7;
            break;
        default:
            ld = 0;
            break;
        }
        switch (kind) {
        case 0:
            if (!m_skip) {
                if (a || c)
                    bits &= 0xfe;
                if (b || d)
                    bits &= 0xfd;
                target->set208((unsigned char)propByte((char *)target + 0x208));
                target->set220((unsigned char)propByte((char *)target + 0x220));
                target->set238((unsigned char)propByte((char *)target + 0x238));
                if (bits & 1) {
                    target->set1a8(propByte((char *)target + 0x1a8));
                    target->set1d8(propByte((char *)target + 0x1d8));
                } else {
                    target->set1a8(0);
                    target->set1d8(0);
                }
                if ((bits >> 1) & 1) {
                    target->set1c0(propByte((char *)target + 0x1c0));
                    target->set1f0(propByte((char *)target + 0x1f0));
                } else {
                    target->set1c0(0);
                    target->set1f0(0);
                }
                target->set264(bits);
                target->send(0);
            }
            m_skip = 0;
            break;
        case 3:
            if (a || c)
                bits |= 1;
            if (b || d)
                bits |= 2;
            target->set264(bits);
            target->set208((unsigned char)propByte((char *)target + 0x208));
            target->set220((unsigned char)propByte((char *)target + 0x220));
            target->set238((unsigned char)propByte((char *)target + 0x238));
            target->set1a8(la);
            target->set1c0(lb);
            target->set1d8(lc);
            target->set1f0(ld);
            target->send(0);
            break;
        default:
            break;
        }
    }
}
