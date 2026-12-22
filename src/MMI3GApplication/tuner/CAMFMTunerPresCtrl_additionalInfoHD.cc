/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN24SAdditionalStationInfoHDC1Ev=0x09073ab0 _ZN24SAdditionalStationInfoHDD1Ev=0x09073ae0 */
#include "CAMFMTunerPresCtrl.h"

extern const CHBTraceInfo traceAdditionalStationInfoHD __asm__("d_09cfa9f4");
extern const char sHandleAdditionalStationInfoHDSendNoUpdate[] __asm__("s_0962cfa0");
extern const char sHandleAdditionalStationInfoHDSendUpdate[] __asm__("s_0962cfd0");
extern const char sYes[] __asm__("s_0962d000");
extern const char sNo[] __asm__("s_0962d004");
extern const char sDigitalAudioPlayingDigitalAudioAvailableProgramPlaying[] __asm__("s_0962d008");
extern const char sProgramsAvailableDigQualityStationNameArtistName[] __asm__("s_0962d058");
extern const char sAlbumTitleSongTitle[] __asm__("s_0962d0a8");

extern const CHBString emptyText __asm__("d_09a6b4c0");
void normalizeInfo(SAdditionalStationInfoHD &info) __asm__("FUN_087dbf20");

struct SProgram {
    unsigned char number;
};

void CAMFMTunerPresCtrl::handleAdditionalStationInfoHD()
{
    CHBTrace trace(&traceAdditionalStationInfoHD);
    if ((getHDMode() == 1 || getHDMode() == 3) && !m_selectHDTimer->isRunning()) {
        int frequency = m_hdDevice->activeStation()->frequency.value();
        if (frequency == m_lastFrequencyHD || m_lastFrequencyHD == 0) {
            int changed = 0;
            if (m_lastSubChannel != 0)
                changed = (unsigned char)m_hdDevice->activeStation()->program.value() != m_lastSubChannel;
            SAdditionalStationInfoHD &current = getAdditionalInfo();
            SAdditionalStationInfoHD info;
            int audioPlaying = changed == 1 ? 0 : m_hdDevice->activeStation()->audioPlaying.value();
            int audioAvailable = changed == 1 ? 0 : m_hdDevice->activeStation()->digital.value();
            SProgram program;
            program.number = changed == 1 ? m_lastSubChannel : m_hdDevice->activeStation()->program.value();
            unsigned char quality = m_hdDevice->activeStation()->quality.value();
            unsigned char programsAvailable = m_hdDevice->activeStation()->programsAvailable.value();
            const CHBString &stationName = changed == 1 ? emptyText : m_hdDevice->activeStation()->stationName.value();
            const CHBString &artist = changed == 1 ? emptyText : m_hdDevice->activeStation()->artist.value();
            const CHBString &album = changed == 1 ? emptyText : m_hdDevice->activeStation()->album.value();
            const CHBString &title = changed == 1 ? emptyText : m_hdDevice->activeStation()->title.value();
            info.set(audioPlaying, audioAvailable, program.number, quality, programsAvailable, stationName, artist,
                     album, title);
            normalizeInfo(info);
            if ((info == current) == 1 && m_sendStationInfoHD == 0 && m_seekDone == 0) {
                trace.info(sHandleAdditionalStationInfoHDSendNoUpdate);
            } else {
                current = info;
                trace.info(sHandleAdditionalStationInfoHDSendUpdate);
                if (trace.isEnabled(64)) {
                    const char *playing = current.audioPlaying == 1 ? sYes : sNo;
                    const char *available = current.audioAvailable == 1 ? sYes : sNo;
                    trace.debug(sDigitalAudioPlayingDigitalAudioAvailableProgramPlaying,
                                playing, available, current.program);
                }
                if (trace.isEnabled(64)) {
                    unsigned char programs = current.programsAvailable;
                    unsigned char quality = current.quality;
                    const char *stationName = current.stationName.c_str();
                    const char *artist = current.artist.c_str();
                    trace.debug(sProgramsAvailableDigQualityStationNameArtistName,
                                programs, quality, stationName, artist);
                }
                if (trace.isEnabled(64))
                    trace.debug(sAlbumTitleSongTitle, current.album.c_str(), current.title.c_str());
                m_sendStationInfoHD = 0;
                notifyChanged(0xc000000b);
            }
        }
    }
}
