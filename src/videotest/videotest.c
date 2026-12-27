#include <ctype.h>
#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/states.h>
#include <time.h>
#include <unistd.h>

#include "videotest.h"

void printUsage(void)
{
    fprintf(stderr, "VideoTest  Version: 1.0\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "videotest [Options]\n");
    fprintf(stderr, "\n\nOptins:\n");
    fprintf(stderr, "-i                 initalizes GF display and capture unit\n");
    fprintf(stderr, "-v 0..n            set the video layer number\n");
    fprintf(stderr, "-l 0..1            enable/disable video layer\n");
    fprintf(stderr, "-g 0..1            enable/disable capture unit\n\n");
    fprintf(stderr, "-d x1,y1,x2,y2     set the size of the video viewport\n");
    fprintf(stderr, "                   e.g.x1=20,y2=20,x2=380,y2=220\n");
    fprintf(stderr, "-d xi1,yi1,xi2,yi2 set the size of the video input viewport\n");
    fprintf(stderr, "                   e.g.xi1=20,yi2=20,xi2=720,yi2=576\n");
    fprintf(stderr, "-d debug           set the size of the video viewport\n");
    fprintf(stderr, "                   via the stdin\n\n");
    fprintf(stderr, "-D 0..1            set display controller\n");
    fprintf(stderr, "-w                 wait for v-sync\n\n");
    fprintf(stderr, "-p 0..n            videoprocessor\n\n");
    fprintf(stderr, "-n NTSC,PAL        set norm/standard\n");
    fprintf(stderr, "-b -128..127       set Brightness\n");
    fprintf(stderr, "-c -128..127       set Contrast\n");
    fprintf(stderr, "-C -128..127       set ColorSaturation\n");
    fprintf(stderr, "-h -128..127       set Hue\n");
    fprintf(stderr, "-s 0..n            set Source of VP\n\n");
    fprintf(stderr, "-m BOB,WEAVE,      set bob or weave mode\n\n");
    fprintf(stderr, "   ODD_ONLY        \n\n");
    fprintf(stderr, "-u                 force update call\n");
    fprintf(stderr, "-S                 get Status\n");
    fprintf(stderr, "-x                 scan inputs\n");
    fprintf(stderr, "-t                 testprogamm (ramps,...)\n");
    fprintf(stderr, "-f                 fade video in/out\n\n");
    fprintf(stderr, "-T <seconds>       Show video for a certain time, then disable video\n");
    fprintf(stderr, "\n");
}

uint64_t getTimeout(int64_t milliseconds)
{
    uint64_t timeout = -1;

    if (milliseconds < 0)
        milliseconds = -1;
    if (milliseconds != -1) {
        ClockTime(CLOCK_MONOTONIC, NULL, &timeout);
        timeout += milliseconds * 1000000;
    }
    return timeout;
}

int openDevice(const char *name)
{
    int error;

    if (name == NULL)
        return 0;
    do {
        error = EOK;
        deviceFd = open(name, O_RDWR | O_CLOEXEC);
        if (deviceFd < 0)
            error = errno;
    } while (error == EINTR);
    if (error != EOK) {
        perror("open failed");
        return 0;
    }
    return 1;
}

int closeDevice(void)
{
    int error;

    do {
        error = EOK;
        if (close(deviceFd) < 0)
            error = errno;
    } while (error == EINTR);
    if (error == ENOSYS)
        error = EOK;
    if (error != EOK) {
        perror("close failed");
        return 0;
    }
    deviceFd = -1;
    return 1;
}

int devctlVideoCtrl(int command, void *data, int size)
{
    int ret = 0;
    uint64_t timeout = getTimeout(devctlTimeout);

    do {
        if (TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY | TIMER_ABSTIME, NULL, &timeout, NULL)
            >= 0)
            ret = devctl(deviceFd, command, data, size, NULL);
    } while (ret == EINTR);
    if (ret == ETIMEDOUT) {
        printf("devctl timeout");
        return 0;
    }
    if (ret != EOK) {
        perror("devctl failed");
        return 0;
    }
    return 1;
}

void updateLayer(void)
{
    if (initialized) {
        if (layerEnabled)
            gf_layer_enable(layer);
        else
            gf_layer_disable(layer);
        if (gf_layer_update(layer, 0) != 0)
            fprintf(stderr, "error in gf_layer_enable\n");
    }
}

void setInputViewport(int print, InputViewport viewport)
{
    inputDimension.processor = viewport.processor;
    if (print)
        printf("Set input dimension to width: %i height: %i\n", inputDimension.w, inputDimension.h);
    if (devctlVideoCtrl(DCMD_VIDEO_INPUT_DIMENSION, &inputDimension, sizeof(inputDimension)) != 1)
        perror("error: devctlVideoCtrl error");
    if (print)
        printf("Set input viewport to x: %i y: %i width: %i height: %i\n", viewport.x, viewport.y, viewport.w,
               viewport.h);
    if (devctlVideoCtrl(DCMD_VIDEO_INPUT_VIEWPORT, &viewport, sizeof(viewport)) != 1)
        perror("error: devctlVideoCtrl error");
}

