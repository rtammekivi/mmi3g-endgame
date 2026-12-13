/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CDDTxBufferEventMsgnwEj=0x0807e738 _ZN19CDDTxBufferEventMsgC1ERKiij=0x09173054 */

struct CDDClient { int m_0[2]; int m_address; };
struct CDDClientList { CDDClient &at(int i) __asm__("FUN_08060c80"); int m_0; };
struct CDDTxBufferEventMsg {
    CDDTxBufferEventMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[124];
};
struct CDDTxBufferEventData { char m_[1]; };
class CSPHDataDisplayStubEvents {
public:
    void informTxBufferFreeElements(const int &freeElements) __asm__("FUN_091716a8");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CDDTxBufferEventMsg *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CDDClientList m_clients;
};
void CSPHDataDisplayStubEvents::informTxBufferFreeElements(const int &freeElements)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CDDTxBufferEventMsg *msg = new CDDTxBufferEventMsg(address, 512, 0x80000000);
        CDDTxBufferEventData &s = *(CDDTxBufferEventData *)(msg->m_raw + 56);
        *(int *)((char *)&s + 64) = freeElements;
        send(client, msg);
    }
}
