#include <stddef.h>

struct mmf_single_channel {
    char pad0[12];
    unsigned flags;
};

struct mmf_single_filter {
    char pad0[8];
    struct mmf_single_channel *input;
    struct mmf_single_channel *output;
};

struct mmf_single_channel *singleIterateInputChannels(struct mmf_single_filter *filter, int *iter)
{
    struct mmf_single_channel *channel;

    if (*iter == 0) {
        *iter = 1;
        channel = filter->input;
    } else {
        channel = NULL;
    }
    return channel;
}

int singleAcquireInputChannel(struct mmf_single_channel *channel)
{
    if (channel->flags & 1)
        return 0xfa8;
    channel->flags |= 1;
    return 0;
}

int singleReleaseInputChannel(struct mmf_single_channel *channel)
{
    if (!(channel->flags & 1))
        return 0xfa9;
    channel->flags &= ~3;
    return 0;
}

struct mmf_single_channel *singleIterateOutputChannels(struct mmf_single_filter *filter, int *iter)
{
    struct mmf_single_channel *channel;

    if (*iter == 0) {
        *iter = 1;
        channel = filter->output;
    } else {
        channel = NULL;
    }
    return channel;
}

int singleAcquireOutputChannel(struct mmf_single_channel *channel)
{
    if (channel->flags & 1)
        return 0xfad;
    channel->flags |= 1;
    return 0;
}

int singleReleaseOutputChannel(struct mmf_single_channel *channel)
{
    if (!(channel->flags & 1))
        return 0xfaf;
    channel->flags &= ~1;
    return 0;
}
