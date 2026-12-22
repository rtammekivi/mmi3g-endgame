#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "options.h"

extern hal_options_t halOptions __asm__("d_08052068");
extern options_t options __asm__("d_0805207c");

void optionsInit(void)
{
    options.level = 0;
    options.channels = 1;
    options.priority = 21;
    options.print = 0;
    options.instance = 0;
    options.protocol = 0x10;
    strcpy(options.name, "ipc");
    halOptions.vendorId = 0x10ee;
    halOptions.deviceId = 0x7007;
    halOptions.offset = 0x3000;
    halOptions.bar = 0;
    halOptions.intr = -1;
}

options_t *optionsGet(void)
{
    return &options;
}

hal_options_t *halOptionsGet(void)
{
    return &halOptions;
}

void optionsParse(int argc, char **argv)
{
    int first = 1;
    unsigned val;

    while (optind < argc) {
        switch (getopt(argc, argv, "vc:n:t:i:p:P:V:D:A:B:I:")) {
        case 'c':
            sscanf(optarg, "%i", &options.channels);
            break;
        case 'v':
            if (first == 1) {
                first = 0;
                options.level = 0;
            }
            options.level++;
            break;
        case 't':
            sscanf(optarg, "%u", &val);
            if (val == 0)
                options.print = 0;
            else
                options.print = 1;
            break;
        case 'p':
            sscanf(optarg, "%u", &val);
            if (val == 2)
                options.protocol = 0x20;
            else
                options.protocol = 0x10;
            break;
        case 'n':
            sscanf(optarg, "%s", options.name);
            break;
        case 'i':
            sscanf(optarg, "%u", &options.instance);
            break;
        case 'V':
            sscanf(optarg, "%x", &halOptions.vendorId);
            break;
        case 'P':
            sscanf(optarg, "%i", &options.priority);
            break;
        case 'I':
            sscanf(optarg, "%i", &halOptions.intr);
            break;
        case 'D':
            sscanf(optarg, "%x", &halOptions.deviceId);
            break;
        case 'B':
            sscanf(optarg, "%x", &halOptions.bar);
            break;
        case 'A':
            sscanf(optarg, "%x", &halOptions.offset);
            break;
        }
    }
}
