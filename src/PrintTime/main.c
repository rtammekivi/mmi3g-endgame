/* cflags: -O0 -fno-builtin */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include <time.h>

int main(int argc, char **argv)
{
    uint64_t start, end;

    ClockTime(CLOCK_MONOTONIC, NULL, &start);
    if (argc > 2 && strncmp(argv[1], "-d", 2) == 0) {
        slogf(10000, _SLOG_DEBUG1, "PT\t%30.30s\t%10.10lld\n", argv[2], start / 1000000);
    } else {
        system(argv[1]);
        ClockTime(CLOCK_MONOTONIC, NULL, &end);
        slogf(10000, _SLOG_DEBUG1, "PT\t%30.30s\t%10.10lld\t%6.6lld\n", argv[1], start / 1000000,
              (end - start) / 1000000);
    }
    return 0;
}
