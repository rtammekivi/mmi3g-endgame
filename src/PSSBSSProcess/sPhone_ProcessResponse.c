/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int id;
    char pad04[0x0c - 0x04];
    const char **name;
};

struct PbEntry {
    int index;
    char name[0xa5 - 0x04];
    char number[0xd0 - 0xa5];
    int numberType;
    unsigned int category;
    int simFlag;
};

struct SubscriberNumber {
    char number[0x2c];
    int type;
    unsigned int service;
};

struct OperatorEntry {
    unsigned int state;
    char code[0x0c - 0x04];
    char name[0x27 - 0x0c];
    char shortName[0x30 - 0x27];
};

struct OperatorInfo {
    unsigned int mode;
    int format;
    char code[0x10 - 0x08];
    char name[0x2b - 0x10];
    char shortName[0x34 - 0x2b];
};

struct PhoneNumber {
    int type;
    char number[0x2c];
};

struct DriverInfo {
    char name[0x18];
    int major;
    int minor;
    int build;
};

struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xb0];
};

struct SmsEntry {
    int index;
    unsigned int status;
    char name[0x34 - 0x08];
    struct SmsPdu pdu;
};

struct SmsTime {
    int sec;
    int min;
    int hour;
    int day;
    int month;
    int year;
    int tz;
};

struct SmsAddress {
    unsigned char len;
    unsigned char toa;
    unsigned char digits[10];
};

struct SmsUserData {
    int len;
    int udhi;
    int dcs;
    unsigned char data[0xa0];
    int udl;
};

struct CradleInfo {
    unsigned char serviceId;
    unsigned char recordLocalId;
    unsigned char partNumber[5];
    unsigned char hwDate[2];
    unsigned char swDate[2];
    unsigned char supplierId;
    unsigned char manufacturingDate[3];
    unsigned char serialNumber[4];
};

struct CradleSelfTest {
    unsigned char status;
    unsigned char audio;
    unsigned char mobile;
    unsigned char defect;
};

struct SignalQuality {
    int feature;
    signed char rssi;
    signed char ber;
};

struct OperatorResp {
    int feature;
    struct OperatorInfo *info;
};

struct sPhoneResp {
    int id;
    int type;
    int status;
    int reason;
    union {
        int value;
        unsigned short count;
        short temperature;
        unsigned int v[15];
        struct CradleInfo cradle;
        struct CradleSelfTest selftest;
        struct SignalQuality quality;
        struct OperatorResp op;
    } u;
    union {
        void *data[4];
        char *text;
        struct DriverInfo *driver;
        struct PhoneNumber *number;
        struct SubscriberNumber *subscribers;
        struct OperatorEntry *operators;
        char (*emergency)[7];
        struct {
            void *pad;
            unsigned int size;
    struct SmsEntry *sms;
            struct PbEntry *entries;
        } list;
    } d;
    char pad5c[0x8c - 0x5c];
    int async;
};

enum sPhoneCmdType {
    PHONE_CMD_DTMF = 24
};

enum sPhoneCmdFlags {
    PHONE_CMD_ASYNC = 1
};

struct sPhoneCmd {
    int id;
    enum sPhoneCmdType type;
    union {
        char *number;
        int callId;
    } u;
    char pad0c[0x48 - 0x0c];
    enum sPhoneCmdFlags flags;
};

