/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc __assert=0x0804cd20 _ZN7CKalmanILi6EEC2Ev=0x0937b79c _ZN10CSensorSumC1Ef=0x0937b278 _ZN17CISGyroBiasKalmanC1Ev=0x0937a514 _ZN20CSensorInitialValuesC1Ev=0x0937b868 _ZTV11CGyroKalman=0x09a1b80c _ZN11CGyroKalmanC1Ev=0x0937b8ac */
#include "CGyroKalman.h"

extern "C" void __assert(const char *expression, const char *file, unsigned line, const char *function);

extern const char textMaximumIndex[] __asm__("s_09a1b8e4");
extern const char gyroKalmanFile[] __asm__("s_09a1b8fc");

CGyroKalman::CGyroKalman()
    : m_state(0), m_660(0), m_isLoaded(0), m_668(0), m_672(0), m_676(0), m_680(0), m_684(0), m_686(0), m_688(0), m_count690(0), m_692(0),
      m_696(0), m_700(0), m_travelled(0), m_708(0), m_angle(0), m_lastAngle(0), m_lastTime(0), m_lastValue(0),
      m_sampleCount(0), m_nextSample(0), m_firstSample(0), m_movementStart(0), m_measuredOffset(0), m_offsetCount(0),
      m_isSwitchRequested(1), m_movementCount(0), m_unmarkedCount(0), m_isMovementLeft(0), m_isCounted(0), m_908(0),
      m_912(0), m_invertedCount(0), m_920(0), m_gyroScale(0), m_gyroOffset(0), m_wheelScale(0), m_savedGyroScale(0),
      m_savedGyroOffset(0), m_savedWheelScale(0), m_heading(0), m_speed(0), m_sine(0), m_cosine(0), m_doubleSine(0),
      m_doubleCosine(0), m_972(1), m_latitude(0), m_longitude(0), m_latitudeCosine(0), m_inverseCosine(0), m_1008(0), m_1012(0),
      m_headingDegrees(0), m_initialCount(0), m_lastTravelled(0), m_initialGyroScale(0), m_initialGyroOffset(0),
      m_initialWheelScale(0), m_1040(0), m_1044(0), m_1048(0), m_1052(0), m_1056(0), m_1060(0), m_1064(0), m_1068(0), m_1072(0), m_1076(0),
      m_angleNoise(0), m_1084(0), m_correctionCount(0), m_1092(1), m_1096(1), m_isStandstill(0), m_1104(), m_1128(0), m_standstillCount(0), m_isStanding(1), m_wheelGap(0), m_1144(0),
      m_1148(0), m_1150(0), m_1152(0), m_isOffsetForced(0), m_1160(0), m_gpsDistance(0), m_1168(0), m_1172(0),
      m_1176(0), m_1180(0), m_1720(32767), m_1724(0), m_reportedAngle(0), m_1732(0), m_lastTelegram(), m_1748(0), m_1752(0),
      m_1754(0), m_1756(0), m_1760(0), m_flags(0), m_isBiasUsed(0), m_1796(0)
{
    if (maximumIndex() != Size)
        __assert(textMaximumIndex, gyroKalmanFile, 465, 0);
}
