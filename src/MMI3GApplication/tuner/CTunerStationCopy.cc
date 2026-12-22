/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CTunerStation {
    char m_band;
    int m_frequency;
    int m_station;
    short m_program;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
};

void copyTunerStation(CTunerStation *station, const CTunerStation &other) __asm__("FUN_09129e7c");

void copyTunerStation(CTunerStation *station, const CTunerStation &other)
{
    station->m_band = other.m_band;
    station->m_frequency = other.m_frequency;
    station->m_station = other.m_station;
    station->m_program = other.m_program;
    station->m_10 = other.m_10;
    station->m_14 = other.m_14;
    station->m_18 = other.m_18;
    station->m_1c = other.m_1c;
    station->m_20 = other.m_20;
}
