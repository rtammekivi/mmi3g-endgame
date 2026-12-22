/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ei=0x081b5dbc _ZN12CChannelListD1Ev=0x0808588c */
#include "CGSyncSrcSRM.h"

extern const char notInRangeText[] __asm__("d_0997d844");
extern const char allocatedTwiceText[] __asm__("d_0997d8ac");
extern const char otherSourceText[] __asm__("d_0997d8ec");
extern const char oldOtherSourceText[] __asm__("d_0997d93c");
extern const char freeChannelBugText[] __asm__("d_0997d990");
extern const char setChannelsText[] __asm__("d_0997daec");
extern const char markInvalidText[] __asm__("d_0997db1c");
extern const unsigned char firstInternalChannel __asm__("d_0997ee4c");
extern const unsigned char invalidChannel __asm__("d_0997d80a");

int CGSyncSrcSRM::isAllocValid(const CChannelList &channels)
{
    int valid = 1;
    CHBTrace trace(&syncSourceInfo);
    for (int i = 0; i < channels.count() && valid; i++) {
        if (channels[i] >= m_132 && (channels[i] < 128 || channels[i] >= m_128 + 128)) {
            const unsigned char &channel = channels[i];
            valid = 0;
            trace.error(notInRangeText, channel, m_132, m_128);
        }
    }
    return valid;
}

int CGSyncSrcSRM::areChannelsUnique(const CChannelList &channels)
{
    CHBTrace trace(&syncSourceInfo);
    int unique = 1;
    int i = 0;
    if (channels.count() > 1) {
        for (; i < channels.count() - 1 && unique; i++) {
            for (int j = i + 1; j < channels.count() && unique; j++) {
                if (channels[i] == channels[j]) {
                    unique = 0;
                    trace.error(allocatedTwiceText, channels[i]);
                }
            }
        }
    }
    return unique;
}

void CGSyncSrcSRM::channelOwner(unsigned channel, char &block, char &instance, unsigned char &source)
{
    for (int i = 0; i < m_80.count(); i++) {
        for (int j = 0; j < m_80.at(i).m_source->m_40.count(); j++) {
            if (channel == m_80.at(i).m_source->m_40.at(j)) {
                block = m_80.at(i).m_source->m_0 >> 8;
                instance = m_80.at(i).m_source->m_0;
                source = m_80.at(i).m_source->m_2;
            }
        }
    }
}

int CGSyncSrcSRM::areChannelsFree(unsigned device, const CChannelList &channels)
{
    CHBTrace trace(&syncSourceInfo);
    int free = 1;
    int i;
    int j;
    int k;
    for (i = 0; i < m_80.count() && free; i++) {
        if ((unsigned char)(m_80.at(i).m_source->m_36->device() >> 12) == device && !m_80.at(i).m_source->m_32) {
            for (j = 0; j < m_80.at(i).m_source->m_40.count() && free; j++) {
                for (k = 0; k < channels.count() && free; k++) {
                    if (channels[k] == m_80.at(i).m_source->m_40.at(j)) {
                        free = 0;
                        trace.error(otherSourceText, channels[k]);
                    }
                }
            }
        }
    }
    int oldFree = 1;
    for (i = 0; i < m_80.count() && free; i++) {
        if ((unsigned char)(m_80.at(i).m_source->m_36->device() >> 12) == device) {
            for (j = 0; j < m_80.at(i).m_source->m_40.count() && free; j++) {
                for (k = 0; k < channels.count() && free; k++) {
                    if (channels[k] == m_80.at(i).m_source->m_40.at(j)) {
                        oldFree = 0;
                        trace.error(oldOtherSourceText, channels[k]);
                    }
                }
            }
        }
    }
    if (!oldFree) {
        if (free)
            trace.info(freeChannelBugText);
    }
    return free;
}


void CGSyncSrcSRM::setNrExtChannels(int count)
{
    CHBTrace trace(&syncSourceInfo);
    trace.info(setChannelsText, count);
    m_132 = count;
    if (!count) {
        for (int i = 0; i < m_80.count(); i++) {
            if (m_80.at(i).m_source->m_40.count() > 0 && m_80.at(i).m_source->m_40.at(0) < firstInternalChannel) {
                trace.info(markInvalidText, m_80.at(i).m_source->m_40.count(), m_80.at(i).m_source->m_40.at(0));
                m_80.at(i).m_source->m_40.resize(0, 0);
                m_80.at(i).m_source->m_40.append(invalidChannel);
            }
        }
    }
}

CChannelList CGSyncSrcSRM::allocatedChannels(unsigned first)
{
    int i;
    int j;
    CChannelList channels(first);
    for (i = 0; i < (unsigned char)first; i++)
        channels.append(112);
    for (i = 0; i < m_80.count(); i++) {
        unsigned lowest = 255;
        for (j = 0; j < m_80.at(i).m_source->m_40.count(); j++) {
            if (m_80.at(i).m_source->m_40.at(j) < first && m_80.at(i).m_source->m_40.at(j) < lowest)
                lowest = m_80.at(i).m_source->m_40.at(j);
        }
        for (j = 0; j < m_80.at(i).m_source->m_40.count(); j++) {
            if (m_80.at(i).m_source->m_40.at(j) < first)
                channels.at(m_80.at(i).m_source->m_40.at(j)) = lowest;
        }
    }
    return channels;
}
