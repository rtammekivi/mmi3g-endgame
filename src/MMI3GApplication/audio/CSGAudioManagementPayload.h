#ifndef CSGAUDIOMANAGEMENTPAYLOAD_H
#define CSGAUDIOMANAGEMENTPAYLOAD_H

struct CAudioManagementAttribute7 {
    CAudioManagementAttribute7();
    CAudioManagementAttribute7 &operator=(const CAudioManagementAttribute7 &v) __asm__("FUN_0838ea88");
    int m_values[3];
};

struct CAudioManagementAttribute0 {
    CAudioManagementAttribute0();
    CAudioManagementAttribute0 &operator=(const CAudioManagementAttribute0 &v) __asm__("FUN_0838e8b2");
    int m_values[3];
};

struct CAudioManagementAttribute1 {
    CAudioManagementAttribute1();
    CAudioManagementAttribute1 &operator=(const CAudioManagementAttribute1 &v) __asm__("FUN_0838e902");
    int m_values[3];
};

struct CAudioManagementAttribute2 {
    CAudioManagementAttribute2();
    CAudioManagementAttribute2 &operator=(const CAudioManagementAttribute2 &v) __asm__("FUN_0838e952");
    int m_values[3];
};

struct CAudioManagementAttribute3 {
    CAudioManagementAttribute3();
    CAudioManagementAttribute3 &operator=(const CAudioManagementAttribute3 &v) __asm__("FUN_0838e9a2");
    int m_values[3];
};

struct CAudioManagementAttribute4 {
    CAudioManagementAttribute4();
    CAudioManagementAttribute4 &operator=(const CAudioManagementAttribute4 &v) __asm__("FUN_0838e9f2");
    int m_values[3];
};

struct CAudioManagementAttribute6 {
    CAudioManagementAttribute6();
    CAudioManagementAttribute6 &operator=(const CAudioManagementAttribute6 &v) __asm__("FUN_0838ea42");
    int m_values[3];
};

struct CAudioManagementAttribute8 {
    CAudioManagementAttribute8();
    CAudioManagementAttribute8 &operator=(const CAudioManagementAttribute8 &v) __asm__("FUN_0838f674");
    int m_values[7];
};

class CSGAudioManagementPayload {
public:
    CSGAudioManagementPayload(const CSGAudioManagementPayload &other);

    const int &attribute5() const { return m_attribute5; }
    const CAudioManagementAttribute7 &attribute7() const { return m_attribute7; }
    const CAudioManagementAttribute0 &attribute0() const { return m_attribute0; }
    const CAudioManagementAttribute1 &attribute1() const { return m_attribute1; }
    const CAudioManagementAttribute2 &attribute2() const { return m_attribute2; }
    const CAudioManagementAttribute3 &attribute3() const { return m_attribute3; }
    const CAudioManagementAttribute4 &attribute4() const { return m_attribute4; }
    const CAudioManagementAttribute6 &attribute6() const { return m_attribute6; }
    const CAudioManagementAttribute8 &attribute8() const { return m_attribute8; }
    const int &connection() const { return m_connection; }
    const bool &connected() const { return m_connected; }
    const bool &active() const { return m_active; }
    const bool &muted() const { return m_muted; }
    const int &result() const { return m_result; }
    const bool &available() const { return m_available; }
    const int &volume() const { return m_volume; }

private:
    int m_attribute5;
    CAudioManagementAttribute7 m_attribute7;
    CAudioManagementAttribute0 m_attribute0;
    CAudioManagementAttribute1 m_attribute1;
    CAudioManagementAttribute2 m_attribute2;
    CAudioManagementAttribute3 m_attribute3;
    CAudioManagementAttribute4 m_attribute4;
    CAudioManagementAttribute6 m_attribute6;
    CAudioManagementAttribute8 m_attribute8;
    int m_connection;
    bool m_connected;
    bool m_active;
    bool m_muted;
    int m_result;
    bool m_available;
    int m_volume;
};

#endif
