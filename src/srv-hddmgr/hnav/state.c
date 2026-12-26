#include "hddmgr.h"
#include "fsm.h"

volatile unsigned hddMgrFlags = 0;
hddmgr_t hddMgr __attribute__((aligned(8))) = { 0 };
hddmgr_ctl_t hddMgrCheckCtl = { 0 };
smart_info_t hddMgrSmart = { 0 };
fsm_iface_t hddMgrFsmIface = { 0 };
eide_t hddMgrEide = { 0 };
