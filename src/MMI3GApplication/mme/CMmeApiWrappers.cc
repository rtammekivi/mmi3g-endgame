/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __get_errno_ptr=0x0804acc0 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const char msgNotConnected[] __asm__("s_0994377c");
extern const char strNull[] __asm__("s_09943ff0");
extern const char fmtMetaStr[] __asm__("s_09943ff8");
extern const char fmtMetaDate[] __asm__("s_09944008");
extern const char lblReleaseDate[] __asm__("s_09944030");
extern const char fmtMetaInt[] __asm__("s_09944040");
extern const char lblTrackNum[] __asm__("s_09944050");
extern const char lblDiscNum[] __asm__("s_09944060");
extern const char fmtSyncElem[] __asm__("s_0994462c");
extern "C" int *__get_errno_ptr() __attribute__((const));
const char *copyModeName(int mode) __asm__("FUN_08f95d98");
const char *trkModeName(int mode) __asm__("FUN_08f95d3c");
const char *metaFieldName(int i) __asm__("FUN_08f95dd8");
const char *boolName(int v) __asm__("FUN_08f95a00") __attribute__((pure));
static inline int toFlag(int t) { int r; if (t) r = 1; else r = 0; return r; }

struct mme_hdl_t;
struct mme_output_attr_t;
struct mme_explore_info_t { int m_0; int idx; const char *name; };
struct mme_metadata_fields_t { const char *str[16]; unsigned short year; unsigned char month; unsigned char day; unsigned short track; unsigned short disc; };
struct mme_copy_info_t { unsigned long long destMsId; const char *destFolder; const char *destFileName; unsigned long long encid; };
struct mme_sync_status_t { unsigned long long msid; unsigned short done; unsigned short current; unsigned short todo; unsigned short pad; int opid; int pad2; };
struct CMmeApiEvents { void *getSigEvent() __asm__("FUN_08f9ce98"); int m_0[7]; };

extern const CHBTraceInfo trace_09d7760c __asm__("d_09d7760c");
extern const CHBTraceInfo trace_09d77618 __asm__("d_09d77618");
extern const CHBTraceInfo trace_09d77624 __asm__("d_09d77624");
extern const CHBTraceInfo trace_09d77630 __asm__("d_09d77630");
extern const CHBTraceInfo trace_09d7763c __asm__("d_09d7763c");
extern const CHBTraceInfo trace_09d77654 __asm__("d_09d77654");
extern const CHBTraceInfo trace_09d77660 __asm__("d_09d77660");
extern const CHBTraceInfo trace_09d7766c __asm__("d_09d7766c");
extern const CHBTraceInfo trace_09d77678 __asm__("d_09d77678");
extern const CHBTraceInfo trace_09d77684 __asm__("d_09d77684");
extern const CHBTraceInfo trace_09d77690 __asm__("d_09d77690");
extern const CHBTraceInfo trace_09d7769c __asm__("d_09d7769c");
extern const CHBTraceInfo trace_09d776a8 __asm__("d_09d776a8");
extern const CHBTraceInfo trace_09d776b4 __asm__("d_09d776b4");

