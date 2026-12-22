/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI12CVideoClientEvPT_PKS1_i=0x0842a4ac _ZN7CHBListI12CVideoClientE7reserveEi=0x0847eed8 */
#include "CHBList.h"

class CValueStream {
public:
    CValueStream &operator>>(int &v) __asm__("FUN_08062310");
};

struct CVideoClient {
    unsigned char m_screen;
    unsigned char m_client;

    int equals(const CVideoClient &client) const __asm__("FUN_0847a790");
};

CValueStream &operator>>(CValueStream &s, CVideoClient &v) __asm__("FUN_0847a7bc");
CValueStream &readClients(CHBList<CVideoClient> &v, CValueStream &s) __asm__("FUN_0847ef48");
int equalClients(const CVideoClient *a, const CVideoClient *b, int n) __asm__("FUN_0847d2e0");

template void CHBList<CVideoClient>::reserve(int n);

int CVideoClient::equals(const CVideoClient &client) const
{
    int equal = 0;
    if (m_screen == client.m_screen)
        if (m_client == client.m_client)
            equal = 1;
    return equal;
}

CValueStream &readClients(CHBList<CVideoClient> &v, CValueStream &s)
{
    int n = 0;
    s >> n >> v.m_default;
    v.reserve(n);
    for (int i = 0; i < n; i++)
        s >> v.m_data[i];
    v.m_count = n;
    return s;
}

int equalClients(const CVideoClient *a, const CVideoClient *b, int n)
{
    int equal = a == b;
    if (!equal) {
        int valid = (a != 0) & (b != 0);
        if (valid) {
            if (n >= 0) {
                equal = 1;
                if (n-- > 0) {
                    do {
                        equal &= -(a[n].equals(b[n]) != 0);
                    } while (n-- > 0 && equal);
                }
            }
        }
    }
    return equal;
}
