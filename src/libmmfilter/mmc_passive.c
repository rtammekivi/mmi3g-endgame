#include <errno.h>
#include <stddef.h>

__SRCVERSION("mmc_passive.c $Rev$");

void *AoGetInterface(void *ctrl, const char *name, int version, int index);

struct mmc_format {
    char pad0[0x430];
    int x430;
    int state;
    char pad438[0x460 - 0x438];
};

struct mmc_channel {
    char pad0[12];
    unsigned flags;
    struct mmc_format format;
    struct mmc_filter *owner;
    void *x474;
    void *x478;
    struct mmc_channel *peer;
};

struct mmc_filter {
    char pad0[8];
    struct mmc_channel *input;
    struct mmc_channel *output;
    char pad10[4];
    void *ctrl;
};

struct mmc_media_output {
    void *pad0[3];
    int (*iterate_formats)(struct mmc_channel *channel, void *iter, void *format);
    int (*accept_verify_formats)(struct mmc_channel *channel, void *formats, void *result);
    int (*set_format)(struct mmc_channel *channel, struct mmc_format *format);
};

struct mmc_channel *singleIterateInputChannels(struct mmc_filter *filter, int *iter);
int singleAcquireInputChannel(struct mmc_channel *channel);
int singleReleaseInputChannel(struct mmc_channel *channel);
int singleAcquireOutputChannel(struct mmc_channel *channel);
int singleReleaseOutputChannel(struct mmc_channel *channel);

struct mmc_channel *MmcPassiveSingleIterateInputChannels(struct mmc_filter *filter, int *iter)
{
    return singleIterateInputChannels(filter, iter);
}

int MmcPassiveAcquireInputChannel(struct mmc_channel *channel)
{
    channel->flags |= 0x20;
    return singleAcquireInputChannel(channel);
}

int MmcPassiveReleaseInputChannel(struct mmc_channel *channel)
{
    return singleReleaseInputChannel(channel);
}

int MmcPassiveRateInputFormat(struct mmc_channel *channel, void *format, int *rating)
{
    return 0;
}

int MmcPassiveSetInputFormat(struct mmc_channel *channel, void *format)
{
    return 0xfb4;
}

int MmcPassiveSetMediaOutput(struct mmc_channel *channel, void *output)
{
    channel->flags |= 2;
    return 0;
}

int MmcPassiveSetInputChannelMemoryPool(struct mmc_channel *channel, void *pool)
{
    if (!(channel->flags & 1))
        return 0xfa9;
    if (!(channel->flags & 2))
        return 0xfac;
    return 0;
}

struct mmc_channel *MmcPassiveSingleIterateOutputChannels(struct mmc_filter *filter, int *iter)
{
    struct mmc_channel *input;
    struct mmc_channel *peer;

    if (filter == NULL || filter->output == NULL || iter == NULL || *iter != 0)
        return NULL;
    *iter = 1;
    input = filter->input;
    if (input != NULL && (input->flags & 2) && (peer = input->peer) != NULL) {
        filter->output->x478 = peer->x478;
        filter->output->x474 = peer->x474;
        filter->output->format = peer->format;
        filter->output->format.state = 2;
        filter->output->format.x430 = 0;
        if (peer->flags & 4)
            filter->output->flags |= 4;
    }
    return filter->output;
}

int MmcPassiveAcquireOutputChannel(struct mmc_channel *channel)
{
    struct mmc_channel *input;

    if (channel == NULL || channel->owner == NULL)
        return EINVAL;
    channel->flags |= 0x20;
    input = channel->owner->input;
    if (input != NULL && (input->flags & 2))
        return singleAcquireOutputChannel(channel);
    return 0xfac;
}

int MmcPassiveReleaseOutputChannel(struct mmc_channel *channel)
{
    return singleReleaseOutputChannel(channel);
}

int MmcPassiveIterateOutputFormats(struct mmc_channel *channel, void *iter, void *format)
{
    struct mmc_filter *owner;
    struct mmc_channel *input;
    struct mmc_media_output *mo;

    if (channel != NULL && (owner = channel->owner) != NULL && iter != NULL && format != NULL
        && (input = owner->input) != NULL && (input->flags & 2) && input->peer != NULL
        && input->peer->owner != NULL) {
        mo = AoGetInterface(input->peer->owner->ctrl, "MediaOutput", 101, 0);
        if (mo != NULL)
            return mo->iterate_formats(input->peer, iter, format);
    }
    return 0;
}

int MmcPassiveAcceptVerifyOutputFormats(struct mmc_channel *channel, void *formats, void *result)
{
    struct mmc_channel *input;
    struct mmc_media_output *mo;

    input = channel->owner->input;
    if (input != NULL && (input->flags & 2) && input->peer != NULL && input->peer->owner != NULL) {
        mo = AoGetInterface(input->peer->owner->ctrl, "MediaOutput", 101, 0);
        if (mo != NULL)
            return mo->accept_verify_formats(input->peer, formats, result);
    }
    return 0;
}

int MmcPassiveSetOutputFormat(struct mmc_channel *channel, struct mmc_format *format)
{
    struct mmc_channel *input;
    struct mmc_media_output *mo;
    int rc;

    input = channel->owner->input;
    if (input != NULL && (input->flags & 2)) {
        if (input->peer != NULL && input->peer->owner != NULL) {
            mo = AoGetInterface(input->peer->owner->ctrl, "MediaOutput", 101, 0);
            if (mo != NULL) {
                rc = mo->set_format(input->peer, format);
                if (rc == 0) {
                    channel->format = *format;
                    channel->format.state = 2;
                    channel->flags |= 8;
                }
            } else {
                rc = 0xfb5;
            }
        } else {
            rc = EINVAL;
        }
    } else {
        rc = 0xfac;
    }
    return rc;
}

int MmcPassiveSetOutputMemoryPool(struct mmc_channel *channel, void *pool)
{
    if (!(channel->flags & 1))
        return 0xfae;
    if (!(channel->flags & 8))
        return 0xfb1;
    return 0;
}