extern const char name_08f96d7c[] __asm__("s_09943f74"), ok_08f96d7c[] __asm__("s_09943f88"), fail_08f96d7c[] __asm__("s_09943fb8");
extern const char name_08f976b0[] __asm__("s_099444c8"), ok_08f976b0[] __asm__("s_099444dc"), fail_08f976b0[] __asm__("s_09944554");
extern const char name_08f97824[] __asm__("s_099445d8"), ok_08f97824[] __asm__("s_099445ec"), fail_08f97824[] __asm__("s_09944674");
extern const char name_08f97970[] __asm__("s_099446ac"), ok_08f97970[] __asm__("s_099446bc"), fail_08f97970[] __asm__("s_099446fc");
extern const char name_08f98d80[] __asm__("s_09945168"), ok_08f98d80[] __asm__("s_09945180"), fail_08f98d80[] __asm__("s_099451bc");
extern const char name_08f98e78[] __asm__("s_099451f8"), ok_08f98e78[] __asm__("s_09945210"), fail_08f98e78[] __asm__("s_09945248");
extern const char name_08f9c26c[] __asm__("s_09946e28"), ok_08f9c26c[] __asm__("s_09946e40"), fail_08f9c26c[] __asm__("s_09946e78");
extern const char name_08f96124[] __asm__("s_09943840"), ok_08f96124[] __asm__("s_09943858"), fail_08f96124[] __asm__("s_09943890");
extern const char name_08f96224[] __asm__("s_099438d4"), ok_08f96224[] __asm__("s_099438ec"), fail_08f96224[] __asm__("s_09943920");
extern const char name_08f96340[] __asm__("s_09943960"), ok_08f96340[] __asm__("s_09943970"), fail_08f96340[] __asm__("s_099439a4");
extern const char name_08f9642c[] __asm__("s_099439d8"), ok_08f9642c[] __asm__("s_099439e8"), fail_08f9642c[] __asm__("s_09943a10");
extern const char name_08f96624[] __asm__("s_09943ad8"), ok_08f96624[] __asm__("s_09943af4"), fail_08f96624[] __asm__("s_09943b2c");
extern const char name_08f9672c[] __asm__("s_09943b6c"), ok_08f9672c[] __asm__("s_09943b84"), fail_08f9672c[] __asm__("s_09943bbc");
extern const char name_08f96834[] __asm__("s_09943c00"), ok_08f96834[] __asm__("s_09943c18"), fail_08f96834[] __asm__("s_09943c4c");
extern const char name_08f9693c[] __asm__("s_09943c8c"), ok_08f9693c[] __asm__("s_09943ca4"), fail_08f9693c[] __asm__("s_09943cd8");
extern const char name_08f96a3c[] __asm__("s_09943db8"), ok_08f96a3c[] __asm__("s_09943dcc"), fail_08f96a3c[] __asm__("s_09943dfc");
extern const char name_08f96b3c[] __asm__("s_09943e38"), ok_08f96b3c[] __asm__("s_09943e54"), fail_08f96b3c[] __asm__("s_09943e90");
extern const char name_08f96c50[] __asm__("s_09943ed8"), ok_08f96c50[] __asm__("s_09943eec"), fail_08f96c50[] __asm__("s_09943f34");
extern const char name_08f96f1c[] __asm__("s_0994406c"), ok_08f96f1c[] __asm__("s_09944088"), fail_08f96f1c[] __asm__("s_099440bc");
extern const char name_08f9701c[] __asm__("s_099440fc"), ok_08f9701c[] __asm__("s_09944118"), fail_08f9701c[] __asm__("s_0994414c");
extern const char name_08f9711c[] __asm__("s_0994418c"), ok_08f9711c[] __asm__("s_099441a8"), fail_08f9711c[] __asm__("s_099441dc");
extern const char name_08f97204[] __asm__("s_0994421c"), ok_08f97204[] __asm__("s_09944234"), fail_08f97204[] __asm__("s_09944264");
extern const char name_08f972e4[] __asm__("s_099442a0"), ok_08f972e4[] __asm__("s_099442b8"), fail_08f972e4[] __asm__("s_099442e8");
extern const char name_08f973c4[] __asm__("s_09944324"), ok_08f973c4[] __asm__("s_0994433c"), fail_08f973c4[] __asm__("s_09944374");
extern const char name_08f974d0[] __asm__("s_099443b4"), ok_08f974d0[] __asm__("s_099443cc"), fail_08f974d0[] __asm__("s_09944400");
extern const char name_08f975c0[] __asm__("s_09944440"), ok_08f975c0[] __asm__("s_09944458"), fail_08f975c0[] __asm__("s_0994448c");
extern const char name_08f97af0[] __asm__("s_0994473c"), ok_08f97af0[] __asm__("s_0994474c"), fail_08f97af0[] __asm__("s_09944780");
extern const char name_08f97be0[] __asm__("s_099447b8"), ok_08f97be0[] __asm__("s_099447cc"), fail_08f97be0[] __asm__("s_09944810");
extern const char name_08f97d10[] __asm__("s_09944854"), ok_08f97d10[] __asm__("s_0994486c"), fail_08f97d10[] __asm__("s_099448a0");
extern const char name_08f97e10[] __asm__("s_0994473c"), ok_08f97e10[] __asm__("s_099448e0"), fail_08f97e10[] __asm__("s_0994490c");
extern const char name_08f98030[] __asm__("s_099449e0"), ok_08f98030[] __asm__("s_099449f8"), fail_08f98030[] __asm__("s_09944a34");
extern const char name_08f98270[] __asm__("s_09944b20"), ok_08f98270[] __asm__("s_09944b44"), fail_08f98270[] __asm__("s_09944b80");
extern const char name_08f98360[] __asm__("s_09944bc8"), ok_08f98360[] __asm__("s_09944be4"), fail_08f98360[] __asm__("s_09944c18");
extern const char name_08f98450[] __asm__("s_09944c54"), ok_08f98450[] __asm__("s_09944c70"), fail_08f98450[] __asm__("s_09944ca8");
extern const char name_08f98724[] __asm__("s_09944df8"), ok_08f98724[] __asm__("s_09944e10"), fail_08f98724[] __asm__("s_09944e48");
extern const char name_08f98938[] __asm__("s_09944f24"), ok_08f98938[] __asm__("s_09944f38"), fail_08f98938[] __asm__("s_09944f6c");
extern const char name_08f98b4c[] __asm__("s_09945040"), ok_08f98b4c[] __asm__("s_09945054"), fail_08f98b4c[] __asm__("s_09945088");
extern const char name_08f98f88[] __asm__("s_09945288"), ok_08f98f88[] __asm__("s_099452a4"), fail_08f98f88[] __asm__("s_099452d8");
extern const char name_08f99158[] __asm__("s_0994538c"), ok_08f99158[] __asm__("s_099453ac"), fail_08f99158[] __asm__("s_099453f4");
extern const char name_08f99284[] __asm__("s_09945448"), ok_08f99284[] __asm__("s_0994545c"), fail_08f99284[] __asm__("s_09945494");
extern const char name_08f993c0[] __asm__("s_099454d8"), ok_08f993c0[] __asm__("s_099454f0"), fail_08f993c0[] __asm__("s_09945534");
extern const char name_08f994c8[] __asm__("s_09945574"), ok_08f994c8[] __asm__("s_09945590"), fail_08f994c8[] __asm__("s_099455d4");
extern const char name_08f995e8[] __asm__("s_09945624"), ok_08f995e8[] __asm__("s_0994563c"), fail_08f995e8[] __asm__("s_09945678");
extern const char name_08f996ec[] __asm__("s_099456b8"), ok_08f996ec[] __asm__("s_099456cc"), fail_08f996ec[] __asm__("s_099456fc");
extern const char name_08f997dc[] __asm__("s_09945734"), ok_08f997dc[] __asm__("s_0994574c"), fail_08f997dc[] __asm__("s_0994578c");
extern const char name_08f99900[] __asm__("s_099457cc"), ok_08f99900[] __asm__("s_099457e0"), fail_08f99900[] __asm__("s_09945814");
extern const char name_08f999f4[] __asm__("s_0994584c"), ok_08f999f4[] __asm__("s_0994585c"), fail_08f999f4[] __asm__("s_09945890");
extern const char name_08f99ae8[] __asm__("s_099458c4"), ok_08f99ae8[] __asm__("s_099458dc"), fail_08f99ae8[] __asm__("s_09945918");
extern const char name_08f99bf8[] __asm__("s_09945954"), ok_08f99bf8[] __asm__("s_09945968"), fail_08f99bf8[] __asm__("s_09945998");
extern const char name_08f99cf8[] __asm__("s_099459d0"), ok_08f99cf8[] __asm__("s_099459ec"), fail_08f99cf8[] __asm__("s_09945a2c");
extern const char name_08f99dec[] __asm__("s_09945a6c"), ok_08f99dec[] __asm__("s_09945a7c"), fail_08f99dec[] __asm__("s_09945aa4");
extern const char name_08f99ecc[] __asm__("s_09945ad8"), ok_08f99ecc[] __asm__("s_09945aec"), fail_08f99ecc[] __asm__("s_09945b20");
extern const char name_08f99fe0[] __asm__("s_09945b5c"), ok_08f99fe0[] __asm__("s_09945b70"), fail_08f99fe0[] __asm__("s_09945ba0");
extern const char name_08f9a0e0[] __asm__("s_09945bdc"), ok_08f9a0e0[] __asm__("s_09945bf0"), fail_08f9a0e0[] __asm__("s_09945c28");
extern const char name_08f9a1f8[] __asm__("s_09945c6c"), ok_08f9a1f8[] __asm__("s_09945c80"), fail_08f9a1f8[] __asm__("s_09945cc0");
extern const char name_08f9a308[] __asm__("s_09945d7c"), ok_08f9a308[] __asm__("s_09945d90"), fail_08f9a308[] __asm__("s_09945dbc");
extern const char name_08f9acc0[] __asm__("s_09946334"), ok_08f9acc0[] __asm__("s_09946348"), fail_08f9acc0[] __asm__("s_09946374");
extern const char name_08f9ada8[] __asm__("s_099463ac"), ok_08f9ada8[] __asm__("s_099463bc"), fail_08f9ada8[] __asm__("s_099463e4");
extern const char name_08f9ae90[] __asm__("s_09946418"), ok_08f9ae90[] __asm__("s_09946424"), fail_08f9ae90[] __asm__("s_0994644c");
extern const char name_08f9af80[] __asm__("s_0994647c"), ok_08f9af80[] __asm__("s_0994648c"), fail_08f9af80[] __asm__("s_099464b8");
extern const char name_08f9b238[] __asm__("s_099465a4"), ok_08f9b238[] __asm__("s_099465b8"), fail_08f9b238[] __asm__("s_099465e8");
extern const char name_08f9b408[] __asm__("s_0994667c"), ok_08f9b408[] __asm__("s_0994668c"), fail_08f9b408[] __asm__("s_099466bc");
extern const char name_08f9b51c[] __asm__("s_099466f8"), ok_08f9b51c[] __asm__("s_09946704"), fail_08f9b51c[] __asm__("s_0994672c");
extern const char name_08f9b610[] __asm__("s_09946760"), ok_08f9b610[] __asm__("s_0994676c"), fail_08f9b610[] __asm__("s_09946794");
extern const char name_08f9b824[] __asm__("s_09946858"), ok_08f9b824[] __asm__("s_09946874"), fail_08f9b824[] __asm__("s_099468a8");
extern const char name_08f9b904[] __asm__("s_099468e8"), ok_08f9b904[] __asm__("s_09946904"), fail_08f9b904[] __asm__("s_09946938");
extern const char name_08f9b9e4[] __asm__("s_09946978"), ok_08f9b9e4[] __asm__("s_09946994"), fail_08f9b9e4[] __asm__("s_099469c8");
extern const char name_08f9bac4[] __asm__("s_09946a08"), ok_08f9bac4[] __asm__("s_09946a24"), fail_08f9bac4[] __asm__("s_09946a58");
extern const char name_08f9bba4[] __asm__("s_09946a98"), ok_08f9bba4[] __asm__("s_09946aac"), fail_08f9bba4[] __asm__("s_09946adc");
extern const char name_08f9bca4[] __asm__("s_09946b14"), ok_08f9bca4[] __asm__("s_09946b28"), fail_08f9bca4[] __asm__("s_09946b58");
extern const char name_08f9bda4[] __asm__("s_09946b94"), ok_08f9bda4[] __asm__("s_09946ba8"), fail_08f9bda4[] __asm__("s_09946bec");
extern const char name_08f9becc[] __asm__("s_09946c28"), ok_08f9becc[] __asm__("s_09946c34"), fail_08f9becc[] __asm__("s_09946c64");
extern const char name_08f9bfc0[] __asm__("s_09946c94"), ok_08f9bfc0[] __asm__("s_09946cb4"), fail_08f9bfc0[] __asm__("s_09946cec");
extern const char name_08f9c0ac[] __asm__("s_09946d30"), ok_08f9c0ac[] __asm__("s_09946d4c"), fail_08f9c0ac[] __asm__("s_09946d80");
extern const char name_08f9c18c[] __asm__("s_09946dc0"), ok_08f9c18c[] __asm__("s_09946dd0"), fail_08f9c18c[] __asm__("s_09946df8");
extern const char name_08f97f10[] __asm__("s_09944944"), ok_08f97f10[] __asm__("s_0994495c"), fail_08f97f10[] __asm__("s_09944998");

