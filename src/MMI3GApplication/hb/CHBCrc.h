#ifndef CHBCRC_H
#define CHBCRC_H

#pragma interface

class CHBCrc {
public:
    CHBCrc(int type);
    virtual ~CHBCrc();
    void update(unsigned char value) __asm__("FUN_08c7cdf4");

private:
    int m_type;
    unsigned m_value;
};

#endif