void setOutputViewport(OutputViewport viewport, int print)
{
    Size size = {viewport.w, viewport.h};

    if (print)
        printf("Set output dimension to width: %i height: %i\n", size.w, size.h);
    gf_vcap_set_output_dimensions(vcap, size.w, size.h);
    if (gf_vcap_update(vcap, 0) != 0)
        fprintf(stderr, "gf_vcap_update error \n");
    if (print)
        printf("Set output viewport to x: %i y: %i width: %i height: %i\n", viewport.x, viewport.y, viewport.w,
               viewport.h);
    gf_layer_set_dst_viewport(layer, viewport.x, viewport.y, viewport.w - 1, viewport.h - 1);
    if (gf_layer_update(layer, 0) != 0)
        fprintf(stderr, "error in gf_layer_set_dst_viewport\n");
}

void initGF(void)
{
    gf_display_info_t info;
    gf_dev_t device;
    gf_display_t display;
    int i;

    if (gf_dev_attach(&device, NULL, NULL) != 0) {
        fprintf(stderr, "gf_dev_attach() failed\n");
        exit(1);
    }
    if (gf_display_attach(&display, device, displayIndex, &info) != 0) {
        fprintf(stderr, "gf_display_attach() failed\n");
        exit(1);
    }
    if (gf_vcap_attach(&vcap, device, displayIndex, 0) != 0) {
        fprintf(stderr, "gf_vcap_attach() failed\n");
        exit(1);
    }
    displayWidth = info.xres;
    displayHeight = info.yres;
    if (layerIndex != -1) {
        i = layerIndex;
        if (gf_layer_attach(&layer, display, i, duration >= 0 ? 0 : 4) != 0) {
            fprintf(stderr, "gf_layer_attach(#%d) failed\n", i);
            exit(1);
        }
        gf_layer_disable(layer);
        if (gf_layer_update(layer, 0) != 0)
            fprintf(stderr, "error in gf_layer_enable\n");
        gf_vcap_bind_to_layer(vcap, layer);
        if (gf_vcap_update(vcap, 0) == 0) {
            printf("showing video on layer #%d\n", i);
        } else {
            gf_layer_detach(layer);
            i = -1;
        }
    } else {
        for (i = info.nlayers - 1; i >= 0; i--) {
            if (gf_layer_attach(&layer, display, i, duration >= 0 ? 0 : 4) != 0) {
                fprintf(stderr, "gf_layer_attach(#%d) failed\n", i);
                exit(1);
            }
            gf_layer_disable(layer);
            if (gf_layer_update(layer, 0) != 0)
                fprintf(stderr, "error in gf_layer_enable\n");
            gf_vcap_bind_to_layer(vcap, layer);
            if (gf_vcap_update(vcap, 0) == 0) {
                printf("showing video on layer #%d\n", i);
                break;
            }
            gf_layer_detach(layer);
            __asm__ ("" : "+m" (layer));
        }
    }
    if (i < 0) {
        fprintf(stderr, "Unable to use any layer for video output\n");
        exit(1);
    }
    if (!outputSet) {
        outputViewport.x = 0;
        outputViewport.y = 0;
        outputViewport.w = displayWidth;
        outputViewport.h = displayHeight;
    } else {
        outputViewport.w -= outputViewport.x;
        outputViewport.h -= outputViewport.y;
    }
    setOutputViewport(outputViewport, 1);
    gf_vcap_enable(vcap);
    if (gf_vcap_update(vcap, 0) != 0)
        fprintf(stderr, "gf_vcap_update error \n");
    initialized = 1;
}

void rampParameter(int command)
{
    Parameter parameter;
    int update = 0;
    int length = 0;
    int i;
    int j;

    parameter.processor = processorIndex;
    for (i = -128; i <= 127; i++) {
        parameter.value = i;
        devctlVideoCtrl(command, &parameter, sizeof(parameter));
        devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update));
        for (j = 0; j < length; j++)
            printf("\b");
        length = printf("%d", i);
        fflush(stdout);
        delay(20);
    }
    parameter.value = 0;
    devctlVideoCtrl(command, &parameter, sizeof(parameter));
    devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update));
}