int mme_08f96d7c(mme_hdl_t *, unsigned long long, mme_metadata_fields_t *, unsigned long long) __asm__("FUN_093c1d20");
int mme_08f976b0(mme_hdl_t *, mme_copy_info_t *, const char *, int) __asm__("FUN_093c0c80");
int mme_08f97824(mme_hdl_t *, mme_sync_status_t *, int) __asm__("FUN_093c1700");
int mme_08f97970(mme_hdl_t *, unsigned long long, const char *, unsigned long long) __asm__("FUN_093bf3e0");
int mme_08f98d80(mme_hdl_t *, char *) __asm__("FUN_093bee80");
int mme_08f98e78(mme_hdl_t *, const char *) __asm__("FUN_093bede0");
int mme_08f9c26c(mme_hdl_t *, int, void *) __asm__("FUN_093c1900");
int mme_08f96124(mme_hdl_t *, int, int) __asm__("FUN_093c0040");
int mme_08f96224(mme_hdl_t *, const char *, unsigned) __asm__("FUN_093bf1a0");
int mme_08f96340(mme_hdl_t *, char *) __asm__("FUN_093bed60");
int mme_08f9642c(mme_hdl_t *, const char *) __asm__("FUN_093becc0");
int mme_08f96624(mme_hdl_t *, unsigned long long, mme_output_attr_t *) __asm__("FUN_093be780");
int mme_08f9672c(mme_hdl_t *, int, int, unsigned long long) __asm__("FUN_093be940");
int mme_08f96834(mme_hdl_t *, int, int, unsigned long long) __asm__("FUN_093be8c0");
int mme_08f9693c(mme_hdl_t *, unsigned long long) __asm__("FUN_093c0a80");
int mme_08f96a3c(mme_hdl_t *, unsigned long long) __asm__("FUN_093c1ac0");
int mme_08f96b3c(mme_hdl_t *, unsigned long long, const char *) __asm__("FUN_093c1a40");
int mme_08f96c50(mme_hdl_t *, unsigned long long, const char *, unsigned long long *) __asm__("FUN_093c19a0");
int mme_08f96f1c(mme_hdl_t *, int *) __asm__("FUN_093c03e0");
int mme_08f9701c(mme_hdl_t *, int) __asm__("FUN_093c0360");
int mme_08f9711c(mme_hdl_t *, void *) __asm__("FUN_093c02a0");
int mme_08f97204(mme_hdl_t *) __asm__("FUN_093c0220");
int mme_08f972e4(mme_hdl_t *) __asm__("FUN_093c0ec0");
int mme_08f973c4(mme_hdl_t *, const char *, int) __asm__("FUN_093c0e00");
int mme_08f974d0(mme_hdl_t *, int) __asm__("FUN_093c0f80");
int mme_08f975c0(mme_hdl_t *, int) __asm__("FUN_093c0f00");
int mme_08f97af0(mme_hdl_t *, int) __asm__("FUN_093bf540");
int mme_08f97be0(mme_hdl_t *, unsigned long long, const char *, int) __asm__("FUN_093bf280");
int mme_08f97d10(mme_hdl_t *, unsigned long long) __asm__("FUN_093c0c00");
int mme_08f97e10(mme_hdl_t *, unsigned long long) __asm__("FUN_093bf020");
int mme_08f98030(mme_hdl_t *, unsigned long long, unsigned long long) __asm__("FUN_093c1f80");
int mme_08f98270(mme_hdl_t *, int, int, int) __asm__("FUN_093c26a0");
int mme_08f98360(mme_hdl_t *, int, const void *, int) __asm__("FUN_093c2600");
int mme_08f98450(mme_hdl_t *, int, int) __asm__("FUN_093c2640");
int mme_08f98724(mme_hdl_t *, unsigned long long, int) __asm__("FUN_093c15e0");
int mme_08f98938(mme_hdl_t *, unsigned long long, int) __asm__("FUN_093c14c0");
int mme_08f98b4c(mme_hdl_t *, unsigned long long, int) __asm__("FUN_093c13a0");
int mme_08f98f88(mme_hdl_t *, void *) __asm__("FUN_093c11c0");
void * mme_08f99158(mme_hdl_t *, int, int, int, const char *, int) __asm__("FUN_093c21a0");
void * mme_08f99284(mme_hdl_t *, unsigned long long, const char *, const char *, int) __asm__("FUN_093c2300");
mme_explore_info_t * mme_08f993c0(void *, int) __asm__("FUN_093be320");
int mme_08f994c8(void *, int, int, const char *, int) __asm__("FUN_093be180");
int mme_08f995e8(void *, int) __asm__("FUN_093be0c0");
int mme_08f996ec(void *) __asm__("FUN_093be020");
void * mme_08f997dc(mme_hdl_t *, unsigned long long, const char *, int) __asm__("FUN_093bdee0");
int mme_08f99900(mme_hdl_t *, unsigned long long *) __asm__("FUN_093bdae0");
int mme_08f999f4(mme_hdl_t *, unsigned long long *) __asm__("FUN_093bdc20");
int mme_08f99ae8(mme_hdl_t *, const char *, unsigned long long *) __asm__("FUN_093bdd80");
int mme_08f99bf8(mme_hdl_t *, unsigned long long) __asm__("FUN_093bdce0");
int mme_08f99cf8(mme_hdl_t *, unsigned long long *) __asm__("FUN_093bda00");
int mme_08f99dec(mme_hdl_t *) __asm__("FUN_093bd940");
int mme_08f99ecc(mme_hdl_t *, const char *, unsigned long long) __asm__("FUN_093bd840");
int mme_08f99fe0(mme_hdl_t *, unsigned long long) __asm__("FUN_093c1ca0");
int mme_08f9a0e0(mme_hdl_t *, unsigned long long, unsigned long long) __asm__("FUN_093c1c00");
int mme_08f9a1f8(mme_hdl_t *, const char *, unsigned long long *) __asm__("FUN_093c1b20");
int mme_08f9a308(mme_hdl_t *, int) __asm__("FUN_093c07e0");
int mme_08f9acc0(mme_hdl_t *, void *) __asm__("FUN_093c0180");
int mme_08f9ada8(mme_hdl_t *, void *) __asm__("FUN_093c0100");
int mme_08f9ae90(mme_hdl_t *, int) __asm__("FUN_093c0b00");
int mme_08f9af80(mme_hdl_t *, long long) __asm__("FUN_093c0080");
int mme_08f9b238(mme_hdl_t *, int) __asm__("FUN_093bff40");
int mme_08f9b408(mme_hdl_t *, unsigned long long, const char *) __asm__("FUN_093bfa20");
int mme_08f9b51c(mme_hdl_t *, unsigned, int) __asm__("FUN_093c2740");
int mme_08f9b610(mme_hdl_t *, unsigned long long) __asm__("FUN_093bf9a0");
int mme_08f9b824(mme_hdl_t *) __asm__("FUN_093c2460");
int mme_08f9b904(mme_hdl_t *) __asm__("FUN_093c0b80");
int mme_08f9b9e4(mme_hdl_t *) __asm__("FUN_093c0980");
int mme_08f9bac4(mme_hdl_t *) __asm__("FUN_093c0900");
int mme_08f9bba4(mme_hdl_t *, unsigned long long) __asm__("FUN_093bf7e0");
int mme_08f9bca4(mme_hdl_t *, unsigned long long) __asm__("FUN_093bf860");
int mme_08f9bda4(mme_hdl_t *, const char *, short, unsigned long long *) __asm__("FUN_093bf8e0");
int mme_08f9becc(mme_hdl_t *, unsigned long long *) __asm__("FUN_093bf660");
int mme_08f9bfc0(mme_hdl_t *, unsigned) __asm__("FUN_093be680");
int mme_08f9c0ac(mme_hdl_t *) __asm__("FUN_093c1000");
int mme_08f9c18c(mme_hdl_t *) __asm__("FUN_093bec40");
int mme_08f97f10(mme_hdl_t *, unsigned long long, unsigned long long, int) __asm__("FUN_093bef00");

