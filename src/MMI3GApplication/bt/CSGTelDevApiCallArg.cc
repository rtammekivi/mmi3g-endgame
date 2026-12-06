/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CMsg_0849eeb8C1EPv13CBSSMessageId=0x0849eeb8 _ZN13CMsg_084a038cC1EPv13CBSSMessageId=0x084a038c _ZN13CMsg_084a2588C1EPv13CBSSMessageId=0x084a2588 _ZN13CMsg_084b0b0cC1EPv13CBSSMessageId=0x084b0b0c _ZN13CMsg_084bc6c8C1EPv13CBSSMessageId=0x084bc6c8 _ZN13CMsg_084be644C1EPv13CBSSMessageId=0x084be644 */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CTelDevApi.h"

class CMsg_0849eeb8 {
public:
    CMsg_0849eeb8(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CMsg_084a038c {
public:
    CMsg_084a038c(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CMsg_084a2588 {
public:
    CMsg_084a2588(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CMsg_084b0b0c {
public:
    CMsg_084b0b0c(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CMsg_084bc6c8 {
public:
    CMsg_084bc6c8(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CMsg_084be644 {
public:
    CMsg_084be644(void *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevDialUpApi {
public:
    int Call_GetGPRSContext(const CHBString & a, int b) __asm__("FUN_0849eed4");
    int Call_CloseConnection(const CHBString & a, int b) __asm__("FUN_0849ef90");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevVCardApi {
public:
    int Call_SetDevGroup(const int & a, int b) __asm__("FUN_084a04f0");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevSMSApi {
public:
    int Call_Write(const int & a, int b) __asm__("FUN_084a27a0");
    int Call_Send(const int & a, int b) __asm__("FUN_084a285c");
    int Call_SetDevGroup(const int & a, int b) __asm__("FUN_084a2a30");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevPhoneApi {
public:
    int Call_MPY_Select(const int & a, int b) __asm__("FUN_084b0c40");
    int Call_MemoryDial(const int & a, int b) __asm__("FUN_084b11e8");
    int Call_Hangup(const int & a, int b) __asm__("FUN_084b1448");
    int Call_Dial(const CHBString & a, int b) __asm__("FUN_084b1504");
    int Call_WriteProductionData(const CHBString & a, int b) __asm__("FUN_084b164c");
    int Call_ReadEmergencyNumbers(const int & a, int b) __asm__("FUN_084b19c4");
    int Call_ReadOperatorList(const int & a, int b) __asm__("FUN_084b1d04");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevSWUpdateApi {
public:
    int Call_StartUpdate(const int & a, int b) __asm__("FUN_084bc770");
    int Call_TransferUpdateData(const CHBString & a, int b) __asm__("FUN_084bc82c");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevDeviceDataApi {
public:
    int Call_WriteEntry(const int & a, int b) __asm__("FUN_084be660");
    int Call_SetDevGroup(const int & a, int b) __asm__("FUN_084be834");

private:
    CBSSHandleT *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandleT *handle, int a, void *msg) __asm__("FUN_08f735c8");
};

extern const CHBTraceInfo trace_GetGPRSContext_0849eed4 __asm__("d_09cdda40");
extern const char msg_GetGPRSContext_0849eed4[] __asm__("s_0952bb38");
extern const CBSSMessageId id_GetGPRSContext_0849eed4 __asm__("d_0952bb64");
extern const char name_GetGPRSContext_0849eed4[] __asm__("s_0952bb6c");
extern const char arg_GetGPRSContext_0849eed4[] __asm__("s_0952bb7c");
extern const CHBTraceInfo trace_CloseConnection_0849ef90 __asm__("d_09cdda58");
extern const char msg_CloseConnection_0849ef90[] __asm__("s_0952bb84");
extern const CBSSMessageId id_CloseConnection_0849ef90 __asm__("d_0952bbb0");
extern const char name_CloseConnection_0849ef90[] __asm__("s_0952bbb8");
extern const char arg_CloseConnection_0849ef90[] __asm__("s_0952bb7c");
extern const CHBTraceInfo trace_SetDevGroup_084a04f0 __asm__("d_09cddb00");
extern const char msg_SetDevGroup_084a04f0[] __asm__("s_0952c4a4");
extern const CBSSMessageId id_SetDevGroup_084a04f0 __asm__("d_0952c4cc");
extern const char name_SetDevGroup_084a04f0[] __asm__("s_0952c4d4");
extern const char arg_SetDevGroup_084a04f0[] __asm__("s_0952c4e4");
extern const CHBTraceInfo trace_Write_084a27a0 __asm__("d_09cddbc0");
extern const char msg_Write_084a27a0[] __asm__("s_0952d180");
extern const CBSSMessageId id_Write_084a27a0 __asm__("d_0952d1a0");
extern const char name_Write_084a27a0[] __asm__("s_0952d1a8");
extern const char arg_Write_084a27a0[] __asm__("s_0952cec8");
extern const CHBTraceInfo trace_Send_084a285c __asm__("d_09cddbd8");
extern const char msg_Send_084a285c[] __asm__("s_0952d1b0");
extern const CBSSMessageId id_Send_084a285c __asm__("d_0952d1d0");
extern const char name_Send_084a285c[] __asm__("s_0952d1d8");
extern const char arg_Send_084a285c[] __asm__("s_0952cec8");
extern const CHBTraceInfo trace_SetDevGroup_084a2a30 __asm__("d_09cddc68");
extern const char msg_SetDevGroup_084a2a30[] __asm__("s_0952d280");
extern const CBSSMessageId id_SetDevGroup_084a2a30 __asm__("d_0952d2a4");
extern const char name_SetDevGroup_084a2a30[] __asm__("s_0952d2ac");
extern const char arg_SetDevGroup_084a2a30[] __asm__("s_0952d2bc");
extern const CHBTraceInfo trace_MPY_Select_084b0c40 __asm__("d_09cdde18");
extern const char msg_MPY_Select_084b0c40[] __asm__("s_09533708");
extern const CBSSMessageId id_MPY_Select_084b0c40 __asm__("d_09533730");
extern const char name_MPY_Select_084b0c40[] __asm__("s_09533738");
extern const char arg_MPY_Select_084b0c40[] __asm__("s_09532aac");
extern const CHBTraceInfo trace_MemoryDial_084b11e8 __asm__("d_09cddf08");
extern const char msg_MemoryDial_084b11e8[] __asm__("s_09533948");
extern const CBSSMessageId id_MemoryDial_084b11e8 __asm__("d_09533970");
extern const char name_MemoryDial_084b11e8[] __asm__("s_09533978");
extern const char arg_MemoryDial_084b11e8[] __asm__("s_09533984");
extern const CHBTraceInfo trace_Hangup_084b1448 __asm__("d_09cddf68");
extern const char msg_Hangup_084b1448[] __asm__("s_09533a40");
extern const CBSSMessageId id_Hangup_084b1448 __asm__("d_09533a64");
extern const char name_Hangup_084b1448[] __asm__("s_09533a6c");
extern const char arg_Hangup_084b1448[] __asm__("s_09532aac");
extern const CHBTraceInfo trace_Dial_084b1504 __asm__("d_09cddf80");
extern const char msg_Dial_084b1504[] __asm__("s_09533a74");
extern const CBSSMessageId id_Dial_084b1504 __asm__("d_09533a94");
extern const char name_Dial_084b1504[] __asm__("s_09533a9c");
extern const char arg_Dial_084b1504[] __asm__("s_09533138");
extern const CHBTraceInfo trace_WriteProductionData_084b164c __asm__("d_09cddfb0");
extern const char msg_WriteProductionData_084b164c[] __asm__("s_09533af0");
extern const CBSSMessageId id_WriteProductionData_084b164c __asm__("d_09533b20");
extern const char name_WriteProductionData_084b164c[] __asm__("s_09533b28");
extern const char arg_WriteProductionData_084b164c[] __asm__("s_09532a6c");
extern const CHBTraceInfo trace_ReadEmergencyNumbers_084b19c4 __asm__("d_09cde100");
extern const char msg_ReadEmergencyNumbers_084b19c4[] __asm__("s_09533ce8");
extern const CBSSMessageId id_ReadEmergencyNumbers_084b19c4 __asm__("d_09533d18");
extern const char name_ReadEmergencyNumbers_084b19c4[] __asm__("s_09533d20");
extern const char arg_ReadEmergencyNumbers_084b19c4[] __asm__("s_09533d38");
extern const CHBTraceInfo trace_ReadOperatorList_084b1d04 __asm__("d_09cde178");
extern const char msg_ReadOperatorList_084b1d04[] __asm__("s_09533e7c");
extern const CBSSMessageId id_ReadOperatorList_084b1d04 __asm__("d_09533ea8");
extern const char name_ReadOperatorList_084b1d04[] __asm__("s_09533eb0");
extern const char arg_ReadOperatorList_084b1d04[] __asm__("s_09533d38");
extern const CHBTraceInfo trace_StartUpdate_084bc770 __asm__("d_09cde274");
extern const char msg_StartUpdate_084bc770[] __asm__("s_095377cc");
extern const CBSSMessageId id_StartUpdate_084bc770 __asm__("d_095377f8");
extern const char name_StartUpdate_084bc770[] __asm__("s_09537800");
extern const char arg_StartUpdate_084bc770[] __asm__("s_09537810");
extern const CHBTraceInfo trace_TransferUpdateData_084bc82c __asm__("d_09cde28c");
extern const char msg_TransferUpdateData_084bc82c[] __asm__("s_0953781c");
extern const CBSSMessageId id_TransferUpdateData_084bc82c __asm__("d_0953784c");
extern const char name_TransferUpdateData_084bc82c[] __asm__("s_09537854");
extern const char arg_TransferUpdateData_084bc82c[] __asm__("s_09537868");
extern const CHBTraceInfo trace_WriteEntry_084be660 __asm__("d_09cde2f8");
extern const char msg_WriteEntry_084be660[] __asm__("s_09538c28");
extern const CBSSMessageId id_WriteEntry_084be660 __asm__("d_09538c54");
extern const char name_WriteEntry_084be660[] __asm__("s_09538c5c");
extern const char arg_WriteEntry_084be660[] __asm__("s_09538c68");
extern const CHBTraceInfo trace_SetDevGroup_084be834 __asm__("d_09cde3a0");
extern const char msg_SetDevGroup_084be834[] __asm__("s_09538d1c");
extern const CBSSMessageId id_SetDevGroup_084be834 __asm__("d_09538d48");
extern const char name_SetDevGroup_084be834[] __asm__("s_09538d50");
extern const char arg_SetDevGroup_084be834[] __asm__("s_09538d60");

int CSGTelDevDialUpApi::Call_GetGPRSContext(const CHBString & a, int b)
{
    CHBTrace trace(&trace_GetGPRSContext_0849eed4);
    trace.info(msg_GetGPRSContext_0849eed4);
    CMsg_0849eeb8 msg(this, id_GetGPRSContext_0849eed4);
    CBSSHandleT *handle = lookup(name_GetGPRSContext_0849eed4);
    if (handle != 0 && handle->checkStr(arg_GetGPRSContext_0849eed4, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevDialUpApi::Call_CloseConnection(const CHBString & a, int b)
{
    CHBTrace trace(&trace_CloseConnection_0849ef90);
    trace.info(msg_CloseConnection_0849ef90);
    CMsg_0849eeb8 msg(this, id_CloseConnection_0849ef90);
    CBSSHandleT *handle = lookup(name_CloseConnection_0849ef90);
    if (handle != 0 && handle->checkStr(arg_CloseConnection_0849ef90, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevVCardApi::Call_SetDevGroup(const int & a, int b)
{
    CHBTrace trace(&trace_SetDevGroup_084a04f0);
    trace.info(msg_SetDevGroup_084a04f0);
    CMsg_084a038c msg(this, id_SetDevGroup_084a04f0);
    CBSSHandleT *handle = lookup(name_SetDevGroup_084a04f0);
    if (handle != 0 && handle->checkInt(arg_SetDevGroup_084a04f0, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevSMSApi::Call_Write(const int & a, int b)
{
    CHBTrace trace(&trace_Write_084a27a0);
    trace.info(msg_Write_084a27a0);
    CMsg_084a2588 msg(this, id_Write_084a27a0);
    CBSSHandleT *handle = lookup(name_Write_084a27a0);
    if (handle != 0 && handle->checkInt(arg_Write_084a27a0, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevSMSApi::Call_Send(const int & a, int b)
{
    CHBTrace trace(&trace_Send_084a285c);
    trace.info(msg_Send_084a285c);
    CMsg_084a2588 msg(this, id_Send_084a285c);
    CBSSHandleT *handle = lookup(name_Send_084a285c);
    if (handle != 0 && handle->checkInt(arg_Send_084a285c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevSMSApi::Call_SetDevGroup(const int & a, int b)
{
    CHBTrace trace(&trace_SetDevGroup_084a2a30);
    trace.info(msg_SetDevGroup_084a2a30);
    CMsg_084a2588 msg(this, id_SetDevGroup_084a2a30);
    CBSSHandleT *handle = lookup(name_SetDevGroup_084a2a30);
    if (handle != 0 && handle->checkInt(arg_SetDevGroup_084a2a30, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_MPY_Select(const int & a, int b)
{
    CHBTrace trace(&trace_MPY_Select_084b0c40);
    trace.info(msg_MPY_Select_084b0c40);
    CMsg_084b0b0c msg(this, id_MPY_Select_084b0c40);
    CBSSHandleT *handle = lookup(name_MPY_Select_084b0c40);
    if (handle != 0 && handle->checkInt(arg_MPY_Select_084b0c40, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_MemoryDial(const int & a, int b)
{
    CHBTrace trace(&trace_MemoryDial_084b11e8);
    trace.info(msg_MemoryDial_084b11e8);
    CMsg_084b0b0c msg(this, id_MemoryDial_084b11e8);
    CBSSHandleT *handle = lookup(name_MemoryDial_084b11e8);
    if (handle != 0 && handle->checkInt(arg_MemoryDial_084b11e8, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_Hangup(const int & a, int b)
{
    CHBTrace trace(&trace_Hangup_084b1448);
    trace.info(msg_Hangup_084b1448);
    CMsg_084b0b0c msg(this, id_Hangup_084b1448);
    CBSSHandleT *handle = lookup(name_Hangup_084b1448);
    if (handle != 0 && handle->checkInt(arg_Hangup_084b1448, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_Dial(const CHBString & a, int b)
{
    CHBTrace trace(&trace_Dial_084b1504);
    trace.info(msg_Dial_084b1504);
    CMsg_084b0b0c msg(this, id_Dial_084b1504);
    CBSSHandleT *handle = lookup(name_Dial_084b1504);
    if (handle != 0 && handle->checkStr(arg_Dial_084b1504, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_WriteProductionData(const CHBString & a, int b)
{
    CHBTrace trace(&trace_WriteProductionData_084b164c);
    trace.info(msg_WriteProductionData_084b164c);
    CMsg_084b0b0c msg(this, id_WriteProductionData_084b164c);
    CBSSHandleT *handle = lookup(name_WriteProductionData_084b164c);
    if (handle != 0 && handle->checkStr(arg_WriteProductionData_084b164c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_ReadEmergencyNumbers(const int & a, int b)
{
    CHBTrace trace(&trace_ReadEmergencyNumbers_084b19c4);
    trace.info(msg_ReadEmergencyNumbers_084b19c4);
    CMsg_084b0b0c msg(this, id_ReadEmergencyNumbers_084b19c4);
    CBSSHandleT *handle = lookup(name_ReadEmergencyNumbers_084b19c4);
    if (handle != 0 && handle->checkInt(arg_ReadEmergencyNumbers_084b19c4, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevPhoneApi::Call_ReadOperatorList(const int & a, int b)
{
    CHBTrace trace(&trace_ReadOperatorList_084b1d04);
    trace.info(msg_ReadOperatorList_084b1d04);
    CMsg_084b0b0c msg(this, id_ReadOperatorList_084b1d04);
    CBSSHandleT *handle = lookup(name_ReadOperatorList_084b1d04);
    if (handle != 0 && handle->checkInt(arg_ReadOperatorList_084b1d04, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevSWUpdateApi::Call_StartUpdate(const int & a, int b)
{
    CHBTrace trace(&trace_StartUpdate_084bc770);
    trace.info(msg_StartUpdate_084bc770);
    CMsg_084bc6c8 msg(this, id_StartUpdate_084bc770);
    CBSSHandleT *handle = lookup(name_StartUpdate_084bc770);
    if (handle != 0 && handle->checkInt(arg_StartUpdate_084bc770, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevSWUpdateApi::Call_TransferUpdateData(const CHBString & a, int b)
{
    CHBTrace trace(&trace_TransferUpdateData_084bc82c);
    trace.info(msg_TransferUpdateData_084bc82c);
    CMsg_084bc6c8 msg(this, id_TransferUpdateData_084bc82c);
    CBSSHandleT *handle = lookup(name_TransferUpdateData_084bc82c);
    if (handle != 0 && handle->checkStr(arg_TransferUpdateData_084bc82c, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevDeviceDataApi::Call_WriteEntry(const int & a, int b)
{
    CHBTrace trace(&trace_WriteEntry_084be660);
    trace.info(msg_WriteEntry_084be660);
    CMsg_084be644 msg(this, id_WriteEntry_084be660);
    CBSSHandleT *handle = lookup(name_WriteEntry_084be660);
    if (handle != 0 && handle->checkInt(arg_WriteEntry_084be660, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGTelDevDeviceDataApi::Call_SetDevGroup(const int & a, int b)
{
    CHBTrace trace(&trace_SetDevGroup_084be834);
    trace.info(msg_SetDevGroup_084be834);
    CMsg_084be644 msg(this, id_SetDevGroup_084be834);
    CBSSHandleT *handle = lookup(name_SetDevGroup_084be834);
    if (handle != 0 && handle->checkInt(arg_SetDevGroup_084be834, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}
