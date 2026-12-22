#ifndef CHBMESSAGEADDRESS_H
#define CHBMESSAGEADDRESS_H

#pragma interface

class CHBMessageAddress {
public:
    CHBMessageAddress();
    ~CHBMessageAddress();

    int m_address;
    int m_instance;
    int m_sequence;
};

struct SNavOrder {
    SNavOrder();
    SNavOrder(int auftragsnummer, const CHBMessageAddress &client);
    ~SNavOrder();

    int m_auftragsnummer;
    CHBMessageAddress m_client;
};

class CNavOrderList {
public:
    void append(const SNavOrder &order) __asm__("FUN_081e2820");
    int count() const { return m_count; }
    SNavOrder &at(int index) __asm__("FUN_08e46a14");
    SNavOrder &itemAt(int index) __asm__("FUN_08e46ac0");
    void remove(int first, int last) __asm__("FUN_08e46af8");

private:
    int m_count;
    int m_capacity;
    SNavOrder *m_data;
    SNavOrder m_default;
};

class CNavOrderVector {
public:
    CNavOrderVector(int capacity);
    virtual ~CNavOrderVector();
    int find(CHBMessageAddress &client, int auftragsnummer) __asm__("FUN_08e46a4c");
    int take(CHBMessageAddress &client, int auftragsnummer) __asm__("FUN_08e46b70");
    void append(const SNavOrder &order) { m_orders.append(order); }

private:
    CNavOrderList m_orders;
};

#endif
