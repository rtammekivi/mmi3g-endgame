/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;

struct Mp4MoovAtom;

struct Mp4Atom {
    u32 type;
    char pad[60];
    void (*destroy)(Mp4Atom *a);
    int (*set_movie)(Mp4Atom *a, struct Mp4Movie *m);
};

struct Mp4InStream {
    u32 available;
    u32 debug;
};

struct Mp4Movie {
    u32 refs;
    u32 x4;
    Mp4InStream *stream;
    Mp4MoovAtom *moov;
    Mp4Atom *mdat;
};

int mp4_parse_atom(Mp4InStream *s, Mp4Atom **out) __asm__("FUN_081374e0");

int mp4_movie_parse(Mp4Movie **out, Mp4Movie *movie, u32 flags) __asm__("FUN_08130ea0");
int mp4_movie_parse(Mp4Movie **out, Mp4Movie *movie, u32 flags)
{
    int err;
    Mp4Atom *atom;
    int done;
    if (movie == 0 || movie->stream == 0) {
        err = -2;
        goto bail;
    }
    movie->stream->debug = flags & 1;
    done = 0;
    do {
        err = mp4_parse_atom(movie->stream, &atom);
        if (err == 1) {
            err = 0;
            break;
        }
        if (err)
            goto bail;
        if (atom->type == 0x6d6f6f76) {
            if (movie->moov) {
                err = -6;
                goto bail;
            }
            atom->set_movie(atom, movie);
            movie->moov = (Mp4MoovAtom *)atom;
        } else if (atom->type == 0x6d646174) {
            if (movie->mdat == 0)
                movie->mdat = atom;
        } else {
            atom->destroy(atom);
            atom = 0;
        }
        if (movie->stream->available == 0)
            done = 1;
    } while (!done);
    if (err)
        goto bail;
    *out = movie;
bail:
    return err;
}
