#include <string.h>

#define classical_genre_count (*(int *)0x082282e4)
#define classical_genres (*(char ***)0x0822d8bc)

int gracenote_genre_is_classical(const char *genre)
{
    int i;

    for (i = 0; i < classical_genre_count; i++)
        if (strcmp(classical_genres[i], genre) == 0)
            return 1;
    return 0;
}
