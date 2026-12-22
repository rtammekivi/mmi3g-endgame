/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlayStateInfoC1Ev=0x0845fb6c _ZN14CPlayStateInfoD1Ev=0x0845fbb4 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceRequestPlayback __asm__("d_09cdb3c8");
extern const CHBTraceInfo traceRequestMetadata __asm__("d_09cdb3b0");
extern const char msgTrackSessionData[] __asm__("s_09504644");
extern const char msgMetadataPath[] __asm__("s_09504680");
extern const char msgMetadataTrack[] __asm__("s_095046c0");
extern const char msgMetadataList[] __asm__("s_095046f8");
extern const CHBTraceInfo traceRequestPos __asm__("d_09cdb3bc");
extern const char msgSetPlayPos[] __asm__("s_095041f8");
extern const char msgSetTrackPos[] __asm__("s_09504238");
extern const char msgSetFilePos[] __asm__("s_09504274");
extern const unsigned long long currentFileId __asm__("d_09504150");
extern const CHBString emptyPath __asm__("d_09a6b4c0");
extern const CHBTraceInfo traceUpdatePlayback __asm__("d_09cdb398");
extern const CHBTraceInfo tracePlayPosition __asm__("d_09cdb38c");
extern const CHBTraceInfo traceSkipPreview __asm__("d_09cdb380");
extern const char msgSkip[] __asm__("s_095041c8");
extern const char msgSlow[] __asm__("s_09504a90");
extern const char msgSeek[] __asm__("s_09504ac0");
extern const char msgPlayPosition[] __asm__("s_09504794");
extern const char msgZoneId[] __asm__("s_09504868");
extern const char msgSkipPreview[] __asm__("s_09504960");
const char *skipDirectionName(int dir) __asm__("FUN_08f75588");
const char *skipPreviewStateName(int state) __asm__("FUN_08f75738");
extern const char msgPlayState[] __asm__("s_09504754");
const char *playStateName(int state) __asm__("FUN_08f75518");
extern const CHBTraceInfo traceResponsePlayback __asm__("d_09cdb3a4");
extern const char msgTrackSessionDataResponse[] __asm__("s_09504bd8");
extern const char msgTrackSessionDataEntry[] __asm__("s_09504c0c");
extern const char msgMetadataListResponse[] __asm__("s_09504c20");
extern const char msgMetadataSeparator[] __asm__("s_09504c4c");
extern const char msgMetadataListEntry[] __asm__("s_09504c50");
const char *metadataResultName(int result) __asm__("FUN_08f75cf4");
extern const char msgSetTrackSession[] __asm__("s_095043c8");
extern const char msgRestoreTrackSession[] __asm__("s_0950441c");
extern const char msgDeleteTrackSession[] __asm__("s_0950444c");
extern const char msgResumeMsid[] __asm__("s_0950447c");
extern const char msgAttachOutput[] __asm__("s_095044c4");
extern const char msgDetachOutput[] __asm__("s_095044ec");
extern const char msgSetOutputAttributes[] __asm__("s_09504514");
extern const char msgResumeBookmark[] __asm__("s_09504594");
extern const char msgDeleteBookmark[] __asm__("s_095045c0");

class CGMmePlaybackImpl {
public:
    void setTrackSession(const unsigned long long &id) __asm__("FUN_083f9100");
    void restoreTrackSession(const unsigned long long &id) __asm__("FUN_083f907c");
    void deleteTrackSession(const unsigned long long &id) __asm__("FUN_083f9234");
    void resume(const unsigned long long &msid) __asm__("FUN_083f932c");
    void attachOutput(const unsigned long long &id) __asm__("FUN_083f98fc");
    void detachOutput(const unsigned long long &id) __asm__("FUN_083f9964");
    void setOutputAttributes(const unsigned long long &id, const int &attrs) __asm__("FUN_083f99cc");
    void resumeBookmark(const unsigned long long &id) __asm__("FUN_083f944c");
    void trackSessionData(const int &track, const int &length) __asm__("FUN_083fb8f4");
    void metadata(const unsigned long long &msid, const CHBString &path, const int &metadata) __asm__("FUN_083fbe08");
    void metadata(const int &track, const int &metadata) __asm__("FUN_083fbde4");
    void metadataList(const int &track, const int &length, const int &metadata) __asm__("FUN_083fbc3c");
    void deleteBookmark(const unsigned long long &id) __asm__("FUN_083f9508");
};