void testRamps(void)
{
    printf("ramps on video processor %d\n", processorIndex);
    printf("\nbrightness (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_BRIGHTNESS);
    printf("\nsaturation (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_SATURATION);
    printf("\ncontrast (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_CONTRAST);
    printf("\nhue (presss any key) ");
    fgetc(stdin);
    rampParameter(DCMD_VIDEO_HUE);
}

void moveViewport(void)
{
    struct timespec now;
    int targetX1 = 0;
    int targetY1 = 0;
    int targetX2 = displayWidth;
    int targetY2 = displayHeight;
    int x1 = 0;
    int y1 = 0;
    int x2 = displayWidth;
    int y2 = displayHeight;

    for (;;) {
        while (targetX1 != x1 || targetY1 != y1 || targetX2 != x2 || targetY2 != y2) {
            outputViewport.x = x1;
            outputViewport.y = y1;
            outputViewport.w = x2;
            outputViewport.h = y2;
            setOutputViewport(outputViewport, 0);
            if (targetX1 < x1)
                x1--;
            else if (targetX1 > x1)
                x1++;
            if (targetY1 < y1)
                y1--;
            else if (targetY1 > y1)
                y1++;
            if (targetX2 < x2)
                x2--;
            else if (targetX2 > x2)
                x2++;
            if (targetY2 < y2)
                y2--;
            else if (targetY2 > y2)
                y2++;
        }
        x1 = targetX1;
        y1 = targetY1;
        x2 = targetX2;
        y2 = targetY2;
        if (clock_gettime(CLOCK_REALTIME, &now) != 0)
            srand(123456789);
        else
            srand(now.tv_sec);
        do {
            targetX1 = rand() % displayWidth;
            targetX2 = rand() % displayWidth;
        } while (targetX1 + 5 > targetX2);
        do {
            targetY1 = rand() % displayHeight;
            targetY2 = rand() % displayHeight;
        } while (targetY1 + 5 > targetY2);
    }
}

static inline int isBelow(int value, int max)
{
    return value < max;
}

void enterViewport(void)
{
    char selection = ' ';
    char viewport = ' ';
    int value = 0;
    int ret = 0;
    int update = 0;
    int x1;
    int y1;
    int x2;
    int y2;

    while (toupper(selection) != 'A' && toupper(selection) != 'M') {
        printf("\nPlease select automatic (a) or manual mode (m) \n");
        scanf("%c", &selection);
        getchar();
    }
    if (toupper(selection) == 'M') {
        do {
            while (toupper(viewport) != 'I' && toupper(viewport) != 'O') {
                printf("Please select inputviewport (i) or ouputviewport (o) \n");
                scanf("%c", &viewport);
                getchar();
            }
            if (toupper(viewport) == 'I')
                printf("Set the position of the input viewport.\n");
            else
                printf("Set the position of the output viewport.\n");
            do {
                printf("Please enter x1 pos \n");
                ret = scanf("%d", &value);
                getchar();
                x1 = value;
            } while (ret == 0 && value >= 0 && isBelow(value, 10));
            do {
                printf("Please enter y1 pos \n");
                ret = scanf("%d", &value);
                getchar();
                y1 = value;
            } while (ret == 0 && value >= 0 && isBelow(value, 10));
            do {
                printf("Please enter x2 pos \n");
                ret = scanf("%d", &value);
                getchar();
                x2 = value;
            } while (ret == 0 && value >= 0 && isBelow(value, 10));
            do {
                printf("Please enter y2 pos \n");
                ret = scanf("%d", &value);
                y2 = value;
            } while (ret == 0 && value >= 0 && isBelow(value, 10));
            if (toupper(viewport) == 'I') {
                inputViewport.x = x1;
                inputViewport.y = y1;
                inputViewport.w = x2 - x1;
                inputViewport.h = y2 - y1;
                setInputViewport(1, inputViewport);
                devctlVideoCtrl(DCMD_VIDEO_UPDATE, &update, sizeof(update));
                setOutputViewport(outputViewport, 1);
            } else {
                outputViewport.x = x1;
                outputViewport.y = y1;
                outputViewport.w = x2 - x1;
                outputViewport.h = y2 - y1;
                setOutputViewport(outputViewport, 1);
            }
            getchar();
            selection = ' ';
            viewport = ' ';
        } while (selection);
    } else {
        printf("Set the position of the output viewport randomly.\n");
        moveViewport();
    }
}

void fadeVideo(void)
{
    gf_alpha_t alpha;
    int i;

    memset(&alpha, 0, sizeof(alpha));
    printf("fading video from bright to dark...\n");
    for (i = 255; i >= 0; i--) {
        alpha.mode = 0x40102;
        alpha.m1 = i;
        gf_layer_set_blending(layer, &alpha);
        gf_layer_update(layer, 0);
    }
    printf("fading video from dark to bright...\n");
    for (i = 0; i <= 254; i++) {
        alpha.mode = 0x40102;
        alpha.m1 = i;
        gf_layer_set_blending(layer, &alpha);
        gf_layer_update(layer, 0);
    }
}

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
        perror("open failed");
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
            perror("error: devctlVideoCtrl error");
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
            perror("error: devctlVideoCtrl error");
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
