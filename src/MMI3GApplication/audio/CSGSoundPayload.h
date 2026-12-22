#ifndef CSGSOUNDPAYLOAD_H
#define CSGSOUNDPAYLOAD_H

#include "CHBString.h"

struct CSoundAttribute0 {
    CSoundAttribute0();
    CSoundAttribute0 &operator=(const CSoundAttribute0 &v) __asm__("FUN_08392b7c");
    int m_values[4];
};

struct CSoundAttribute1 {
    CSoundAttribute1();
    CSoundAttribute1 &operator=(const CSoundAttribute1 &v) __asm__("FUN_08392b3a");
    int m_values[1];
};

struct CSoundAttribute3 {
    CSoundAttribute3();
    CSoundAttribute3 &operator=(const CSoundAttribute3 &v) __asm__("FUN_08392c9e");
    int m_values[1];
};

struct CSoundLevel {
    CSoundLevel();
    CSoundLevel &operator=(const CSoundLevel &v) __asm__("FUN_08392cda");
    int m_values[1];
};

struct CSoundAttribute12 {
    CSoundAttribute12();
    CSoundAttribute12 &operator=(const CSoundAttribute12 &v) __asm__("FUN_08392d30");
    int m_values[12];
};

struct CSoundRange {
    CSoundRange();
    CSoundRange &operator=(const CSoundRange &v) __asm__("FUN_08392bce");
    int m_values[3];
};

struct CSoundTable {
    CSoundTable();
    CSoundTable &operator=(const CSoundTable &v) __asm__("FUN_08392c1a");
    int m_values[3];
};

struct CSoundAttribute15 {
    CSoundAttribute15();
    CSoundAttribute15 &operator=(const CSoundAttribute15 &v) __asm__("FUN_08392c5e");
    int m_values[3];
};

class CSGSoundPayload {
public:
    CSGSoundPayload(const CSGSoundPayload &other);

    const CSoundAttribute0 &attribute0() const { return m_attribute0; }
    const CSoundAttribute1 &attribute1() const { return m_attribute1; }
    const CSoundAttribute3 &attribute3() const { return m_attribute3; }
    const CSoundLevel &attribute4() const { return m_attribute4; }
    const CSoundLevel &attribute5() const { return m_attribute5; }
    const CSoundLevel &attribute6() const { return m_attribute6; }
    const CSoundLevel &attribute7() const { return m_attribute7; }
    const CSoundLevel &attribute8() const { return m_attribute8; }
    const CSoundLevel &attribute9() const { return m_attribute9; }
    const CSoundLevel &attribute10() const { return m_attribute10; }
    const CSoundLevel &attribute20() const { return m_attribute20; }
    const CSoundLevel &attribute11() const { return m_attribute11; }
    const CSoundAttribute12 &attribute12() const { return m_attribute12; }
    const int &attribute13() const { return m_attribute13; }
    const CSoundRange &attribute2() const { return m_attribute2; }
    const CSoundTable &attribute14() const { return m_attribute14; }
    const CSoundAttribute15 &attribute15() const { return m_attribute15; }
    const CSoundRange &attribute16() const { return m_attribute16; }
    const CSoundTable &attribute17() const { return m_attribute17; }
    const CSoundRange &attribute18() const { return m_attribute18; }
    const CSoundRange &attribute19() const { return m_attribute19; }
    const CSoundTable &attribute21() const { return m_attribute21; }
    const CHBString &name0() const { return m_name0; }
    const CHBString &name1() const { return m_name1; }
    const CHBString &name2() const { return m_name2; }
    const CHBString &name3() const { return m_name3; }
    const CHBString &name4() const { return m_name4; }
    const int &sink() const { return m_sink; }
    const int &source() const { return m_source; }
    const CSoundLevel &level0() const { return m_level0; }
    const CSoundLevel &level1() const { return m_level1; }
    const CSoundLevel &level2() const { return m_level2; }
    const CSoundLevel &level3() const { return m_level3; }
    void setAttribute0(const CSoundAttribute0 &value) { m_attribute0 = value; }
    void setAttribute1(const CSoundAttribute1 &value) { m_attribute1 = value; }
    void setAttribute3(const CSoundAttribute3 &value) { m_attribute3 = value; }
    void setAttribute4(const CSoundLevel &value) { m_attribute4 = value; }
    void setAttribute5(const CSoundLevel &value) { m_attribute5 = value; }
    void setAttribute6(const CSoundLevel &value) { m_attribute6 = value; }
    void setAttribute7(const CSoundLevel &value) { m_attribute7 = value; }
    void setAttribute8(const CSoundLevel &value) { m_attribute8 = value; }
    void setAttribute9(const CSoundLevel &value) { m_attribute9 = value; }
    void setAttribute10(const CSoundLevel &value) { m_attribute10 = value; }
    void setAttribute20(const CSoundLevel &value) { m_attribute20 = value; }
    void setAttribute11(const CSoundLevel &value) { m_attribute11 = value; }
    void setAttribute12(const CSoundAttribute12 &value) { m_attribute12 = value; }
    void setAttribute13(const int &value) { m_attribute13 = value; }
    void setAttribute2(const CSoundRange &value) { m_attribute2 = value; }
    void setAttribute14(const CSoundTable &value) { m_attribute14 = value; }
    void setAttribute15(const CSoundAttribute15 &value) { m_attribute15 = value; }
    void setAttribute16(const CSoundRange &value) { m_attribute16 = value; }
    void setAttribute17(const CSoundTable &value) { m_attribute17 = value; }
    void setAttribute18(const CSoundRange &value) { m_attribute18 = value; }
    void setAttribute19(const CSoundRange &value) { m_attribute19 = value; }
    void setAttribute21(const CSoundTable &value) { m_attribute21 = value; }
    void setName0(const CHBString &value) { m_name0 = value; }
    void setName1(const CHBString &value) { m_name1 = value; }
    void setName2(const CHBString &value) { m_name2 = value; }
    void setName3(const CHBString &value) { m_name3 = value; }
    void setName4(const CHBString &value) { m_name4 = value; }

private:
    CSoundAttribute0 m_attribute0;
    CSoundAttribute1 m_attribute1;
    CSoundAttribute3 m_attribute3;
    CSoundLevel m_attribute4;
    CSoundLevel m_attribute5;
    CSoundLevel m_attribute6;
    CSoundLevel m_attribute7;
    CSoundLevel m_attribute8;
    CSoundLevel m_attribute9;
    CSoundLevel m_attribute10;
    CSoundLevel m_attribute20;
    CSoundLevel m_attribute11;
    CSoundAttribute12 m_attribute12;
    int m_attribute13;
    CSoundRange m_attribute2;
    CSoundTable m_attribute14;
    CSoundAttribute15 m_attribute15;
    CSoundRange m_attribute16;
    CSoundTable m_attribute17;
    CSoundRange m_attribute18;
    CSoundRange m_attribute19;
    CSoundTable m_attribute21;
    CHBString m_name0;
    CHBString m_name1;
    CHBString m_name2;
    CHBString m_name3;
    CHBString m_name4;
    int m_sink;
    int m_source;
    CSoundLevel m_level0;
    CSoundLevel m_level1;
    CSoundLevel m_level2;
    CSoundLevel m_level3;
};

#endif