class CGMmePlaybackPos {
public:
    void slow(const int &dir, const int &speed) __asm__("FUN_08406438");
    void seek(const int &dir, const unsigned &speed) __asm__("FUN_08406758");
    void skip(const int &dir, const int &force) __asm__("FUN_08404140");
    void setPos(const unsigned long long &fileId, const int &track, const CHBString &path, const int &time) __asm__("FUN_08403df0");
};

struct CPlayPosition {
    unsigned long long m_fileId;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct CSkipPreview {
    unsigned long long m_fileId;
    int m_index;
    int m_state;
};

class CPlayStateInfo {
public:
    CPlayStateInfo();
    ~CPlayStateInfo();
    int m_state;
    int m_speed;
};

class CFileIdList {
public:
    int count() const { return m_count; }
    const unsigned long long &operator[](int i) const __asm__("FUN_083fe92c");

private:
    int m_count;
};

struct CMetadataValue {
    int m_type;
    int m_invalid;
    CHBString m_text;
};

class CMetadataValueList {
public:
    int count() const { return m_count; }
    const CMetadataValue &operator[](int i) const __asm__("FUN_083fea48");

private:
    int m_count;
    int m_capacity;
    CMetadataValue *m_data;
};

struct CMetadataEntry {
    int m_track;
    CMetadataValueList m_values;
};

class CMetadataList {
public:
    int count() const { return m_count; }
    const CMetadataEntry &operator[](int i) const __asm__("FUN_083fea10");

private:
    int m_count;
};

class CGMmePlaybackIf {
public:
    void requestSkip(const int &dir, const int &force) __asm__("FUN_083fc450");
    void requestSlow(const int &dir, const int &speed) __asm__("FUN_083fdb00");
    void requestSeek(const int &dir, const unsigned &speed) __asm__("FUN_083fdbb8");
    void notifyError(const int &type, const int &reason, const unsigned long long &data) __asm__("FUN_083fda60");
    void setPlayPosition(const CPlayPosition &pos) __asm__("FUN_083fd32c");
    void setPlayState(const int &state, int speed) __asm__("FUN_083fd22c");
    void responseTrackSessionData(const CFileIdList &files) __asm__("FUN_083fe964");
    void responseMetadataList(const CMetadataList &list, const int &result) __asm__("FUN_083fea80");
    void setZoneId(const unsigned long long &id) __asm__("FUN_083fd558");
    void setSkipPreview(const CSkipPreview &preview) __asm__("FUN_083fd7b4");
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void onSetPlayState(const CPlayStateInfo &info);
    virtual void vf6();
    virtual void onSetPlayPosition(const CPlayPosition &pos);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void onSetZoneId(const unsigned long long &id);
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void onSetSkipPreview(const CSkipPreview &preview);
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void onTrackSessionData(const CFileIdList &files);
    virtual void onMetadataList(const CMetadataList &list, const int &result);
    void requestSetPlayPos(const unsigned long long &fileId, const int &time, const int &useTime) __asm__("FUN_083fc4dc");
    void requestSetTrackPos(const int &track, const int &time, const int &useTime) __asm__("FUN_083fc580");
    void requestSetFilePos(const unsigned long long &msid, const CHBString &path, const int &time, const int &useTime) __asm__("FUN_083fc61c");
    void requestSetTrackSession(const unsigned long long &id) __asm__("FUN_083fc9a4");
    void requestRestoreTrackSession(const unsigned long long &id) __asm__("FUN_083fca68");
    void requestDeleteTrackSession(const unsigned long long &id) __asm__("FUN_083fcad4");
    void requestResume(const unsigned long long &msid) __asm__("FUN_083fcb40");
    void requestAttachOutput(const unsigned long long &id) __asm__("FUN_083fcc20");
    void requestDetachOutput(const unsigned long long &id) __asm__("FUN_083fcc8c");
    void requestSetOutputAttributes(const unsigned long long &id, const int &attrs) __asm__("FUN_083fccf8");
    void requestResumeBookmark(const unsigned long long &id) __asm__("FUN_083fce4c");
    void requestDeleteBookmark(const unsigned long long &id) __asm__("FUN_083fceb8");
    void requestTrackSessionData(const int &track, const int &length) __asm__("FUN_083fcfd4");
    void requestMetadata(const unsigned long long &msid, const CHBString &path, const int &metadata) __asm__("FUN_083fd048");
    void requestMetadata(const int &track, const int &metadata) __asm__("FUN_083fd0cc");
    void requestMetadataList(const int &track, const int &length, const int &metadata) __asm__("FUN_083fd140");

private:
    char m_pad4[0x158 - 4];
    CGMmePlaybackImpl *m_impl;
    CGMmePlaybackPos *m_pos;
    CHBString m_name;
};

void CGMmePlaybackIf::requestSetTrackSession(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgSetTrackSession, m_name.c_str(), id);
    m_impl->setTrackSession(id);
}

