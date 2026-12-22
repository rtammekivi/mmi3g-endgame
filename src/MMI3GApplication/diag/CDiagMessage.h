#ifndef CDIAGMESSAGE_H
#define CDIAGMESSAGE_H

#include "CDiagParameters.h"

class CDiagMessage {
public:
    CDiagMessage(int operation, int scope, int id, int index, int type, CDiagParameters *parameters);
    int operation() const __asm__("FUN_086f16ac");
    int scope() const __asm__("FUN_086f16bc");
    int id() const __asm__("FUN_086f16cc");
    int index() const __asm__("FUN_08fd32e8");
    int data() const __asm__("FUN_08fd32f8");
    int type() const __asm__("FUN_086f16dc");
    CDiagParameters *parameters() const __asm__("FUN_086f16ec");

private:
    int m_operation;
    int m_scope;
    int m_id;
    int m_index;
    int m_data;
    CDiagParameters *m_parameters;
    int m_type;
};

#endif
