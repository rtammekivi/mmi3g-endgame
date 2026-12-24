/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/lmgr -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringaSERKS_=0x080641d0 _ZN10CTVProgramC1Ev=0x0907ce6c _ZN10CTVProgramD1Ev=0x0907cee8 _ZN16CTVProgramDetailC1Ev=0x0907d1f8 _ZN16CTVProgramDetailD1Ev=0x0907d258 _ZN12CTVEpgDetailC1Ev=0x0907d398 _ZN12CTVEpgDetailD1Ev=0x0907d3cc _ZN16CTVEpgDetailDataC1ERKS_=0x089b3ec8 _ZN16CTVEpgDetailDataD1Ev=0x08474d94 _ZN19CTVTunedProgramDataC1ERKS_=0x089b3710 _ZN19CTVTunedProgramDataD1Ev=0x08474d64 _ZN10CTVServiceC1Ev=0x0907c9a8 _ZN10CTVServiceD1Ev=0x0907ca08 _ZN15CTVTunedProgramC1Ev=0x0907caf0 _ZN15CTVTunedProgramD1Ev=0x0907cb74 */
#include "CTVTunerDevCtrl.h"

extern const CHBTraceInfo processEpgDetailTrace __asm__("d_09d08604");
extern const CHBTraceInfo processTunedProgramTrace __asm__("d_09d086ac");
extern const char s_validEpgDetail[] __asm__("s_09716af4");
extern const char s_epgDetail[] __asm__("s_09716b1c");
extern const char s_ignoringNorm[] __asm__("s_0971694c");
extern const char s_unknownFormat[] __asm__("s_09716988");
extern const char s_format43[] __asm__("d_0971698c");
extern const char s_format169[] __asm__("s_09716990");
extern const char s_tuned[] __asm__("s_09716998");

void CTVTunerPresCtrl::processEpgDetail()
{
    CHBTrace trace(&processEpgDetailTrace);
    int state = m_tvTuner->epgDetailState();
    CTVEpgDetailData data(m_tvTuner->epgDetail());
    if (state == 2) {
        trace.info(s_validEpgDetail);
        CTVEpgDetail detail;
        CTVProgram program;
        CTVProgramDetail programDetail;
        int type = convertType(data.m_type);
        detail.setService(data.m_pid, type);
        program.setInfo(data.m_now.m_info);
        program.setStart(convertTime(data.m_now.m_start));
        program.setStop(convertTime(data.m_now.m_stop));
        programDetail.m_program = program;
        programDetail.setGenre(convertGenre(data.m_now.m_genre));
        programDetail.setRating(data.m_now.m_rating);
        programDetail.setAudio(data.m_now.m_audio);
        programDetail.setScrambled(data.m_now.m_scrambled == 1);
        programDetail.setTitle(data.m_now.m_title);
        programDetail.setText(data.m_now.m_text);
        programDetail.setLanguage(data.m_now.m_language);
        programDetail.setExtra(data.m_now.m_extra);
        detail.m_now = programDetail;
        program.setInfo(data.m_next.m_info);
        program.setStart(convertTime(data.m_next.m_start));
        program.setStop(convertTime(data.m_next.m_stop));
        programDetail.m_program = program;
        programDetail.setGenre(convertGenre(data.m_next.m_genre));
        programDetail.setRating(data.m_next.m_rating);
        programDetail.setAudio(data.m_next.m_audio);
        programDetail.setScrambled(data.m_next.m_scrambled == 1);
        programDetail.setTitle(data.m_next.m_title);
        programDetail.setText(data.m_next.m_text);
        programDetail.setLanguage(data.m_next.m_language);
        programDetail.setExtra(data.m_next.m_extra);
        detail.m_next = programDetail;
        sendEpgDetail(detail);
        trace.info(s_epgDetail, data.m_pid, type);
    }
}

void CTVTunerPresCtrl::processTunedProgram()
{
    CHBTrace trace(&processTunedProgramTrace);
    int state = m_tvTuner->tunedProgramState();
    CTVTunedProgramData data(m_tvTuner->tunedProgram());
    if (state == 2) {
        CTVService service;
        CTVTunedProgram program;
        const int &source = avSource();
        int type = convertType(data.m_type);
        service.set(data.m_name, data.m_pid, type, data.m_scrambled);
        if (source != 0)
            trace.info(s_ignoringNorm, source);
        else
            setNorm(getNorm(service.m_norm));
        program.m_service = service;
        program.m_info = data.m_info;
        program.m_format = convertVideoFormat(data.m_format);
        program.m_stereo = data.m_stereo;
        program.setAudio(convertAudio(data.m_audio));
        if (data.m_videotext)
            program.m_videotext = 2;
        if (data.m_subtitle)
            program.m_subtitle = 2;
        if (data.m_epg)
            program.m_epg = 2;
        if (data.m_radio)
            program.m_radio = 2;
        if (data.m_ews)
            program.m_ews = 2;
        program.m_audioChannel = data.m_audioChannel;
        program.m_audioChannels = data.m_audioChannels;
        if (program.m_audioChannels == 1)
            program.m_language = data.m_language;
        else
            program.m_language = 0;
        program.setGenre(convertGenre(data.m_genre));
        program.setRating(data.m_rating);
        program.setStart(convertTime(data.m_start));
        program.setStop(convertTime(data.m_stop));
        program.m_audioName = data.m_audioName;
        const char *format;
        switch (data.m_format) {
        case 1:
            format = s_format43;
            if (m_pictureFormat == 6)
                setPictureFormat(1);
            break;
        case 0:
            format = s_format169;
            if (m_pictureFormat == 6)
                setPictureFormat(2);
            break;
        default:
            format = s_unknownFormat;
            break;
        }
        if (trace.isEnabled(64))
            trace.debug(s_tuned, data.m_pid, data.m_type, data.m_name.c_str(), format, service.norm(), program.audio());
        updateTunedProgram(program);
    }
}
