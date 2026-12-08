/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CTelPhoneFeaturesC1Ev=0x08f7c134 _ZN17CTelPhoneFeaturesD1Ev=0x08f7c1a4 */
#include "CHBTrace.h"

struct CTelPhoneFeatures {
    CTelPhoneFeatures();
    ~CTelPhoneFeatures();
    int f[9];
};

struct FeatureList {
    int m_count;
    int m_cap;
    int *m_data;
    int m_dflt;
};

const int *featureAt(const FeatureList *l, int i) __asm__("FUN_084ab134");

typedef void (*CbFeatures)(void *, const CTelPhoneFeatures *);

class CSGTelDevPhoneFeat {
public:
    void Evnt_PhoneEvSupportedFeatures(const FeatureList &list, int gcf) __asm__("FUN_084ab178");

private:
    char *callbacks() { return (char *)this + 20; }

    char m_0[20];
};

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgPhoneEvSupportedFeatures[] __asm__("s_09530654");
extern const char errPhoneEvSupportedFeatures[] __asm__("s_09530678");

void CSGTelDevPhoneFeat::Evnt_PhoneEvSupportedFeatures(const FeatureList &list, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvSupportedFeatures, list.m_count, gcf);
    CTelPhoneFeatures features;
    if (gcf == 0) {
        for (int i = 0; i < list.m_count; i++) {
            switch (*featureAt(&list, i)) {
            case 0:
                features.f[0] = 1;
                break;
            case 1:
                features.f[1] = 1;
                break;
            case 2:
                features.f[2] = 1;
                break;
            case 3:
                features.f[3] = 1;
                break;
            case 4:
                features.f[4] = 1;
                break;
            case 5:
                features.f[5] = 1;
                break;
            case 6:
                features.f[6] = 1;
                break;
            case 7:
                features.f[7] = 1;
                break;
            case 8:
                features.f[8] = 1;
                break;
            default:
                trace.error(errPhoneEvSupportedFeatures, *featureAt(&list, i));
                break;
            }
        }
        (*(CbFeatures *)(*(char **)callbacks() + 48))(callbacks(), &features);
    }
}
