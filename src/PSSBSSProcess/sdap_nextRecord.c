/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

struct sdap_iter {
    int count;
    struct bt_service *svc;
    int idx;
};

struct sdap_record {
    const unsigned char *rec;
    short len;
};

extern struct sdap_iter sdap_iter __asm__("d_083b9794");
extern struct sdap_record sdap_record __asm__("d_083b8cc8");
extern const unsigned char sdap_recEnd[] __asm__("d_083864e8");
extern const unsigned char sdap_rec_a2dpSrc[] __asm__("d_0838660c");
extern const unsigned char sdap_rec_a2dpSink[] __asm__("d_083865f8");
extern const unsigned char sdap_rec_avrcp[] __asm__("d_083864cc");
extern const unsigned char sdap_rec_bths[] __asm__("d_083865d8");
extern const unsigned char sdap_rec_fbusRfcomm[] __asm__("d_083865b8");
extern const unsigned char sdap_rec_fbusL2cap[] __asm__("d_08386598");
extern const unsigned char sdap_rec_hfpgw[] __asm__("d_08386588");
extern const unsigned char sdap_rec_hsp[] __asm__("d_08386578");
extern const unsigned char sdap_rec_irmc[] __asm__("d_08386568");
extern const unsigned char sdap_rec_opp[] __asm__("d_08386550");
extern const unsigned char sdap_rec_sdap[] __asm__("d_08386540");
extern const unsigned char sdap_rec_simap[] __asm__("d_08386530");
extern const unsigned char sdap_rec_sppcrd[] __asm__("d_08386520");
extern const unsigned char sdap_rec_sppdun[] __asm__("d_08386510");

struct sdap_record *sdap_nextRecord(void) __asm__("FUN_081df21c");

struct sdap_record *sdap_nextRecord(void)
{
    sdap_record.rec = 0;
    sdap_record.len = 0;
    for (; sdap_iter.idx < sdap_iter.count && sdap_record.rec == 0; sdap_iter.idx++) {
        if (sdap_iter.svc[sdap_iter.idx].value != 1)
            continue;
        if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "A2DP_SOURCE") == 0) {
            sdap_record.rec = sdap_rec_a2dpSrc;
            sdap_record.len = 18;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "A2DP_SINK") == 0) {
            sdap_record.rec = sdap_rec_a2dpSink;
            sdap_record.len = 18;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "AVRCP_CONTROLLER") == 0) {
            sdap_record.rec = sdap_rec_avrcp;
            sdap_record.len = 18;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "AVRCP_TARGET") == 0) {
            sdap_record.rec = sdap_rec_avrcp;
            sdap_record.len = 18;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "BTHS") == 0) {
            sdap_record.rec = sdap_rec_bths;
            sdap_record.len = 29;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "FBUS_RFCOMM") == 0) {
            sdap_record.rec = sdap_rec_fbusRfcomm;
            sdap_record.len = 29;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "FBUS_L2CAP") == 0) {
            sdap_record.rec = sdap_rec_fbusL2cap;
            sdap_record.len = 29;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "HFPGW") == 0) {
            sdap_record.rec = sdap_rec_hfpgw;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "HSP") == 0) {
            sdap_record.rec = sdap_rec_hsp;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "IrMC") == 0) {
            sdap_record.rec = sdap_rec_irmc;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "OPP") == 0) {
            sdap_record.rec = sdap_rec_opp;
            sdap_record.len = 21;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "SDAP") == 0) {
            sdap_record.rec = sdap_rec_sdap;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "SIMAP") == 0) {
            sdap_record.rec = sdap_rec_simap;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "SPPCRD") == 0) {
            sdap_record.rec = sdap_rec_sppcrd;
            sdap_record.len = 15;
        } else if (StarRec_PAL_strcmp(sdap_iter.svc[sdap_iter.idx].name, "SPPDUN") == 0) {
            sdap_record.rec = sdap_rec_sppdun;
            sdap_record.len = 15;
        }
    }
    if (sdap_record.rec == 0 && sdap_iter.idx == sdap_iter.count) {
        sdap_record.rec = sdap_recEnd;
        sdap_record.len = 38;
        sdap_iter.idx++;
    }
    return &sdap_record;
}
