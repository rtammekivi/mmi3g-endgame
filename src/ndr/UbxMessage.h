#ifndef NDR_UBXMESSAGE_H
#define NDR_UBXMESSAGE_H

class UbxMsg {
public:
    UbxMsg(const unsigned char *data, int len) : m_data(data), m_len(len) {}
    virtual ~UbxMsg();
    virtual const char *getName() = 0;
    virtual int getClass() = 0;
    virtual int getId() = 0;
    virtual int check() __asm__("FUN_0807d088");
    void operator delete(void *) {}

    const unsigned char *m_data;
    int m_len;
};

class UbxNavPOSLLH : public UbxMsg {
public:
    UbxNavPOSLLH(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-POSLLH"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 2; }
    int lon() __asm__("FUN_0807d0b4");
    int lat() __asm__("FUN_0807d0ec");
    int height() __asm__("FUN_0807d124");
    int hMSL() __asm__("FUN_0807d160");
    unsigned hAcc() __asm__("FUN_0807d19c");
    unsigned vAcc() __asm__("FUN_0807d1cc");
};

class UbxNavDOP : public UbxMsg {
public:
    UbxNavDOP(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-DOP"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 4; }
    short pDOP() __asm__("FUN_0807d218");
    short vDOP() __asm__("FUN_0807d24c");
    short hDOP() __asm__("FUN_0807d280");
};

class UbxNavSOL : public UbxMsg {
public:
    UbxNavSOL(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-SOL"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 6; }
    short pDOP() __asm__("FUN_0807d2d0");
    int fixType() __asm__("FUN_0807d304");
};

class UbxNavTIMEUTC : public UbxMsg {
public:
    UbxNavTIMEUTC(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-TIMEUTC"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 33; }
};

class UbxNavVELNED : public UbxMsg {
public:
    UbxNavVELNED(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-VELNED"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 18; }
    unsigned speed() __asm__("FUN_0807d384");
    unsigned gSpeed() __asm__("FUN_0807d3bc");
    short heading() __asm__("FUN_0807d3f4");
    short cAcc() __asm__("FUN_0807d448");
};

class UbxNavSVINFO : public UbxMsg {
public:
    UbxNavSVINFO(const unsigned char *data, int len);
    virtual const char *getName() { return "NAV-SVINFO"; }
    virtual int getClass() { return 1; }
    virtual int getId() { return 48; }
    int prRes(int i) __asm__("FUN_0807d4b8");
};

class UbxMonHW : public UbxMsg {
public:
    UbxMonHW(const unsigned char *data, int len);
    virtual const char *getName() { return "MON-HW"; }
    virtual int getClass() { return 10; }
    virtual int getId() { return 9; }
};

#endif
