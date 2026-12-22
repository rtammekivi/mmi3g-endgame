/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN15CSwdlStringListC1ERKS_=0x0806c508 _ZN12CSwdlIntListC1ERKS_=0x0831b288 _ZN13CSwdlTaskListC1ERKS_=0x080bbb08 _ZN13CSwdlFlashJobC1ERKS_=0x0861f9c4 _ZN22CSwdlFlashNotificationC1ERKS_=0x0861fd20 _ZTV22CSwdlFlashNotification=0x095b1a14 */
#include "CSwdlFlashEvent.h"



CSwdlFlashJob::CSwdlFlashJob(const CSwdlFlashJob &job)
    : m_id(job.m_id), m_name(job.m_name), m_module(job.m_module), m_instance(job.m_instance), m_device(job.m_device),
      m_14(job.m_14), m_18(job.m_18), m_1c(job.m_1c), m_20(job.m_20), m_30(job.m_30), m_40(job.m_40), m_50(job.m_50),
      m_60(job.m_60), m_70(job.m_70), m_80(job.m_80), m_90(job.m_90), m_a0(job.m_a0), m_b0(job.m_b0), m_c0(job.m_c0),
      m_d0(job.m_d0), m_e0(job.m_e0), m_f0(job.m_f0), m_100(job.m_100), m_110(job.m_110), m_120(job.m_120),
      m_130(job.m_130), m_134(job.m_134), m_138(job.m_138), m_13c(job.m_13c), m_140(job.m_140),
      m_deviceProgress(job.m_deviceProgress), m_moduleProgress(job.m_moduleProgress), m_14c(job.m_14c),
      m_150(job.m_150), m_size(job.m_size), m_15c(job.m_15c), m_160(job.m_160), m_164(job.m_164), m_174(job.m_174),
      m_medium(job.m_medium), m_188(job.m_188), m_18c(job.m_18c), m_190(job.m_190), m_194(job.m_194),
      m_tasks(job.m_tasks), m_1a8(job.m_1a8), m_1ac(job.m_1ac), m_1b0(job.m_1b0), m_1b4(job.m_1b4), m_1b8(job.m_1b8)
{
}

CSwdlFlashNotification::CSwdlFlashNotification(const CSwdlFlashNotification &notification)
    : m_state(notification.m_state), m_job(notification.m_job), m_moduleState(notification.m_moduleState),
      m_1c8(notification.m_1c8), m_button(notification.m_button), m_text(notification.m_text)
{
}
