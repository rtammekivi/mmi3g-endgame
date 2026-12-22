/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceConversion __asm__("d_09d78128");
extern const char msgTVTypeToSType[] __asm__("s_09950e18");
extern const char msgSTypeToTVType[] __asm__("s_09950e6c");
extern const char msgMOAVNormToSGTVStandard[] __asm__("s_09951084");
extern const char msgSGTMStatusToMOTMStatus[] __asm__("s_099510e0");
extern const char msgMOTMStatusToSGTMStatus[] __asm__("s_0995113c");
extern const char msgSGScreenModeTTToMOScreenModeTT[] __asm__("s_09951198");
extern const char msgMOScreenModeTTToSGScreenModeTT[] __asm__("s_09951200");
extern const char msgMOTVMuteStatusToSGTVMuteStatus[] __asm__("s_099513a4");
extern const char msgMOCASInfoToSGCASInfo[] __asm__("s_0995146c");
extern const char msgSGKBDIDToMOKBDID[] __asm__("s_099514c8");
extern const char msgMOKBDIDToSGKBDID[] __asm__("s_09951520");
extern const char msgMOKBDEVToSGKBDEV[] __asm__("s_099515d0");
extern const char msgMOEWSTypeToSGEWSType[] __asm__("s_09951710");
extern const char msgMOEWSAreaToSGEWSArea[] __asm__("s_0995176c");
extern const char msgTVNormAreaToSystem[] __asm__("s_09950f64");
extern const char msgMOVideoFormatToSGSystem[] __asm__("s_09950fc0");

struct CTVSystem {
    int m_standard;
    int m_colour;
    int m_line;
};

struct CTVVideoSystem {
    int m_standard;
    int m_format;
};

namespace NTVHI01Conversion {

void convertTVNormAreaToSystem(CTVSystem &system, unsigned area) __asm__("FUN_08fac4c0");
void convertMOVideoFormatToSGSystem(CTVVideoSystem &system, int format) __asm__("FUN_08fac568");
int convertTVTypeToSType(const int &value) __asm__("FUN_08fac2e0");
int convertSTypeToTVType(const unsigned char &value) __asm__("FUN_08fac3b8");
int convertMOAVNormToSGTVStandard(const unsigned char &value) __asm__("FUN_08fac668");
int convertSGTMStatusToMOTMStatus(const int &value) __asm__("FUN_08fac6e0");
int convertMOTMStatusToSGTMStatus(const unsigned char &value) __asm__("FUN_08fac764");
int convertSGScreenModeTTToMOScreenModeTT(const int &value) __asm__("FUN_08fac7f0");
int convertMOScreenModeTTToSGScreenModeTT(const unsigned char &value) __asm__("FUN_08fac89c");
int convertMOTVMuteStatusToSGTVMuteStatus(const unsigned char &value) __asm__("FUN_08faca14");
int convertMOCASInfoToSGCASInfo(const unsigned char &value) __asm__("FUN_08faca90");
int convertSGKBDIDToMOKBDID(const int &value) __asm__("FUN_08facb0c");
int convertMOKBDIDToSGKBDID(const unsigned char &value) __asm__("FUN_08facbc8");
int convertMOKBDEVToSGKBDEV(const unsigned char &value) __asm__("FUN_08faccc8");
int convertMOEWSTypeToSGEWSType(int value) __asm__("FUN_08face04");
int convertMOEWSAreaToSGEWSArea(int value) __asm__("FUN_08faceb4");

int convertTVTypeToSType(const int &value)
{
    int result = 0;
    switch (value) {
    case 255:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 10;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgTVTypeToSType, value);
        break;
    }
    }
    return result;
}

int convertSTypeToTVType(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 255;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 10;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgSTypeToTVType, value);
        break;
    }
    }
    return result;
}

int convertMOAVNormToSGTVStandard(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOAVNormToSGTVStandard, value);
        break;
    }
    }
    return result;
}

int convertSGTMStatusToMOTMStatus(const int &value)
{
    int result = 0;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgSGTMStatusToMOTMStatus, value);
        break;
    }
    }
    return result;
}

int convertMOTMStatusToSGTMStatus(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOTMStatusToSGTMStatus, value);
        break;
    }
    }
    return result;
}

int convertSGScreenModeTTToMOScreenModeTT(const int &value)
{
    int result = 0;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 10;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    case 14:
        result = 14;
        break;
    case 15:
        result = 15;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgSGScreenModeTTToMOScreenModeTT, value);
        break;
    }
    }
    return result;
}

int convertMOScreenModeTTToSGScreenModeTT(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 10;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    case 14:
        result = 14;
        break;
    case 15:
        result = 15;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOScreenModeTTToSGScreenModeTT, value);
        break;
    }
    }
    return result;
}

int convertMOTVMuteStatusToSGTVMuteStatus(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOTVMuteStatusToSGTVMuteStatus, value);
        break;
    }
    }
    return result;
}

int convertMOCASInfoToSGCASInfo(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOCASInfoToSGCASInfo, value);
        break;
    }
    }
    return result;
}

int convertSGKBDIDToMOKBDID(const int &value)
{
    int result = 0;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 255:
        result = 0;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgSGKBDIDToMOKBDID, value);
        break;
    }
    }
    return result;
}

int convertMOKBDIDToSGKBDID(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOKBDIDToSGKBDID, value);
        break;
    }
    }
    return result;
}

int convertMOKBDEVToSGKBDEV(const unsigned char &value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOKBDEVToSGKBDEV, value);
        break;
    }
    }
    return result;
}

int convertMOEWSTypeToSGEWSType(int value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 255;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    case 6:
        result = 6;
        break;
    case 7:
        result = 7;
        break;
    case 8:
        result = 8;
        break;
    case 9:
        result = 9;
        break;
    case 10:
        result = 10;
        break;
    case 11:
        result = 11;
        break;
    case 12:
        result = 12;
        break;
    case 13:
        result = 13;
        break;
    case 14:
        result = 14;
        break;
    case 15:
        result = 15;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOEWSTypeToSGEWSType, value);
        break;
    }
    }
    return result;
}

int convertMOEWSAreaToSGEWSArea(int value)
{
    int result = 255;
    switch (value) {
    case 0:
        result = 255;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    case 5:
        result = 5;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOEWSAreaToSGEWSArea, value);
        break;
    }
    }
    return result;
}

void convertTVNormAreaToSystem(CTVSystem &system, const unsigned area)
{
    if (area <= 37) {
        system.m_line = 0;
        system.m_standard = 0;
        system.m_colour = 1;
        switch ((int)area) {
        case 0:
            system.m_line = 255;
            system.m_colour = 255;
            break;
        case 6:
        case 8:
        case 22:
        case 33:
        case 34:
            system.m_line = 1;
            system.m_standard = 1;
            break;
        default:
            system.m_line = 0;
            system.m_standard = 0;
            system.m_colour = 1;
            break;
        }
    } else {
        CHBTrace trace(&traceConversion);
        trace.info(msgTVNormAreaToSystem, area);
    }
}

void convertMOVideoFormatToSGSystem(CTVVideoSystem &system, int format)
{
    system.m_format = 255;
    switch (format) {
    case 1:
        system.m_format = 1;
        break;
    case 0:
        system.m_format = 0;
        break;
    default: {
        CHBTrace trace(&traceConversion);
        trace.info(msgMOVideoFormatToSGSystem, format);
        break;
    }
    }
}

}
