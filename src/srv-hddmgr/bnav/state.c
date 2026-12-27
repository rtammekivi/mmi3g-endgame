#include "hddmgr.h"
#include "fsm.h"

volatile unsigned hddMgrFlags = 0;
hddmgr_t hddMgr __attribute__((aligned(8))) = { 0 };
fsm_iface_t hddMgrFsmIface = { 0 };