void CGMmePlaybackIf::requestRestoreTrackSession(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgRestoreTrackSession, m_name.c_str(), id);
    m_impl->restoreTrackSession(id);
}

void CGMmePlaybackIf::requestDeleteTrackSession(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgDeleteTrackSession, m_name.c_str(), id);
    m_impl->deleteTrackSession(id);
}

void CGMmePlaybackIf::requestResume(const unsigned long long &msid)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgResumeMsid, m_name.c_str(), msid);
    m_impl->resume(msid);
}

void CGMmePlaybackIf::requestAttachOutput(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgAttachOutput, m_name.c_str(), id);
    m_impl->attachOutput(id);
}

void CGMmePlaybackIf::requestDetachOutput(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgDetachOutput, m_name.c_str(), id);
    m_impl->detachOutput(id);
}

void CGMmePlaybackIf::requestSetOutputAttributes(const unsigned long long &id, const int &attrs)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgSetOutputAttributes, m_name.c_str(), id);
    m_impl->setOutputAttributes(id, attrs);
}

void CGMmePlaybackIf::requestResumeBookmark(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgResumeBookmark, m_name.c_str(), id);
    m_impl->resumeBookmark(id);
}

void CGMmePlaybackIf::requestDeleteBookmark(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgDeleteBookmark, m_name.c_str(), id);
    m_impl->deleteBookmark(id);
}

void CGMmePlaybackIf::requestTrackSessionData(const int &track, const int &length)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgTrackSessionData, m_name.c_str(), track, length);
    m_impl->trackSessionData(track, length);
}

void CGMmePlaybackIf::requestMetadata(const unsigned long long &msid, const CHBString &path, const int &metadata)
{
    CHBTrace trace(&traceRequestMetadata);
    trace.info(msgMetadataPath, m_name.c_str(), msid, path.c_str(), metadata);
    m_impl->metadata(msid, path, metadata);
}

void CGMmePlaybackIf::requestMetadata(const int &track, const int &metadata)
{
    CHBTrace trace(&traceRequestMetadata);
    trace.info(msgMetadataTrack, m_name.c_str(), track, metadata);
    m_impl->metadata(track, metadata);
}

void CGMmePlaybackIf::requestMetadataList(const int &track, const int &length, const int &metadata)
{
    CHBTrace trace(&traceRequestMetadata);
    trace.info(msgMetadataList, m_name.c_str(), track, length, metadata);
    m_impl->metadataList(track, length, metadata);
}

void CGMmePlaybackIf::requestSetPlayPos(const unsigned long long &fileId, const int &time, const int &useTime)
{
    CHBTrace trace(&traceRequestPos);
    trace.info(msgSetPlayPos, m_name.c_str(), fileId, time, useTime);
    m_pos->setPos(fileId, -1, emptyPath, useTime ? time : -1);
}

