/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-delete-null-pointer-checks -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN20CLwtPoiEntryIteratorC1EP18CLwtPoiResultEntryPS1_i=0x08f25c08 _ZN20CLwtPoiEntryIteratorD1Ev=0x08f25c28 _ZN19CLwtPoiSearchResultC1EP17CLwtPoiResultList=0x08f181ac _ZN19CLwtPoiSearchResultD1Ev=0x08f181f0 _ZN19CLwtPoiResultWriterC1EP13CLwtListReplytPKc=0x08f25c36 _ZN17SLwtPoiListStatusC1Etiii=0x08f259fc */
#include "CLwtPoiSearchListResult.h"
#include "CLwtPoiResultWriter.h"
#include "CNavDataQueue.h"
#include "lwtTracing.h"

extern const char listStatus[] __asm__("s_099228cc");
extern const char searchFailed[] __asm__("s_0992292c");
extern const char searchCancelled[] __asm__("s_09922960");
extern const char isListComplete __asm__("d_09874974");

struct SLwtPoiListStatus {
    SLwtPoiListStatus(unsigned short handle, int state, int radius, int amount);

    void *operator new(unsigned, void *place) throw() { return place; }

    int m_values[5];
};

int CLwtPoiSearchListResult::isFinished(const SLwtPoiRequest &request, int isActive)
{
    SLwtPoiListJob *job = addListJob(request);
    if (job) {
        job->m_maximum = request.m_1192;
        job->m_columnFlags = request.m_1196;
        job->m_flags = request.m_1200;
        job->m_details = request.m_mode;
        copyLitText(job->m_position, request.getText(), sizeof job->m_position);
        copyLitText(job->m_text, request.m_city, sizeof job->m_text);
    }
    if (isActive)
        m_statusHandle = request.getHandle();
    return job != 0;
}

void CLwtPoiSearchListResult::sendListGetStatus(const CLwtPoiResultHandle &handle)
{
    if (m_request.getStatusQueue()) {
        void *message = m_request.getStatusQueue()->reserve(sizeof(SLwtPoiListStatus));
        if (message) {
            ListState state = ListFailed;
            switch (handle.getState()) {
            case CLwtPoiResultHandle::StateSearching:
                state = ListSearching;
                break;
            case CLwtPoiResultHandle::StateFinished:
                state = ListFinished;
                break;
            }
            lwtTrace(lwtTraceInfo, listStatus, m_statusHandle, state, handle.getAmount(), handle.getRadius(), handle.getList() ? handle.getList()->getAmount() : 0);
            new (message) SLwtPoiListStatus(m_statusHandle, state, handle.getRadius(), handle.getAmount());
            m_request.getStatusQueue()->commit(sizeof(SLwtPoiListStatus));
        }
    }
}

int CLwtPoiSearchListResult::isComplete(const CLwtPoiResultHandle &handle, const SLwtPoiListJob &job)
{
    int isEnough = 0;
    CLwtPoiEntryIterator iterator(handle.getList()->getEntries(), 0, handle.getAmount());
    int position = 0;
    if (!*job.m_position || (position = iterator.find(job.m_position, 0, 1)) >= 0) {
        position = handle.getAmount() - job.m_maximum - position;
        if (isListComplete && job.m_maximum)
            isEnough = position >= 0;
        else
            isEnough = position > 0;
    }
    return isEnough;
}

int CLwtPoiSearchListResult::sendList(const CLwtPoiResultHandle &handle, const SLwtPoiListJob &job)
{
    CLwtListReply *reply = (CLwtListReply *)getResultMsg(m_request, CLwtListReply::getMaximumSize(), job.m_handle);
    if (reply) {
        reply->init(job.m_handle, job.m_job);
        switch (handle.getState()) {
        case CLwtPoiResultHandle::StateFailed:
            reply->m_error = 1;
            break;
        case CLwtPoiResultHandle::StateCancelled:
            reply->m_error = 2;
            break;
        case CLwtPoiResultHandle::StateSearching:
        case CLwtPoiResultHandle::StateFinished: {
            int maximum = job.m_maximum;
            if (maximum > SLwtPoiListJob::MaximumEntries)
                maximum = SLwtPoiListJob::MaximumEntries;
            int isSorted = job.m_flags & 1;
            const char *text = job.m_position;
            CLwtPoiSearchResult result(handle.getList());
            if (result.select(text, handle.getAmount(), isSorted)) {
                SLwtPosition position;
                position.m_x = m_request.getX();
                position.m_y = m_request.getY();
                initScale(&position);
                m_details.select(job.m_details, &position);
                CLwtPoiResultWriter writer(reply, maximum, job.m_text);
                writer.writeList((CLwtPoiResultCursor *)&result, job.m_columnFlags >> 6 & 1);
                if (isListComplete) {
                    int hasNext = writer.getHasNext();
                    int isMore;
                    if (handle.getState() == CLwtPoiResultHandle::StateSearching)
                        isMore = 1;
                    else
                        isMore = hasNext != 0;
                    reply->setHasNext(isMore);
                } else {
                    reply->setHasNext(writer.getHasNext());
                }
                reply->setHasPrevious(writer.getHasPrevious());
            }
            break;
        }
        }
        sendMessage(m_request, reply->getSize());
    }
    return reply != 0;
}

int CLwtPoiSearchListResult::handleResult(const CLwtPoiResultHandle &handle)
{
    switch (handle.getState()) {
    case CLwtPoiResultHandle::StateFailed:
        lwtTrace(lwtTraceInfo, searchFailed);
        break;
    case CLwtPoiResultHandle::StateCancelled:
        lwtTrace(lwtTraceInfo, searchCancelled);
        break;
    }
    sendListGetStatus(handle);
    if (m_jobAmount) {
        SLwtPoiListJob *job = m_listJobs;
        for (unsigned short i = 0; i < JobAmount; i++, job++) {
            if (job->m_isUsed) {
                if (handle.getState() != CLwtPoiResultHandle::StateSearching || (job->m_flags ^ 1) & 1 && isComplete(handle, *job)) {
                    if (sendList(handle, *job))
                        removeJob(job);
                }
            }
        }
    }
    return 0;
}
