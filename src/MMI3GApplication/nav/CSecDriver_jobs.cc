/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZGVZN10CSecDriver6statusEvE4text=0x09cd844c _ZN8CSecText5clearEv=0x0822c3a8 _ZN8CSecTextC1Ev=0x08e7cad4 _ZZN10CSecDriver6statusEvE4text=0x09cd8454 */
#include "CSecDriver.h"
#include "CSpeechQueue.h"

extern const char cancelText[] __asm__("s_0947c6b4");
extern const char noPendingJobs[] __asm__("s_0947c6dc");
extern const char noCancel[] __asm__("s_0947c704");
extern const char blank[] __asm__("s_0947c710");
extern const char jobsCancelled[] __asm__("s_0947c714");
extern const char nackBegin[] __asm__("s_0947ca50");
extern const char ackEnd[] __asm__("s_0947ca5c");
extern const char ackBegin[] __asm__("s_0947ca68");
extern const char checkJobs1[] __asm__("s_0947ca74");
extern const char checkJobs2[] __asm__("s_0947ca88");
extern const char traceOn[] __asm__("s_0947cdf0");
extern const char traceOff[] __asm__("s_0947cdf8");
extern const char requestIdle[] __asm__("s_0947ce00");
extern const char requestBegin[] __asm__("s_0947ce08");
extern const char requestEnd[] __asm__("s_0947ce14");
extern const char acknowledgeUndefined[] __asm__("s_0947ce20");
extern const char acknowledgeBegin[] __asm__("s_0947ce30");
extern const char acknowledgeEnd[] __asm__("s_0947ce3c");
extern const char allJobsIdle[] __asm__("s_0947ce48");
extern const char openBracket[] __asm__("s_0947ce5c");
extern const char jobIdle[] __asm__("s_0947ce60");
extern const char jobReady[] __asm__("s_0947ce6c");
extern const char jobWaitBegin[] __asm__("s_0947ce80");
extern const char jobSpeaking[] __asm__("s_0947ce94");
extern const char jobWaitEnd[] __asm__("s_0947cea8");
extern const char jobEnding[] __asm__("s_0947cec0");

extern int audioState __asm__("d_09a32fc4");
extern int expectedAudioState __asm__("d_09a32fc8");
extern CSecTimer jobTimer __asm__("d_09cd8408");
extern const char *const jobTexts[] __asm__("d_09a32f8c");

void CSecDriver::cancelSpeech(int level)
{
    int removed = 0;
    int isCancelled = 0;
    const char *before = 0;
    const char *after = 0;
    CSecJob *job;
    int count = secJobs.count();
    secInfo.print(cancelText, level, count);
    if (level == -1) {
        if (m_isSpeaking)
            abortSpeech();
        secJobLock.lock();
        job = secJobs.first();
        if (job) {
            job->setState(CSecJob::ENDING);
            audioState = 0;
            expectedAudioState = -1;
        }
        secJobLock.unlock();
        return;
    }
    if (secJobs.isEmpty()) {
        secInfo.print(noPendingJobs);
        return;
    }
    secJobLock.lock();
    while (count > 1) {
        job = secJobs.at(1);
        if (job && !job->priority()) {
            secJobs.remove(1);
            removed++;
        }
        count--;
    }
    job = secJobs.first();
    if (job) {
        if (!job->priority()) {
            switch (job->state()) {
            case CSecJob::IDLE:
                before = job->stateName();
                removed++;
                secJobs.removeFirst();
                break;
            case CSecJob::READY:
                before = job->stateName();
                removed++;
                secJobs.removeFirst();
                break;
            case CSecJob::WAIT_FOR_BEGIN:
                before = job->stateName();
                job->setState(CSecJob::ENDING);
                after = job->stateName();
                audioState = 0;
                expectedAudioState = -1;
                break;
            case CSecJob::SPEAKING_START:
                before = job->stateName();
                job->setState(CSecJob::ENDING);
                after = job->stateName();
                audioState = 0;
                expectedAudioState = -1;
                break;
            case CSecJob::WAIT_FOR_END:
                before = job->stateName();
                if (level == 0 || m_settings.m_option344) {
                    job->setState(CSecJob::ENDING);
                    after = job->stateName();
                    isCancelled = 1;
                    audioState = 0;
                    expectedAudioState = -1;
                }
                break;
            }
        } else {
            before = after = noCancel;
        }
    }
    secJobLock.unlock();
    if (isCancelled)
        abortSpeech();
    secInfo.print(jobsCancelled, removed, isCancelled, before ? before : blank, after ? after : blank);
}

