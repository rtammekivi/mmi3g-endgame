/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
class CNavOptionValues {
public:
    int &operator[](int option) __asm__("FUN_0829aa90");
    void setDefaults() __asm__("FUN_0829aab4");

    int m_values[9];
};

struct SVehicleSettings {
    int m_0[2];
    int m_type;
};

struct SGuidanceState {
    int m_0[7];
    int m_28;
};

extern SVehicleSettings *vehicleSettings __asm__("d_09874968");
extern SGuidanceState guidanceState __asm__("d_09a5b274");

void CNavOptionValues::setDefaults()
{
    SVehicleSettings *settings;
    (*this)[1] = (settings = vehicleSettings)->m_type == 2;
    (*this)[2] = 0;
    (*this)[3] = 0;
    (*this)[4] = 0;
    (*this)[5] = 0;
    (*this)[7] = 10;
    (*this)[6] = guidanceState.m_28;
    (*this)[8] = settings->m_type == 1 ? 60 : 180;
}
