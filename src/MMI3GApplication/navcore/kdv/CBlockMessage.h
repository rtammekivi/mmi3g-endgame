#ifndef CBLOCKMESSAGE_H
#define CBLOCKMESSAGE_H

class CBlockMessage {
public:
    CBlockMessage(int number, int type, int usage, int option);
    int id() const __asm__("FUN_08ed6644");

private:
    int m_number;
    int m_type;
    int m_usage;
    int m_option;
};

#endif
