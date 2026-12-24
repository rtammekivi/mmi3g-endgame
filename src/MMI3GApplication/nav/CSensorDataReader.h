#ifndef CSENSORDATAREADER_H
#define CSENSORDATAREADER_H

class CSensorDataReader {
public:
    CSensorDataReader(const char *data, int length);
    ~CSensorDataReader();
    bool isValid() const __asm__("FUN_09375cac");
    int size() const __asm__("FUN_09375b5c");
    int next() __asm__("FUN_09375c54");
    int identifier() const __asm__("FUN_09375e24");
    int length() const __asm__("FUN_09375c80");
    const void *data() const __asm__("FUN_09375c98");
    int readInteger() const __asm__("FUN_09375cd8");
    int readShort() const __asm__("FUN_09375cc0");
    float readFloat() const __asm__("FUN_0937a438");

private:
    int m_0[12];
};

#endif
