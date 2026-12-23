/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strtol=0x0804a400 */
extern "C" long strtol(const char *text, char **end, int base);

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
extern const short *characterTypes __asm__("d_09a610f0");

void scaleValue(int kind, const char *text, char mode, int *value, int limit) __asm__("FUN_08299418");

static inline int isDigit(unsigned char c)
{
    return characterTypes[c] & 32;
}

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

void scaleValue(int kind, const char *text, char mode, int *value, int limit)
{
    int result = *value;
    if (text) {
        while (*text && !isDigit(*text))
            text++;
        if (*text)
            result = strtol(text, 0, 10);
    } else {
        switch (mode) {
        case '1':
            result = result / 2;
            break;
        case '2':
            result = result * 3 / 4;
            break;
        case '3':
            result = result * 9 / 10;
            break;
        case '4':
            break;
        case '5':
            result = result * 10 / 9;
            break;
        case '6':
            result = result * 4 / 3;
            break;
        case '7':
            result = result * 2;
            break;
        default:
            return;
        }
        if (result <= 0)
            result = 1;
        if (result > limit)
            result = limit;
    }
    if (result >= 0 & limit >= result)
        *value = result;
}
