/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CSensorPhalanxPart {
public:
    void initialize() __asm__("FUN_0937e7ec");
};

void CSensorPhalanxPart::initialize()
{
}

class CSensorTemperature {
public:
    void requestSwitch() __asm__("FUN_09376008");

private:
    char m_temperature[888];
    int m_switchRequested;
};

void CSensorTemperature::requestSwitch()
{
    m_switchRequested = 1;
}

class CSensorGpsTime {
public:
    void invalidate() __asm__("FUN_09380224");

private:
    char m_time[480];
    int m_offset;
};

void CSensorGpsTime::invalidate()
{
    m_offset = -250000;
}
