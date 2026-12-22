/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNaviPositionC1Ev=0x08340410 _ZN13CNaviPositionC1ERKiS1_=0x080c0750 _ZN13CNaviPositionC1ERKS_=0x08340424 _ZN13CNaviPositionD1Ev=0x0834043a _ZN16CLocationElementC1Ev=0x08340884 _ZN16CLocationElementD1Ev=0x08340920 _ZN19CLocationDescriptorC1Ev=0x08343ed8 _ZN19CLocationDescriptorC1ERKS_=0x08343194 _ZN19CLocationDescriptorD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CLocationElement.h"

extern "C" int abs(int value);

extern const char textNorth[] __asm__("d_0948c4d4");
extern const char textSouth[] __asm__("d_0948c4d8");
extern const char formatLatitude[] __asm__("s_0948c4dc");
extern const char textEast[] __asm__("d_0948c4ec");
extern const char textWest[] __asm__("d_0948c4f0");
extern const char formatLongitude[] __asm__("s_0948c4f4");

int CNaviPosition::operator==(const CNaviPosition &other) const
{
    if (getLatitude() == other.getLatitude() && getLongitude() == other.getLongitude())
        return 1;
    return 0;
}

void CNaviPosition::split(int angle, int &degree, int &minute, int &second, int &fraction) const
{
    degree = angle / 11930464;
    angle -= degree * 11930464;
    angle = abs(angle);
    fraction = angle / 11930;
    minute = angle / 198841;
    angle -= minute * 198841;
    second = angle / 3314;
}

CHBString CNaviPosition::toString() const
{
    CHBString text;
    CHBString direction;
    int second;
    int fraction;
    int degree;
    int minute;
    direction = textNorth;
    int latitude = m_latitude;
    split(latitude, degree, minute, second, fraction);
    if (latitude < 0)
        direction = textSouth;
    direction.format(formatLatitude, degree, minute, second, direction.c_str());
    text += direction.c_str();
    int longitude = m_longitude;
    split(longitude, degree, minute, second, fraction);
    direction = textEast;
    if (longitude < 0)
        direction = textWest;
    direction.format(formatLongitude, degree, minute, second, direction.c_str());
    text += direction;
    return text;
}

void CNaviPosition::splitLongitude(int angle, int &degree, int &minute, int &second, int &fraction, int &direction) const
{
    degree = angle / 11930464;
    int rest = abs(angle - degree * 11930464);
    fraction = rest / 11930;
    minute = rest / 198841;
    rest -= minute * 198841;
    second = rest / 3314;
    if (degree < 0)
        degree = -degree;
    direction = 1;
    if (angle < 0)
        direction = 0;
}

void CNaviPosition::splitLatitude(int angle, int &degree, int &minute, int &second, int &fraction, int &direction) const
{
    degree = angle / 11930464;
    int rest = abs(angle - degree * 11930464);
    fraction = rest / 11930;
    minute = rest / 198841;
    rest -= minute * 198841;
    second = rest / 3314;
    if (degree < 0)
        degree = -degree;
    direction = 0;
    if (angle < 0)
        direction = 1;
}

int CLocationElement::operator==(const CLocationElement &other) const
{
    return getText() == other.getText() && getFormat() == other.getFormat() && getType() == other.getType() && getPosition() == other.getPosition();
}
