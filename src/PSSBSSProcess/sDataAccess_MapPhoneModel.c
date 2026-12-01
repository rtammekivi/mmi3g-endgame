/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct DA_PhoneModel {
    int vendor;
    int model;
    int version;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

extern const char msg_vendorName[] __asm__("s_08268dd8");
extern const char msg_modelName[] __asm__("s_08268e18");
extern const char msg_phoneModel[] __asm__("s_08268e58");
extern const char str_vendor_siemens[] __asm__("s_08268e98");
extern const char str_model_siemens_ac45[] __asm__("s_08268eb0");
extern const char str_model_siemens_ac75[] __asm__("s_08268ecc");
extern const char str_model_siemens_s55[] __asm__("s_08268ee8");
extern const char str_model_siemens_s65[] __asm__("s_08268f00");
extern const char str_model_siemens_s75[] __asm__("s_08268f18");
extern const char str_model_siemens_sk65[] __asm__("s_08268f30");
extern const char str_model_siemens_sp65[] __asm__("s_08268f4c");
extern const char str_model_siemens_cx75[] __asm__("s_08268f68");
extern const char str_model_siemens_sl75[] __asm__("s_08268f84");
extern const char str_vendor_nokia[] __asm__("s_08268fa0");
extern const char str_model_nokia_3230[] __asm__("s_08268fb4");
extern const char str_model_nokia_3650[] __asm__("s_08268fcc");
extern const char str_model_nokia_6021[] __asm__("s_08268fe4");
extern const char str_model_nokia_6230i[] __asm__("s_08268ffc");
extern const char str_model_nokia_6230[] __asm__("s_08269014");
extern const char str_model_nokia_6260[] __asm__("s_0826902c");
extern const char str_model_nokia_6310i[] __asm__("s_08269044");
extern const char str_model_nokia_6310[] __asm__("s_0826905c");
extern const char str_model_nokia_6600[] __asm__("s_08269074");
extern const char str_model_nokia_6630[] __asm__("s_0826908c");
extern const char str_model_nokia_6650[] __asm__("s_082690a4");
extern const char str_model_nokia_6680[] __asm__("s_082690bc");
extern const char str_model_nokia_6810[] __asm__("s_082690d4");
extern const char str_model_nokia_6820[] __asm__("s_082690ec");
extern const char str_model_nokia_6822[] __asm__("s_08269104");
extern const char str_model_nokia_7600[] __asm__("s_0826911c");
extern const char str_model_nokia_7610[] __asm__("s_08269134");
extern const char str_model_nokia_8910i[] __asm__("s_0826914c");
extern const char str_model_nokia_9300[] __asm__("s_08269164");
extern const char str_model_nokia_9500[] __asm__("s_0826917c");
extern const char str_vendor_motorola[] __asm__("s_08269194");
extern const char str_model_motorola_v600[] __asm__("s_082691ac");
extern const char str_model_motorola_v635[] __asm__("s_082691c8");
extern const char str_model_motorola_v525m[] __asm__("s_082691e4");
extern const char str_model_motorola_e550[] __asm__("s_08269200");
extern const char str_model_motorola_e1000[] __asm__("s_0826921c");
extern const char str_model_motorola_e1rokr[] __asm__("s_08269238");
extern const char str_model_motorola_l6[] __asm__("s_08269254");
extern const char str_model_motorola_v3[] __asm__("s_0826926c");
extern const char str_model_motorola_v3c[] __asm__("s_08269284");
extern const char str_model_motorola_v3x[] __asm__("s_082692a0");
extern const char str_model_motorola_v500[] __asm__("s_082692bc");
extern const char str_vendor_sonyericsson[] __asm__("s_082692d8");
extern const char str_model_sonyericsson_w800[] __asm__("s_082692f4");
extern const char str_model_sonyericsson_w900i[] __asm__("s_08269314");
extern const char str_model_sonyericsson_k750i[] __asm__("s_08269334");
extern const char str_model_sonyericsson_k700i[] __asm__("s_08269354");
extern const char str_model_sonyericsson_k510a[] __asm__("s_08269374");
extern const char str_model_sonyericsson_s700i[] __asm__("s_08269394");
extern const char str_model_sonyericsson_t610[] __asm__("s_082693b4");
extern const char str_model_sonyericsson_t628[] __asm__("s_082693d4");
extern const char str_model_sonyericsson_t630[] __asm__("s_082693f4");
extern const char str_model_sonyericsson_z600[] __asm__("s_08269414");
extern const char str_model_sonyericsson_z520a[] __asm__("s_08269434");
extern const char str_model_sonyericsson_m600i[] __asm__("s_08269454");
extern const char str_model_sonyericsson_w880i[] __asm__("s_08269474");
extern const char str_vendor_rim[] __asm__("s_08269494");
extern const char str_model_rim_bb8700[] __asm__("s_082694a8");
extern const char str_model_rim_bb8100[] __asm__("s_082694c0");
extern const char str_model_rim_bb7290[] __asm__("s_082694d8");
extern const char str_model_rim_bb7250[] __asm__("s_082694f0");
extern const char str_model_rim_bb7130e[] __asm__("s_08269508");
extern const char str_model_rim_bb7100[] __asm__("s_08269520");
extern const char str_model_rim_bb8800[] __asm__("s_08269538");
extern const char str_model_rim_bbx[] __asm__("s_08269550");
extern const char str_vendor_samsung[] __asm__("s_08269564");
extern const char str_model_samsung_u700[] __asm__("s_0826957c");
extern const char str_vendor_sagem[] __asm__("s_08269598");
extern const char str_vendor_sharp[] __asm__("s_082695ac");
extern const char str_vendor_wavecom[] __asm__("s_082695c0");
extern const char str_vendor_apple[] __asm__("s_082695d8");
extern const char str_vendor_ecallboard[] __asm__("s_082695ec");
extern const char str_vendor_telit[] __asm__("s_08269604");
extern const char str_vendor_peiker[] __asm__("s_08269618");
extern const char str_model_peiker_psc[] __asm__("s_0826962c");
extern const char str_model_peiker_sia[] __asm__("s_08269644");

int sDataAccess_MapPhoneModel(struct DataAccess *m, const char *vendor, const char *model, int version,
                              struct DA_PhoneModel *pm) __asm__("FUN_0806561c");

int sDataAccess_MapPhoneModel(struct DataAccess *m, const char *vendor, const char *model, int version,
                              struct DA_PhoneModel *pm)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (m->owner == 0)
        ;
    else if (vendor == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_vendorName);
    } else if (model == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_modelName);
    } else if (pm == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_phoneModel);
    } else {
        if (StarRec_PAL_strcmp(str_vendor_siemens, vendor) == 0) {
            pm->vendor = 1;
            if (StarRec_PAL_strcmp(str_model_siemens_ac45, model) == 0)
                pm->model = 1;
            else if (StarRec_PAL_strcmp(str_model_siemens_ac75, model) == 0)
                pm->model = 2;
            else if (StarRec_PAL_strcmp(str_model_siemens_s55, model) == 0)
                pm->model = 3;
            else if (StarRec_PAL_strcmp(str_model_siemens_s65, model) == 0)
                pm->model = 5;
            else if (StarRec_PAL_strcmp(str_model_siemens_s75, model) == 0)
                pm->model = 6;
            else if (StarRec_PAL_strcmp(str_model_siemens_sk65, model) == 0)
                pm->model = 7;
            else if (StarRec_PAL_strcmp(str_model_siemens_sp65, model) == 0)
                pm->model = 8;
            else if (StarRec_PAL_strcmp(str_model_siemens_cx75, model) == 0)
                pm->model = 9;
            else if (StarRec_PAL_strcmp(str_model_siemens_sl75, model) == 0)
                pm->model = 10;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_nokia, vendor) == 0) {
            pm->vendor = 2;
            if (StarRec_PAL_strcmp(str_model_nokia_3230, model) == 0)
                pm->model = 1;
            else if (StarRec_PAL_strcmp(str_model_nokia_3650, model) == 0)
                pm->model = 2;
            else if (StarRec_PAL_strcmp(str_model_nokia_6021, model) == 0)
                pm->model = 3;
            else if (StarRec_PAL_strcmp(str_model_nokia_6230i, model) == 0)
                pm->model = 4;
            else if (StarRec_PAL_strcmp(str_model_nokia_6230, model) == 0)
                pm->model = 5;
            else if (StarRec_PAL_strcmp(str_model_nokia_6260, model) == 0)
                pm->model = 7;
            else if (StarRec_PAL_strcmp(str_model_nokia_6310i, model) == 0)
                pm->model = 9;
            else if (StarRec_PAL_strcmp(str_model_nokia_6310, model) == 0)
                pm->model = 10;
            else if (StarRec_PAL_strcmp(str_model_nokia_6600, model) == 0)
                pm->model = 11;
            else if (StarRec_PAL_strcmp(str_model_nokia_6630, model) == 0)
                pm->model = 12;
            else if (StarRec_PAL_strcmp(str_model_nokia_6650, model) == 0)
                pm->model = 13;
            else if (StarRec_PAL_strcmp(str_model_nokia_6680, model) == 0)
                pm->model = 14;
            else if (StarRec_PAL_strcmp(str_model_nokia_6810, model) == 0)
                pm->model = 16;
            else if (StarRec_PAL_strcmp(str_model_nokia_6820, model) == 0)
                pm->model = 17;
            else if (StarRec_PAL_strcmp(str_model_nokia_6822, model) == 0)
                pm->model = 18;
            else if (StarRec_PAL_strcmp(str_model_nokia_7600, model) == 0)
                pm->model = 19;
            else if (StarRec_PAL_strcmp(str_model_nokia_7610, model) == 0)
                pm->model = 20;
            else if (StarRec_PAL_strcmp(str_model_nokia_8910i, model) == 0)
                pm->model = 22;
            else if (StarRec_PAL_strcmp(str_model_nokia_9300, model) == 0)
                pm->model = 23;
            else if (StarRec_PAL_strcmp(str_model_nokia_9500, model) == 0)
                pm->model = 24;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_motorola, vendor) == 0) {
            pm->vendor = 3;
            if (StarRec_PAL_strcmp(str_model_motorola_v600, model) == 0)
                pm->model = 1;
            else if (StarRec_PAL_strcmp(str_model_motorola_v635, model) == 0)
                pm->model = 2;
            else if (StarRec_PAL_strcmp(str_model_motorola_v525m, model) == 0)
                pm->model = 3;
            else if (StarRec_PAL_strcmp(str_model_motorola_e550, model) == 0)
                pm->model = 4;
            else if (StarRec_PAL_strcmp(str_model_motorola_e1000, model) == 0)
                pm->model = 6;
            else if (StarRec_PAL_strcmp(str_model_motorola_e1rokr, model) == 0)
                pm->model = 7;
            else if (StarRec_PAL_strcmp(str_model_motorola_l6, model) == 0)
                pm->model = 9;
            else if (StarRec_PAL_strcmp(str_model_motorola_v3, model) == 0)
                pm->model = 13;
            else if (StarRec_PAL_strcmp(str_model_motorola_v3c, model) == 0)
                pm->model = 14;
            else if (StarRec_PAL_strcmp(str_model_motorola_v3x, model) == 0)
                pm->model = 16;
            else if (StarRec_PAL_strcmp(str_model_motorola_v500, model) == 0)
                pm->model = 17;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_sonyericsson, vendor) == 0) {
            pm->vendor = 4;
            if (StarRec_PAL_strcmp(str_model_sonyericsson_w800, model) == 0)
                pm->model = 13;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_w900i, model) == 0)
                pm->model = 2;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_k750i, model) == 0)
                pm->model = 3;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_k700i, model) == 0)
                pm->model = 4;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_k510a, model) == 0)
                pm->model = 5;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_s700i, model) == 0)
                pm->model = 6;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_t610, model) == 0)
                pm->model = 7;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_t628, model) == 0)
                pm->model = 8;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_t630, model) == 0)
                pm->model = 9;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_z600, model) == 0)
                pm->model = 10;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_z520a, model) == 0)
                pm->model = 11;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_m600i, model) == 0)
                pm->model = 12;
            else if (StarRec_PAL_strcmp(str_model_sonyericsson_w880i, model) == 0)
                pm->model = 13;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_rim, vendor) == 0) {
            pm->vendor = 5;
            if (StarRec_PAL_strcmp(str_model_rim_bb8700, model) == 0)
                pm->model = 1;
            else if (StarRec_PAL_strcmp(str_model_rim_bb8100, model) == 0)
                pm->model = 2;
            else if (StarRec_PAL_strcmp(str_model_rim_bb7290, model) == 0)
                pm->model = 3;
            else if (StarRec_PAL_strcmp(str_model_rim_bb7250, model) == 0)
                pm->model = 4;
            else if (StarRec_PAL_strcmp(str_model_rim_bb7130e, model) == 0)
                pm->model = 5;
            else if (StarRec_PAL_strcmp(str_model_rim_bb7100, model) == 0)
                pm->model = 6;
            else if (StarRec_PAL_strcmp(str_model_rim_bb8800, model) == 0)
                pm->model = 7;
            else if (StarRec_PAL_strcmp(str_model_rim_bbx, model) == 0)
                pm->model = 8;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_samsung, vendor) == 0) {
            pm->vendor = 11;
            if (StarRec_PAL_strcmp(str_model_samsung_u700, model) == 0)
                pm->model = 1;
            else
                pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_sagem, vendor) == 0) {
            pm->vendor = 0;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_sharp, vendor) == 0) {
            pm->vendor = 6;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_wavecom, vendor) == 0) {
            pm->vendor = 7;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_apple, vendor) == 0) {
            pm->vendor = 9;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_ecallboard, vendor) == 0) {
            pm->vendor = 0;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_telit, vendor) == 0) {
            pm->vendor = 0;
            pm->model = 0;
            pm->version = version;
        } else if (StarRec_PAL_strcmp(str_vendor_peiker, vendor) == 0) {
            pm->vendor = 8;
            if (StarRec_PAL_strcmp(str_model_peiker_psc, model) == 0)
                pm->model = 1;
            else if (StarRec_PAL_strcmp(str_model_peiker_sia, model) == 0)
                pm->model = 2;
            else
                pm->model = 0;
            pm->version = version;
        } else {
            pm->vendor = 0;
            pm->model = 0;
            pm->version = 0;
        }
    }
    return ret;
}
