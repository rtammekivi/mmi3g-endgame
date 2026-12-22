#ifndef CDIAGMESSAGE_H
#define CDIAGMESSAGE_H

#include "CDiagParameters.h"

class CDiagMessage {
public:
    int operation() const __asm__("FUN_086f16ac");
    int scope() const __asm__("FUN_086f16bc");
    int id() const __asm__("FUN_086f16cc");
    int index() const __asm__("FUN_08fd32e8");
    int data() const __asm__("FUN_08fd32f8");
    int type() const __asm__("FUN_086f16dc");
    CDiagParameters *parameters() const __asm__("FUN_086f16ec");
};

#endif
