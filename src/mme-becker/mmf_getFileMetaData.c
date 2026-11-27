#include "sync.h"

struct mmf_meta_ops {
    void *f0;
    void (*close)(void *h);
};

struct mmf_file_ops {
    void *f0;
    void (*close)(void *f);
};

struct mmf_file {
    void *f0;
    struct mmf_file_ops *ops;
};

struct mmf_fourcc {
    const char *name;
    int code;
    int id;
};

extern struct mmf_fourcc mmf_fourccs[];
__asm__("\t.set mmf_fourccs, 0x08228080");

struct mmf_file *AoOpenFilespec(const char *path, const char *mode);
struct mmf_meta_ops *AoFindMetadataParser(struct mmf_file *f, void **h);
int getFileField(struct mmf_meta_ops *ops, void *h, struct mmf_file *f, const char *name, const char *key, char *buf, unsigned size);

int mmf_getFileMetaData(void *db, struct md *md, const char *path)
{
    int rc = 0;
    struct mmf_file *f;
    struct mmf_meta_ops *ops;
    char buf[50];
    void *h;
    int code;
    int i;

    if (strrchr(path, '/') == NULL) {
        MME_VLOG(0, 3, "mmf_getFileMetaData", 110, 1, "Failed to get filename from path '%s'", path);
        return -1;
    }
    if ((f = AoOpenFilespec(path, "rb")) == NULL) {
        MME_VLOG(0, 3, "mmf_getFileMetaData", 116, 1, "Failed to open %s. '%s'", path, strerror(errno));
        return -1;
    }
    if ((ops = AoFindMetadataParser(f, &h)) != NULL) {
        getFileField(ops, h, f, "title", "Name", md->title, 1024);
        getFileField(ops, h, f, "artist", "Artist", md->artist, 1024);
        getFileField(ops, h, f, "composer", "Composer", md->composer, 1024);
        getFileField(ops, h, f, "album", "Album", md->album, 1024);
        getFileField(ops, h, f, "genre", "Genre", md->genre, 1024);
        getFileField(ops, h, f, "comment", "Comment", md->description, 1024);
        if (getFileField(ops, h, f, "year", "Year", buf, sizeof(buf)))
            md->year = atoi(buf);
        if (getFileField(ops, h, f, "duration", "Duration", buf, sizeof(buf))) {
            md->f32 = strtoull(buf, NULL, 0);
            md->f32 = md->f32 / 1000;
        }
        if (getFileField(ops, h, f, "bitrate", "Bitrate", buf, sizeof(buf)))
            md->bitrate = strtoull(buf, NULL, 0);
        if (getFileField(ops, h, f, "samplerate", "Samplerate", buf, sizeof(buf)))
            md->samplerate = strtoull(buf, NULL, 0);
        if (getFileField(ops, h, f, "channels", "Channels", buf, sizeof(buf)))
            md->num_channels = strtoull(buf, NULL, 0);
        if (getFileField(ops, h, f, "track", "Track", buf, sizeof(buf))
                || getFileField(ops, h, f, "track number", "Track Number", buf, sizeof(buf)))
            md->tracknum = atoi(buf);
        if (getFileField(ops, h, f, "disc", "Disc", buf, sizeof(buf))
                || getFileField(ops, h, f, "disc number", "Disc Number", buf, sizeof(buf))
                || getFileField(ops, h, f, "disk number", "Disk Number", buf, sizeof(buf)))
            md->discnum = atoi(buf);
        if (getFileField(ops, h, f, "fourcc", "Fourcc", buf, sizeof(buf))) {
            code = atol(buf);
            for (i = 0; mmf_fourccs[i].id != 0 && code != mmf_fourccs[i].code; i++)
                ;
            md->f80 = mmf_fourccs[i].id;
        }
        if (getFileField(ops, h, f, "Protected", "Protected", buf, sizeof(buf))) {
            md->f104 = 0;
            if (buf[0] != 0 && buf[1] == 0)
                md->f104 = atoi(buf);
        }
        ops->close(h);
        rc = 1;
    }
    f->ops->close(f);
    return rc;
}
