#include "aoi_private.h"

static void NoLogger(int32_t, const char *, va_list)
{
}

static AoLogger_t *logger = NoLogger;

void AoLog(int32_t level, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    logger(level, fmt, ap);
    va_end(ap);
}

void AoLogv(int32_t level, const char *fmt, va_list ap)
{
    logger(level, fmt, ap);
}

AoLogger_t *AoSetLogger(AoLogger_t *l)
{
    AoLogger_t *old = logger;

    logger = l;
    return old;
}

const AOICtrl_t *AoFindMime(const char *mimetype, int32_t *rating, const char *oiface, int32_t version)
{
    int32_t cookie;
    AOMimetypeInspector *insp;
    const AOICtrl_t *ctrl, *best;
    int32_t r, br;

    best = 0;
    br = 0;
    cookie = 0;
    while ((ctrl = AoIterateHoldGet("AOMimetypeInspector", AOMIMETYPEINSPECTOR_VERSION, &cookie, (void **)&insp)) != 0) {
        if (oiface && AoGetInterface(ctrl, oiface, version, 0) == 0) {
            AoRelease(ctrl);
            continue;
        }
        r = insp->RateMimetype(mimetype);
        if (r > br) {
            if (best)
                AoRelease(best);
            br = r;
            best = ctrl;
        } else {
            AoRelease(ctrl);
        }
    }
    if (best == 0)
        return 0;
    if (rating)
        *rating = br;
    return best;
}

const AOICtrl_t *AoFindExt(const char *ext, int32_t *rating, const char *oiface, int32_t version)
{
    int32_t cookie;
    AOExtInspector *insp;
    const AOICtrl_t *ctrl, *best;
    int32_t r, br;

    best = 0;
    br = 0;
    cookie = 0;
    while ((ctrl = AoIterateHoldGet("AOExtInspector", AOEXTINSPECTOR_VERSION, &cookie, (void **)&insp)) != 0) {
        if (oiface && AoGetInterface(ctrl, oiface, version, 0) == 0) {
            AoRelease(ctrl);
            continue;
        }
        r = insp->RateExtension(ext);
        if (r > br) {
            if (best)
                AoRelease(best);
            br = r;
            best = ctrl;
        } else {
            AoRelease(ctrl);
        }
    }
    if (best == 0)
        return 0;
    if (rating)
        *rating = br;
    return best;
}

const AOICtrl_t *AoFindStreams(AOIStream_t *stream, int32_t *rating, const char *oiface, int32_t version)
{
    int32_t cookie;
    AOStreamInspector *insp;
    const AOICtrl_t *ctrl, *best;
    int32_t r, br;

    best = 0;
    br = 0;
    cookie = 0;
    if (stream == 0)
        return 0;
    while ((ctrl = AoIterateHoldGet("AOStreamInspector", AOSTREAMINSPECTOR_VERSION, &cookie, (void **)&insp)) != 0) {
        if (oiface && AoGetInterface(ctrl, oiface, version, 0) == 0) {
            AoRelease(ctrl);
            continue;
        }
        r = insp->RateStream(stream);
        if (r > br) {
            if (best)
                AoRelease(best);
            br = r;
            best = ctrl;
        } else {
            AoRelease(ctrl);
        }
    }
    if (best == 0)
        return 0;
    if (rating)
        *rating = br;
    return best;
}

const AOICtrl_t *AoFindFormats(const AODataFormat_t *fmt, int32_t *rating, const char *oiface, int32_t version)
{
    int32_t cookie;
    AOFormatInspector *insp;
    const AOICtrl_t *ctrl, *best;
    int32_t r, br;

    best = 0;
    br = 0;
    cookie = 0;
    while ((ctrl = AoIterateHoldGet("AOFormatInspector", AOFORMATINSPECTOR_VERSION, &cookie, (void **)&insp)) != 0) {
        if (oiface && AoGetInterface(ctrl, oiface, version, 0) == 0) {
            AoRelease(ctrl);
            continue;
        }
        r = insp->RateFormat(fmt);
        if (r > br) {
            if (best)
                AoRelease(best);
            br = r;
            best = ctrl;
        } else {
            AoRelease(ctrl);
        }
    }
    if (best == 0)
        return 0;
    if (rating)
        *rating = br;
    return best;
}

AOIStream_t *AoOpenFilespec(const char *fspec, const char *mode)
{
    int32_t cookie;
    AOStreamer *s;
    const AOICtrl_t *ctrl;
    AOIStream_t *st;

    cookie = 0;
    while ((ctrl = AoIterateHoldGet("AOStreamer", AOSTREAMER_VERSION, &cookie, (void **)&s)) != 0) {
        if ((st = s->Open(fspec, mode)) != 0) {
            if (st->ctrl == 0)
                st->ctrl = ctrl;
            else
                AoRelease(ctrl);
            return st;
        }
        AoRelease(ctrl);
    }
    return 0;
}

void *AoFindMetadataParser(const char *name, int32_t *ctx)
{
    int32_t cookie;
    AOMetadataParser *p;
    const AOICtrl_t *ctrl;
    int32_t r;

    cookie = 0;
    while ((ctrl = AoIterateHoldGet("AOMetadataParser", 100, &cookie, (void **)&p)) != 0) {
        if ((r = p->Rate(name)) != 0) {
            *ctx = r;
            return p;
        }
        AoRelease(ctrl);
    }
    return 0;
}