class CMmeApiW {
public:
    void setApiTimeout(int timeout) __asm__("FUN_08f95e5c");
    int mapError(int error) __asm__("FUN_08f95fac");
    int metadataSet(unsigned long long fid, mme_metadata_fields_t *fields) __asm__("FUN_08f96d7c");
    int mediacopierAdd(unsigned long long destMsId, const CHBString &destFolder, const CHBString &destFileName, unsigned long long encid, const CHBString &src, int flags) __asm__("FUN_08f976b0");
    int syncGetStatus(mme_sync_status_t *entries, unsigned *count) __asm__("FUN_08f97824");
    int syncFile(unsigned long long msid, const CHBString &path, unsigned long long fid, int &syncid) __asm__("FUN_08f97970");
    int mediaGetDefLang(char *lang) __asm__("FUN_08f98d80");
    int mediaSetDefLang(const char *lang) __asm__("FUN_08f98e78");
    int registerForEvents(int classes, int enable) __asm__("FUN_08f9c26c");
    int playSetTransition(int a, int b) __asm__("FUN_08f96124");
    int charconvertSetup(const CHBString &name, int type) __asm__("FUN_08f96224");
    int getLocale(char *locale) __asm__("FUN_08f96340");
    int setLocale(const char *locale) __asm__("FUN_08f9642c");
    int playSetOutputAttr(unsigned long long id, mme_output_attr_t *attr) __asm__("FUN_08f96624");
    int playDetachOutput(unsigned long long id) __asm__("FUN_08f9672c");
    int playAttachOutput(unsigned long long id) __asm__("FUN_08f96834");
    int playResumeMsid(unsigned long long msid) __asm__("FUN_08f9693c");
    int playlistDelete(unsigned long long id) __asm__("FUN_08f96a3c");
    int playlistSetStatement(unsigned long long id, const CHBString &stmt) __asm__("FUN_08f96b3c");
    int playlistCreate(unsigned long long msid, const CHBString &name, unsigned long long &id) __asm__("FUN_08f96c50");
    int mediacopierGetMode(int *mode) __asm__("FUN_08f96f1c");
    int mediacopierSetMode(int mode) __asm__("FUN_08f9701c");
    int mediacopierGetStatus(void *info) __asm__("FUN_08f9711c");
    int mediacopierCleanup() __asm__("FUN_08f97204");
    int mediacopierClear() __asm__("FUN_08f972e4");
    int mediacopierRemove(const CHBString &s, int flags) __asm__("FUN_08f973c4");
    int mediacopierDisable(int id) __asm__("FUN_08f974d0");
    int mediacopierEnable(int id) __asm__("FUN_08f975c0");
    int directedSyncCancel(int id) __asm__("FUN_08f97af0");
    int syncDirected(unsigned long long msid, const CHBString &path, int flags, int &syncid) __asm__("FUN_08f97be0");
    int setPriorityFolder(unsigned long long folderid) __asm__("FUN_08f97d10");
    int syncCancel(unsigned long long id) __asm__("FUN_08f97e10");
    int resyncMediastore(unsigned long long msid, unsigned long long folderid, int flags) __asm__("FUN_08f97f10");
    int seekTitleChapter(unsigned long long title, unsigned long long chapter) __asm__("FUN_08f98030");
    int dvdSetDriveParentalControl(int a, int b) __asm__("FUN_08f98270");
    int setCppmCryptedKey(const void *a, int b) __asm__("FUN_08f98360");
    int dvdSetDriveRegion(int region) __asm__("FUN_08f98450");
    int videoSetSubtitle(unsigned long long title, int idx) __asm__("FUN_08f98724");
    int videoSetAudio(unsigned long long title, int idx) __asm__("FUN_08f98938");
    int videoSetAngle(unsigned long long title, int idx) __asm__("FUN_08f98b4c");
    int videoSetProperties(void *props) __asm__("FUN_08f98f88");
    int trksessionviewMetadataGet(int a, int b, int c, const CHBString &s, void *&out) __asm__("FUN_08f99158");
    int msMetadataGet(unsigned long long msid, const CHBString &a, const CHBString &b, void *&out) __asm__("FUN_08f99284");
    int msExploreInfoGet(void *&hdl, mme_explore_info_t *&out) __asm__("FUN_08f993c0");
    int msExplorePositionSet(void *&hdl, int a, int b, const CHBString &s) __asm__("FUN_08f994c8");
    int msExploreSizeGet(void *&hdl, int &size) __asm__("FUN_08f995e8");
    int msExploreEnd(void *&hdl) __asm__("FUN_08f996ec");
    int msExploreStart(unsigned long long msid, const CHBString &s, void *&hdl) __asm__("FUN_08f997dc");
    int browseGetBid(unsigned long long *bid) __asm__("FUN_08f99900");
    int browseBack(unsigned long long *bid) __asm__("FUN_08f999f4");
    int browseEnterPath(const CHBString &path, unsigned long long *bid) __asm__("FUN_08f99ae8");
    int browseEnter(unsigned long long bid) __asm__("FUN_08f99bf8");
    int browseGetCapabilities(unsigned long long *caps) __asm__("FUN_08f99cf8");
    int browseEnd() __asm__("FUN_08f99dec");
    int browseStart(const CHBString &db, unsigned long long msid) __asm__("FUN_08f99ecc");
    int playBookmark(unsigned long long id) __asm__("FUN_08f99fe0");
    int bookmarkDelete(unsigned long long fid, unsigned long long id) __asm__("FUN_08f9a0e0");
    int bookmarkCreate(const CHBString &name, unsigned long long *id) __asm__("FUN_08f9a1f8");
    int setAutoPause(int enable) __asm__("FUN_08f9a308");
    int playGetStatus(void *info) __asm__("FUN_08f9acc0");
    int getEvent(void *ev) __asm__("FUN_08f9ada8");
    int button(int btn) __asm__("FUN_08f9ae90");
    int seekToTime(int time) __asm__("FUN_08f9af80");
    int playSetSpeed(int speed) __asm__("FUN_08f9b238");
    int playFile(unsigned long long msid, const CHBString &path) __asm__("FUN_08f9b408");
    int playAt(unsigned pos) __asm__("FUN_08f9b51c");
    int play(unsigned long long fid) __asm__("FUN_08f9b610");
    int trksessionviewWriteDb() __asm__("FUN_08f9b824");
    int trksessionviewUpdate() __asm__("FUN_08f9b904");
    int trksessionResumeState() __asm__("FUN_08f9b9e4");
    int trksessionSaveState() __asm__("FUN_08f9bac4");
    int rmTrksession(unsigned long long id) __asm__("FUN_08f9bba4");
    int setTrksession(unsigned long long id) __asm__("FUN_08f9bca4");
    int newTrksession(const CHBString &stmt, int mode, unsigned long long &id) __asm__("FUN_08f9bda4");
    int getCcid(unsigned long long *id) __asm__("FUN_08f9becc");
    int setNotificationInterval(unsigned val) __asm__("FUN_08f9bfc0");
    int startDeviceDetection() __asm__("FUN_08f9c0ac");
    int shutdown() __asm__("FUN_08f9c18c");
    void *m_vptr;
    CHBString m_path;
    CHBString m_name;
    mme_hdl_t *m_hdl;
    int m_connected;
    int m_flags;
    CMmeApiEvents m_events;
    unsigned m_timeout;
    unsigned m_38;
    int m_busy;
    const char *m_call;
};