struct sPhone {
    void *owner;
    char pad004[0x00c - 0x004];
    void *phone;
    char pad010[0xc54 - 0x010];
    void *respMgr;
    char padc58[0xc64 - 0xc58];
    void *codecMgr;
    char padc68[0xc88 - 0xc68];
    int nadPresent;
    char padc8c[0xed0 - 0xc8c];
    int diagPending;
    char paded4[0xee0 - 0xed4];
    const char *codec;
    char padee4[0xef8 - 0xee4];
    void *diagSema;
    int diagState;
    char padf00[0xf04 - 0xf00];
    char diagData[0xf1a - 0xf04];
    char diagCradle[0xf34 - 0xf1a];
    char diagResult;
    char padf35[0xff4 - 0xf35];
    int nadPower;
    unsigned int nadModemState;
    int dtmfActive;
    char *dtmfSeq;
    int dtmfCallId;
    unsigned int dtmfPos;
    void *offTimer;
    int offTimerId;
    void *savedResp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SMS_SendReadPropertyResp(void *p, void *gcf, int used, int total, const char *result) __asm__("FUN_0812a830");
int sPhone_SendCallHandlingResp(void *p, void *gcf, const char *reason, const char *result) __asm__("FUN_08126854");
int sPhone_SendCradleSelfTestResp(void *p, void *gcf, const char *status, const char *audioConnection, const char *mobileConnection, const char *hwDefect, const char *result) __asm__("FUN_0812aca8");
int sPhone_SendDiagAntennaResp(void *p, void *gcf, const char *status, const char *result) __asm__("FUN_0812aad0");
int sPhone_SendDialResp(void *p, void *gcf, int callId, const char *reason, const char *result) __asm__("FUN_08121cf4");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SendGetBatteryChargeResp(void *p, void *gcf, int level, const char *result) __asm__("FUN_08125744");
int sPhone_SendGetCradleStateResp(void *p, void *gcf, const char *cradleState, const char *result) __asm__("FUN_0812ae50");
int sPhone_SendGetDebugEERResp(void *p, void *gcf, int locationId, int reason, int ssRelease, const char *result) __asm__("FUN_0812b03c");
int sPhone_SendGetDriverInfoResp(void *p, void *gcf, const char *name, const char *version, const char *result) __asm__("FUN_0812a2cc");
int sPhone_SendGetEchoCancellationResp(void *p, void *gcf, const char *value, const char *result) __asm__("FUN_08128e50");
int sPhone_SendGetExtendedReleaseCauseResp(void *p, void *gcf, const char *releaseCause, const char *result) __asm__("FUN_0812b114");
int sPhone_SendGetInbandRingingResp(void *p, void *gcf, const char *value, const char *result) __asm__("FUN_08128db0");
int sPhone_SendGetLocalSIMStateResp(void *p, void *gcf, const char *value, const char *result) __asm__("FUN_08128f90");
int sPhone_SendGetLockstateResp(void *p, void *gcf, const char *lockState, const char *result) __asm__("FUN_08123d40");
int sPhone_SendGetMobileStandardResp(void *p, void *gcf, const char *mobileStandard, const char *result) __asm__("FUN_0812b1b4");
int sPhone_SendGetMuteStateResp(void *p, void *gcf, const char *muteState, const char *result) __asm__("FUN_0812adb0");
int sPhone_SendGetNetworkOperatorResp(void *p, void *gcf, const char *code, const char *name, const char *shortName, const char *mode, const char *result) __asm__("FUN_08128958");
int sPhone_SendGetPINCountResp(void *p, void *gcf, int pinCount, const char *result) __asm__("FUN_08124eb8");
int sPhone_SendGetPhonebooksResp(void *p, void *gcf, void *list, const char *result) __asm__("FUN_0812a01c");
int sPhone_SendGetPowerStateResp(void *p, void *gcf, const char *powerState, const char *result) __asm__("FUN_081250f4");
int sPhone_SendGetRadioBandsResp(void *p, void *resp, unsigned int bands, const char *result) __asm__("FUN_0812a470");
int sPhone_SendGetRegisterStateResp(void *p, void *gcf, const char *registerState, const char *result) __asm__("FUN_0812595c");
int sPhone_SendGetSIMStateResp(void *p, void *gcf, const char *value, const char *result) __asm__("FUN_08128ef0");
int sPhone_SendGetSMSMemStateResp(void *p, void *gcf, const char *state, const char *result) __asm__("FUN_08125300");
int sPhone_SendGetSignalQualityResp(void *p, void *gcf, int rssi, int ber, const char *result) __asm__("FUN_0812550c");
int sPhone_SendGetSupportedFeaturesResp(void *p, void *gcf, void *features, const char *result) __asm__("FUN_0812af90");
int sPhone_SendGetTempStateResp(void *p, void *gcf, const char *tempState, const char *result) __asm__("FUN_0812aef0");
int sPhone_SendGetTemperatureResp(void *p, void *gcf, int temperature, const char *result) __asm__("FUN_08129f6c");
int sPhone_SendIdentifyCradleResp(void *p, void *gcf, int serviceId, int recordLocalId, const char *partNumber, const char *hwDate, const char *swDate, int suplierId, const char *manufacturingDate, const char *serialNumber, const char *result) __asm__("FUN_0812ab70");
int sPhone_SendIdentifyModelResp(void *p, void *gcf, const char *vendor, const char *model, const char *version, const char *result) __asm__("FUN_08124954");
int sPhone_SendReadEmergencyNumbersResp(void *p, void *gcf, int count, void *numbers, const char *result) __asm__("FUN_0812a5fc");
int sPhone_SendReadOperatorListResp(void *p, void *gcf, int count, void *stateList, void *codeList, void *nameList, void *shortNameList, const char *reason, const char *result) __asm__("FUN_081264a4");
int sPhone_SendReadPhonebookEntryResp(void *p, void *gcf, void *fv1, void *fv2, void *fv3, void *fv4, void *fv5, const char *result) __asm__("FUN_0812a0c8");
int sPhone_SendReadPhonebookPropertyResp(void *p, void *gcf, int used, int total, int firstIndex, int lastIndex, int numberLength, int nameLength, const char *result) __asm__("FUN_0812a1c4");
int sPhone_SendReadProductionDataResp(void *p, void *gcf, const char *data, const char *result) __asm__("FUN_081286f4");
int sPhone_SendReadRingtonePropertiesResp(void *p, void *gcf, int minIndex, int maxIndex, int minVolume, int maxVolume, const char *result) __asm__("FUN_0812a388");
int sPhone_SendReadStoragesResp(void *p, void *gcf, void *rdList, void *wrList, void *rxList, const char *result) __asm__("FUN_08126ba0");
int sPhone_SendReadStringResp(void *p, void *gcf, const char *ident, const char *value, const char *resultIdent, const char *result) __asm__("FUN_08127108");
int sPhone_SendReadSubscriberNumberListResp(void *p, void *gcf, int count, void *numberList, void *numberTypeList, void *serviceList, const char *result) __asm__("FUN_08126134");
int sPhone_SendReadVoiceMailNumberResp(void *p, void *gcf, const char *number, int numberType, const char *result) __asm__("FUN_08127cb4");
int sPhone_SendSMSPeekDetailPDUResp(void *p, void *gcf, const char *name, const char *status, const char *pdu, const char *result) __asm__("FUN_0812a9d0");
int sPhone_SendSMSPeekDetailResp(void *p, void *gcf, const char *serviceCenter, int year, int month, int day, int hour, int minute, int second, int timezone, const char *name, const char *number, const char *status, const char *text, const char *result) __asm__("FUN_08127f40");
int sPhone_SendSMSReadSCAResp(void *p, void *gcf, const char *number, int numberType, const char *result) __asm__("FUN_0812a8f8");
int sPhone_SendSMSWritePDUResp(void *p, void *gcf, int index, const char *result) __asm__("FUN_0812a780");
int sPhone_SendSendPDUResp(void *p, void *gcf, int msgReference, const char *result) __asm__("FUN_0812a6d0");
int sPhone_SendSimAPResp(void *p, void *gcf, const char *simapResult, const char *result) __asm__("FUN_08129030");
int sPhone_ProcessNADModemState(void *handle, unsigned int state) __asm__("FUN_0812b254");
int sPhone_ProcessResponseNOK(struct sPhone *p, struct sPhoneResp *resp, struct GcfMsg *gcf) __asm__("FUN_0812b470");
int sPhone_SwitchOffTimerExpired(void *timer, void *handle) __asm__("FUN_0813ebc8");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int StarRec_PAL_TimerStart(void *timer, int ms, int (*cb)(void *timer, void *arg), void *arg, int *id) __asm__("FUN_08046b00");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
int SmsPdu_GetTimestamp(struct SmsPdu *pdu, struct SmsTime *t) __asm__("FUN_0815a280");
int SmsPdu_GetAddress(struct SmsPdu *pdu, struct SmsAddress *addr) __asm__("FUN_0815a0b4");
int SmsPdu_DecodeAddress(const struct SmsAddress *addr, char *out, int size) __asm__("FUN_0815a568");
int SmsPdu_GetUserData(struct SmsPdu *pdu, struct SmsUserData *ud) __asm__("FUN_0815a370");
int SmsPdu_UserDataToUtf8(struct SmsUserData *ud, char *out, unsigned int outLen) __asm__("FUN_0815a7c0");
int SmsPdu_GetDcs(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a134");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int ResponseMgr_GetRespStruct(void *mgr, int id, struct GcfMsg **resp) __asm__("FUN_0813ef38");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int sPhone_ProcessResponse(struct sPhone *p, struct sPhoneResp *resp) __asm__("FUN_0812c620");

extern const char fmt_hex1[] __asm__("s_08326028");
extern const char fmt_hex2[] __asm__("s_08326030");
extern const char fmt_hex3[] __asm__("s_0832603c");
extern const char fmt_version[] __asm__("s_083257ac");
extern const char msg_ResponseMgr_GetRespStruct[] __asm__("s_08324f5c");
extern const char msg_ResponseMgr_Remove[] __asm__("s_08324f9c");
extern const char msg_invalid_parameter[] __asm__("s_08324f2c");
extern const char msg_ok_GCFStruct_AppendIdentListFV[] __asm__("s_083251e4");
extern const char msg_ok_GCFStruct_AppendIntListFV[] __asm__("s_08325264");
extern const char msg_ok_GCFStruct_AppendStringListFV[] __asm__("s_083252a4");
extern const char msg_ok_GCFStruct_InitListFV[] __asm__("s_08325118");
extern const char msg_ok_GPhone_Execute[] __asm__("s_08326d1c");
extern const char msg_ok_StarRec_PAL_SemaSignal[] __asm__("s_08326138");
extern const char msg_ok_StarRec_PAL_calloc[] __asm__("s_08326ca4");
extern const char msg_ok_StarRec_PAL_strcpy[] __asm__("s_08326ce0");
extern const char msg_ok_StarRec_StrCodecMgrEncode[] __asm__("s_08325d50");
extern const char msg_ok_invalid_parameter[] __asm__("s_08324fe0");
extern const char msg_ok_pdu_Convert_Address2String[] __asm__("s_08325e44");
extern const char msg_ok_pdu_Convert_UD2String[] __asm__("s_08325ebc");
extern const char msg_ok_pdu_Get_Address[] __asm__("s_08325e0c");
extern const char msg_ok_pdu_Get_DCS[] __asm__("s_08325ef8");
extern const char msg_ok_pdu_Get_SCTS[] __asm__("s_08325dd8");
extern const char msg_ok_pdu_Get_UD[] __asm__("s_08325e88");
extern const char msg_ok_sPhone_ProcessNADModemState[] __asm__("s_08326e04");
extern const char msg_ok_sPhone_SMS_SendReadPropertyResp[] __asm__("s_08325c6c");
extern const char msg_ok_sPhone_SendCallHandlingResp[] __asm__("s_08326d54");
extern const char msg_ok_sPhone_SendCradleSelfTestResp[] __asm__("s_083260f4");
extern const char msg_ok_sPhone_SendDiagAntennaResp[] __asm__("s_08325fd4");
extern const char msg_ok_sPhone_SendDialResp[] __asm__("s_08325010");
extern const char msg_ok_sPhone_SendGCFResp[] __asm__("s_08325228");
extern const char msg_ok_sPhone_SendGetBatteryChargeResp[] __asm__("s_08326320");
extern const char msg_ok_sPhone_SendGetCradleStateResp[] __asm__("s_08326794");
extern const char msg_ok_sPhone_SendGetDebugEERResp[] __asm__("s_083269e0");
extern const char msg_ok_sPhone_SendGetEchoCancellationResp[] __asm__("s_0832660c");
extern const char msg_ok_sPhone_SendGetExtendedReleaseCauseResp[] __asm__("s_08326bd4");
extern const char msg_ok_sPhone_SendGetInbandRingingResp[] __asm__("s_083265a8");
extern const char msg_ok_sPhone_SendGetLocalSIMStateResp[] __asm__("s_083266f4");
extern const char msg_ok_sPhone_SendGetLockStateResp[] __asm__("s_08326294");
extern const char msg_ok_sPhone_SendGetMobileStandardResp[] __asm__("s_08326c5c");
extern const char msg_ok_sPhone_SendGetMuteStateResp[] __asm__("s_083261a0");
extern const char msg_ok_sPhone_SendGetPINCountResp[] __asm__("s_08325090");
extern const char msg_ok_sPhone_SendGetRadioBandsResp[] __asm__("s_08325928");
extern const char msg_ok_sPhone_SendGetRegisterStateResp[] __asm__("s_08326408");
extern const char msg_ok_sPhone_SendGetSMSMemStateResp[] __asm__("s_08326520");
extern const char msg_ok_sPhone_SendGetSignalQualityResp[] __asm__("s_083262d8");
extern const char msg_ok_sPhone_SendGetSupportedFeaturesResp[] __asm__("s_08326994");
extern const char msg_ok_sPhone_SendGetTempStateResp[] __asm__("s_08326864");
extern const char msg_ok_sPhone_SendGetTemperatureResp[] __asm__("s_083250d4");
extern const char msg_ok_sPhone_SendIdentifyCradleResp[] __asm__("s_0832604c");
extern const char msg_ok_sPhone_SendIdentifyModelResp[] __asm__("s_0832504c");
extern const char msg_ok_sPhone_SendReadEmergencyNumbersResp[] __asm__("s_08325b54");
extern const char msg_ok_sPhone_SendReadOperatorListResp[] __asm__("s_08325b0c");
extern const char msg_ok_sPhone_SendReadProductionDataResp[] __asm__("s_08326dbc");
extern const char msg_ok_sPhone_SendReadRingtonePropertiesResp[] __asm__("s_083258dc");
extern const char msg_ok_sPhone_SendReadStoragesResp[] __asm__("s_08325f2c");
extern const char msg_ok_sPhone_SendReadStringResp[] __asm__("s_083242d8");
extern const char msg_ok_sPhone_SendReadSubscriberNumberListResp[] __asm__("s_08325a40");
extern const char msg_ok_sPhone_SendReadVoiceMailNumberResp[] __asm__("s_08325890");
extern const char msg_ok_sPhone_SendSMSPeekDetailPDUResp[] __asm__("s_08325d90");
extern const char msg_ok_sPhone_SendSMSReadSCAResp[] __asm__("s_08325cb4");
extern const char msg_ok_sPhone_SendSMSReadStoragesResp[] __asm__("s_08325ba0");
extern const char msg_ok_sPhone_SendSMSSendPDUResp[] __asm__("s_08325be8");
extern const char msg_ok_sPhone_SendSMSWritePDUResp[] __asm__("s_08325c28");
extern const char msg_sPhone_ProcessResponseNOK[] __asm__("s_08326e88");
extern const char msg_sPhone_ProcessResponseOK[] __asm__("s_08326e48");
extern const char str_category_list[] __asm__("s_08324278");
extern const char str_cnum_service_async_modem[] __asm__("s_08325988");
extern const char str_cnum_service_fax[] __asm__("s_08325a28");
extern const char str_cnum_service_packet_access[] __asm__("s_083259e8");
extern const char str_cnum_service_pad_access[] __asm__("s_083259c8");
extern const char str_cnum_service_sync_modem[] __asm__("s_083259a8");
extern const char str_cnum_service_unknown[] __asm__("s_0832596c");
extern const char str_cnum_service_voice[] __asm__("s_08325a0c");
extern const char str_code_list[] __asm__("s_0831e904");
extern const char str_codec_hex[] __asm__("s_0830d680");
extern const char str_cr_selftest_failed[] __asm__("s_083247a8");
extern const char str_cr_selftest_idle[] __asm__("s_083260cc");
extern const char str_cr_selftest_in_progress[] __asm__("s_08326090");
extern const char str_cr_selftest_success[] __asm__("s_083260b0");
extern const char str_cradlestate_attached[] __asm__("s_08326778");
extern const char str_cradlestate_connected[] __asm__("s_0832673c");
extern const char str_cradlestate_not_connected[] __asm__("s_08326758");
extern const char str_cradlestate_undefined[] __asm__("s_08324bec");
extern const char str_data[] __asm__("s_08319654");
extern const char str_diag_antenna_normal[] __asm__("s_083246ec");
extern const char str_diag_antenna_not_connected[] __asm__("s_08325fb0");
extern const char str_diag_antenna_short_gnd[] __asm__("s_08325f70");
extern const char str_diag_antenna_short_vcc[] __asm__("s_08325f90");
extern const char str_diag_error[] __asm__("s_08324794");
extern const char str_diag_ok[] __asm__("s_083260e4");
extern const char str_diag_result_ok[] __asm__("s_08326018");
extern const char str_echo_cancellation_off[] __asm__("s_08324abc");
extern const char str_echo_cancellation_on[] __asm__("s_083265f0");
extern const char str_error[] __asm__("s_08324eb0");
extern const char str_feature_callstatus_enh[] __asm__("s_08326958");
extern const char str_feature_calltransfer[] __asm__("s_0832693c");
extern const char str_feature_conference[] __asm__("s_08326920");
extern const char str_feature_hangup_enh[] __asm__("s_083268ec");
extern const char str_feature_list[] __asm__("s_08324cfc");
extern const char str_feature_reject[] __asm__("s_083268a8");
extern const char str_feature_replace[] __asm__("s_083268c0");
extern const char str_feature_resp_and_hold[] __asm__("s_08326978");
extern const char str_feature_select[] __asm__("s_08326908");
extern const char str_feature_swap[] __asm__("s_083268d8");
extern const char str_imei[] __asm__("s_083200d4");
extern const char str_imsi[] __asm__("s_0831fef4");
extern const char str_inband_ringing_not_supported[] __asm__("s_08326584");
extern const char str_inband_ringing_supported[] __asm__("s_08326564");
extern const char str_index_list[] __asm__("s_0832426c");
extern const char str_local_simstate_inserted[] __asm__("s_083266d4");
extern const char str_local_simstate_no_sim[] __asm__("s_083266b8");
extern const char str_local_simstate_undefined[] __asm__("s_08324b84");
extern const char str_lockstate_pin[] __asm__("s_08326200");
extern const char str_lockstate_pin2[] __asm__("s_08326214");
extern const char str_lockstate_puk[] __asm__("s_0832622c");
extern const char str_lockstate_puk2[] __asm__("s_08326240");
extern const char str_lockstate_puk2_blocked[] __asm__("s_08326274");
extern const char str_lockstate_puk_blocked[] __asm__("s_08326258");
extern const char str_lockstate_undefined[] __asm__("s_0831b814");
extern const char str_lockstate_unlocked[] __asm__("s_083261e4");
extern const char str_mobilestandard_cdma[] __asm__("s_08326c40");
extern const char str_mobilestandard_gsm[] __asm__("s_08326c24");
extern const char str_mobilestandard_undefined[] __asm__("s_08324e04");
extern const char str_model[] __asm__("s_08319bbc");
extern const char str_model_apple_iphone[] __asm__("s_0831aaa0");
extern const char str_model_hb_ecall[] __asm__("s_0831aabc");
extern const char str_model_motorola_e1000[] __asm__("s_0831a24c");
extern const char str_model_motorola_e1rokr[] __asm__("s_0831a268");
extern const char str_model_motorola_e550[] __asm__("s_0831a214");
extern const char str_model_motorola_e815[] __asm__("s_0831a230");
extern const char str_model_motorola_k1m[] __asm__("s_0831a284");
extern const char str_model_motorola_l6[] __asm__("s_0831a2a0");
extern const char str_model_motorola_l7[] __asm__("s_0831a2b8");
extern const char str_model_motorola_m702ig[] __asm__("s_0831a3f8");
extern const char str_model_motorola_m702is[] __asm__("s_0831a3dc");
extern const char str_model_motorola_q[] __asm__("s_0831a2e8");
extern const char str_model_motorola_u6[] __asm__("s_0831a2d0");
extern const char str_model_motorola_v3[] __asm__("s_0831a300");
extern const char str_model_motorola_v360[] __asm__("s_0831a36c");
extern const char str_model_motorola_v3c[] __asm__("s_0831a318");
extern const char str_model_motorola_v3m[] __asm__("s_0831a334");
extern const char str_model_motorola_v3x[] __asm__("s_0831a350");
extern const char str_model_motorola_v500[] __asm__("s_0831a388");
extern const char str_model_motorola_v525m[] __asm__("s_0831a1f8");
extern const char str_model_motorola_v551[] __asm__("s_0831a3a4");
extern const char str_model_motorola_v557[] __asm__("s_0831a3c0");
extern const char str_model_motorola_v600[] __asm__("s_0831a1c0");
extern const char str_model_motorola_v635[] __asm__("s_0831a1dc");
extern const char str_model_nokia_3230[] __asm__("s_08319f80");
extern const char str_model_nokia_3650[] __asm__("s_08319f98");
extern const char str_model_nokia_6021[] __asm__("s_08319fb0");
extern const char str_model_nokia_6230[] __asm__("s_08319fe0");
extern const char str_model_nokia_6230i[] __asm__("s_08319fc8");
extern const char str_model_nokia_6233[] __asm__("s_08319ff8");
extern const char str_model_nokia_6260[] __asm__("s_0831a010");
extern const char str_model_nokia_6265i[] __asm__("s_0831a028");
extern const char str_model_nokia_6310[] __asm__("s_0831a058");
extern const char str_model_nokia_6310i[] __asm__("s_0831a040");
extern const char str_model_nokia_6600[] __asm__("s_0831a070");
extern const char str_model_nokia_6630[] __asm__("s_0831a088");
extern const char str_model_nokia_6650[] __asm__("s_0831a0a0");
extern const char str_model_nokia_6680[] __asm__("s_0831a0b8");
extern const char str_model_nokia_6682[] __asm__("s_0831a0d0");
extern const char str_model_nokia_6810[] __asm__("s_0831a0e8");
extern const char str_model_nokia_6820[] __asm__("s_0831a100");
extern const char str_model_nokia_6822[] __asm__("s_0831a118");
extern const char str_model_nokia_7600[] __asm__("s_0831a130");
extern const char str_model_nokia_7610[] __asm__("s_0831a148");
extern const char str_model_nokia_8801[] __asm__("s_0831a160");
extern const char str_model_nokia_8910i[] __asm__("s_0831a178");
extern const char str_model_nokia_9300[] __asm__("s_0831a190");
extern const char str_model_nokia_9500[] __asm__("s_0831a1a8");
extern const char str_model_peiker_psc[] __asm__("s_0831aa70");
extern const char str_model_peiker_sia[] __asm__("s_0831aa88");
extern const char str_model_rim_bb7100[] __asm__("s_0831a9cc");
extern const char str_model_rim_bb7130e[] __asm__("s_0831a9b4");
extern const char str_model_rim_bb7250[] __asm__("s_0831a99c");
extern const char str_model_rim_bb7290[] __asm__("s_0831a984");
extern const char str_model_rim_bb8100[] __asm__("s_0831a96c");
extern const char str_model_rim_bb8700[] __asm__("s_0831a954");
extern const char str_model_rim_bb8800[] __asm__("s_0831a9e4");
extern const char str_model_rim_bbx[] __asm__("s_0831a9fc");
extern const char str_model_samsung_u700[] __asm__("s_0831aad4");
extern const char str_model_sharp_804sh[] __asm__("s_0831aa10");
extern const char str_model_sharp_904sh[] __asm__("s_0831aa28");
extern const char str_model_sharp_905sh[] __asm__("s_0831aa40");
extern const char str_model_siemens_ac75[] __asm__("s_08319e10");
extern const char str_model_siemens_cx75[] __asm__("s_08319edc");
extern const char str_model_siemens_ef81[] __asm__("s_08319f30");
extern const char str_model_siemens_el71[] __asm__("s_08319f4c");
extern const char str_model_siemens_m75[] __asm__("s_08319e8c");
extern const char str_model_siemens_s55[] __asm__("s_08319e2c");
extern const char str_model_siemens_s56[] __asm__("s_08319e44");
extern const char str_model_siemens_s65[] __asm__("s_08319e5c");
extern const char str_model_siemens_s68[] __asm__("s_08319f68");
extern const char str_model_siemens_s75[] __asm__("s_08319e74");
extern const char str_model_siemens_sk65[] __asm__("s_08319ea4");
extern const char str_model_siemens_sl75[] __asm__("s_08319ef8");
extern const char str_model_siemens_sp65[] __asm__("s_08319ec0");
extern const char str_model_siemens_sxg75[] __asm__("s_08319f14");
extern const char str_model_sonyericsson_d750i[] __asm__("s_0831a5b4");
extern const char str_model_sonyericsson_g700[] __asm__("s_0831a5d4");
extern const char str_model_sonyericsson_g900[] __asm__("s_0831a5f4");
extern const char str_model_sonyericsson_k510a[] __asm__("s_0831a494");
extern const char str_model_sonyericsson_k510i[] __asm__("s_0831a614");
extern const char str_model_sonyericsson_k550i[] __asm__("s_0831a634");
extern const char str_model_sonyericsson_k600i[] __asm__("s_0831a654");
extern const char str_model_sonyericsson_k610i[] __asm__("s_0831a674");
extern const char str_model_sonyericsson_k660i[] __asm__("s_0831a694");
extern const char str_model_sonyericsson_k700i[] __asm__("s_0831a474");
extern const char str_model_sonyericsson_k750i[] __asm__("s_0831a454");
extern const char str_model_sonyericsson_k800i[] __asm__("s_0831a6b4");
extern const char str_model_sonyericsson_k810i[] __asm__("s_0831a6d4");
extern const char str_model_sonyericsson_k850i[] __asm__("s_0831a6f4");
extern const char str_model_sonyericsson_m600i[] __asm__("s_0831a574");
extern const char str_model_sonyericsson_p1i[] __asm__("s_0831a714");
extern const char str_model_sonyericsson_p990i[] __asm__("s_0831a734");
extern const char str_model_sonyericsson_s500i[] __asm__("s_0831a754");
extern const char str_model_sonyericsson_s700i[] __asm__("s_0831a4b4");
extern const char str_model_sonyericsson_t610[] __asm__("s_0831a4d4");
extern const char str_model_sonyericsson_t616[] __asm__("s_0831a774");
extern const char str_model_sonyericsson_t628[] __asm__("s_0831a4f4");
extern const char str_model_sonyericsson_t630[] __asm__("s_0831a514");
extern const char str_model_sonyericsson_t637[] __asm__("s_0831a794");
extern const char str_model_sonyericsson_v640i[] __asm__("s_0831a7b4");
extern const char str_model_sonyericsson_w550[] __asm__("s_0831a7d4");
extern const char str_model_sonyericsson_w610i[] __asm__("s_0831a7f4");
extern const char str_model_sonyericsson_w710i[] __asm__("s_0831a814");
extern const char str_model_sonyericsson_w800[] __asm__("s_0831a414");
extern const char str_model_sonyericsson_w810i[] __asm__("s_0831a834");
extern const char str_model_sonyericsson_w850i[] __asm__("s_0831a854");
extern const char str_model_sonyericsson_w880i[] __asm__("s_0831a594");
extern const char str_model_sonyericsson_w890i[] __asm__("s_0831a874");
extern const char str_model_sonyericsson_w900i[] __asm__("s_0831a434");
extern const char str_model_sonyericsson_w910i[] __asm__("s_0831a894");
extern const char str_model_sonyericsson_w950i[] __asm__("s_0831a8b4");
extern const char str_model_sonyericsson_w960i[] __asm__("s_0831a8d4");
extern const char str_model_sonyericsson_z520a[] __asm__("s_0831a554");
extern const char str_model_sonyericsson_z600[] __asm__("s_0831a534");
extern const char str_model_sonyericsson_z610i[] __asm__("s_0831a8f4");
extern const char str_model_sonyericsson_z710i[] __asm__("s_0831a914");
extern const char str_model_sonyericsson_z800[] __asm__("s_0831a934");
extern const char str_model_undefined[] __asm__("s_08319df8");
extern const char str_model_wavecom_mds[] __asm__("s_0831aa58");
extern const char str_mutestate_off[] __asm__("s_08326178");
extern const char str_mutestate_on[] __asm__("s_0832618c");
extern const char str_mutestate_undefined[] __asm__("s_0832480c");
extern const char str_name_list[] __asm__("s_0831e910");
extern const char str_number_list[] __asm__("s_08318768");
extern const char str_number_type_list[] __asm__("s_08318774");
extern const char str_operatormode_auto[] __asm__("s_0831ec6c");
extern const char str_operatormode_deregister[] __asm__("s_0831ec9c");
extern const char str_operatormode_manu[] __asm__("s_0831ec84");
extern const char str_operatormode_manu_auto[] __asm__("s_0831ecbc");
extern const char str_operatormode_undefined[] __asm__("s_083211b0");
extern const char str_operatorstate_available[] __asm__("s_08325ab0");
extern const char str_operatorstate_forbidden[] __asm__("s_08325ad0");
extern const char str_operatorstate_selected[] __asm__("s_08325a90");
extern const char str_operatorstate_unknown[] __asm__("s_08325af0");
extern const char str_pb_cat_car[] __asm__("s_083252e8");
extern const char str_pb_cat_car_pref[] __asm__("s_08325630");
extern const char str_pb_cat_cell[] __asm__("s_08325730");
extern const char str_pb_cat_cell_car[] __asm__("s_08325544");
extern const char str_pb_cat_cell_car_pref[] __asm__("s_0832568c");
extern const char str_pb_cat_cell_pref[] __asm__("s_083255f0");
extern const char str_pb_cat_country[] __asm__("s_08325374");
extern const char str_pb_cat_extended_address[] __asm__("s_08325748");
extern const char str_pb_cat_fax[] __asm__("s_083255ac");
extern const char str_pb_cat_fax_pref[] __asm__("s_08325708");
extern const char str_pb_cat_home[] __asm__("s_08325490");
extern const char str_pb_cat_home_car[] __asm__("s_08325534");
extern const char str_pb_cat_home_car_pref[] __asm__("s_08325640");
extern const char str_pb_cat_home_cell[] __asm__("s_083254b8");
extern const char str_pb_cat_home_cell_car[] __asm__("s_0832550c");
extern const char str_pb_cat_home_cell_car_pref[] __asm__("s_08325670");
extern const char str_pb_cat_home_cell_pref[] __asm__("s_083254e0");
extern const char str_pb_cat_home_country[] __asm__("s_08325444");
extern const char str_pb_cat_home_extended_address[] __asm__("s_08325354");
extern const char str_pb_cat_home_fax[] __asm__("s_0832559c");
extern const char str_pb_cat_home_fax_pref[] __asm__("s_083256c0");
extern const char str_pb_cat_home_locality[] __asm__("s_083253b4");
extern const char str_pb_cat_home_pager[] __asm__("s_08325564");
extern const char str_pb_cat_home_pager_pref[] __asm__("s_083256f0");
extern const char str_pb_cat_home_post_office_box[] __asm__("s_08325398");
extern const char str_pb_cat_home_postal_code[] __asm__("s_083252f4");
extern const char str_pb_cat_home_pref[] __asm__("s_083255dc");
extern const char str_pb_cat_home_region[] __asm__("s_083253cc");
extern const char str_pb_cat_home_street[] __asm__("s_08325760");
extern const char str_pb_cat_locality[] __asm__("s_08325344");
extern const char str_pb_cat_none[] __asm__("s_0832578c");
extern const char str_pb_cat_organisation_name[] __asm__("s_0832549c");
extern const char str_pb_cat_pager[] __asm__("s_08325554");
extern const char str_pb_cat_pager_pref[] __asm__("s_08325604");
extern const char str_pb_cat_post_office_box[] __asm__("s_0832531c");
extern const char str_pb_cat_postal_code[] __asm__("s_08325384");
extern const char str_pb_cat_pref[] __asm__("s_08325590");
extern const char str_pb_cat_region[] __asm__("s_0832530c");
extern const char str_pb_cat_sim[] __asm__("s_0832573c");
extern const char str_pb_cat_street[] __asm__("s_08325334");
extern const char str_pb_cat_undefined[] __asm__("s_08325798");
extern const char str_pb_cat_work[] __asm__("s_08325484");
extern const char str_pb_cat_work_car[] __asm__("s_08325524");
extern const char str_pb_cat_work_car_pref[] __asm__("s_08325618");
extern const char str_pb_cat_work_cell[] __asm__("s_083254cc");
extern const char str_pb_cat_work_cell_car[] __asm__("s_08325578");
extern const char str_pb_cat_work_cell_car_pref[] __asm__("s_083256a4");
extern const char str_pb_cat_work_cell_pref[] __asm__("s_08325658");
extern const char str_pb_cat_work_country[] __asm__("s_083253e0");
extern const char str_pb_cat_work_extended_address[] __asm__("s_08325424");
extern const char str_pb_cat_work_fax[] __asm__("s_083255b8");
extern const char str_pb_cat_work_fax_pref[] __asm__("s_08325718");
extern const char str_pb_cat_work_locality[] __asm__("s_08325774");
extern const char str_pb_cat_work_pager[] __asm__("s_083254f8");
extern const char str_pb_cat_work_pager_pref[] __asm__("s_083256d8");
extern const char str_pb_cat_work_post_office_box[] __asm__("s_08325408");
extern const char str_pb_cat_work_postal_code[] __asm__("s_0832546c");
extern const char str_pb_cat_work_pref[] __asm__("s_083255c8");
extern const char str_pb_cat_work_region[] __asm__("s_08325458");
extern const char str_pb_cat_work_street[] __asm__("s_083253f4");
extern const char str_pb_type_ap[] __asm__("s_083251d8");
extern const char str_pb_type_dc[] __asm__("s_08325178");
extern const char str_pb_type_en[] __asm__("s_083251c0");
extern const char str_pb_type_fd[] __asm__("s_083251b4");
extern const char str_pb_type_ld[] __asm__("s_0832516c");
extern const char str_pb_type_mc[] __asm__("s_08325184");
extern const char str_pb_type_me[] __asm__("s_08325160");
extern const char str_pb_type_mt[] __asm__("s_0832519c");
extern const char str_pb_type_on[] __asm__("s_083251a8");
extern const char str_pb_type_rc[] __asm__("s_08325190");
extern const char str_pb_type_sm[] __asm__("s_08325154");
extern const char str_pb_type_ta[] __asm__("s_083251cc");
extern const char str_pdu[] __asm__("s_0832465c");
extern const char str_phonebook_list[] __asm__("s_083241e4");
extern const char str_powerstate_error[] __asm__("s_083264bc");
extern const char str_powerstate_off[] __asm__("s_08326470");
extern const char str_powerstate_on[] __asm__("s_083264a8");
extern const char str_powerstate_switching_off[] __asm__("s_08326450");
extern const char str_powerstate_switching_on[] __asm__("s_08326488");
extern const char str_powerstate_undefined[] __asm__("s_0831ce64");
extern const char str_read_error_none[] __asm__("s_08326d98");
extern const char str_reason_unknown[] __asm__("s_08319278");
extern const char str_regstate_denied[] __asm__("s_083263b8");
extern const char str_regstate_home[] __asm__("s_08326388");
extern const char str_regstate_not_registered[] __asm__("s_08326368");
extern const char str_regstate_operator_denied[] __asm__("s_083263e8");
extern const char str_regstate_roaming[] __asm__("s_083263d0");
extern const char str_regstate_searching[] __asm__("s_0832639c");
extern const char str_regstate_unknown[] __asm__("s_0831d940");
extern const char str_relcs_ext_call_barring_active[] __asm__("s_08326af8");
extern const char str_relcs_ext_call_rejected[] __asm__("s_08326b40");
extern const char str_relcs_ext_network_failure[] __asm__("s_08326ad8");
extern const char str_relcs_ext_no_line[] __asm__("s_08326a3c");
extern const char str_relcs_ext_normal[] __asm__("s_08326a24");
extern const char str_relcs_ext_number_busy[] __asm__("s_08326a70");
extern const char str_relcs_ext_number_changed[] __asm__("s_08326b60");
extern const char str_relcs_ext_number_invalid_incomplete[] __asm__("s_08326b80");
extern const char str_relcs_ext_number_not_assigned[] __asm__("s_08326a8c");
extern const char str_relcs_ext_number_not_reachable[] __asm__("s_08326ab0");
extern const char str_relcs_ext_service_not_available[] __asm__("s_08326bac");
extern const char str_relcs_ext_system_busy[] __asm__("s_08326a54");
extern const char str_relcs_ext_unknown[] __asm__("s_08324d9c");
extern const char str_relcs_ext_user_not_responding[] __asm__("s_08326b1c");
extern const char str_result[] __asm__("s_08318674");
extern const char str_result_ok[] __asm__("s_08318f6c");
extern const char str_revision[] __asm__("s_083242cc");
extern const char str_service_list[] __asm__("s_0831e4c0");
extern const char str_short_name_list[] __asm__("s_0831e91c");
extern const char str_sim_id[] __asm__("s_0831fd10");
extern const char str_simap_result_err_active[] __asm__("s_0832584c");
extern const char str_simap_result_err_busy[] __asm__("s_083257d0");
extern const char str_simap_result_err_idbusy[] __asm__("s_0832582c");
extern const char str_simap_result_err_nomux[] __asm__("s_083257ec");
extern const char str_simap_result_err_parameter[] __asm__("s_0832586c");
extern const char str_simap_result_err_unspecified[] __asm__("s_08324318");
extern const char str_simap_result_err_wrongmux[] __asm__("s_0832580c");
extern const char str_simap_result_ok[] __asm__("s_083257b8");
extern const char str_simstate_error[] __asm__("s_08326688");
extern const char str_simstate_inserted[] __asm__("s_08326670");
extern const char str_simstate_no_sim[] __asm__("s_08326658");
extern const char str_simstate_ready[] __asm__("s_083266a0");
extern const char str_simstate_undefined[] __asm__("s_08324b24");
extern const char str_sms_memstate_free[] __asm__("s_083264d4");
extern const char str_sms_memstate_full[] __asm__("s_083264ec");
extern const char str_sms_memstate_overflow[] __asm__("s_08326504");
extern const char str_sms_memstate_undefined[] __asm__("s_0831d0f4");
extern const char str_sms_storage_bm[] __asm__("s_0831f3ac");
extern const char str_sms_storage_me[] __asm__("s_0831f37c");
extern const char str_sms_storage_mt[] __asm__("s_0831f394");
extern const char str_sms_storage_sm[] __asm__("s_0831f364");
extern const char str_sms_storage_sr[] __asm__("s_0831f3dc");
extern const char str_sms_storage_ta[] __asm__("s_0831f3c4");
extern const char str_smsstatus_received_read[] __asm__("s_08325cf4");
extern const char str_smsstatus_received_unread[] __asm__("s_083208ec");
extern const char str_smsstatus_stored_sent[] __asm__("s_08325d14");
extern const char str_smsstatus_stored_unsent[] __asm__("s_08325d30");
extern const char str_state_list[] __asm__("s_0831e8f8");
extern const char str_storage_list_rd[] __asm__("s_0831f0d4");
extern const char str_storage_list_rx[] __asm__("s_0831f138");
extern const char str_storage_list_wr[] __asm__("s_0831f128");
extern const char str_tempstate_alert_high[] __asm__("s_08326848");
extern const char str_tempstate_alert_low[] __asm__("s_0832682c");
extern const char str_tempstate_normal[] __asm__("s_083267d8");
extern const char str_tempstate_undefined[] __asm__("s_08324c9c");
extern const char str_tempstate_warning_high[] __asm__("s_0832680c");
extern const char str_tempstate_warning_low[] __asm__("s_083267f0");
extern const char str_vendor[] __asm__("s_08319b6c");
extern const char str_vendor_apple[] __asm__("s_08319d88");
extern const char str_vendor_hb[] __asm__("s_08319d9c");
extern const char str_vendor_motorola[] __asm__("s_08319d00");
extern const char str_vendor_nokia[] __asm__("s_08319cec");
extern const char str_vendor_peiker[] __asm__("s_08319d74");
extern const char str_vendor_rim[] __asm__("s_08319d34");
extern const char str_vendor_samsung[] __asm__("s_08319dac");
extern const char str_vendor_sharp[] __asm__("s_08319d48");
extern const char str_vendor_siemens[] __asm__("s_08319cd4");
extern const char str_vendor_sonyericsson[] __asm__("s_08319d18");
extern const char str_vendor_undefined[] __asm__("s_08319cbc");
extern const char str_vendor_wavecom[] __asm__("s_08319d5c");
extern const char str_version_1_1_3[] __asm__("s_0831ab78");
extern const char str_version_ccap[] __asm__("s_0831ab50");
extern const char str_version_clcc[] __asm__("s_0831ab3c");
extern const char str_version_hfp15[] __asm__("s_0831ab64");
extern const char str_version_undefined[] __asm__("s_0831ab24");
extern const char str_write_error_none[] __asm__("s_08326da8");
extern const char str_no_center[] __asm__("s_0830d8e4");

static inline int sPhone_ProcessResponseOK(struct sPhone *p, struct sPhoneResp *resp, struct GcfMsg *gcf)
{
    int ret = 0;
    const char *mobileStandard = 0;
    const char *result = str_result_ok;
    void *phonebookList = 0;
    void *indexList = 0;
    void *numberList = 0;
    void *numberTypeList = 0;
    void *categoryList = 0;
    void *nameList = 0;
    void *numberList2 = 0;
    void *numberTypeList2 = 0;
    void *serviceList = 0;
    void *stateList = 0;
    void *codeList = 0;
    void *nameList2 = 0;
    void *shortNameList = 0;
    void *storageListRd = 0;
    void *storageListWr = 0;
    void *storageListRx = 0;
    void *numberList3 = 0;
    void *featureList = 0;
    char *data = 0;
    int len = 0;
    char partNumber[11] = "";
    char hwDate[5] = "";
    char swDate[5] = "";
    char manufacturingDate[7] = "";
    char serialNumber[9] = "";
    struct SmsTime time;
    struct SmsAddress address;
    char number[21] = "";
    struct SmsUserData userData;
    char text[0x2c1] = "";
    int dcs = 0;
    char version[20] = "";
    struct sPhoneCmd cmd;
    const char *feature;
    const char *name;
    const char *state;
    const char *model;
    const char *modelVersion;
    const char *audio;
    const char *mobile;
    const char *defect;
    struct OperatorInfo *op;
    struct SmsEntry *sms;
    struct SmsPdu *pdu;
    void *list;
    unsigned int features;
    unsigned int i;
    unsigned int j;

    if (p == 0)
        ret = 1;
    else if (resp == 0) {
        CDispatcher_SendError2Router(p->owner, msg_ok_invalid_parameter);
        ret = 1;
    } else {
        switch (resp->type) {
        case 10:
            if (sPhone_SendDialResp(p, gcf, resp->u.value, str_reason_unknown, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendDialResp);
                ret = 1;
            }
            if (p->dtmfActive != 0)
                p->dtmfCallId = resp->u.value;
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 5:
        case 17:
            switch (resp->u.v[0]) {
            case 1:
                name = str_vendor_siemens;
                switch (resp->u.v[1]) {
                case 2:
                    model = str_model_siemens_ac75;
                    break;
                case 3:
                    model = str_model_siemens_s55;
                    break;
                case 4:
                    model = str_model_siemens_s56;
                    break;
                case 5:
                    model = str_model_siemens_s65;
                    break;
                case 7:
                    model = str_model_siemens_sk65;
                    break;
                case 8:
                    model = str_model_siemens_sp65;
                    break;
                case 6:
                    model = str_model_siemens_s75;
                    break;
                case 11:
                    model = str_model_siemens_m75;
                    break;
                case 9:
                    model = str_model_siemens_cx75;
                    break;
                case 10:
                    model = str_model_siemens_sl75;
                    break;
                case 12:
                    model = str_model_siemens_sxg75;
                    break;
                case 13:
                    model = str_model_siemens_ef81;
                    break;
                case 14:
                    model = str_model_siemens_el71;
                    break;
                case 15:
                    model = str_model_siemens_s68;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 2:
                name = str_vendor_nokia;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_nokia_3230;
                    break;
                case 2:
                    model = str_model_nokia_3650;
                    break;
                case 3:
                    model = str_model_nokia_6021;
                    break;
                case 4:
                    model = str_model_nokia_6230i;
                    break;
                case 5:
                    model = str_model_nokia_6230;
                    break;
                case 6:
                    model = str_model_nokia_6233;
                    break;
                case 7:
                    model = str_model_nokia_6260;
                    break;
                case 8:
                    model = str_model_nokia_6265i;
                    break;
                case 9:
                    model = str_model_nokia_6310i;
                    break;
                case 10:
                    model = str_model_nokia_6310;
                    break;
                case 11:
                    model = str_model_nokia_6600;
                    break;
                case 12:
                    model = str_model_nokia_6630;
                    break;
                case 13:
                    model = str_model_nokia_6650;
                    break;
                case 14:
                    model = str_model_nokia_6680;
                    break;
                case 15:
                    model = str_model_nokia_6682;
                    break;
                case 16:
                    model = str_model_nokia_6810;
                    break;
                case 17:
                    model = str_model_nokia_6820;
                    break;
                case 18:
                    model = str_model_nokia_6822;
                    break;
                case 19:
                    model = str_model_nokia_7600;
                    break;
                case 20:
                    model = str_model_nokia_7610;
                    break;
                case 21:
                    model = str_model_nokia_8801;
                    break;
                case 22:
                    model = str_model_nokia_8910i;
                    break;
                case 23:
                    model = str_model_nokia_9300;
                    break;
                case 24:
                    model = str_model_nokia_9500;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 3:
                name = str_vendor_motorola;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_motorola_v600;
                    break;
                case 2:
                    model = str_model_motorola_v635;
                    break;
                case 3:
                    model = str_model_motorola_v525m;
                    break;
                case 4:
                    model = str_model_motorola_e550;
                    break;
                case 5:
                    model = str_model_motorola_e815;
                    break;
                case 6:
                    model = str_model_motorola_e1000;
                    break;
                case 7:
                    model = str_model_motorola_e1rokr;
                    break;
                case 8:
                    model = str_model_motorola_k1m;
                    break;
                case 9:
                    model = str_model_motorola_l6;
                    break;
                case 10:
                    model = str_model_motorola_l7;
                    break;
                case 12:
                    model = str_model_motorola_q;
                    break;
                case 11:
                    model = str_model_motorola_u6;
                    break;
                case 13:
                    model = str_model_motorola_v3;
                    break;
                case 14:
                    model = str_model_motorola_v3c;
                    break;
                case 15:
                    model = str_model_motorola_v3m;
                    break;
                case 16:
                    model = str_model_motorola_v3x;
                    break;
                case 20:
                    model = str_model_motorola_v360;
                    break;
                case 17:
                    model = str_model_motorola_v500;
                    break;
                case 18:
                    model = str_model_motorola_v551;
                    break;
                case 19:
                    model = str_model_motorola_v557;
                    break;
                case 22:
                    model = str_model_motorola_m702is;
                    break;
                case 21:
                    model = str_model_motorola_m702ig;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 4:
                name = str_vendor_sonyericsson;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_sonyericsson_w800;
                    break;
                case 2:
                    model = str_model_sonyericsson_w900i;
                    break;
                case 3:
                    model = str_model_sonyericsson_k750i;
                    break;
                case 4:
                    model = str_model_sonyericsson_k700i;
                    break;
                case 5:
                    model = str_model_sonyericsson_k510a;
                    break;
                case 6:
                    model = str_model_sonyericsson_s700i;
                    break;
                case 7:
                    model = str_model_sonyericsson_t610;
                    break;
                case 8:
                    model = str_model_sonyericsson_t628;
                    break;
                case 9:
                    model = str_model_sonyericsson_t630;
                    break;
                case 10:
                    model = str_model_sonyericsson_z600;
                    break;
                case 11:
                    model = str_model_sonyericsson_z520a;
                    break;
                case 12:
                    model = str_model_sonyericsson_m600i;
                    break;
                case 13:
                    model = str_model_sonyericsson_w880i;
                    break;
                case 14:
                    model = str_model_sonyericsson_d750i;
                    break;
                case 15:
                    model = str_model_sonyericsson_g700;
                    break;
                case 16:
                    model = str_model_sonyericsson_g900;
                    break;
                case 17:
                    model = str_model_sonyericsson_k510i;
                    break;
                case 18:
                    model = str_model_sonyericsson_k550i;
                    break;
                case 19:
                    model = str_model_sonyericsson_k600i;
                    break;
                case 20:
                    model = str_model_sonyericsson_k610i;
                    break;
                case 21:
                    model = str_model_sonyericsson_k660i;
                    break;
                case 22:
                    model = str_model_sonyericsson_k800i;
                    break;
                case 23:
                    model = str_model_sonyericsson_k810i;
                    break;
                case 24:
                    model = str_model_sonyericsson_k850i;
                    break;
                case 25:
                    model = str_model_sonyericsson_p1i;
                    break;
                case 26:
                    model = str_model_sonyericsson_p990i;
                    break;
                case 27:
                    model = str_model_sonyericsson_s500i;
                    break;
                case 28:
                    model = str_model_sonyericsson_t616;
                    break;
                case 29:
                    model = str_model_sonyericsson_t637;
                    break;
                case 30:
                    model = str_model_sonyericsson_v640i;
                    break;
                case 31:
                    model = str_model_sonyericsson_w550;
                    break;
                case 32:
                    model = str_model_sonyericsson_w610i;
                    break;
                case 33:
                    model = str_model_sonyericsson_w710i;
                    break;
                case 34:
                    model = str_model_sonyericsson_w810i;
                    break;
                case 35:
                    model = str_model_sonyericsson_w850i;
                    break;
                case 36:
                    model = str_model_sonyericsson_w890i;
                    break;
                case 37:
                    model = str_model_sonyericsson_w910i;
                    break;
                case 38:
                    model = str_model_sonyericsson_w950i;
                    break;
                case 39:
                    model = str_model_sonyericsson_w960i;
                    break;
                case 40:
                    model = str_model_sonyericsson_z610i;
                    break;
                case 41:
                    model = str_model_sonyericsson_z710i;
                    break;
                case 42:
                    model = str_model_sonyericsson_z800;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 5:
                name = str_vendor_rim;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_rim_bb8700;
                    break;
                case 2:
                    model = str_model_rim_bb8100;
                    break;
                case 3:
                    model = str_model_rim_bb7290;
                    break;
                case 4:
                    model = str_model_rim_bb7250;
                    break;
                case 5:
                    model = str_model_rim_bb7130e;
                    break;
                case 6:
                    model = str_model_rim_bb7100;
                    break;
                case 7:
                    model = str_model_rim_bb8800;
                    break;
                case 8:
                    model = str_model_rim_bbx;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 6:
                name = str_vendor_sharp;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_sharp_804sh;
                    break;
                case 2:
                    model = str_model_sharp_904sh;
                    break;
                case 3:
                    model = str_model_sharp_905sh;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 7:
                name = str_vendor_wavecom;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_wavecom_mds;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 8:
                name = str_vendor_peiker;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_peiker_psc;
                    break;
                case 2:
                    model = str_model_peiker_sia;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 9:
                name = str_vendor_apple;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_apple_iphone;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 10:
                name = str_vendor_hb;
                switch (resp->u.v[1]) {
                case 4:
                    model = str_model_hb_ecall;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            case 11:
                name = str_vendor_samsung;
                switch (resp->u.v[1]) {
                case 1:
                    model = str_model_samsung_u700;
                    break;
                default:
                    model = str_model_undefined;
                    break;
                }
                break;
            default:
                name = str_vendor_undefined;
                model = str_model_undefined;
                break;
            }
            switch (resp->u.v[2]) {
            case 0:
                modelVersion = str_version_undefined;
                break;
            case 1:
                modelVersion = str_version_clcc;
                break;
            case 2:
                modelVersion = str_version_ccap;
                break;
            case 3:
                modelVersion = str_version_hfp15;
                break;
            case 4:
                modelVersion = str_version_1_1_3;
                break;
            default:
                modelVersion = str_version_undefined;
                break;
            }
            if (sPhone_SendIdentifyModelResp(p, gcf, name, model, modelVersion, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendIdentifyModelResp);
                ret = 1;
            }
            break;
        case 21:
            if (sPhone_SendGetPINCountResp(p, gcf, resp->u.count, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetPINCountResp);
                ret = 1;
            }
            break;
        case 20:
            if (sPhone_SendGetTemperatureResp(p, gcf, resp->u.temperature, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetTemperatureResp);
                ret = 1;
            }
            break;
        case 43:
            if (GCFStruct_InitListFV(&phonebookList, str_phonebook_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                for (i = 0; i < 12; i++) {
                    if ((resp->u.count >> i) & 1) {
                        switch (i) {
                        case 0:
                            name = str_pb_type_sm;
                            break;
                        case 1:
                            name = str_pb_type_me;
                            break;
                        case 2:
                            name = str_pb_type_ld;
                            break;
                        case 3:
                            name = str_pb_type_dc;
                            break;
                        case 4:
                            name = str_pb_type_mc;
                            break;
                        case 5:
                            name = str_pb_type_rc;
                            break;
                        case 6:
                            name = str_pb_type_mt;
                            break;
                        case 7:
                            name = str_pb_type_on;
                            break;
                        case 8:
                            name = str_pb_type_fd;
                            break;
                        case 9:
                            name = str_pb_type_en;
                            break;
                        case 10:
                            name = str_pb_type_ta;
                            break;
                        case 11:
                            name = str_pb_type_ap;
                            break;
                        default:
                            name = str_pb_type_sm;
                            break;
                        }
                        if (GCFStruct_AppendIdentListFV(phonebookList, name) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                            ret = 1;
                        }
                    }
                }
                if (sPhone_SendGetPhonebooksResp(p, gcf, phonebookList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                    GCFStruct_FreeFV(phonebookList);
                    ret = 1;
                }
            }
            break;
        case 41:
            if (GCFStruct_InitListFV(&indexList, str_index_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&numberList, str_number_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&numberTypeList, str_number_type_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&categoryList, str_category_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&nameList, str_name_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                for (i = 0; (i < resp->u.count) & !ret; i++) {
                    if (GCFStruct_AppendIntListFV(indexList, resp->d.list.entries[i].index) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIntListFV);
                        ret = 1;
                    } else if (GCFStruct_AppendStringListFV(numberList, resp->d.list.entries[i].number) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                        ret = 1;
                    } else if (GCFStruct_AppendIntListFV(numberTypeList, resp->d.list.entries[i].numberType) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIntListFV);
                        ret = 1;
                    } else if (GCFStruct_AppendStringListFV(nameList, resp->d.list.entries[i].name) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                        ret = 1;
                    } else {
                        len = 0;
                        switch (resp->d.list.entries[i].category) {
                        case 0:
                            if (resp->d.data[0] == 0) {
                                name = str_pb_cat_sim;
                                break;
                            }
                            name = str_pb_cat_undefined;
                            break;
                        case 8:
                            name = str_pb_cat_sim;
                            break;
                        case 32:
                            name = str_pb_cat_post_office_box;
                            break;
                        case 33:
                            name = str_pb_cat_extended_address;
                            break;
                        case 34:
                            name = str_pb_cat_street;
                            break;
                        case 35:
                            name = str_pb_cat_locality;
                            break;
                        case 36:
                            name = str_pb_cat_region;
                            break;
                        case 37:
                            name = str_pb_cat_postal_code;
                            break;
                        case 38:
                            name = str_pb_cat_country;
                            break;
                        case 40:
                            name = str_pb_cat_home_post_office_box;
                            break;
                        case 41:
                            name = str_pb_cat_home_extended_address;
                            break;
                        case 42:
                            name = str_pb_cat_home_street;
                            break;
                        case 43:
                            name = str_pb_cat_home_locality;
                            break;
                        case 44:
                            name = str_pb_cat_home_region;
                            break;
                        case 45:
                            name = str_pb_cat_home_postal_code;
                            break;
                        case 46:
                            name = str_pb_cat_home_country;
                            break;
                        case 48:
                            name = str_pb_cat_work_post_office_box;
                            break;
                        case 49:
                            name = str_pb_cat_work_extended_address;
                            break;
                        case 50:
                            name = str_pb_cat_work_street;
                            break;
                        case 51:
                            name = str_pb_cat_work_locality;
                            break;
                        case 52:
                            name = str_pb_cat_work_region;
                            break;
                        case 53:
                            name = str_pb_cat_work_postal_code;
                            break;
                        case 54:
                            name = str_pb_cat_work_country;
                            break;
                        case 64:
                            name = str_pb_cat_organisation_name;
                            break;
                        case 128:
                        case 228:
                            name = str_pb_cat_none;
                            break;
                        case 129:
                            name = str_pb_cat_home;
                            break;
                        case 130:
                            name = str_pb_cat_work;
                            break;
                        case 132:
                        case 229:
                            name = str_pb_cat_cell;
                            break;
                        case 133:
                            name = str_pb_cat_home_cell;
                            break;
                        case 134:
                            name = str_pb_cat_work_cell;
                            break;
                        case 136:
                            name = str_pb_cat_car;
                            break;
                        case 137:
                            name = str_pb_cat_home_car;
                            break;
                        case 138:
                            name = str_pb_cat_work_car;
                            break;
                        case 140:
                            name = str_pb_cat_cell_car;
                            break;
                        case 141:
                            name = str_pb_cat_home_cell_car;
                            break;
                        case 142:
                            name = str_pb_cat_work_cell_car;
                            break;
                        case 144:
                            name = str_pb_cat_pager;
                            break;
                        case 145:
                            name = str_pb_cat_home_pager;
                            break;
                        case 146:
                            name = str_pb_cat_work_pager;
                            break;
                        case 160:
                            name = str_pb_cat_fax;
                            break;
                        case 161:
                            name = str_pb_cat_home_fax;
                            break;
                        case 162:
                            name = str_pb_cat_work_fax;
                            break;
                        case 192:
                            name = str_pb_cat_pref;
                            break;
                        case 193:
                            name = str_pb_cat_home_pref;
                            break;
                        case 194:
                            name = str_pb_cat_work_pref;
                            break;
                        case 196:
                            name = str_pb_cat_cell_pref;
                            break;
                        case 197:
                            name = str_pb_cat_home_cell_pref;
                            break;
                        case 198:
                            name = str_pb_cat_work_cell_pref;
                            break;
                        case 200:
                            name = str_pb_cat_car_pref;
                            break;
                        case 201:
                            name = str_pb_cat_home_car_pref;
                            break;
                        case 202:
                            name = str_pb_cat_work_car_pref;
                            break;
                        case 204:
                            name = str_pb_cat_cell_car_pref;
                            break;
                        case 205:
                            name = str_pb_cat_home_cell_car_pref;
                            break;
                        case 206:
                            name = str_pb_cat_work_cell_car_pref;
                            break;
                        case 208:
                            name = str_pb_cat_pager_pref;
                            break;
                        case 209:
                            name = str_pb_cat_home_pager_pref;
                            break;
                        case 210:
                            name = str_pb_cat_work_pager_pref;
                            break;
                        case 224:
                            name = str_pb_cat_fax_pref;
                            break;
                        case 225:
                            name = str_pb_cat_home_fax_pref;
                            break;
                        case 226:
                            name = str_pb_cat_work_fax_pref;
                            break;
                        default:
                            name = str_pb_cat_undefined;
                        }
                        if (GCFStruct_AppendIdentListFV(categoryList, name) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                            ret = 1;
                        }
                    }
                }
                if (ret == 0 && sPhone_SendReadPhonebookEntryResp(p, gcf, indexList, numberList, numberTypeList, categoryList, nameList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                    GCFStruct_FreeFV(indexList);
                    GCFStruct_FreeFV(numberList);
                    GCFStruct_FreeFV(numberTypeList);
                    GCFStruct_FreeFV(categoryList);
                    GCFStruct_FreeFV(nameList);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->d.data[3]);
            break;
        case 42:
            if (sPhone_SendReadPhonebookPropertyResp(p, gcf, resp->u.v[1], resp->u.v[2], resp->u.v[3], resp->u.v[4], resp->u.v[5], resp->u.v[6], result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 45:
            if (sPhone_SendReadStringResp(p, gcf, str_imei, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 46:
            if (sPhone_SendReadStringResp(p, gcf, str_imsi, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 50:
            if (sPhone_SendReadStringResp(p, gcf, str_sim_id, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 48:
            if (sPhone_SendReadStringResp(p, gcf, str_vendor, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 49:
            if (sPhone_SendReadStringResp(p, gcf, str_model, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 51:
            if (sPhone_SendReadStringResp(p, gcf, str_revision, resp->d.data[0], str_result, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 18:
            StarRec_PAL_sprintf(version, fmt_version, resp->d.driver->major, resp->d.driver->minor, resp->d.driver->build);
            if (sPhone_SendGetDriverInfoResp(p, gcf, resp->d.data[0], version, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 22:
            switch (resp->u.value) {
            case 0:
                name = str_simap_result_ok;
                break;
            case 1:
                name = str_simap_result_err_unspecified;
                break;
            case 2:
                name = str_simap_result_err_busy;
                break;
            case 3:
                name = str_simap_result_err_nomux;
                break;
            case 4:
                name = str_simap_result_err_wrongmux;
                break;
            case 5:
                name = str_simap_result_err_idbusy;
                break;
            case 6:
                name = str_simap_result_err_active;
                break;
            case 7:
                name = str_simap_result_err_parameter;
                break;
            default:
                name = str_simap_result_err_unspecified;
                break;
            }
            if (sPhone_SendSimAPResp(p, gcf, name, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            break;
        case 23:
            switch (resp->u.value) {
            case 0:
                name = str_simap_result_ok;
                break;
            case 1:
                name = str_simap_result_err_unspecified;
                break;
            case 2:
                name = str_simap_result_err_busy;
                break;
            case 3:
                name = str_simap_result_err_nomux;
                break;
            case 4:
                name = str_simap_result_err_wrongmux;
                break;
            case 5:
                name = str_simap_result_err_idbusy;
                break;
            case 6:
                name = str_simap_result_err_active;
                break;
            case 7:
                name = str_simap_result_err_parameter;
                break;
            default:
                name = str_simap_result_err_unspecified;
                break;
            }
            if (sPhone_SendSimAPResp(p, gcf, name, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                ret = 1;
            }
            break;
        case 70:
            if (sPhone_SendReadVoiceMailNumberResp(p, gcf, resp->d.number->number, resp->d.number->type, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadVoiceMailNumberResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 71:
            if (sPhone_SendReadRingtonePropertiesResp(p, gcf, resp->u.v[0], resp->u.v[1], resp->u.v[2], resp->u.v[3], result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadRingtonePropertiesResp);
                ret = 1;
            }
            break;
        case 74:
            if (sPhone_SendGetRadioBandsResp(p, gcf, resp->u.value, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetRadioBandsResp);
                ret = 1;
            }
            break;
        case 47:
            if (GCFStruct_InitListFV(&numberList2, str_number_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&numberTypeList2, str_number_type_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&serviceList, str_service_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                for (i = 0; i < resp->d.list.size && ((i < resp->u.count) & !ret); i++) {
                    if (GCFStruct_AppendStringListFV(numberList2, resp->d.subscribers[i].number) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                        ret = 1;
                    } else if (GCFStruct_AppendIntListFV(numberTypeList2, resp->d.subscribers[i].type) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                        ret = 1;
                    } else {
                        switch (resp->d.subscribers[i].service) {
                        case 0:
                            name = str_cnum_service_async_modem;
                            break;
                        case 1:
                            name = str_cnum_service_sync_modem;
                            break;
                        case 2:
                            name = str_cnum_service_pad_access;
                            break;
                        case 3:
                            name = str_cnum_service_packet_access;
                            break;
                        case 4:
                            name = str_cnum_service_voice;
                            break;
                        case 5:
                            name = str_cnum_service_fax;
                            break;
                        default:
                            name = str_cnum_service_unknown;
                            break;
                        }
                        if (GCFStruct_AppendIdentListFV(serviceList, name) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                            ret = 1;
                        }
                    }
                }
                if (ret == 0 && sPhone_SendReadSubscriberNumberListResp(p, gcf, resp->u.count, numberList2, numberTypeList2, serviceList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadSubscriberNumberListResp);
                    GCFStruct_FreeFV(numberList2);
                    GCFStruct_FreeFV(numberTypeList2);
                    GCFStruct_FreeFV(serviceList);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 36:
            if (GCFStruct_InitListFV(&stateList, str_state_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                if (GCFStruct_InitListFV(&codeList, str_code_list) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                    ret = 1;
                } else if (GCFStruct_InitListFV(&nameList2, str_name_list) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                    ret = 1;
                } else if (GCFStruct_InitListFV(&shortNameList, str_short_name_list) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                    ret = 1;
                } else {
                    for (i = 0; i < resp->d.list.size && ((i < resp->u.count) & !ret); i++) {
                        if (GCFStruct_AppendStringListFV(codeList, resp->d.operators[i].code) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                            ret = 1;
                        } else if (GCFStruct_AppendStringListFV(nameList2, resp->d.operators[i].name) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                            ret = 1;
                        } else if (GCFStruct_AppendStringListFV(shortNameList, resp->d.operators[i].shortName) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                            ret = 1;
                        } else {
                            switch (resp->d.operators[i].state) {
                            case 2:
                                name = str_operatorstate_available;
                                break;
                            case 3:
                                name = str_operatorstate_selected;
                                break;
                            case 4:
                                name = str_operatorstate_forbidden;
                                break;
                            default:
                                name = str_operatorstate_unknown;
                                break;
                            }
                            if (GCFStruct_AppendIdentListFV(stateList, name) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                                ret = 1;
                            }
                        }
                    }
                    if (ret == 0 && sPhone_SendReadOperatorListResp(p, gcf, resp->u.count, stateList, codeList, nameList2, shortNameList, str_reason_unknown, result) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadOperatorListResp);
                        GCFStruct_FreeFV(stateList);
                        GCFStruct_FreeFV(codeList);
                        GCFStruct_FreeFV(nameList2);
                        GCFStruct_FreeFV(shortNameList);
                        ret = 1;
                    }
                }
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 86:
            if (GCFStruct_InitListFV(&numberList3, str_number_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                for (i = 0; i < resp->d.list.size && ((i < resp->u.count) & !ret); i++) {
                    if (GCFStruct_AppendStringListFV(numberList3, resp->d.emergency[i]) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendStringListFV);
                        ret = 1;
                    }
                }
                if (ret == 0 && sPhone_SendReadEmergencyNumbersResp(p, gcf, resp->u.count, numberList3, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadEmergencyNumbersResp);
                    GCFStruct_FreeFV(numberList3);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 58:
            if (GCFStruct_InitListFV(&storageListRd, str_storage_list_rd) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&storageListWr, str_storage_list_wr) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else if (GCFStruct_InitListFV(&storageListRx, str_storage_list_rx) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                ret = 1;
            } else {
                for (i = 0; (i < 3) & !ret; i++) {
                    switch (i) {
                    case 0:
                        list = storageListRd;
                        break;
                    case 1:
                        list = storageListWr;
                        break;
                    case 2:
                        list = storageListRx;
                        break;
                    default:
                        list = storageListRd;
                        break;
                    }
                    for (j = 0; (j < 6) & !ret; j++) {
                        if (resp->u.v[i] & (1 << j)) {
                            switch (j) {
                            case 0:
                                name = str_sms_storage_sm;
                                break;
                            case 1:
                                name = str_sms_storage_me;
                                break;
                            case 2:
                                name = str_sms_storage_mt;
                                break;
                            case 3:
                                name = str_sms_storage_bm;
                                break;
                            case 4:
                                name = str_sms_storage_ta;
                                break;
                            case 5:
                                name = str_sms_storage_sr;
                                break;
                            default:
                                name = str_sms_storage_sm;
                                break;
                            }
                            if (GCFStruct_AppendIdentListFV(list, name) != 0) {
                                CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                                ret = 1;
                            }
                        }
                    }
                }
                if (sPhone_SendReadStoragesResp(p, gcf, storageListRd, storageListWr, storageListRx, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSReadStoragesResp);
                    GCFStruct_FreeFV(storageListRd);
                    GCFStruct_FreeFV(storageListWr);
                    GCFStruct_FreeFV(storageListRx);
                    ret = 1;
                }
            }
            break;
        case 61:
            if (sPhone_SendSendPDUResp(p, gcf, resp->u.value, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSSendPDUResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 62:
            if (sPhone_SendSendPDUResp(p, gcf, resp->u.value, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSSendPDUResp);
                ret = 1;
            }
            break;
        case 63:
            if (sPhone_SendSMSWritePDUResp(p, gcf, resp->u.value, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSWritePDUResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[1]);
            break;
        case 59:
            if (sPhone_SMS_SendReadPropertyResp(p, gcf, resp->u.v[0], resp->u.v[1], result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SMS_SendReadPropertyResp);
                ret = 1;
            }
            break;
        case 60:
            if (sPhone_SendSMSReadSCAResp(p, gcf, resp->d.number->number, resp->d.number->type, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSReadSCAResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 54:
        case 56:
            sms = resp->d.list.sms;
            switch (sms->status) {
            case 1:
                name = str_smsstatus_received_read;
                break;
            case 0:
                name = str_smsstatus_received_unread;
                break;
            case 3:
                name = str_smsstatus_stored_sent;
                break;
            case 2:
                name = str_smsstatus_stored_unsent;
                break;
            default:
                name = str_smsstatus_received_unread;
                break;
            }
            if (StarRec_PAL_strstr(*gcf->name, str_pdu) != 0) {
                len = sizeof(text);
                if (StarRec_StrCodecMgrEncode(p->codecMgr, str_codec_hex, sms->pdu.buf, sms->pdu.len, text, &len) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_StrCodecMgrEncode);
                    ret = 1;
                } else if (sPhone_SendSMSPeekDetailPDUResp(p, gcf, sms->name, name, text, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendSMSPeekDetailPDUResp);
                    ret = 1;
                }
            } else {
                pdu = &sms->pdu;
                if (SmsPdu_GetTimestamp(pdu, &time) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Get_SCTS);
                    ret = 1;
                } else if (SmsPdu_GetAddress(pdu, &address) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Get_Address);
                    ret = 1;
                } else if (SmsPdu_DecodeAddress(&address, number, sizeof(number)) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Convert_Address2String);
                    ret = 1;
                } else if (SmsPdu_GetUserData(pdu, &userData) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Get_UD);
                    ret = 1;
                } else {
                    if (userData.len != 0) {
                        if (SmsPdu_UserDataToUtf8(&userData, text, sizeof(text)) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Convert_UD2String);
                            ret = 1;
                        } else if (SmsPdu_GetDcs(pdu, &dcs) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_pdu_Get_DCS);
                            ret = 1;
                        }
                    }
                    if (ret == 0 && sPhone_SendSMSPeekDetailResp(p, gcf, str_no_center, time.year, time.month, time.day, time.hour, time.min, time.sec, time.tz, sms->name, number, name, text, result) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStoragesResp);
                        ret = 1;
                    }
                }
            }
            internStarRec_PAL_free(resp->d.data[2]);
            break;
        case 25:
            switch (resp->u.value) {
            case 0:
                name = str_diag_antenna_normal;
                break;
            case 1:
                name = str_diag_antenna_short_gnd;
                break;
            case 2:
                name = str_diag_antenna_short_vcc;
                break;
            case 3:
                name = str_diag_antenna_not_connected;
                break;
            default:
                name = str_diag_antenna_normal;
                break;
            }
            if (sPhone_SendDiagAntennaResp(p, gcf, name, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendDiagAntennaResp);
                ret = 1;
            }
            break;
        case 77:
            result = str_diag_result_ok;
            for (i = 0; i < 5; i++)
                StarRec_PAL_sprintf(partNumber + i * 2, fmt_hex1, resp->u.cradle.partNumber[i]);
            StarRec_PAL_sprintf(hwDate, fmt_hex2, resp->u.cradle.hwDate[0], resp->u.cradle.hwDate[1]);
            StarRec_PAL_sprintf(swDate, fmt_hex2, resp->u.cradle.swDate[0], resp->u.cradle.swDate[1]);
            StarRec_PAL_sprintf(manufacturingDate, fmt_hex3, resp->u.cradle.manufacturingDate[0], resp->u.cradle.manufacturingDate[1], resp->u.cradle.manufacturingDate[2]);
            for (i = 0; i < 4; i++)
                StarRec_PAL_sprintf(serialNumber + i * 2, fmt_hex1, resp->u.cradle.serialNumber[i]);
            if (sPhone_SendIdentifyCradleResp(p, gcf, resp->u.cradle.serviceId, resp->u.cradle.recordLocalId, partNumber, hwDate, swDate, resp->u.cradle.supplierId, manufacturingDate, serialNumber, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendIdentifyCradleResp);
                ret = 1;
            }
            break;
        case 78:
            result = str_diag_result_ok;
            switch (resp->u.selftest.status) {
            case 1:
                state = str_cr_selftest_in_progress;
                break;
            case 2:
                state = str_cr_selftest_success;
                break;
            case 3:
                state = str_cr_selftest_failed;
                break;
            case 4:
                state = str_cr_selftest_idle;
                break;
            default:
                state = str_cr_selftest_failed;
                break;
            }
            if (resp->u.selftest.audio == 0)
                audio = str_diag_ok;
            else
                audio = str_diag_error;
            if (resp->u.selftest.mobile == 0)
                mobile = str_diag_ok;
            else
                mobile = str_diag_error;
            if (resp->u.selftest.defect == 0)
                defect = str_diag_ok;
            else
                defect = str_diag_error;
            if (sPhone_SendCradleSelfTestResp(p, gcf, state, audio, mobile, defect, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendCradleSelfTestResp);
                ret = 1;
            }
            break;
        case 79:
            p->diagState = 1;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 83:
            p->diagState = 1;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 80:
            p->diagState = 1;
            StarRec_PAL_memcpy(p->diagData, &resp->u, sizeof(p->diagData));
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 81:
            p->diagState = 1;
            StarRec_PAL_memcpy(p->diagCradle, &resp->u, sizeof(p->diagCradle));
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 84:
            p->diagState = 1;
            p->diagPending = 0;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 82:
            p->diagState = 1;
            StarRec_PAL_memcpy(&p->diagResult, &resp->u, sizeof(p->diagResult));
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_SemaSignal);
                ret = 1;
            }
            break;
        case 88:
            switch ((int)resp->d.data[0]) {
            case 0:
                state = str_mutestate_off;
                break;
            case 1:
                state = str_mutestate_on;
                break;
            default:
                state = str_mutestate_undefined;
                break;
            }
            if (sPhone_SendGetMuteStateResp(p, gcf, state, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetMuteStateResp);
                ret = 1;
            }
            break;
        case 1:
            switch (resp->u.value) {
            case 7:
                switch (resp->u.v[1]) {
                case 2:
                    state = str_lockstate_unlocked;
                    break;
                case 3:
                    state = str_lockstate_pin;
                    break;
                case 4:
                    state = str_lockstate_pin2;
                    break;
                case 5:
                    state = str_lockstate_puk;
                    break;
                case 6:
                    state = str_lockstate_puk2;
                    break;
                case 7:
                    state = str_lockstate_puk_blocked;
                    break;
                case 8:
                    state = str_lockstate_puk2_blocked;
                    break;
                case 1:
                case 9:
                    state = str_lockstate_undefined;
                    break;
                default:
                    state = str_lockstate_undefined;
                    break;
                }
                if (sPhone_SendGetLockstateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetLockStateResp);
                    ret = 1;
                }
                break;
            case 14:
                if (sPhone_SendGetSignalQualityResp(p, gcf, resp->u.quality.rssi, resp->u.quality.ber, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetSignalQualityResp);
                    ret = 1;
                }
                break;
            case 15:
                if (sPhone_SendGetBatteryChargeResp(p, gcf, resp->u.v[1], result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetBatteryChargeResp);
                    ret = 1;
                }
                break;
            case 12:
                switch (resp->u.v[1]) {
                case 0:
                    state = str_regstate_not_registered;
                    break;
                case 1:
                    state = str_regstate_home;
                    break;
                case 2:
                    state = str_regstate_searching;
                    break;
                case 3:
                    state = str_regstate_denied;
                    break;
                case 5:
                    state = str_regstate_roaming;
                    break;
                case 6:
                    state = str_regstate_operator_denied;
                    break;
                default:
                    state = str_regstate_unknown;
                    break;
                }
                if (sPhone_SendGetRegisterStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetRegisterStateResp);
                    ret = 1;
                }
                break;
            case 11:
                switch (resp->u.v[1]) {
                case 2:
                    state = str_powerstate_switching_off;
                    break;
                case 3:
                    state = str_powerstate_off;
                    break;
                case 4:
                    state = str_powerstate_switching_on;
                    break;
                case 5:
                    state = str_powerstate_on;
                    break;
                case 6:
                    state = str_powerstate_error;
                    break;
                default:
                    state = str_powerstate_undefined;
                    break;
                }
                if (p->nadPresent == 1 && resp->u.v[1] == 0 && p->nadPower == 3)
                    state = str_powerstate_off;
                if (sPhone_SendGetPowerStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetRegisterStateResp);
                    ret = 1;
                }
                break;
            case 19:
                switch (resp->u.v[1]) {
                case 0:
                    state = str_sms_memstate_undefined;
                    break;
                case 1:
                    state = str_sms_memstate_free;
                    break;
                case 2:
                    state = str_sms_memstate_full;
                    break;
                case 3:
                    state = str_sms_memstate_overflow;
                    break;
                default:
                    state = str_sms_memstate_undefined;
                    break;
                }
                if (sPhone_SendGetSMSMemStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetSMSMemStateResp);
                    ret = 1;
                }
                break;
            case 6:
                if (resp->u.v[1] != 0)
                    state = str_inband_ringing_supported;
                else
                    state = str_inband_ringing_not_supported;
                if (sPhone_SendGetInbandRingingResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetInbandRingingResp);
                    ret = 1;
                }
                break;
            case 9:
                if (resp->u.v[1] != 0)
                    state = str_echo_cancellation_on;
                else
                    state = str_echo_cancellation_off;
                if (sPhone_SendGetEchoCancellationResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetEchoCancellationResp);
                    ret = 1;
                }
                break;
            case 17:
                switch (resp->u.v[1]) {
                case 1:
                    state = str_simstate_no_sim;
                    break;
                case 2:
                    state = str_simstate_inserted;
                    break;
                case 4:
                    state = str_simstate_error;
                    break;
                case 3:
                case 5:
                    state = str_simstate_ready;
                    break;
                default:
                    state = str_simstate_undefined;
                    break;
                }
                if (sPhone_SendGetSIMStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetRegisterStateResp);
                    ret = 1;
                }
                break;
            case 18:
                switch (resp->u.v[1]) {
                case 1:
                    state = str_local_simstate_no_sim;
                    break;
                case 2:
                    state = str_local_simstate_inserted;
                    break;
                default:
                    state = str_local_simstate_undefined;
                    break;
                }
                if (sPhone_SendGetLocalSIMStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetLocalSIMStateResp);
                    ret = 1;
                }
                break;
            case 3:
                switch (resp->u.v[1]) {
                case 2:
                    state = str_cradlestate_connected;
                    break;
                case 1:
                    state = str_cradlestate_not_connected;
                    break;
                case 3:
                    state = str_cradlestate_attached;
                    break;
                default:
                    state = str_cradlestate_undefined;
                    break;
                }
                if (sPhone_SendGetCradleStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetCradleStateResp);
                    ret = 1;
                }
                break;
            case 10:
                op = resp->u.op.info;
                switch (op->mode) {
                case 0:
                    state = str_operatormode_auto;
                    break;
                case 1:
                    state = str_operatormode_manu;
                    break;
                case 2:
                    state = str_operatormode_deregister;
                    break;
                case 3:
                    state = str_operatormode_manu_auto;
                    break;
                case 4:
                    state = str_operatormode_undefined;
                    break;
                default:
                    state = str_operatormode_auto;
                    break;
                }
                if (sPhone_SendGetNetworkOperatorResp(p, gcf, op->code, op->name, op->shortName, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendIdentifyModelResp);
                    ret = 1;
                }
                break;
            case 22:
                switch (resp->u.v[1]) {
                case 0:
                    state = str_tempstate_undefined;
                    break;
                case 1:
                    state = str_tempstate_normal;
                    break;
                case 2:
                    state = str_tempstate_warning_low;
                    break;
                case 3:
                    state = str_tempstate_warning_high;
                    break;
                case 4:
                    state = str_tempstate_alert_low;
                    break;
                case 5:
                    state = str_tempstate_alert_high;
                    break;
                default:
                    state = str_tempstate_undefined;
                    break;
                }
                if (sPhone_SendGetTempStateResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetTempStateResp);
                    ret = 1;
                }
                break;
            case 23:
                if (GCFStruct_InitListFV(&featureList, str_feature_list) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_InitListFV);
                    ret = 1;
                } else {
                    features = resp->u.v[1];
                    for (i = 0; i < 9; i++) {
                        feature = 0;
                        if (features & (1 << i)) {
                            switch (i) {
                            case 0:
                                feature = str_feature_reject;
                                break;
                            case 1:
                                feature = str_feature_replace;
                                break;
                            case 2:
                                feature = str_feature_swap;
                                break;
                            case 3:
                                feature = str_feature_hangup_enh;
                                break;
                            case 4:
                                feature = str_feature_select;
                                break;
                            case 5:
                                feature = str_feature_conference;
                                break;
                            case 6:
                                feature = str_feature_calltransfer;
                                break;
                            case 7:
                                feature = str_feature_callstatus_enh;
                                break;
                            case 8:
                                feature = str_feature_resp_and_hold;
                                break;
                            }
                        }
                        if (feature != 0 && GCFStruct_AppendIdentListFV(featureList, feature) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GCFStruct_AppendIdentListFV);
                            GCFStruct_FreeFV(featureList);
                            ret = 1;
                        }
                    }
                    if (ret == 0 && sPhone_SendGetSupportedFeaturesResp(p, gcf, featureList, result) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetSupportedFeaturesResp);
                        GCFStruct_FreeFV(featureList);
                        ret = 1;
                    }
                }
                break;
            case 4:
                if (sPhone_SendGetDebugEERResp(p, gcf, resp->u.v[1], resp->u.v[2], resp->u.v[3], result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetDebugEERResp);
                    ret = 1;
                }
                break;
            case 5:
                switch (resp->u.v[1]) {
                case 0:
                    state = str_relcs_ext_unknown;
                    break;
                case 1:
                    state = str_relcs_ext_normal;
                    break;
                case 2:
                    state = str_relcs_ext_no_line;
                    break;
                case 3:
                    state = str_relcs_ext_system_busy;
                    break;
                case 4:
                    state = str_relcs_ext_number_busy;
                    break;
                case 5:
                    state = str_relcs_ext_number_not_assigned;
                    break;
                case 6:
                    state = str_relcs_ext_number_not_reachable;
                    break;
                case 7:
                    state = str_relcs_ext_network_failure;
                    break;
                case 8:
                    state = str_relcs_ext_call_barring_active;
                    break;
                case 9:
                    state = str_relcs_ext_user_not_responding;
                    break;
                case 10:
                    state = str_relcs_ext_call_rejected;
                    break;
                case 11:
                    state = str_relcs_ext_number_changed;
                    break;
                case 12:
                    state = str_relcs_ext_number_invalid_incomplete;
                    break;
                case 13:
                    state = str_relcs_ext_service_not_available;
                    break;
                default:
                    state = str_relcs_ext_unknown;
                    break;
                }
                if (sPhone_SendGetExtendedReleaseCauseResp(p, gcf, state, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetExtendedReleaseCauseResp);
                    ret = 1;
                }
                break;
            case 27:
                switch (resp->u.v[1]) {
                case 0:
                    mobileStandard = str_mobilestandard_undefined;
                    break;
                case 1:
                    mobileStandard = str_mobilestandard_gsm;
                    break;
                case 2:
                    mobileStandard = str_mobilestandard_cdma;
                    break;
                }
                if (sPhone_SendGetMobileStandardResp(p, gcf, mobileStandard, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGetMobileStandardResp);
                    GCFStruct_FreeFV(featureList);
                    ret = 1;
                }
                break;
            default:
                if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                    ret = 1;
                }
                break;
            }
            break;
        case 9:
            internStarRec_PAL_free(resp->d.data[0]);
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 66:
            internStarRec_PAL_free(resp->d.data[3]);
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 24:
            internStarRec_PAL_free(resp->d.data[0]);
            if (resp->async != 0) {
                if (p->dtmfActive != 0) {
                    cmd.type = PHONE_CMD_DTMF;
                    cmd.id = 0;
                    cmd.u.number = 0;
                    cmd.flags = PHONE_CMD_ASYNC;
                    p->dtmfPos++;
                    if (p->dtmfPos < StarRec_PAL_strlen(p->dtmfSeq)) {
                        cmd.u.number = internStarRec_PAL_calloc(2, 1);
                        if (cmd.u.number == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_calloc);
                            ret = 1;
                        } else if (StarRec_PAL_strncpy(cmd.u.number, p->dtmfSeq + p->dtmfPos, 1) == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_strcpy);
                            ret = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, 0) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_ok_GPhone_Execute);
                            ret = 1;
                        }
                        if (ret != 0) {
                            if (cmd.u.number != 0)
                                internStarRec_PAL_free(cmd.u.number);
                            p->dtmfActive = 0;
                            internStarRec_PAL_free(p->dtmfSeq);
                            p->dtmfSeq = 0;
                        }
                    } else {
                        p->dtmfActive = 0;
                        internStarRec_PAL_free(p->dtmfSeq);
                        p->dtmfSeq = 0;
                    }
                }
            } else if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 37:
            internStarRec_PAL_free(resp->d.data[1]);
            if (sPhone_SendCallHandlingResp(p, gcf, str_reason_unknown, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendCallHandlingResp);
                ret = 1;
            }
            break;
        case 40:
            internStarRec_PAL_free(resp->d.data[0]);
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 100:
            result = str_read_error_none;
            if (StarRec_StrCodecMgrEncode(p->codecMgr, p->codec, resp->d.data[2], resp->d.list.size, 0, &len) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_StrCodecMgrEncode);
                ret = 1;
            } else {
                data = internStarRec_PAL_calloc(len + 1, 1);
                if (data == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_PAL_calloc);
                    ret = 1;
                } else if (StarRec_StrCodecMgrEncode(p->codecMgr, p->codec, resp->d.data[2], resp->d.list.size, data, &len) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_StarRec_StrCodecMgrEncode);
                    ret = 1;
                } else if (sPhone_SendReadStringResp(p, gcf, str_data, data, str_error, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadStringResp);
                    ret = 1;
                }
            }
            if (data != 0)
                internStarRec_PAL_free(data);
            internStarRec_PAL_free(resp->d.data[2]);
            break;
        case 67:
            if (resp->d.data[3] != 0)
                internStarRec_PAL_free(resp->d.data[3]);
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 99:
            if (sPhone_SendGCFResp(p, gcf, str_result, str_write_error_none) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[2]);
            break;
        case 76:
            if (sPhone_SendReadProductionDataResp(p, gcf, resp->d.data[0], str_write_error_none) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendReadProductionDataResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 75:
            if (sPhone_SendGCFResp(p, gcf, str_result, str_write_error_none) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->d.data[0]);
            break;
        case 6:
            if (p->nadPresent == 1 && sPhone_ProcessNADModemState(p, p->nadModemState) != 0)
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_ProcessNADModemState);
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 44:
            if (p->savedResp != 0) {
                StarRec_PAL_TimerStart(p->offTimer, 30000, sPhone_SwitchOffTimerExpired, p, &p->offTimerId);
                internStarRec_PAL_free(gcf);
            } else if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
            if (sPhone_SendCallHandlingResp(p, gcf, str_reason_unknown, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendCallHandlingResp);
                ret = 1;
            }
            break;
        default:
            if (sPhone_SendGCFResp(p, gcf, str_result, str_result_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ok_sPhone_SendGCFResp);
                ret = 1;
            }
            break;
        case 35:
        case 101:
            break;
        }
    }
    return ret;
}

int sPhone_ProcessResponse(struct sPhone *p, struct sPhoneResp *resp)
{
    int ret = 0;
    struct GcfMsg *gcf = 0;

    if (p == 0)
        ret = 1;
    else if (resp == 0) {
        CDispatcher_SendError2Router(p->owner, msg_invalid_parameter);
        ret = 1;
    } else {
        if (resp->async == 0) {
            if (ResponseMgr_GetRespStruct(p->respMgr, resp->id, &gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ResponseMgr_GetRespStruct);
                ret = 1;
            } else if (ResponseMgr_Remove(p->respMgr, gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_ResponseMgr_Remove);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (resp->status == 0) {
                if (sPhone_ProcessResponseOK(p, resp, gcf) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_sPhone_ProcessResponseOK);
                    ret = 1;
                }
            } else if (sPhone_ProcessResponseNOK(p, resp, gcf) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sPhone_ProcessResponseNOK);
                ret = 1;
            }
        }
        if (ret != 0) {
            if (gcf != 0) {
                internStarRec_PAL_free(gcf);
                gcf = 0;
            }
        }
    }
    return ret;
}
