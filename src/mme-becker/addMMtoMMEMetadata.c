#include "mmeint.h"

struct mm_metadata {
    char *str[6];
    char pad18[0x28];
    uint16_t track;
    uint16_t pad42;
    uint16_t disc;
    uint16_t year;
};

struct mm_mediainfo {
    char pad0[0x20];
    uint32_t duration;
    uint32_t bitrate;
    uint64_t size;
    uint8_t channels;
};

struct mme_metadata_info {
    char pad0[0x20];
    uint64_t size;
    uint64_t track;
    uint64_t year;
    uint64_t pad38;
    uint64_t disc;
    uint64_t duration;
    uint64_t pad50;
    uint64_t channels;
    uint64_t bitrate;
    uint64_t pad68;
    char title[0x400];
    char artist[0x400];
    char genre[0x400];
    char composer[0x400];
    char album[0x400];
    char comment[0x400];
};

int addMMtoMMEMetadata(struct mm_metadata *mm, struct mm_mediainfo *info, struct mme_metadata_info *out)
{
    int i;

    if (out == NULL || (mm == NULL && info == NULL))
        return -1;
    if (info) {
        out->duration = info->duration;
        out->bitrate = info->bitrate;
        out->channels = info->channels;
        out->size = info->size;
    }
    if (mm) {
        out->track = mm->track;
        out->disc = mm->disc;
        out->year = mm->year;
        for (i = 0; i < 6; i++) {
            const char *str = mm->str[i];

            if (str) {
                switch (i) {
                case 0:
                    strncpy(out->title, str, sizeof out->title);
                    break;
                case 1:
                    strncpy(out->artist, str, sizeof out->artist);
                    break;
                case 2:
                    strncpy(out->album, str, sizeof out->album);
                    break;
                case 3:
                    strncpy(out->genre, str, sizeof out->genre);
                    break;
                case 4:
                    strncpy(out->composer, str, sizeof out->composer);
                    break;
                case 5:
                    strncpy(out->comment, str, sizeof out->comment);
                    break;
                default:
                    if (verbose > 0)
                        MME_LOG(3, "addMMtoMMEMetadata", 101, 1, "Unhandled string index %d->%s", i, str);
                    break;
                }
            }
        }
    }
    return 0;
}