int CMmeApiW::playSetTransition(int a, int b)
{
    int result = 0;
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96124);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96124;
    setApiTimeout(m_timeout);
    int rc = mme_08f96124(m_hdl, a, b);
    if (rc != -1) {
        trace.info(ok_08f96124, m_name.c_str(), a, b);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96124, m_name.c_str(), a, b, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::charconvertSetup(const CHBString &name, int type)
{
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96224);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96224;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f96224(m_hdl, name.c_str(), toFlag(type));
    if (rc != -1) {
        trace.info(ok_08f96224, m_name.c_str(), name.c_str(), toFlag(type));
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96224, m_name.c_str(), name.c_str(), toFlag(type), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::getLocale(char *locale)
{
    int result = 0;
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96340);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96340;
    setApiTimeout(m_timeout);
    int rc = mme_08f96340(m_hdl, locale);
    if (rc != -1) {
        trace.info(ok_08f96340, m_name.c_str(), locale);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96340, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setLocale(const char *locale)
{
    int result = 0;
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9642c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9642c;
    setApiTimeout(m_timeout);
    int rc = mme_08f9642c(m_hdl, locale);
    if (rc != -1) {
        trace.info(ok_08f9642c, m_name.c_str(), locale);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9642c, m_name.c_str(), locale, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playSetOutputAttr(unsigned long long id, mme_output_attr_t *attr)
{
    int result = 0;
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96624);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96624;
    setApiTimeout(m_timeout);
    int rc = mme_08f96624(m_hdl, id, attr);
    if (rc != -1) {
        trace.info(ok_08f96624, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96624, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playDetachOutput(unsigned long long id)
{
    int result = 0;
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9672c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9672c;
    setApiTimeout(m_timeout);
    int rc = mme_08f9672c(m_hdl, 0, 0, id);
    if (rc != -1) {
        trace.info(ok_08f9672c, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9672c, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playAttachOutput(unsigned long long id)
{
    int result = 0;
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96834);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96834;
    setApiTimeout(m_timeout);
    int rc = mme_08f96834(m_hdl, 0, 0, id);
    if (rc != -1) {
        trace.info(ok_08f96834, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96834, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playResumeMsid(unsigned long long msid)
{
    int result = 0;
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9693c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9693c;
    setApiTimeout(m_timeout);
    int rc = mme_08f9693c(m_hdl, msid);
    if (rc != -1) {
        trace.info(ok_08f9693c, m_name.c_str(), msid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9693c, m_name.c_str(), msid, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playlistDelete(unsigned long long id)
{
    int result = 0;
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96a3c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96a3c;
    setApiTimeout(m_timeout);
    int rc = mme_08f96a3c(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f96a3c, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96a3c, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playlistSetStatement(unsigned long long id, const CHBString &stmt)
{
    CHBTrace trace(&trace_09d77684);
    int result = 0;
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96b3c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96b3c;
    setApiTimeout(m_timeout);
    int rc = mme_08f96b3c(m_hdl, id, stmt.c_str());
    if (rc != -1) {
        trace.info(ok_08f96b3c, m_name.c_str(), id, stmt.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96b3c, m_name.c_str(), id, stmt.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playlistCreate(unsigned long long msid, const CHBString &name, unsigned long long &id)
{
    CHBTrace trace(&trace_09d77684);
    int result = 0;
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96c50);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96c50;
    setApiTimeout(m_timeout);
    int rc = mme_08f96c50(m_hdl, msid, name.c_str(), &id);
    if (rc != -1) {
        trace.info(ok_08f96c50, m_name.c_str(), msid, name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96c50, m_name.c_str(), msid, name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierGetMode(int *mode)
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96f1c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96f1c;
    setApiTimeout(m_timeout);
    int rc = mme_08f96f1c(m_hdl, mode);
    if (rc != -1) {
        trace.info(ok_08f96f1c, m_name.c_str(), copyModeName(*mode));
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96f1c, m_name.c_str(), copyModeName(*mode), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierSetMode(int mode)
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9701c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9701c;
    setApiTimeout(m_timeout);
    int rc = mme_08f9701c(m_hdl, mode);
    if (rc != -1) {
        trace.info(ok_08f9701c, m_name.c_str(), copyModeName(mode));
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9701c, m_name.c_str(), copyModeName(mode), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierGetStatus(void *info)
{
    int result = 0;
    CHBTrace trace(&trace_09d77618);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9711c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9711c;
    setApiTimeout(m_timeout);
    int rc = mme_08f9711c(m_hdl, info);
    if (rc != -1) {
        trace.info(ok_08f9711c, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9711c, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierCleanup()
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97204);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97204;
    setApiTimeout(m_timeout);
    int rc = mme_08f97204(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f97204, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97204, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierClear()
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f972e4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f972e4;
    setApiTimeout(m_timeout);
    int rc = mme_08f972e4(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f972e4, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f972e4, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierRemove(const CHBString &s, int flags)
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f973c4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f973c4;
    setApiTimeout(m_timeout);
    int rc = mme_08f973c4(m_hdl, s.c_str(), flags);
    if (rc != -1) {
        trace.info(ok_08f973c4, m_name.c_str(), s.c_str(), flags);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f973c4, m_name.c_str(), s.c_str(), flags, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierDisable(int id)
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f974d0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f974d0;
    setApiTimeout(m_timeout);
    int rc = mme_08f974d0(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f974d0, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f974d0, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediacopierEnable(int id)
{
    int result = 0;
    CHBTrace trace(&trace_09d77624);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f975c0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f975c0;
    setApiTimeout(m_timeout);
    int rc = mme_08f975c0(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f975c0, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f975c0, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::directedSyncCancel(int id)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97af0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97af0;
    setApiTimeout(m_timeout);
    int rc = mme_08f97af0(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f97af0, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97af0, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::syncDirected(unsigned long long msid, const CHBString &path, int flags, int &syncid)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97be0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97be0;
    setApiTimeout(m_timeout);
    int rc = mme_08f97be0(m_hdl, msid, path.c_str(), flags);
    if (rc != -1) {
        syncid = rc;
        trace.info(ok_08f97be0, m_name.c_str(), msid, path.c_str(), flags, rc);
    } else {
        int error = *__get_errno_ptr();
        syncid = rc;
        trace.warning(fail_08f97be0, m_name.c_str(), msid, path.c_str(), flags, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setPriorityFolder(unsigned long long folderid)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97d10);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97d10;
    setApiTimeout(m_timeout);
    int rc = mme_08f97d10(m_hdl, folderid);
    if (rc != -1) {
        trace.info(ok_08f97d10, m_name.c_str(), folderid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97d10, m_name.c_str(), folderid, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::syncCancel(unsigned long long id)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97e10);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97e10;
    setApiTimeout(m_timeout);
    int rc = mme_08f97e10(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f97e10, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97e10, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::seekTitleChapter(unsigned long long title, unsigned long long chapter)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98030);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98030;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98030(m_hdl, title, chapter);
    if (rc != -1) {
        trace.info(ok_08f98030, m_name.c_str(), title, chapter);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98030, m_name.c_str(), title, chapter, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::dvdSetDriveParentalControl(int a, int b)
{
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98270);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98270;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98270(m_hdl, 0, a, b);
    if (rc != -1) {
        trace.info(ok_08f98270, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98270, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setCppmCryptedKey(const void *a, int b)
{
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98360);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98360;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98360(m_hdl, 0, a, b);
    if (rc != -1) {
        trace.info(ok_08f98360, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98360, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::dvdSetDriveRegion(int region)
{
    CHBTrace trace(&trace_09d7760c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98450);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98450;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98450(m_hdl, 0, region);
    if (rc != -1) {
        trace.info(ok_08f98450, m_name.c_str(), region);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98450, m_name.c_str(), region, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::videoSetSubtitle(unsigned long long title, int idx)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98724);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98724;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98724(m_hdl, title, idx);
    if (rc != -1) {
        trace.info(ok_08f98724, m_name.c_str(), title, idx);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98724, m_name.c_str(), title, idx, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::videoSetAudio(unsigned long long title, int idx)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98938);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98938;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98938(m_hdl, title, idx);
    if (rc != -1) {
        trace.info(ok_08f98938, m_name.c_str(), title, idx);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98938, m_name.c_str(), title, idx, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::videoSetAngle(unsigned long long title, int idx)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98b4c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98b4c;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98b4c(m_hdl, title, idx);
    if (rc != -1) {
        trace.info(ok_08f98b4c, m_name.c_str(), title, idx);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98b4c, m_name.c_str(), title, idx, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::videoSetProperties(void *props)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98f88);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98f88;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f98f88(m_hdl, props);
    if (rc != -1) {
        trace.info(ok_08f98f88, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f98f88, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::trksessionviewMetadataGet(int a, int b, int c, const CHBString &s, void *&out)
{
    CHBTrace trace(&trace_09d77660);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99158);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99158;
    setApiTimeout(m_timeout);
    int result = 0;
    void * rc = mme_08f99158(m_hdl, a, b, c, s.c_str(), 0);
    if (rc != 0) {
        trace.info(ok_08f99158, m_name.c_str(), a, b, c, s.c_str());
        out = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99158, m_name.c_str(), a, b, c, s.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msMetadataGet(unsigned long long msid, const CHBString &a, const CHBString &b, void *&out)
{
    CHBTrace trace(&trace_09d77660);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99284);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99284;
    setApiTimeout(m_timeout);
    int result = 0;
    void * rc = mme_08f99284(m_hdl, msid, a.c_str(), b.c_str(), 0);
    if (rc != 0) {
        trace.info(ok_08f99284, m_name.c_str(), msid, a.c_str(), b.c_str());
        out = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99284, m_name.c_str(), msid, a.c_str(), b.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msExploreInfoGet(void *&hdl, mme_explore_info_t *&out)
{
    CHBTrace trace(&trace_09d7766c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f993c0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f993c0;
    setApiTimeout(m_timeout);
    int result = 0;
    mme_explore_info_t * rc = mme_08f993c0(hdl, 0);
    if (rc != 0) {
        trace.info(ok_08f993c0, m_name.c_str(), hdl, rc->idx, rc->name);
        out = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f993c0, m_name.c_str(), hdl, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msExplorePositionSet(void *&hdl, int a, int b, const CHBString &s)
{
    CHBTrace trace(&trace_09d7766c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f994c8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f994c8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f994c8(hdl, a, b, s.c_str(), 0);
    if (rc != -1) {
        trace.info(ok_08f994c8, m_name.c_str(), hdl, a, b, s.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f994c8, m_name.c_str(), hdl, a, b, s.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msExploreSizeGet(void *&hdl, int &size)
{
    CHBTrace trace(&trace_09d7766c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f995e8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f995e8;
    setApiTimeout(m_timeout);
    int result = 0;
    int rc = mme_08f995e8(hdl, 0);
    if (rc != -1) {
        trace.info(ok_08f995e8, m_name.c_str(), hdl, rc);
        size = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f995e8, m_name.c_str(), hdl, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msExploreEnd(void *&hdl)
{
    CHBTrace trace(&trace_09d7766c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f996ec);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f996ec;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f996ec(hdl);
    if (rc != -1) {
        trace.info(ok_08f996ec, m_name.c_str(), hdl);
        hdl = 0;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f996ec, m_name.c_str(), hdl, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::msExploreStart(unsigned long long msid, const CHBString &s, void *&hdl)
{
    CHBTrace trace(&trace_09d7766c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f997dc);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f997dc;
    setApiTimeout(m_timeout);
    int result = 0;
    void * rc = mme_08f997dc(m_hdl, msid, s.c_str(), 0);
    if (rc != 0) {
        trace.info(ok_08f997dc, m_name.c_str(), msid, s.c_str(), rc);
        hdl = rc;
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f997dc, m_name.c_str(), msid, s.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseGetBid(unsigned long long *bid)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99900);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99900;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f99900(m_hdl, bid);
    if (rc != -1) {
        trace.info(ok_08f99900, m_name.c_str(), *bid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99900, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseBack(unsigned long long *bid)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f999f4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f999f4;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f999f4(m_hdl, bid);
    if (rc != -1) {
        trace.info(ok_08f999f4, m_name.c_str(), *bid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f999f4, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseEnterPath(const CHBString &path, unsigned long long *bid)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99ae8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99ae8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f99ae8(m_hdl, path.c_str(), bid);
    if (rc != -1) {
        trace.info(ok_08f99ae8, m_name.c_str(), path.c_str(), *bid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99ae8, m_name.c_str(), path.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseEnter(unsigned long long bid)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99bf8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99bf8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f99bf8(m_hdl, bid);
    if (rc != -1) {
        trace.info(ok_08f99bf8, m_name.c_str(), bid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99bf8, m_name.c_str(), bid, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseGetCapabilities(unsigned long long *caps)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99cf8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99cf8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f99cf8(m_hdl, caps);
    if (rc != -1) {
        trace.info(ok_08f99cf8, m_name.c_str(), *caps);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99cf8, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseEnd()
{
    int result = 0;
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99dec);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99dec;
    setApiTimeout(m_timeout);
    int rc = mme_08f99dec(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f99dec, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99dec, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::browseStart(const CHBString &db, unsigned long long msid)
{
    CHBTrace trace(&trace_09d77678);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99ecc);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99ecc;
    setApiTimeout(m_timeout);
    int result = 0;
    int rc = mme_08f99ecc(m_hdl, db.c_str(), msid);
    if (rc != -1) {
        trace.info(ok_08f99ecc, m_name.c_str(), db.c_str(), msid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99ecc, m_name.c_str(), db.c_str(), msid, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playBookmark(unsigned long long id)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f99fe0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f99fe0;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f99fe0(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f99fe0, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f99fe0, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::bookmarkDelete(unsigned long long fid, unsigned long long id)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9a0e0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9a0e0;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9a0e0(m_hdl, fid, id);
    if (rc != -1) {
        trace.info(ok_08f9a0e0, m_name.c_str(), fid, id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9a0e0, m_name.c_str(), fid, id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::bookmarkCreate(const CHBString &name, unsigned long long *id)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9a1f8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9a1f8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9a1f8(m_hdl, name.c_str(), id);
    if (rc != -1) {
        trace.info(ok_08f9a1f8, m_name.c_str(), name.c_str(), *id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9a1f8, m_name.c_str(), name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setAutoPause(int enable)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9a308);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9a308;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9a308(m_hdl, enable);
    if (rc != -1) {
        trace.info(ok_08f9a308, m_name.c_str(), enable);
    } else {
        int error = *__get_errno_ptr();
        trace.info(fail_08f9a308, m_name.c_str(), enable, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playGetStatus(void *info)
{
    CHBTrace trace(&trace_09d77690);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9acc0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9acc0;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9acc0(m_hdl, info);
    if (rc != -1) {
        trace.info(ok_08f9acc0, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9acc0, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::getEvent(void *ev)
{
    CHBTrace trace(&trace_09d776a8);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9ada8);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9ada8;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9ada8(m_hdl, ev);
    if (rc != -1) {
        trace.info(ok_08f9ada8, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9ada8, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::button(int btn)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9ae90);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9ae90;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9ae90(m_hdl, btn);
    if (rc != -1) {
        trace.info(ok_08f9ae90, m_name.c_str(), btn);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9ae90, m_name.c_str(), btn, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::seekToTime(int time)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9af80);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9af80;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9af80(m_hdl, (long long)time);
    if (rc != -1) {
        trace.info(ok_08f9af80, m_name.c_str(), time);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9af80, m_name.c_str(), time, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playSetSpeed(int speed)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b238);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b238;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b238(m_hdl, speed);
    if (rc != -1) {
        trace.info(ok_08f9b238, m_name.c_str(), speed);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b238, m_name.c_str(), speed, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playFile(unsigned long long msid, const CHBString &path)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b408);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b408;
    setApiTimeout(m_timeout);
    int result = 0;
    int rc = mme_08f9b408(m_hdl, msid, path.c_str());
    if (rc != -1) {
        trace.info(ok_08f9b408, m_name.c_str(), msid, path.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b408, m_name.c_str(), msid, path.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::playAt(unsigned pos)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b51c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b51c;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b51c(m_hdl, pos, 0);
    if (rc != -1) {
        trace.info(ok_08f9b51c, m_name.c_str(), pos);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b51c, m_name.c_str(), pos, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::play(unsigned long long fid)
{
    CHBTrace trace(&trace_09d7769c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b610);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b610;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b610(m_hdl, fid);
    if (rc != -1) {
        trace.info(ok_08f9b610, m_name.c_str(), fid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b610, m_name.c_str(), fid, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::trksessionviewWriteDb()
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b824);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b824;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b824(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9b824, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b824, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::trksessionviewUpdate()
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b904);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b904;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b904(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9b904, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b904, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::trksessionResumeState()
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9b9e4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9b9e4;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9b9e4(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9b9e4, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9b9e4, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::trksessionSaveState()
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9bac4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9bac4;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9bac4(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9bac4, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9bac4, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::rmTrksession(unsigned long long id)
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9bba4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9bba4;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9bba4(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f9bba4, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9bba4, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setTrksession(unsigned long long id)
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9bca4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9bca4;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9bca4(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f9bca4, m_name.c_str(), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9bca4, m_name.c_str(), id, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::newTrksession(const CHBString &stmt, int mode, unsigned long long &id)
{
    CHBTrace trace(&trace_09d77684);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9bda4);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9bda4;
    setApiTimeout(m_timeout);
    int result = 0;
    int rc = mme_08f9bda4(m_hdl, stmt.c_str(), (short)mode, &id);
    if (rc != -1) {
        trace.info(ok_08f9bda4, m_name.c_str(), stmt.c_str(), trkModeName(mode), id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9bda4, m_name.c_str(), stmt.c_str(), trkModeName(mode), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::getCcid(unsigned long long *id)
{
    CHBTrace trace(&trace_09d776b4);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9becc);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9becc;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9becc(m_hdl, id);
    if (rc != -1) {
        trace.info(ok_08f9becc, m_name.c_str(), *id);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9becc, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::setNotificationInterval(unsigned val)
{
    CHBTrace trace(&trace_09d776b4);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9bfc0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9bfc0;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9bfc0(m_hdl, val);
    if (rc != -1) {
        trace.info(ok_08f9bfc0, m_name.c_str(), val);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9bfc0, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::startDeviceDetection()
{
    CHBTrace trace(&trace_09d776b4);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9c0ac);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9c0ac;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9c0ac(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9c0ac, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9c0ac, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::shutdown()
{
    CHBTrace trace(&trace_09d776b4);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9c18c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9c18c;
    int result = 0;
    setApiTimeout(m_timeout);
    int rc = mme_08f9c18c(m_hdl);
    if (rc != -1) {
        trace.info(ok_08f9c18c, m_name.c_str());
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9c18c, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::metadataSet(unsigned long long fid, mme_metadata_fields_t *fields)
{
    CHBTrace trace(&trace_09d77624);
    int result = 0;
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f96d7c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f96d7c;
    setApiTimeout(m_timeout);
    int rc = mme_08f96d7c(m_hdl, fid, fields, 0ULL);
    if (rc != -1) {
        trace.info(ok_08f96d7c, m_name.c_str(), fid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f96d7c, m_name.c_str(), fid, error);
        result = mapError(error);
    }
    for (int i = 0; i < 6; i++)
        trace.info(fmtMetaStr, metaFieldName(i), fields->str[i] ? fields->str[i] : strNull);
    trace.info(fmtMetaDate, lblReleaseDate, fields->year, fields->month, fields->day);
    trace.info(fmtMetaInt, lblTrackNum, fields->track);
    trace.info(fmtMetaInt, lblDiscNum, fields->disc);
    __asm__ volatile("" : : "r"(fields));
    return result;
}

int CMmeApiW::mediacopierAdd(unsigned long long destMsId, const CHBString &destFolder, const CHBString &destFileName,
                             unsigned long long encid, const CHBString &src, int flags)
{
    CHBTrace trace(&trace_09d77624);
    int result = 0;
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f976b0);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f976b0;
    setApiTimeout(m_timeout);
    mme_copy_info_t info;
    info.destMsId = destMsId;
    info.destFolder = destFolder.c_str();
    info.destFileName = destFileName.c_str();
    info.encid = encid;
    int rc = mme_08f976b0(m_hdl, &info, src.c_str(), flags);
    if (rc != -1) {
        trace.info(ok_08f976b0, m_name.c_str(), info.destMsId, info.destFolder, info.destFileName, info.encid, src.c_str(), flags);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f976b0, m_name.c_str(), info.destMsId, info.destFolder, info.destFileName, info.encid, src.c_str(), flags, error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::syncGetStatus(mme_sync_status_t *entries, unsigned *count)
{
    int result = 0;
    CHBTrace trace(&trace_09d77630);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97824);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97824;
    setApiTimeout(m_timeout);
    int rc = mme_08f97824(m_hdl, entries, 8);
    if (rc != -1) {
        *count = rc;
        trace.info(ok_08f97824, m_name.c_str(), rc);
        for (unsigned i = 0; i < *count; i++)
            trace.info(fmtSyncElem, m_name.c_str(), entries[i].msid, entries[i].done, entries[i].current, entries[i].todo, entries[i].opid);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97824, m_name.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::syncFile(unsigned long long msid, const CHBString &path, unsigned long long fid, int &syncid)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97970);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97970;
    setApiTimeout(m_timeout);
    int rc;
    if (path.isEmpty())
        rc = mme_08f97970(m_hdl, msid, 0, fid);
    else
        rc = mme_08f97970(m_hdl, msid, path.c_str(), fid);
    if (rc != -1) {
        syncid = rc;
        trace.info(ok_08f97970, m_name.c_str(), msid, fid, path.isEmpty() ? strNull : path.c_str(), syncid);
    } else {
        int error = *__get_errno_ptr();
        syncid = rc;
        trace.warning(fail_08f97970, m_name.c_str(), msid, fid, path.isEmpty() ? strNull : path.c_str(), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::mediaGetDefLang(char *lang)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98d80);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98d80;
    int result = 0;
    setApiTimeout(m_timeout);
    if (lang != 0) {
        int rc = mme_08f98d80(m_hdl, lang);
        if (rc != -1) {
            trace.info(ok_08f98d80, m_name.c_str(), lang[0], lang[1]);
        } else {
            int error = *__get_errno_ptr();
            trace.warning(fail_08f98d80, m_name.c_str(), error);
            result = mapError(error);
        }
    } else {
        result = 5;
    }
    return result;
}

int CMmeApiW::mediaSetDefLang(const char *lang)
{
    CHBTrace trace(&trace_09d77654);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f98e78);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f98e78;
    setApiTimeout(m_timeout);
    int result = 0;
    if (lang != 0) {
        int rc = mme_08f98e78(m_hdl, lang);
        if (rc != -1) {
            trace.info(ok_08f98e78, m_name.c_str(), lang[0], lang[1]);
        } else {
            int error = *__get_errno_ptr();
            trace.warning(fail_08f98e78, m_name.c_str(), lang[0], lang[1], error);
            result = mapError(error);
        }
    } else {
        result = 5;
    }
    return result;
}

int CMmeApiW::registerForEvents(int classes, int enable)
{
    int result = 0;
    CHBTrace trace(&trace_09d776b4);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f9c26c);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f9c26c;
    setApiTimeout(m_timeout);
    void *ev = 0;
    if (enable == 1)
        ev = m_events.getSigEvent();
    int rc = mme_08f9c26c(m_hdl, classes, ev);
    if (rc != -1) {
        trace.info(ok_08f9c26c, m_name.c_str(), classes, boolName(enable));
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f9c26c, m_name.c_str(), classes, boolName(enable), error);
        result = mapError(error);
    }
    return result;
}

int CMmeApiW::resyncMediastore(unsigned long long msid, unsigned long long folderid, int flags)
{
    int result = 0;
    CHBTrace trace(&trace_09d7763c);
    if (!m_connected) {
        trace.warning(msgNotConnected, m_name.c_str(), name_08f97f10);
        return 4;
    }
    if (m_busy)
        return 2;
    m_call = name_08f97f10;
    setApiTimeout(m_timeout);
    int rc = mme_08f97f10(m_hdl, msid, folderid, flags);
    if (rc != -1) {
        trace.info(ok_08f97f10, m_name.c_str(), msid, folderid, flags);
    } else {
        int error = *__get_errno_ptr();
        trace.warning(fail_08f97f10, m_name.c_str(), msid, folderid, flags, error);
        result = mapError(error);
    }
    return result;
}
