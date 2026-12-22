#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "videotest.h"

extern char *standardNames[] __asm__("d_08045264");
extern char *modeNames[] __asm__("d_08045254");
extern char *viewportNames[] __asm__("d_0804522c");

int main(int argc, char **argv)
{
    char *options;
    char *value;
    int errors = 0;
    int init = 0;
    int fade = 0;
    Parameter parameter = {0, 0};
    int update = 0;
    int ok = 1;
    int c;

    if (argc <= 1) {
        printUsage();
        exit(1);
    }
    if (!openDevice(deviceName))
        perror(openFailed);
    while ((c = getopt(argc, argv, "n:C:c:h:b:s:Siwp:xtT:l:g:d:D:m:fv:u")) != -1) {
        switch (c) {
        case 'i':
            init = 1;
            break;
        case 'v':
            layerIndex = strtoul(optarg, NULL, 0);
            break;
        case 'l':
            layerEnabled = strtoul(optarg, NULL, 0);
            break;
        case 'f':
            init = 1;
            fade = 1;
            break;
        case 'g':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_CAPTURE, &parameter, sizeof(parameter));
            printf("capture video: %d\n", parameter.value);
            break;
        case 'D':
            displayIndex = strtoul(optarg, NULL, 0);
            break;
        case 'w':
            update = 1;
            printf(" wait for sync\n");
            break;
        case 'p':
            processorIndex = strtoul(optarg, NULL, 0);
            standard.processor = processorIndex;
            inputViewport.processor = processorIndex;
            parameter.processor = processorIndex;
            mode.processor = processorIndex;
            printf("set VP: %d\n", processorIndex);
            break;
        case 'd':
            options = optarg;
            while (*options != '\0') {
                switch (getsubopt(&options, viewportNames, &value)) {
                case 0:
                    if (value == NULL) {
                        errors++;
                    } else {
                        outputViewport.x = strtol(value, NULL, 0);
                        outputSet = 1;
                    }
                    break;
                case 1:
                    if (value == NULL) {
                        errors++;
                    } else {
                        outputViewport.y = strtol(value, NULL, 0);
                        outputSet = 1;
                    }
                    break;
                case 2:
                    if (value == NULL) {
                        errors++;
                    } else {
                        outputViewport.w = strtol(value, NULL, 0);
                        outputSet = 1;
                    }
                    break;
                case 3:
                    if (value == NULL) {
                        errors++;
                    } else {
                        outputViewport.h = strtol(value, NULL, 0);
                        outputSet = 1;
                    }
                    break;
                case 8:
                    askViewport = 1;
                    break;
                case 4:
                    if (value == NULL) {
                        errors++;
                    } else {
                        inputViewport.x = strtol(value, NULL, 0);
                        inputSet = 1;
                    }
                    break;
                case 5:
                    if (value == NULL) {
                        errors++;
                    } else {
                        inputViewport.y = strtol(value, NULL, 0);
                        inputSet = 1;
                    }
                    break;
                case 6:
                    if (value == NULL) {
                        errors++;
                    } else {
                        inputViewport.w = strtol(value, NULL, 0);
                        inputSet = 1;
                    }
                    break;
                case 7:
                    if (value == NULL) {
                        errors++;
                    } else {
                        inputViewport.h = strtol(value, NULL, 0);
                        inputSet = 1;
                    }
                    break;
                default:
                    errors++;
                    printf("error: invalid viewport\n");
                    break;
                }
            }
            break;
        case 'n':
            options = optarg;
            switch (getsubopt(&options, standardNames, &value)) {
            case 0:
                standardSet = 1;
                standard.value = 2;
                printf("set standard: NTSC\n");
                break;
            case 1:
                standardSet = 1;
                standard.value = 1;
                printf("set standard: PAL\n");
                break;
            default:
                errors = 1;
                printf("error: invalid standard\n");
                break;
            }
            ok = devctlVideoCtrl(DCMD_VIDEO_STANDARD, &standard, sizeof(standard));
            break;
        case 'b':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_BRIGHTNESS, &parameter, sizeof(parameter));
            printf("set brightness: %d\n", parameter.value);
            break;
        case 'c':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_CONTRAST, &parameter, sizeof(parameter));
            printf("set contrast: %d\n", parameter.value);
            break;
        case 'C':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_SATURATION, &parameter, sizeof(parameter));
            printf("set saturation: %d\n", parameter.value);
            break;
        case 'h':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_HUE, &parameter, sizeof(parameter));
            printf("set hue: %d\n", parameter.value);
            break;
        case 's':
            parameter.value = strtoul(optarg, NULL, 0);
            ok = devctlVideoCtrl(DCMD_VIDEO_SOURCE, &parameter, sizeof(parameter));
            printf("set source: %d\n", parameter.value);
            break;
        case 'm':
            options = optarg;
            switch (getsubopt(&options, modeNames, &value)) {
            case 0:
                mode.value = 0;
                ok = devctlVideoCtrl(DCMD_VIDEO_MODE, &mode, sizeof(mode));
                printf("set mode: BOB\n");
                break;
            case 1:
                mode.value = 1;
                ok = devctlVideoCtrl(DCMD_VIDEO_MODE, &mode, sizeof(mode));
                printf("set mode: WEAVE\n");
                break;
            case 2:
                mode.value = 2;
                ok = devctlVideoCtrl(DCMD_VIDEO_MODE, &mode, sizeof(mode));
                printf("set mode: ODD ONLY\n");
                break;
            default:
                errors++;
                printf("error: invalid mode\n");
                break;
            }
            break;
        case 'x': {
            Parameter status;
            int apply;
            unsigned processor;
            unsigned source;

            printf("scanning inputs...\n");
            apply = 0;
            for (processor = 0; processor <= 1; processor++) {
                printf("Videoprocessor %d\n", processor);
                status.processor = processor;
                for (source = 0; source <= 5; source++) {
                    status.value = source;
                    if (devctlVideoCtrl(DCMD_VIDEO_SOURCE, &status, sizeof(status))
                        && devctlVideoCtrl(DCMD_VIDEO_UPDATE, &apply, sizeof(apply))) {
                        delay(300);
                        status.value = 0;
                        if (devctlVideoCtrl(DCMD_VIDEO_STATUS, &status, sizeof(status))) {
                            if (status.value != 0) {
                                printf("  status src: %d ", source);
                                if ((status.value & 0xf0) != 0xf0) {
                                    if (status.value & 0x10) {
                                        printf("SYNC_LOCKED ");
                                        if (status.value & 0x20)
                                            printf("COLOR_DETECTED ");
                                        if ((status.value & 0x300) != 0x300) {
                                            if ((status.value & 0x300) == 0)
                                                printf("50Hz ");
                                            if ((status.value & 0x300) == 0x100)
                                                printf("60Hz ");
                                        }
                                        if ((status.value & 0xf000000) != 0xf000000) {
                                            if ((status.value & 0xf000000) == 0)
                                                printf("NTSC_M ");
                                            if ((status.value & 0xf000000) == 0x4000000)
                                                printf("PAL_B/G/H/I/D ");
                                        }
                                    } else {
                                        printf("--- ");
                                    }
                                }
                            } else {
                                printf("--- ");
                            }
                            printf("\n");
                        }
                    }
                    delay(1000);
                }
            }
            break;
        }
        case 't':
            printf("tests...\n");
            testRamps();
            break;
        case 'T':
            duration = strtoul(optarg, NULL, 0);
            printf("video duration: %d sec\n", duration);
            break;
        case 'S':
            ok = devctlVideoCtrl(DCMD_VIDEO_STATUS, &parameter, sizeof(parameter));
            printf("\nget status: ");
            if ((parameter.value & 0xf0) != 0xf0) {
                if (parameter.value & 0x10)
                    printf("SYNC_LOCKED ");
                if (parameter.value & 0x20)
                    printf("COLOR_DETECTED ");
            }
            if ((parameter.value & 0x300) != 0x300) {
                if ((parameter.value & 0x300) == 0)
                    printf("50Hz ");
                if ((parameter.value & 0x300) == 0x100)
                    printf("60Hz ");
            }
            if ((parameter.value & 0xf000000) != 0xf000000) {
                if ((parameter.value & 0xf000000) == 0)
                    printf("NTSC_M ");
                if ((parameter.value & 0xf000000) == 0x4000000)
                    printf("PAL_B/G/H/I/D ");
            }
            printf("\n");
            break;
        case 'u':
            forceUpdate = 1;
            break;
        default:
            errors++;
            break;
        }
        if (errors) {
            printUsage();
            exit(1);
        }
        if (ok != 1) {
            perror(devctlError);
            exit(1);
        }
    }
    if (errors) {
        Parameter status;

        devctlVideoCtrl(DCMD_VIDEO_STATUS, &status, sizeof(status));
    }
    if (init || inputSet || standardSet) {
        if (!inputSet) {
            if (standard.value == 2) {
                inputViewport.x = 0;
                inputViewport.y = 0;
                inputViewport.w = 720;
                inputViewport.h = 480;
                inputDimension.w = 720;
                inputDimension.h = 486;
            } else {
                inputViewport.x = 0;
                inputViewport.y = 0;
                inputViewport.w = 720;
                inputViewport.h = 576;
                inputDimension.w = 720;
                inputDimension.h = 576;
            }
        } else {
            if (standard.value == 2) {
                inputDimension.w = 720;
                inputDimension.h = 486;
            } else {
                inputDimension.w = 720;
                inputDimension.h = 576;
            }
            inputViewport.w -= inputViewport.x;
            inputViewport.h -= inputViewport.y;
        }
        setInputViewport(1, inputViewport);
    }
    if (forceUpdate | init) {
        if (devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update)) != 1) {
            perror(devctlError);
            exit(1);
        }
    }
    if (init) {
        initGF();
        usleep(64000);
        updateLayer();
        if (askViewport)
            enterViewport();
        if (fade)
            fadeVideo();
    }
    if (duration != -1) {
        printf("waiting for %d seconds...\n", duration);
        sleep(duration);
        if (initialized) {
            gf_layer_disable(layer);
            gf_layer_update(layer, 0);
            gf_vcap_disable(vcap);
            gf_vcap_update(vcap, 0);
        }
    }
    if (initialized) {
        gf_layer_detach(layer);
        gf_vcap_detach(vcap);
    }
    printf("\ndone\n");
    return 0;
}
