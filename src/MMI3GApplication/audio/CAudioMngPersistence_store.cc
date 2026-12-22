/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _ZN16CProfileItemTimeD1Ev=0x08084da2 */
#include "CHBTrace.h"
#include "CAudioPersistencyMapper.h"

extern const CHBTraceInfo tracePersistence __asm__("d_09cd918c");
extern const char msgRequestStore[] __asm__("s_09496f34");

struct CAudioPersistencyOwner {
    int m_0[6];
};

class CAudioMngPersistence : public CAudioPersistencyOwner, public CAudioPersistencyMapper {
public:
    CAudioMngPersistence();
    void requestStoreProfilePersistency() __asm__("FUN_08369bb8");

private:
    void writeSetting(int setting, CHBByteStream &stream) __asm__("FUN_08368de4");
};

void CAudioMngPersistence::requestStoreProfilePersistency()
{
    CHBTrace trace(&tracePersistence);
    trace.info(msgRequestStore);
    CHBByteStream stream;
    m_volume.m_stream.clear();
    writeSetting(0, m_volume.m_stream);
    pack(stream.m_data, m_volume);
    send(m_volume.m_storeId, m_volume.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_bass.m_stream.clear();
    writeSetting(5, m_bass.m_stream);
    pack(stream.m_data, m_bass);
    send(m_bass.m_storeId, m_bass.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_treble.m_stream.clear();
    writeSetting(6, m_treble.m_stream);
    pack(stream.m_data, m_treble);
    send(m_treble.m_storeId, m_treble.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_balance.m_stream.clear();
    writeSetting(3, m_balance.m_stream);
    pack(stream.m_data, m_balance);
    send(m_balance.m_storeId, m_balance.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_fader.m_stream.clear();
    writeSetting(4, m_fader.m_stream);
    pack(stream.m_data, m_fader);
    send(m_fader.m_storeId, m_fader.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_inputGain.m_stream.clear();
    writeSetting(13, m_inputGain.m_stream);
    pack(stream.m_data, m_inputGain);
    send(m_inputGain.m_storeId, m_inputGain.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_volEntNav.m_stream.clear();
    writeSetting(2, m_volEntNav.m_stream);
    pack(stream.m_data, m_volEntNav);
    send(m_volEntNav.m_storeId, m_volEntNav.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_volEntAps.m_stream.clear();
    writeSetting(1, m_volEntAps.m_stream);
    pack(stream.m_data, m_volEntAps);
    send(m_volEntAps.m_storeId, m_volEntAps.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_subwoofer.m_stream.clear();
    writeSetting(7, m_subwoofer.m_stream);
    pack(stream.m_data, m_subwoofer);
    send(m_subwoofer.m_storeId, m_subwoofer.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_surrLevel.m_stream.clear();
    writeSetting(8, m_surrLevel.m_stream);
    pack(stream.m_data, m_surrLevel);
    send(m_surrLevel.m_storeId, m_surrLevel.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_soundSet.m_stream.clear();
    writeSetting(10, m_soundSet.m_stream);
    pack(stream.m_data, m_soundSet);
    send(m_soundSet.m_storeId, m_soundSet.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_dynSndCtrl.m_stream.clear();
    writeSetting(11, m_dynSndCtrl.m_stream);
    pack(stream.m_data, m_dynSndCtrl);
    send(m_dynSndCtrl.m_storeId, m_dynSndCtrl.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_onVolPlayMin.m_stream.clear();
    writeSetting(21, m_onVolPlayMin.m_stream);
    pack(stream.m_data, m_onVolPlayMin);
    send(m_onVolPlayMin.m_storeId, m_onVolPlayMin.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_onVolPlayMax.m_stream.clear();
    writeSetting(22, m_onVolPlayMax.m_stream);
    pack(stream.m_data, m_onVolPlayMax);
    send(m_onVolPlayMax.m_storeId, m_onVolPlayMax.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_volLevel.m_stream.clear();
    writeSetting(9, m_volLevel.m_stream);
    pack(stream.m_data, m_volLevel);
    send(m_volLevel.m_storeId, m_volLevel.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_subActivity.m_stream.clear();
    writeSetting(20, m_subActivity.m_stream);
    pack(stream.m_data, m_subActivity);
    send(m_subActivity.m_storeId, m_subActivity.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
    stream.clear();
    m_surroundMode.m_stream.clear();
    writeSetting(35, m_surroundMode.m_stream);
    pack(stream.m_data, m_surroundMode);
    send(m_surroundMode.m_storeId, m_surroundMode.time(), stream, ACCESS_PROFILE, PRIORITY_NORMAL);
}
