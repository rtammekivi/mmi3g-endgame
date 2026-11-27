/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneModelCmd {
    int id;
    int type;
    int vendor;
    int model;
    int version;
    char pad14[0x48 - 0x14];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    char padc58[0xc8c - 0xc58];
    int vendor;
    int model;
    char padc94[0x1018 - 0xc94];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneModelCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SelectModelCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081228d0");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_smInvalid[] __asm__("s_08319ac4");
extern const char msg_smType[] __asm__("s_08319af4");
extern const char msg_smRespHeader[] __asm__("s_08319b28");
extern const char id_vendor[] __asm__("s_08319b6c");
extern const char msg_smVendor[] __asm__("s_08319b74");
extern const char id_model[] __asm__("s_08319bbc");
extern const char msg_smModel[] __asm__("s_08319bc4");
extern const char id_version[] __asm__("s_08319c0c");
extern const char msg_smVersion[] __asm__("s_08319c14");
extern const char msg_smNotOpen[] __asm__("s_08319c5c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_smPaused[] __asm__("s_08319c8c");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_smBadVendor[] __asm__("s_08319dc4");
extern const char msg_smBadModel[] __asm__("s_0831aaf0");
extern const char msg_smBadVersion[] __asm__("s_0831ab8c");
extern const char msg_smRespAdd[] __asm__("s_0831abc4");
extern const char msg_smExecute[] __asm__("s_0831abfc");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_smResp[] __asm__("s_0831ac34");
extern const char vendor_UNDEFINED[] __asm__("s_08319cbc");
extern const char vendor_SIEMENS[] __asm__("s_08319cd4");
extern const char vendor_NOKIA[] __asm__("s_08319cec");
extern const char vendor_MOTOROLA[] __asm__("s_08319d00");
extern const char vendor_SONYERICSSON[] __asm__("s_08319d18");
extern const char vendor_RIM[] __asm__("s_08319d34");
extern const char vendor_SHARP[] __asm__("s_08319d48");
extern const char vendor_WAVECOM[] __asm__("s_08319d5c");
extern const char vendor_PEIKER[] __asm__("s_08319d74");
extern const char vendor_APPLE[] __asm__("s_08319d88");
extern const char vendor_HB[] __asm__("s_08319d9c");
extern const char vendor_SAMSUNG[] __asm__("s_08319dac");
extern const char model_UNDEFINED[] __asm__("s_08319df8");
extern const char model_SIEMENS_AC75[] __asm__("s_08319e10");
extern const char model_SIEMENS_S55[] __asm__("s_08319e2c");
extern const char model_SIEMENS_S56[] __asm__("s_08319e44");
extern const char model_SIEMENS_S65[] __asm__("s_08319e5c");
extern const char model_SIEMENS_S75[] __asm__("s_08319e74");
extern const char model_SIEMENS_M75[] __asm__("s_08319e8c");
extern const char model_SIEMENS_SK65[] __asm__("s_08319ea4");
extern const char model_SIEMENS_SP65[] __asm__("s_08319ec0");
extern const char model_SIEMENS_CX75[] __asm__("s_08319edc");
extern const char model_SIEMENS_SL75[] __asm__("s_08319ef8");
extern const char model_SIEMENS_SXG75[] __asm__("s_08319f14");
extern const char model_SIEMENS_EF81[] __asm__("s_08319f30");
extern const char model_SIEMENS_EL71[] __asm__("s_08319f4c");
extern const char model_SIEMENS_S68[] __asm__("s_08319f68");
extern const char model_NOKIA_3230[] __asm__("s_08319f80");
extern const char model_NOKIA_3650[] __asm__("s_08319f98");
extern const char model_NOKIA_6021[] __asm__("s_08319fb0");
extern const char model_NOKIA_6230i[] __asm__("s_08319fc8");
extern const char model_NOKIA_6230[] __asm__("s_08319fe0");
extern const char model_NOKIA_6233[] __asm__("s_08319ff8");
extern const char model_NOKIA_6260[] __asm__("s_0831a010");
extern const char model_NOKIA_6265i[] __asm__("s_0831a028");
extern const char model_NOKIA_6310i[] __asm__("s_0831a040");
extern const char model_NOKIA_6310[] __asm__("s_0831a058");
extern const char model_NOKIA_6600[] __asm__("s_0831a070");
extern const char model_NOKIA_6630[] __asm__("s_0831a088");
extern const char model_NOKIA_6650[] __asm__("s_0831a0a0");
extern const char model_NOKIA_6680[] __asm__("s_0831a0b8");
extern const char model_NOKIA_6682[] __asm__("s_0831a0d0");
extern const char model_NOKIA_6810[] __asm__("s_0831a0e8");
extern const char model_NOKIA_6820[] __asm__("s_0831a100");
extern const char model_NOKIA_6822[] __asm__("s_0831a118");
extern const char model_NOKIA_7600[] __asm__("s_0831a130");
extern const char model_NOKIA_7610[] __asm__("s_0831a148");
extern const char model_NOKIA_8801[] __asm__("s_0831a160");
extern const char model_NOKIA_8910i[] __asm__("s_0831a178");
extern const char model_NOKIA_9300[] __asm__("s_0831a190");
extern const char model_NOKIA_9500[] __asm__("s_0831a1a8");
extern const char model_MOTOROLA_V600[] __asm__("s_0831a1c0");
extern const char model_MOTOROLA_V635[] __asm__("s_0831a1dc");
extern const char model_MOTOROLA_V525M[] __asm__("s_0831a1f8");
extern const char model_MOTOROLA_E550[] __asm__("s_0831a214");
extern const char model_MOTOROLA_E815[] __asm__("s_0831a230");
extern const char model_MOTOROLA_E1000[] __asm__("s_0831a24c");
extern const char model_MOTOROLA_E1ROKR[] __asm__("s_0831a268");
extern const char model_MOTOROLA_K1M[] __asm__("s_0831a284");
extern const char model_MOTOROLA_L6[] __asm__("s_0831a2a0");
extern const char model_MOTOROLA_L7[] __asm__("s_0831a2b8");
extern const char model_MOTOROLA_U6[] __asm__("s_0831a2d0");
extern const char model_MOTOROLA_Q[] __asm__("s_0831a2e8");
extern const char model_MOTOROLA_V3[] __asm__("s_0831a300");
extern const char model_MOTOROLA_V3C[] __asm__("s_0831a318");
extern const char model_MOTOROLA_V3M[] __asm__("s_0831a334");
extern const char model_MOTOROLA_V3X[] __asm__("s_0831a350");
extern const char model_MOTOROLA_V360[] __asm__("s_0831a36c");
extern const char model_MOTOROLA_V500[] __asm__("s_0831a388");
extern const char model_MOTOROLA_V551[] __asm__("s_0831a3a4");
extern const char model_MOTOROLA_V557[] __asm__("s_0831a3c0");
extern const char model_MOTOROLA_M702IS[] __asm__("s_0831a3dc");
extern const char model_MOTOROLA_M702IG[] __asm__("s_0831a3f8");
extern const char model_SONYERICSSON_W800[] __asm__("s_0831a414");
extern const char model_SONYERICSSON_W900I[] __asm__("s_0831a434");
extern const char model_SONYERICSSON_K750I[] __asm__("s_0831a454");
extern const char model_SONYERICSSON_K700I[] __asm__("s_0831a474");
extern const char model_SONYERICSSON_K510A[] __asm__("s_0831a494");
extern const char model_SONYERICSSON_S700I[] __asm__("s_0831a4b4");
extern const char model_SONYERICSSON_T610[] __asm__("s_0831a4d4");
extern const char model_SONYERICSSON_T628[] __asm__("s_0831a4f4");
extern const char model_SONYERICSSON_T630[] __asm__("s_0831a514");
extern const char model_SONYERICSSON_Z600[] __asm__("s_0831a534");
extern const char model_SONYERICSSON_Z520A[] __asm__("s_0831a554");
extern const char model_SONYERICSSON_M600I[] __asm__("s_0831a574");
extern const char model_SONYERICSSON_W880I[] __asm__("s_0831a594");
extern const char model_SONYERICSSON_D750I[] __asm__("s_0831a5b4");
extern const char model_SONYERICSSON_G700[] __asm__("s_0831a5d4");
extern const char model_SONYERICSSON_G900[] __asm__("s_0831a5f4");
extern const char model_SONYERICSSON_K510I[] __asm__("s_0831a614");
extern const char model_SONYERICSSON_K550I[] __asm__("s_0831a634");
extern const char model_SONYERICSSON_K600I[] __asm__("s_0831a654");
extern const char model_SONYERICSSON_K610I[] __asm__("s_0831a674");
extern const char model_SONYERICSSON_K660I[] __asm__("s_0831a694");
extern const char model_SONYERICSSON_K800I[] __asm__("s_0831a6b4");
extern const char model_SONYERICSSON_K810I[] __asm__("s_0831a6d4");
extern const char model_SONYERICSSON_K850I[] __asm__("s_0831a6f4");
extern const char model_SONYERICSSON_P1I[] __asm__("s_0831a714");
extern const char model_SONYERICSSON_P990I[] __asm__("s_0831a734");
extern const char model_SONYERICSSON_S500I[] __asm__("s_0831a754");
extern const char model_SONYERICSSON_T616[] __asm__("s_0831a774");
extern const char model_SONYERICSSON_T637[] __asm__("s_0831a794");
extern const char model_SONYERICSSON_V640I[] __asm__("s_0831a7b4");
extern const char model_SONYERICSSON_W550[] __asm__("s_0831a7d4");
extern const char model_SONYERICSSON_W610I[] __asm__("s_0831a7f4");
extern const char model_SONYERICSSON_W710I[] __asm__("s_0831a814");
extern const char model_SONYERICSSON_W810I[] __asm__("s_0831a834");
extern const char model_SONYERICSSON_W850I[] __asm__("s_0831a854");
extern const char model_SONYERICSSON_W890I[] __asm__("s_0831a874");
extern const char model_SONYERICSSON_W910I[] __asm__("s_0831a894");
extern const char model_SONYERICSSON_W950I[] __asm__("s_0831a8b4");
extern const char model_SONYERICSSON_W960I[] __asm__("s_0831a8d4");
extern const char model_SONYERICSSON_Z610I[] __asm__("s_0831a8f4");
extern const char model_SONYERICSSON_Z710I[] __asm__("s_0831a914");
extern const char model_SONYERICSSON_Z800[] __asm__("s_0831a934");
extern const char model_RIM_BB8700[] __asm__("s_0831a954");
extern const char model_RIM_BB8100[] __asm__("s_0831a96c");
extern const char model_RIM_BB7290[] __asm__("s_0831a984");
extern const char model_RIM_BB7250[] __asm__("s_0831a99c");
extern const char model_RIM_BB7130E[] __asm__("s_0831a9b4");
extern const char model_RIM_BB7100[] __asm__("s_0831a9cc");
extern const char model_RIM_BB8800[] __asm__("s_0831a9e4");
extern const char model_RIM_BBx[] __asm__("s_0831a9fc");
extern const char model_SHARP_804SH[] __asm__("s_0831aa10");
extern const char model_SHARP_904SH[] __asm__("s_0831aa28");
extern const char model_SHARP_905SH[] __asm__("s_0831aa40");
extern const char model_WAVECOM_MDS[] __asm__("s_0831aa58");
extern const char model_PEIKER_PSC[] __asm__("s_0831aa70");
extern const char model_PEIKER_SIA[] __asm__("s_0831aa88");
extern const char model_APPLE_IPHONE[] __asm__("s_0831aaa0");
extern const char model_HB_ECALL[] __asm__("s_0831aabc");
extern const char model_SAMSUNG_U700[] __asm__("s_0831aad4");
extern const char version_UNDEFINED[] __asm__("s_0831ab24");
extern const char version_CLCC[] __asm__("s_0831ab3c");
extern const char version_CCAP[] __asm__("s_0831ab50");
extern const char version_HFP15[] __asm__("s_0831ab64");
extern const char version_1_1_3[] __asm__("s_0831ab78");

int sPhone_SelectModelCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneModelCmd cmd;
    const char *result = res_ok;
    const char *vendor = 0;
    const char *model = 0;
    void *resp = 0;
    const char *version = 0;
    int respId = 0;
    int vendorId = 0;
    int modelId = 0;
    int versionId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_smInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_smType);
            err = 1;
        } else {
            cmd.type = 6;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_vendor, &vendor) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smVendor);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_model, &model) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smModel);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_version, &version) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smVersion);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_smPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(vendor, vendor_UNDEFINED) == 0)
                    vendorId = 0;
                else if (StarRec_PAL_strcmp(vendor, vendor_SIEMENS) == 0)
                    vendorId = 1;
                else if (StarRec_PAL_strcmp(vendor, vendor_NOKIA) == 0)
                    vendorId = 2;
                else if (StarRec_PAL_strcmp(vendor, vendor_MOTOROLA) == 0)
                    vendorId = 3;
                else if (StarRec_PAL_strcmp(vendor, vendor_SONYERICSSON) == 0)
                    vendorId = 4;
                else if (StarRec_PAL_strcmp(vendor, vendor_RIM) == 0)
                    vendorId = 5;
                else if (StarRec_PAL_strcmp(vendor, vendor_SHARP) == 0)
                    vendorId = 6;
                else if (StarRec_PAL_strcmp(vendor, vendor_WAVECOM) == 0)
                    vendorId = 7;
                else if (StarRec_PAL_strcmp(vendor, vendor_PEIKER) == 0)
                    vendorId = 8;
                else if (StarRec_PAL_strcmp(vendor, vendor_APPLE) == 0)
                    vendorId = 9;
                else if (StarRec_PAL_strcmp(vendor, vendor_HB) == 0)
                    vendorId = 10;
                else if (StarRec_PAL_strcmp(vendor, vendor_SAMSUNG) == 0)
                    vendorId = 11;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_smBadVendor);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(model, model_UNDEFINED) == 0)
                    modelId = 0;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_AC75) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_S55) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_S56) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_S65) == 0)
                    modelId = 5;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_S75) == 0)
                    modelId = 6;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_M75) == 0)
                    modelId = 11;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_SK65) == 0)
                    modelId = 7;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_SP65) == 0)
                    modelId = 8;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_CX75) == 0)
                    modelId = 9;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_SL75) == 0)
                    modelId = 10;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_SXG75) == 0)
                    modelId = 12;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_EF81) == 0)
                    modelId = 13;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_EL71) == 0)
                    modelId = 14;
                else if (StarRec_PAL_strcmp(model, model_SIEMENS_S68) == 0)
                    modelId = 15;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_3230) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_3650) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6021) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6230i) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6230) == 0)
                    modelId = 5;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6233) == 0)
                    modelId = 6;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6260) == 0)
                    modelId = 7;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6265i) == 0)
                    modelId = 8;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6310i) == 0)
                    modelId = 9;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6310) == 0)
                    modelId = 10;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6600) == 0)
                    modelId = 11;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6630) == 0)
                    modelId = 12;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6650) == 0)
                    modelId = 13;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6680) == 0)
                    modelId = 14;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6682) == 0)
                    modelId = 15;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6810) == 0)
                    modelId = 16;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6820) == 0)
                    modelId = 17;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_6822) == 0)
                    modelId = 18;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_7600) == 0)
                    modelId = 19;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_7610) == 0)
                    modelId = 20;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_8801) == 0)
                    modelId = 21;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_8910i) == 0)
                    modelId = 22;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_9300) == 0)
                    modelId = 23;
                else if (StarRec_PAL_strcmp(model, model_NOKIA_9500) == 0)
                    modelId = 24;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V600) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V635) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V525M) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_E550) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_E815) == 0)
                    modelId = 5;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_E1000) == 0)
                    modelId = 6;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_E1ROKR) == 0)
                    modelId = 7;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_K1M) == 0)
                    modelId = 8;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_L6) == 0)
                    modelId = 9;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_L7) == 0)
                    modelId = 10;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_U6) == 0)
                    modelId = 11;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_Q) == 0)
                    modelId = 12;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V3) == 0)
                    modelId = 13;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V3C) == 0)
                    modelId = 14;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V3M) == 0)
                    modelId = 15;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V3X) == 0)
                    modelId = 16;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V360) == 0)
                    modelId = 20;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V500) == 0)
                    modelId = 17;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V551) == 0)
                    modelId = 18;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_V557) == 0)
                    modelId = 19;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_M702IS) == 0)
                    modelId = 22;
                else if (StarRec_PAL_strcmp(model, model_MOTOROLA_M702IG) == 0)
                    modelId = 21;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W800) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W900I) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K750I) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K700I) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K510A) == 0)
                    modelId = 5;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_S700I) == 0)
                    modelId = 6;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_T610) == 0)
                    modelId = 7;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_T628) == 0)
                    modelId = 8;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_T630) == 0)
                    modelId = 9;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_Z600) == 0)
                    modelId = 10;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_Z520A) == 0)
                    modelId = 11;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_M600I) == 0)
                    modelId = 12;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W880I) == 0)
                    modelId = 13;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_D750I) == 0)
                    modelId = 14;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_G700) == 0)
                    modelId = 15;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_G900) == 0)
                    modelId = 16;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K510I) == 0)
                    modelId = 17;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K550I) == 0)
                    modelId = 18;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K600I) == 0)
                    modelId = 19;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K610I) == 0)
                    modelId = 20;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K660I) == 0)
                    modelId = 21;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K800I) == 0)
                    modelId = 22;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K810I) == 0)
                    modelId = 23;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_K850I) == 0)
                    modelId = 24;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_P1I) == 0)
                    modelId = 25;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_P990I) == 0)
                    modelId = 26;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_S500I) == 0)
                    modelId = 27;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_T616) == 0)
                    modelId = 28;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_T637) == 0)
                    modelId = 29;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_V640I) == 0)
                    modelId = 30;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W550) == 0)
                    modelId = 31;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W610I) == 0)
                    modelId = 32;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W710I) == 0)
                    modelId = 33;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W810I) == 0)
                    modelId = 34;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W850I) == 0)
                    modelId = 35;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W890I) == 0)
                    modelId = 36;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W910I) == 0)
                    modelId = 37;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W950I) == 0)
                    modelId = 38;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_W960I) == 0)
                    modelId = 39;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_Z610I) == 0)
                    modelId = 40;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_Z710I) == 0)
                    modelId = 41;
                else if (StarRec_PAL_strcmp(model, model_SONYERICSSON_Z800) == 0)
                    modelId = 42;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB8700) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB8100) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB7290) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB7250) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB7130E) == 0)
                    modelId = 5;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB7100) == 0)
                    modelId = 6;
                else if (StarRec_PAL_strcmp(model, model_RIM_BB8800) == 0)
                    modelId = 7;
                else if (StarRec_PAL_strcmp(model, model_RIM_BBx) == 0)
                    modelId = 8;
                else if (StarRec_PAL_strcmp(model, model_SHARP_804SH) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_SHARP_904SH) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_SHARP_905SH) == 0)
                    modelId = 3;
                else if (StarRec_PAL_strcmp(model, model_WAVECOM_MDS) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_PEIKER_PSC) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_PEIKER_SIA) == 0)
                    modelId = 2;
                else if (StarRec_PAL_strcmp(model, model_APPLE_IPHONE) == 0)
                    modelId = 1;
                else if (StarRec_PAL_strcmp(model, model_HB_ECALL) == 0)
                    modelId = 4;
                else if (StarRec_PAL_strcmp(model, model_SAMSUNG_U700) == 0)
                    modelId = 1;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_smBadModel);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(version, version_UNDEFINED) == 0)
                    versionId = 0;
                else if (StarRec_PAL_strcmp(version, version_CLCC) == 0)
                    versionId = 1;
                else if (StarRec_PAL_strcmp(version, version_CCAP) == 0)
                    versionId = 2;
                else if (StarRec_PAL_strcmp(version, version_HFP15) == 0)
                    versionId = 3;
                else if (StarRec_PAL_strcmp(version, version_1_1_3) == 0)
                    versionId = 4;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_smBadVersion);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    p->vendor = vendorId;
                    p->model = modelId;
                    cmd.vendor = vendorId;
                    cmd.model = modelId;
                    cmd.version = versionId;
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_smRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_smExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_smResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
