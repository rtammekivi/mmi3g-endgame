/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int id;
    char pad04[0x0c - 0x04];
    const char **name;
};

struct sPhoneResp {
    int id;
    int type;
    int status;
    int reason;
    unsigned int value;
    char pad14[0x4c - 0x14];
    void *data[4];
    char pad5c[0x8c - 0x5c];
    int async;
};

struct sPhone {
    void *owner;
    char pad04[0xef8 - 0x04];
    void *diagSema;
    int diagState;
    char padf00[0xffc - 0xf00];
    int dtmfActive;
    void *dtmfSeq;
    char pad1004[0x1014 - 0x1004];
    void *savedResp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
const char *sPhone_ReasonToString(int reason) __asm__("FUN_0812b338") __attribute__((pure));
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
int sPhone_ProcessResponseNOK(struct sPhone *p, struct sPhoneResp *resp, struct GcfMsg *gcf) __asm__("FUN_0812b470");

extern const char msg_InitListFV[] __asm__("s_083241f4");
extern const char msg_SemaSignal[] __asm__("s_0832486c");
extern const char msg_SendCallHandlingResp[] __asm__("s_08324e6c");
extern const char msg_SendCradleSelfTestResp[] __asm__("s_083247c4");
extern const char msg_SendDiagAntennaResp[] __asm__("s_08324708");
extern const char msg_SendDialResp[] __asm__("s_083240d8");
extern const char msg_SendGCFResp[] __asm__("s_08324230");
extern const char msg_SendGetBatteryChargeResp[] __asm__("s_08324938");
extern const char msg_SendGetCradleStateResp[] __asm__("s_08324c08");
extern const char msg_SendGetDebugEERResp[] __asm__("s_08324d58");
extern const char msg_SendGetEchoCancellationResp[] __asm__("s_08324ad8");
extern const char msg_SendGetExtendedReleaseCauseResp[] __asm__("s_08324db4");
extern const char msg_SendGetInbandRingingResp[] __asm__("s_08324a74");
extern const char msg_SendGetLocalSIMStateResp[] __asm__("s_08324ba4");
extern const char msg_SendGetLockStateResp[] __asm__("s_083248ac");
extern const char msg_SendGetMobileStandardResp[] __asm__("s_08324e24");
extern const char msg_SendGetMuteStateResp[] __asm__("s_08324828");
extern const char msg_SendGetNetworkOperatorResp[] __asm__("s_08324c50");
extern const char msg_SendGetPINCountResp[] __asm__("s_08324158");
extern const char msg_SendGetPowerStateResp[] __asm__("s_083249c8");
extern const char msg_SendGetRadioBandsResp[] __asm__("s_083243d8");
extern const char msg_SendGetRegisterStateResp[] __asm__("s_08324980");
extern const char msg_SendGetSIMStateResp[] __asm__("s_08324b40");
extern const char msg_SendGetSMSMemStateResp[] __asm__("s_08324a0c");
extern const char msg_SendGetSignalQualityResp[] __asm__("s_083248f0");
extern const char msg_SendGetSupportedFeaturesResp[] __asm__("s_08324d0c");
extern const char msg_SendGetTempStateResp[] __asm__("s_08324cb8");
extern const char msg_SendGetTemperatureResp[] __asm__("s_0832419c");
extern const char msg_SendIdentifyCradleResp[] __asm__("s_0832474c");
extern const char msg_SendIdentifyModelResp[] __asm__("s_08324114");
extern const char msg_SendReadEmergencyNumbersResp[] __asm__("s_083244b4");
extern const char msg_SendReadOperatorListResp[] __asm__("s_0832446c");
extern const char msg_SendReadProductionDataResp[] __asm__("s_08324ee0");
extern const char msg_SendReadPropertyResp[] __asm__("s_083245d0");
extern const char msg_SendReadRingtonePropertiesResp[] __asm__("s_08324388");
extern const char msg_SendReadStringResp[] __asm__("s_08324288");
extern const char msg_SendReadSubscriberNumberListResp[] __asm__("s_0832441c");
extern const char msg_SendReadVoiceMailNumberResp[] __asm__("s_0832433c");
extern const char msg_SendSMSPeekDetailPDUResp[] __asm__("s_08324660");
extern const char msg_SendSMSPeekDetailResp[] __asm__("s_083246a8");
extern const char msg_SendSMSReadSCAResp[] __asm__("s_08324618");
extern const char msg_SendSMSReadStoragesResp[] __asm__("s_08324500");
extern const char msg_SendSMSSendPDUResp[] __asm__("s_08324548");
extern const char msg_SendSMSWritePDUResp[] __asm__("s_0832458c");
extern const char msg_invalid_parameter[] __asm__("s_08324074");
extern const char res_aborted[] __asm__("s_083240c0");
extern const char res_not_allowed[] __asm__("s_083190e0");
extern const char res_not_supported[] __asm__("s_0831944c");
extern const char res_parameter_error[] __asm__("s_08319054");
extern const char res_system_error[] __asm__("s_083240a4");
extern const char str_category_list[] __asm__("s_08324278");
extern const char str_code_list[] __asm__("s_0831e904");
extern const char str_cr_selftest_failed[] __asm__("s_083247a8");
extern const char str_cradlestate_undefined[] __asm__("s_08324bec");
extern const char str_data[] __asm__("s_08319654");
extern const char str_diag_antenna_normal[] __asm__("s_083246ec");
extern const char str_diag_error[] __asm__("s_08324794");
extern const char str_echo_cancellation_off[] __asm__("s_08324abc");
extern const char str_empty[] __asm__("s_0830d8e4");
extern const char str_error[] __asm__("s_08324eb0");
extern const char str_feature_list[] __asm__("s_08324cfc");
extern const char str_imei[] __asm__("s_083200d4");
extern const char str_imsi[] __asm__("s_0831fef4");
extern const char str_inband_ringing_undefined[] __asm__("s_08324a54");
extern const char str_index_list[] __asm__("s_0832426c");
extern const char str_local_simstate_undefined[] __asm__("s_08324b84");
extern const char str_lockstate_undefined[] __asm__("s_0831b814");
extern const char str_mobilestandard_undefined[] __asm__("s_08324e04");
extern const char str_model[] __asm__("s_08319bbc");
extern const char str_model_undefined[] __asm__("s_08319df8");
extern const char str_mutestate_undefined[] __asm__("s_0832480c");
extern const char str_name_list[] __asm__("s_0831e910");
extern const char str_number_list[] __asm__("s_08318768");
extern const char str_number_type_list[] __asm__("s_08318774");
extern const char str_operatormode_auto[] __asm__("s_0831ec6c");
extern const char str_pdu[] __asm__("s_0832465c");
extern const char str_phonebook_list[] __asm__("s_083241e4");
extern const char str_powerstate_undefined[] __asm__("s_0831ce64");
extern const char str_read_error_default[] __asm__("s_08324eb8");
extern const char str_regstate_unknown[] __asm__("s_0831d940");
extern const char str_relcs_ext_unknown[] __asm__("s_08324d9c");
extern const char str_result[] __asm__("s_08318674");
extern const char str_revision[] __asm__("s_083242cc");
extern const char str_service_list[] __asm__("s_0831e4c0");
extern const char str_short_name_list[] __asm__("s_0831e91c");
extern const char str_sim_id[] __asm__("s_0831fd10");
extern const char str_simap_result_err_unspecified[] __asm__("s_08324318");
extern const char str_simstate_undefined[] __asm__("s_08324b24");
extern const char str_sms_memstate_undefined[] __asm__("s_0831d0f4");
extern const char str_smsstatus_received_unread[] __asm__("s_083208ec");
extern const char msg_okSendReadStringResp[] __asm__("s_083242d8");
extern const char str_state_list[] __asm__("s_0831e8f8");
extern const char str_storage_list_rd[] __asm__("s_0831f0d4");
extern const char str_storage_list_rx[] __asm__("s_0831f138");
extern const char str_storage_list_wr[] __asm__("s_0831f128");
extern const char str_tempstate_undefined[] __asm__("s_08324c9c");
extern const char str_vendor[] __asm__("s_08319b6c");
extern const char str_vendor_undefined[] __asm__("s_08319cbc");
extern const char str_version_undefined[] __asm__("s_0831ab24");
extern const char str_write_error_default[] __asm__("s_08324ecc");

int sPhone_ProcessResponseNOK(struct sPhone *p, struct sPhoneResp *resp, struct GcfMsg *gcf)
{
    const char *reason;
    const char *result;
    int ret;
    void *phonebookList;
    void *indexList;
    void *numberList;
    void *numberTypeList;
    void *categoryList;
    void *nameList;
    void *numberList2;
    void *numberTypeList2;
    void *serviceList;
    void *stateList;
    void *codeList;
    void *nameList2;
    void *shortNameList;
    void *numberList3;
    void *storageListRd;
    void *storageListWr;
    void *storageListRx;
    void *featureList;

    ret = 0;
    phonebookList = 0;
    indexList = 0;
    numberList = 0;
    numberTypeList = 0;
    categoryList = 0;
    nameList = 0;
    numberList2 = 0;
    numberTypeList2 = 0;
    serviceList = 0;
    stateList = 0;
    codeList = 0;
    nameList2 = 0;
    shortNameList = 0;
    featureList = 0;
    storageListRd = 0;
    storageListWr = 0;
    storageListRx = 0;
    numberList3 = 0;
    if (p == 0)
        ret = 1;
    else if (resp == 0) {
        ret = 1;
        CDispatcher_SendError2Router(p->owner, msg_invalid_parameter);
    } else {
        result = res_system_error;
        switch (resp->status) {
        case 2:
            result = res_not_supported;
            break;
        case 3:
            result = res_not_allowed;
            break;
        case 4:
            result = res_parameter_error;
            break;
        case 1:
            result = res_aborted;
            break;
        }
        switch (resp->type) {
        case 10:
            internStarRec_PAL_free(resp->data[0]);
            if (sPhone_SendDialResp(p, gcf, 0, sPhone_ReasonToString(resp->reason), result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendDialResp);
            }
            if (p->dtmfActive != 0) {
                p->dtmfActive = 0;
                internStarRec_PAL_free(p->dtmfSeq);
                p->dtmfSeq = 0;
            }
            break;
        case 5:
        case 17:
            if (sPhone_SendIdentifyModelResp(p, gcf, str_vendor_undefined, str_model_undefined, str_version_undefined, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendIdentifyModelResp);
            }
            break;
        case 21:
            if (sPhone_SendGetPINCountResp(p, gcf, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGetPINCountResp);
            }
            break;
        case 20:
            if (sPhone_SendGetTemperatureResp(p, gcf, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGetTemperatureResp);
            }
            break;
        case 43:
            if (GCFStruct_InitListFV(&phonebookList, str_phonebook_list) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
            } else {
                if (sPhone_SendGetPhonebooksResp(p, gcf, phonebookList, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
                    GCFStruct_FreeFV(phonebookList);
                }
            }
            break;
        case 41:
            if (GCFStruct_InitListFV(&indexList, str_index_list) != 0 ||
                GCFStruct_InitListFV(&numberList, str_number_list) != 0 ||
                GCFStruct_InitListFV(&numberTypeList, str_number_type_list) != 0 ||
                GCFStruct_InitListFV(&categoryList, str_category_list) != 0 ||
                GCFStruct_InitListFV(&nameList, str_name_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                ret = 1;
            } else {
                if (sPhone_SendReadPhonebookEntryResp(p, gcf, indexList, numberList, numberTypeList, categoryList, nameList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
                    GCFStruct_FreeFV(indexList);
                    GCFStruct_FreeFV(numberList);
                    GCFStruct_FreeFV(numberTypeList);
                    GCFStruct_FreeFV(categoryList);
                    GCFStruct_FreeFV(nameList);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->data[3]);
            break;
        case 42:
            if (sPhone_SendReadPhonebookPropertyResp(p, gcf, 0, 0, 0, 0, 0, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
                GCFStruct_FreeFV(phonebookList);
            }
            break;
        case 45:
            if (sPhone_SendReadStringResp(p, gcf, str_imei, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 46:
            if (sPhone_SendReadStringResp(p, gcf, str_imsi, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 50:
            if (sPhone_SendReadStringResp(p, gcf, str_sim_id, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 48:
            if (sPhone_SendReadStringResp(p, gcf, str_vendor, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 49:
            if (sPhone_SendReadStringResp(p, gcf, str_model, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 51:
            if (sPhone_SendReadStringResp(p, gcf, str_revision, str_empty, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 18:
            if (sPhone_SendGetDriverInfoResp(p, gcf, str_empty, str_empty, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_okSendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 22:
            if (sPhone_SendSimAPResp(p, gcf, str_simap_result_err_unspecified, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_okSendReadStringResp);
            }
            break;
        case 23:
            if (sPhone_SendSimAPResp(p, gcf, str_simap_result_err_unspecified, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_okSendReadStringResp);
            }
            break;
        case 70:
            if (sPhone_SendReadVoiceMailNumberResp(p, gcf, str_empty, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadVoiceMailNumberResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 71:
            if (sPhone_SendReadRingtonePropertiesResp(p, gcf, 0, 0, 0, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadRingtonePropertiesResp);
            }
            break;
        case 74:
            if (sPhone_SendGetRadioBandsResp(p, gcf, resp->value, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGetRadioBandsResp);
            }
            break;
        case 47:
            if (GCFStruct_InitListFV(&numberList2, str_number_list) != 0 ||
                GCFStruct_InitListFV(&numberTypeList2, str_number_type_list) != 0 ||
                GCFStruct_InitListFV(&serviceList, str_service_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                ret = 1;
            } else {
                if (sPhone_SendReadSubscriberNumberListResp(p, gcf, 0, numberList2, numberTypeList2, serviceList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_SendReadSubscriberNumberListResp);
                    GCFStruct_FreeFV(numberList2);
                    GCFStruct_FreeFV(numberTypeList2);
                    GCFStruct_FreeFV(serviceList);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 36:
            if (GCFStruct_InitListFV(&stateList, str_state_list) != 0 ||
                GCFStruct_InitListFV(&codeList, str_code_list) != 0 ||
                GCFStruct_InitListFV(&nameList2, str_name_list) != 0 ||
                GCFStruct_InitListFV(&shortNameList, str_short_name_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                ret = 1;
            } else {
                if (sPhone_SendReadOperatorListResp(p, gcf, 0, stateList, codeList, nameList2, shortNameList, sPhone_ReasonToString(resp->reason), result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_SendReadOperatorListResp);
                    GCFStruct_FreeFV(stateList);
                    GCFStruct_FreeFV(codeList);
                    GCFStruct_FreeFV(nameList2);
                    GCFStruct_FreeFV(shortNameList);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 86:
            if (GCFStruct_InitListFV(&numberList3, str_number_list) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                ret = 1;
            } else {
                if (sPhone_SendReadEmergencyNumbersResp(p, gcf, 0, numberList3, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_SendReadEmergencyNumbersResp);
                    GCFStruct_FreeFV(numberList3);
                    ret = 1;
                }
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 58:
            if (GCFStruct_InitListFV(&storageListRd, str_storage_list_rd) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_InitListFV);
            } else {
                if (GCFStruct_InitListFV(&storageListWr, str_storage_list_wr) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                } else {
                    if (GCFStruct_InitListFV(&storageListRx, str_storage_list_rx) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                    } else {
                        if (sPhone_SendReadStoragesResp(p, gcf, storageListRd, storageListWr, storageListRx, result) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(p->owner, msg_SendSMSReadStoragesResp);
                            GCFStruct_FreeFV(storageListRd);
                            GCFStruct_FreeFV(storageListWr);
                            GCFStruct_FreeFV(storageListRx);
                        }
                    }
                }
            }
            break;
        case 61:
            if (sPhone_SendSendPDUResp(p, gcf, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendSMSSendPDUResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 62:
            if (sPhone_SendSendPDUResp(p, gcf, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendSMSSendPDUResp);
            }
            break;
        case 63:
            if (sPhone_SendSMSWritePDUResp(p, gcf, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendSMSWritePDUResp);
            }
            internStarRec_PAL_free(resp->data[1]);
            break;
        case 59:
            if (sPhone_SMS_SendReadPropertyResp(p, gcf, 0, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadPropertyResp);
            }
            break;
        case 60:
            if (sPhone_SendSMSReadSCAResp(p, gcf, str_empty, 0, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendSMSReadSCAResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 54:
        case 56:
            if (StarRec_PAL_strstr(*gcf->name, str_pdu) != 0) {
                if (sPhone_SendSMSPeekDetailPDUResp(p, gcf, str_empty, str_smsstatus_received_unread, str_empty, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_SendSMSPeekDetailPDUResp);
                    ret = 1;
                }
            } else if (sPhone_SendSMSPeekDetailResp(p, gcf, str_empty, 0, 0, 0, 0, 0, 0, 0, str_empty, str_empty, str_smsstatus_received_unread, str_empty, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_SendSMSPeekDetailResp);
                ret = 1;
            }
            internStarRec_PAL_free(resp->data[2]);
            break;
        case 25:
            if (sPhone_SendDiagAntennaResp(p, gcf, str_diag_antenna_normal, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendDiagAntennaResp);
            }
            break;
        case 77:
            if (sPhone_SendIdentifyCradleResp(p, gcf, 0, 0, str_empty, str_empty, str_empty, 0, str_empty, str_empty, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendIdentifyCradleResp);
            }
            break;
        case 78:
            if (sPhone_SendCradleSelfTestResp(p, gcf, str_cr_selftest_failed, str_diag_error, str_diag_error, str_diag_error, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendCradleSelfTestResp);
            }
            break;
        case 88:
            if (sPhone_SendGetMuteStateResp(p, gcf, str_mutestate_undefined, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGetMuteStateResp);
            }
            break;
        case 79:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 83:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 80:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 81:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 84:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 82:
            p->diagState = 2;
            if (StarRec_PAL_SemaSignal(p->diagSema) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SemaSignal);
            }
            break;
        case 1:
            switch ((int)resp->data[0]) {
            case 7:
                if (sPhone_SendGetLockstateResp(p, gcf, str_lockstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetLockStateResp);
                }
                break;
            case 14:
                if (sPhone_SendGetSignalQualityResp(p, gcf, 0, 0, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetSignalQualityResp);
                }
                break;
            case 15:
                if (sPhone_SendGetBatteryChargeResp(p, gcf, 0, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetBatteryChargeResp);
                }
                break;
            case 12:
                if (sPhone_SendGetRegisterStateResp(p, gcf, str_regstate_unknown, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetRegisterStateResp);
                }
                break;
            case 11:
                if (sPhone_SendGetPowerStateResp(p, gcf, str_powerstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetPowerStateResp);
                }
                break;
            case 19:
                if (sPhone_SendGetSMSMemStateResp(p, gcf, str_sms_memstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetSMSMemStateResp);
                }
                break;
            case 6:
                if (sPhone_SendGetInbandRingingResp(p, gcf, str_inband_ringing_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetInbandRingingResp);
                }
                break;
            case 9:
                if (sPhone_SendGetEchoCancellationResp(p, gcf, str_echo_cancellation_off, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetEchoCancellationResp);
                }
                break;
            case 17:
                if (sPhone_SendGetSIMStateResp(p, gcf, str_simstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetSIMStateResp);
                }
                break;
            case 18:
                if (sPhone_SendGetLocalSIMStateResp(p, gcf, str_local_simstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetLocalSIMStateResp);
                }
                break;
            case 3:
                if (sPhone_SendGetCradleStateResp(p, gcf, str_cradlestate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetCradleStateResp);
                }
                break;
            case 10:
                if (sPhone_SendGetNetworkOperatorResp(p, gcf, str_empty, str_empty, str_empty, str_operatormode_auto, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetNetworkOperatorResp);
                }
                break;
            case 22:
                if (sPhone_SendGetTempStateResp(p, gcf, str_tempstate_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetTempStateResp);
                }
                break;
            case 23:
                if (GCFStruct_InitListFV(&featureList, str_feature_list) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_InitListFV);
                } else {
                    if (sPhone_SendGetSupportedFeaturesResp(p, gcf, featureList, result) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(p->owner, msg_SendGetSupportedFeaturesResp);
                        GCFStruct_FreeFV(featureList);
                    }
                }
                break;
            case 4:
                if (sPhone_SendGetDebugEERResp(p, gcf, 0, 0, 0, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetDebugEERResp);
                }
                break;
            case 5:
                if (sPhone_SendGetExtendedReleaseCauseResp(p, gcf, str_relcs_ext_unknown, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetExtendedReleaseCauseResp);
                }
                break;
            case 27:
                if (sPhone_SendGetMobileStandardResp(p, gcf, str_mobilestandard_undefined, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGetMobileStandardResp);
                    GCFStruct_FreeFV(featureList);
                }
                break;
            default:
                if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
                }
                break;
            }
            break;
        case 9:
            internStarRec_PAL_free(resp->data[0]);
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 66:
            internStarRec_PAL_free(resp->data[3]);
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 24:
            internStarRec_PAL_free(resp->data[0]);
            if (resp->async != 0) {
                if (p->dtmfActive != 0) {
                    p->dtmfActive = 0;
                    internStarRec_PAL_free(p->dtmfSeq);
                    p->dtmfSeq = 0;
                }
            } else if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 37:
            internStarRec_PAL_free(resp->data[1]);
            reason = sPhone_ReasonToString(resp->reason);
            if (sPhone_SendCallHandlingResp(p, gcf, reason, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendCallHandlingResp);
            }
            break;
        case 40:
            internStarRec_PAL_free(resp->data[0]);
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 100:
            result = str_read_error_default;
            if (sPhone_SendReadStringResp(p, gcf, str_data, str_empty, str_error, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadStringResp);
            }
            internStarRec_PAL_free(resp->data[2]);
            break;
        case 67:
            if (resp->data[3] != 0) {
                internStarRec_PAL_free(resp->data[3]);
            }
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 99:
            if (sPhone_SendGCFResp(p, gcf, str_result, str_write_error_default) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            internStarRec_PAL_free(resp->data[2]);
            break;
        case 76:
            if (sPhone_SendReadProductionDataResp(p, gcf, str_empty, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendReadProductionDataResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 75:
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            internStarRec_PAL_free(resp->data[0]);
            break;
        case 44:
            internStarRec_PAL_free(p->savedResp);
            p->savedResp = 0;
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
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
            reason = sPhone_ReasonToString(resp->reason);
            if (sPhone_SendCallHandlingResp(p, gcf, reason, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendCallHandlingResp);
            }
            break;
        default:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 19:
        case 26:
        case 27:
        case 28:
        case 38:
        case 39:
        case 52:
        case 53:
        case 55:
        case 57:
        case 64:
        case 65:
        case 68:
        case 69:
        case 72:
        case 73:
        case 85:
        case 87:
        case 89:
        case 90:
        case 91:
        case 92:
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
            if (sPhone_SendGCFResp(p, gcf, str_result, result) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(p->owner, msg_SendGCFResp);
            }
            break;
        case 35:
        case 101:
            break;
        }
    }
    return ret;
}
