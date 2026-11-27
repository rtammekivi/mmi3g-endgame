#include "mmf.h"

int MmfGetGraphClock(struct mmf_graph *graph, void **clock, void **timebase)
{
    if (graph == NULL || graph->clock == NULL || clock == NULL || timebase == NULL)
        return EINVAL;
    if (graph->sync != NULL)
        *timebase = graph->sync;
    else if (graph->timebase != NULL)
        *timebase = graph->timebase;
    else
        return EINVAL;
    *clock = graph->clock;
    return 0;
}

int MmfGetGraphParams(struct mmf_graph *graph, void **params)
{
    if (graph == NULL || params == NULL)
        return EINVAL;
    *params = graph->params;
    return 0;
}

char *MmfGetGraphString(struct mmf_graph *graph, const char *name)
{
    char **p;
    char *s;
    int len;

    if (graph != NULL && name != NULL && (p = graph->strings) != NULL) {
        len = strlen(name) + 1;
        for (s = *p++; s; s = *p++) {
            if (memcmp(s, name, len) == 0)
                return s + len;
        }
    }
    return NULL;
}

int MmfGetInputStream(struct mmf_filter *filter, void **stream)
{
    if (filter == NULL || filter->input == NULL || stream == NULL)
        return EINVAL;
    if (!(filter->flags & 0x10) || filter->input->instream == NULL)
        return 0xfa1;
    *stream = filter->input->instream;
    return 0;
}

void *MmfGetStreamerInterface(void *ctrl, const char *name, int version, int index)
{
    if (ctrl == NULL || name == NULL)
        return NULL;
    return AoGetInterface(ctrl, name, version, index);
}

int MmfAllocateReadlist(struct mmf_readlist **out, struct mmf_filter *filter, int nlists, int nentries)
{
    struct mmf_readlist *rl;
    int i;
    int j;

    if (out == NULL || filter == NULL || filter->input == NULL)
        return EINVAL;
    if (nlists <= 0 || nentries <= 0)
        return 37;
    if (!(filter->flags & 0x10) || filter->input->outstream == NULL)
        return 0xfa1;
    rl = calloc(1, sizeof *rl);
    if (rl == NULL)
        return ENOMEM;
    rl->nlists = nlists;
    rl->nentries = nentries;
    rl->current = 0;
    rl->lists = calloc(nlists, sizeof *rl->lists);
    if (rl->lists == NULL) {
        free(rl);
        return ENOMEM;
    }
    rl->entries = calloc(nlists * nentries, sizeof *rl->entries);
    if (rl->entries == NULL) {
        free(rl->lists);
        free(rl);
        return ENOMEM;
    }
    j = 0;
    for (i = 0, j = 0; i < nlists; i++, j += nentries) {
        rl->lists[i].owner = rl;
        rl->lists[i].entries = &rl->entries[j];
        rl->lists[i].size = nentries;
        rl->lists[i].count = 0;
    }
    rl->stream = filter->input->outstream;
    rl->filter = filter;
    rl->reader = AoGetInterface(rl->stream->ctrl, "MediaListReader", 100, 0);
    if (rl->reader == NULL) {
        free(rl->lists);
        free(rl->entries);
        free(rl);
        return 0xfba;
    }
    rl->maker = AoGetInterface(rl->filter->output->ctrl, "MediaListMaker", 100, 0);
    if (rl->maker == NULL) {
        free(rl->lists);
        free(rl->entries);
        free(rl);
        return 0xfbb;
    }
    *out = rl;
    return 0;
}

int MmfFreeReadlist(struct mmf_readlist *rl)
{
    if (rl == NULL)
        return EINVAL;
    free(rl->lists);
    free(rl->entries);
    free(rl);
    return 0;
}

int MmfAcquireReadList(struct mmf_readlist *rl, struct mmf_list **list)
{
    if (rl == NULL || rl->lists == NULL || rl->entries == NULL || rl->stream == NULL
        || rl->filter == NULL || rl->reader == NULL || rl->maker == NULL)
        return EINVAL;
    rl->lists[rl->current].size = rl->nentries;
    rl->lists[rl->current].count = 0;
    *list = &rl->lists[rl->current];
    rl->current++;
    if (rl->current >= rl->nlists)
        rl->current = 0;
    return 0;
}

int MmfGetNextReadList(struct mmf_readlist *rl, int arg)
{
    void *list;
    int rc;

    if (rl == NULL || rl->lists == NULL || rl->entries == NULL || rl->stream == NULL
        || rl->filter == NULL || rl->reader == NULL || rl->maker == NULL)
        return EINVAL;
    rc = rl->maker->make(rl->filter, &list, arg);
    if (rc == 0)
        rc = rl->reader->next(rl->stream, list);
    return rc;
}

int MmfStreamerSetListMode(struct mmf_readlist *rl, unsigned mode)
{
    int rc;

    if (rl == NULL || rl->lists == NULL || rl->entries == NULL || rl->stream == NULL
        || rl->filter == NULL || rl->reader == NULL || rl->maker == NULL)
        return EINVAL;
    if (mode <= 1) {
        rc = MmfGetNextReadList(rl, 0);
        if (rc == 0)
            rc = rl->reader->set_mode(rl->stream, mode);
    } else {
        rc = EINVAL;
    }
    return rc;
}
