/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN13CHBParaStringD1Ev=0x08c57098 _ZN13CHBParaString14readFromStreamEP9CHBStreami=0x08c57460 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CMediaFileC1Ev=0x085d4334 _ZN10CMediaFileD1Ev=0x085d435c _ZN9CHBStringC1ERKS_=0x08078b38 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CGAudioManagementFiles.h"
#include "CHBParaString.h"
#include "CHBParaTag.h"

extern "C" {
void *memset(void *data, int value, unsigned size);
char *strncpy(char *destination, const char *source, unsigned size);
}

void genreName(unsigned genre, CHBString &name) __asm__("FUN_085dcad0");

extern const CHBTraceInfo traceTagInfo __asm__("d_09ce19c0");
extern const char sEmpty[] __asm__("s_0958df84");
extern const char sParseError[] __asm__("s_0958e654");
extern const char sUpdate[] __asm__("s_0958e674");
extern const char sEntry[] __asm__("s_0958e6b0");
extern const char sTitle[] __asm__("s_0958e6f0");
extern const char sArtist[] __asm__("s_0958e70c");
extern const char sAlbum[] __asm__("s_0958e728");
extern const char sReleaseDate[] __asm__("s_0958e744");
extern const char sComment[] __asm__("s_0958e764");
extern const char sGenreValue[] __asm__("s_0958e780");
extern const char sGenre[] __asm__("s_0958e7a4");
extern const char sUnknownEntry[] __asm__("s_0958e7c0");
extern const char sDeliver[] __asm__("s_0958e860");

enum { NO_FILE = 0xffff };

void CGAudioManagementDevCtrl::handleTagInfo()
{
    CHBTrace trace(&traceTagInfo);
    if (m_player != 0) {
        CHBMessageStream stream(m_player->tagInfo()->data().stream());
        int folderId = m_player->tagInfo()->folderId().value() << 16;
        CHBParaString text(CHBString(sEmpty), 255, 0, 0, 0, '?');
        CHBParaTag number(0);
        CMediaFile file;
        CHBString unknownText;
        bool failed = false;
        for (;;) {
            bool idFailed = failed || !number.read(&stream, 0);
            int fileId = number.currentValue();
            file.m_id = (((unsigned)folderId >> 16) << 16) | fileId;
            bool titleFailed = idFailed || !text.readFromStream(&stream, 0);
            file.m_title = text.getValue();
            bool artistFailed = titleFailed || !text.readFromStream(&stream, 0);
            file.m_artist = text.getValue();
            bool albumFailed = artistFailed || !text.readFromStream(&stream, 0);
            file.m_album = text.getValue();
            bool releaseDateFailed = albumFailed || !text.readFromStream(&stream, 0);
            file.m_releaseDate = text.getValue();
            bool commentFailed = releaseDateFailed || !text.readFromStream(&stream, 0);
            file.m_comment = text.getValue();
            bool genreFailed = commentFailed || !number.read(&stream, 0);
            failed = genreFailed;
            int genre = number.currentValue();
            if (genreFailed) {
                trace.error(sParseError);
            } else if (fileId != NO_FILE) {
                trace.info(sUpdate);
                if (trace.isEnabled(64))
                    trace.debug(sEntry, (unsigned)folderId >> 16, fileId, file.m_id);
                if (trace.isEnabled(64))
                    trace.debug(sTitle, file.m_title.c_str());
                if (trace.isEnabled(64))
                    trace.debug(sArtist, file.m_artist.c_str());
                if (trace.isEnabled(64))
                    trace.debug(sAlbum, file.m_album.c_str());
                if (trace.isEnabled(64))
                    trace.debug(sReleaseDate, file.m_releaseDate.c_str());
                if (trace.isEnabled(64))
                    trace.debug(sComment, file.m_comment.c_str());
                trace.info(sGenreValue, genre);
                genreName(genre, file.m_genre);
                if (trace.isEnabled(64))
                    trace.debug(sGenre, file.m_genre.c_str());
                int index = m_files.indexOf(folderId);
                if (index != -1) {
                    CMediaFileList &files = m_files.value(index);
                    int isNew = 1;
                    int position = 0;
                    while (position < files.count() && isNew) {
                        if (file.isSame(files.at(position)))
                            isNew = 0;
                        else
                            position++;
                    }
                    if (isNew) {
                        trace.warning(sUnknownEntry);
                    } else {
                        CMediaFile &known = files.at(position);
                        CHBString name(known.m_name);
                        int length = known.m_length;
                        known = file;
                        known.m_name = name;
                        known.m_length = length;
                    }
                } else {
                    trace.warning(sUnknownEntry);
                }
                trace.info(sDeliver);
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->title(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->album(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->artist(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->genre(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->composer(reply, 0);
                }
                {
                    CMediaDateReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    strncpy(reply.m_text, sEmpty, 41);
                    m_replies->releaseDate(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->publisher(reply, 0);
                }
                {
                    CMediaTextReply reply;
                    memset(&reply, 0, sizeof reply);
                    reply.m_id = file.m_id;
                    reply.m_status = 0;
                    strncpy(reply.m_text, sEmpty, 601);
                    m_replies->comment(reply, 0);
                }
            }
            if (fileId == NO_FILE || failed || stream.m_size == 0)
                break;
        }
    }
}
