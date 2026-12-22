#ifndef CNDLFILEKEY_H
#define CNDLFILEKEY_H

class CNdlFileKey {
public:
    CNdlFileKey();
    CNdlFileKey(const void *key, int first, int second, int third, unsigned short type, long long size);
    CNdlFileKey(const char *path, int first, int second, int third, unsigned short type, long long size);
    bool isValid() __asm__("FUN_08237290");

private:
    char m_key[20];
    int m_first;
    int m_second;
    int m_third;
    unsigned short m_type;
    long long m_size;
    int m_isValid;
};

#endif
