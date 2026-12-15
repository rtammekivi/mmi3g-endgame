#include <stdio.h>

void usage(int argc, char *argv[])
{
    if (argv != NULL) {
        fprintf(stderr, "\n%s - Process launch manager (version core %d.%d.%d)\n", argv[0], 1, 2, 250);
        fprintf(stderr, "\n%s -c filename.cfg [options] &\n", argv[0]);
        fprintf(stderr, "\nOptions:\n");
        fprintf(stderr, " -c path      Full path to xml configuration file\n");
        fprintf(stderr, " -h           Help message\n");
        fprintf(stderr, " -o           Observe daemons\n");
        fprintf(stderr, " -p number    Set priority level of this process\n");
        fprintf(stderr, " -v           Increase verbosity level\n");
        fprintf(stderr, " -g           Send debug output to slog (default stderr)\n");
        fprintf(stderr, " -e           Send error output to slog (default stderr)\n");
        fprintf(stderr, " -d           Enable debug mode (default disabled)\n");
        fprintf(stderr, " -s           show status at termination on stdout\n");
        fprintf(stderr, "\nExamples:\n");
        fprintf(stderr, "%s -c filename.cfg -v &\n", argv[0]);
    }
}