void CGMmePlaybackIf::requestSetTrackPos(const int &track, const int &time, const int &useTime)
{
    CHBTrace trace(&traceRequestPos);
    trace.info(msgSetTrackPos, m_name.c_str(), track, time, useTime);
    m_pos->setPos(currentFileId, track, emptyPath, useTime ? time : -1);
}

void CGMmePlaybackIf::requestSetFilePos(const unsigned long long &msid, const CHBString &path, const int &time, const int &useTime)
{
    CHBTrace trace(&traceRequestPos);
    trace.info(msgSetFilePos, m_name.c_str(), msid, path.c_str(), time, useTime);
    m_pos->setPos(msid, -1, path, useTime ? time : -1);
}

void CGMmePlaybackIf::requestSkip(const int &dir, const int &force)
{
    CHBTrace trace(&traceRequestPos);
    trace.info(msgSkip, m_name.c_str(), skipDirectionName(dir), force ? (const int &)1 : (const int &)0);
    m_pos->skip(dir, force);
}

void CGMmePlaybackIf::requestSlow(const int &dir, const int &speed)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgSlow, m_name.c_str(), skipDirectionName(dir), speed);
    if (speed > 0 && speed < 1000)
        m_pos->slow(dir, speed);
    else
        notifyError(1, 6, 0);
}

void CGMmePlaybackIf::requestSeek(const int &dir, const unsigned &speed)
{
    CHBTrace trace(&traceRequestPlayback);
    trace.info(msgSeek, m_name.c_str(), skipDirectionName(dir), speed);
    if (speed > 1000)
        m_pos->seek(dir, speed);
    else
        notifyError(1, 6, 0);
}

void CGMmePlaybackIf::setPlayPosition(const CPlayPosition &pos)
{
    CHBTrace trace(&tracePlayPosition);
    trace.info(msgPlayPosition, m_name.c_str(), pos.m_fileId, pos.m_10, pos.m_14, pos.m_8, pos.m_c);
    onSetPlayPosition(pos);
}

void CGMmePlaybackIf::setZoneId(const unsigned long long &id)
{
    CHBTrace trace(&traceUpdatePlayback);
    trace.info(msgZoneId, m_name.c_str(), id);
    onSetZoneId(id);
}

void CGMmePlaybackIf::setSkipPreview(const CSkipPreview &preview)
{
    CHBTrace trace(&traceSkipPreview);
    trace.info(msgSkipPreview, m_name.c_str(), preview.m_fileId, preview.m_index, skipPreviewStateName(preview.m_state));
    onSetSkipPreview(preview);
}

void CGMmePlaybackIf::setPlayState(const int &state, int speed)
{
    CHBTrace trace(&traceUpdatePlayback);
    CPlayStateInfo info;
    info.m_state = state;
    info.m_speed = speed;
    trace.info(msgPlayState, m_name.c_str(), playStateName(info.m_state), speed);
    onSetPlayState(info);
}

void CGMmePlaybackIf::responseTrackSessionData(const CFileIdList &files)
{
    CHBTrace trace(&traceResponsePlayback);
    trace.info(msgTrackSessionDataResponse, m_name.c_str(), files.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < files.count(); i++) {
            const unsigned long long &fid = files[i];
            trace.info(msgTrackSessionDataEntry, i, fid);
        }
    }
    onTrackSessionData(files);
}

void CGMmePlaybackIf::responseMetadataList(const CMetadataList &list, const int &result)
{
    CHBTrace trace(&traceResponsePlayback);
    trace.info(msgMetadataListResponse, m_name.c_str(), metadataResultName(result));
    if (trace.isEnabled(8)) {
        for (int i = 0; i < list.count(); i++) {
            const CMetadataEntry &entry = list[i];
            CHBString text;
            for (int j = 0; j < entry.m_values.count(); j++) {
                if (j > 0)
                    text.append(msgMetadataSeparator);
                if (entry.m_values[j].m_invalid == 0)
                    text.append(entry.m_values[j].m_text);
            }
            trace.info(msgMetadataListEntry, i, entry.m_track, text.c_str());
        }
    }
    onMetadataList(list, result);
}