void CSecDriver::checkJobs()
{
    const char *text = 0;
    const char *detail = 0;
    if (secJobs.isEmpty())
        return;
    secJobLock.lock();
    CSecJob *job = secJobs.first();
    if (job) {
        switch (job->state()) {
        case CSecJob::IDLE:
            text = jobTexts[0];
            break;
        case CSecJob::READY:
            audioState = 0;
            expectedAudioState = 1;
            job->setState(CSecJob::WAIT_FOR_BEGIN);
            jobTimer.start();
            text = jobTexts[1];
            break;
        case CSecJob::WAIT_FOR_BEGIN:
            switch (audioState) {
            case 1:
                job->setState(CSecJob::SPEAKING_START);
                text = jobTexts[2];
                break;
            case 13:
            case -1:
                expectedAudioState = -1;
                jobTimer.start();
                text = jobTexts[7];
                if (audioState == 13)
                    detail = nackBegin;
                else if (audioState == -1)
                    detail = ackEnd;
                job->setState(CSecJob::ENDING);
                break;
            default:
                text = 0;
                if (jobTimer.isExpired(3000)) {
                    expectedAudioState = -1;
                    job->setState(CSecJob::ENDING);
                    jobTimer.start();
                    text = jobTexts[8];
                }
                break;
            }
            break;
        case CSecJob::SPEAKING_START:
            text = jobTexts[4];
            _smp_xchg(&m_isSpeaking, 1);
            if (!speakImmediately(job->text())) {
                secJobs.removeFirst();
                job->setState(CSecJob::ENDING);
                audioState = 0;
                expectedAudioState = -1;
                _smp_xchg(&m_isSpeaking, 0);
                text = jobTexts[10];
                job->setState(CSecJob::ENDING);
                jobTimer.start();
                while (secJobs.count() > 1)
                    secJobs.remove(1);
            } else {
                job->setState(CSecJob::WAIT_FOR_END);
            }
            break;
        case CSecJob::WAIT_FOR_END:
            if (!m_isSpeaking) {
                if (secJobs.count() > 1) {
                    CSecJob *next = secJobs.at(1);
                    if (next) {
                        next->setState(CSecJob::SPEAKING_START);
                        text = jobTexts[12];
                        detail = next->text();
                        secJobs.removeFirst();
                    }
                } else {
                    audioState = 0;
                    expectedAudioState = -1;
                    text = jobTexts[5];
                    job->setState(CSecJob::ENDING);
                    jobTimer.start();
                }
            }
            break;
        case CSecJob::ENDING:
            switch (audioState) {
            case -1:
                secJobs.removeFirst();
                text = jobTexts[6];
                break;
            case 1:
                expectedAudioState = -1;
                audioState = 0;
                text = jobTexts[13];
                jobTimer.start();
                break;
            case 13:
                secJobs.removeFirst();
                text = jobTexts[11];
                if (audioState == 13)
                    detail = nackBegin;
                else if (audioState == 1)
                    detail = ackBegin;
                break;
            default:
                text = 0;
                if (jobTimer.isExpired(3000)) {
                    secJobs.removeFirst();
                    text = jobTexts[9];
                }
                break;
            }
            break;
        }
    }
    secJobLock.unlock();
    if (text) {
        if (!detail)
            secInfo.print(checkJobs1, text);
        else
            secInfo.print(checkJobs2, text, detail);
    }
}

const char *CSecDriver::status()
{
    static CSecText text;
    text.clear();
    if (m_isTraced)
        text.print(traceOn);
    else
        text.print(traceOff);
    switch (request()) {
    case 0:
        text.print(requestIdle);
        break;
    case 1:
        text.print(requestBegin);
        break;
    case -1:
        text.print(requestEnd);
        break;
    }
    switch (acknowledge()) {
    case 0:
        text.print(acknowledgeUndefined);
        break;
    case 1:
        text.print(acknowledgeBegin);
        break;
    case -1:
        text.print(acknowledgeEnd);
        break;
    }
    if (secJobs.isEmpty()) {
        text.print(allJobsIdle);
    } else {
        int count = secJobs.count();
        for (int i = 0; i < count; i++) {
            CSecJob *job = secJobs.at(i);
            if (!job)
                break;
            text.print(openBracket);
            text.print(i);
            switch (job->state()) {
            case CSecJob::IDLE:
                text.print(jobIdle);
                break;
            case CSecJob::READY:
                text.print(jobReady);
                break;
            case CSecJob::WAIT_FOR_BEGIN:
                text.print(jobWaitBegin);
                break;
            case CSecJob::SPEAKING_START:
                text.print(jobSpeaking);
                break;
            case CSecJob::WAIT_FOR_END:
                text.print(jobWaitEnd);
                break;
            case CSecJob::ENDING:
                text.print(jobEnding);
                break;
            }
        }
    }
    return secTextContent(&text);
}
