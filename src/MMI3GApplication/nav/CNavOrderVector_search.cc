/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 */
#include "CHBMessageAddress.h"

SNavOrder::SNavOrder(int auftragsnummer, const CHBMessageAddress &client)
    : m_auftragsnummer(auftragsnummer), m_client(client)
{
}

int CNavOrderVector::find(CHBMessageAddress &client, int auftragsnummer)
{
    bool isFound = false;
    int count = m_orders.count();
    for (int i = 0; i < count && !isFound; i++) {
        if (auftragsnummer == m_orders.at(i).m_auftragsnummer) {
            client = m_orders.at(i).m_client;
            isFound = true;
        }
    }
    return isFound;
}

int CNavOrderVector::take(CHBMessageAddress &client, int auftragsnummer)
{
    bool isFound = false;
    int count = m_orders.count();
    for (int i = 0; i < count && !isFound; i++) {
        if (auftragsnummer == m_orders.itemAt(i).m_auftragsnummer) {
            client = m_orders.itemAt(i).m_client;
            m_orders.remove(i, i);
            isFound = true;
        }
    }
    return isFound;
}
