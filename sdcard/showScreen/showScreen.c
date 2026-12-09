#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "gf.h"
#include "img.h"
#include "GLayermanagerComponent.h"
#include "GLayermanagerHMI.h"

#define VERSION 0.4
#define SPLASH_CID 40
#define NUM_CIDS 3

typedef struct {
    gf_dev_t dev;
    gf_dev_info_t devInfo;
    gf_display_t display;
    gf_display_info_t displayInfo;
    gf_surface_t surface;
    img_lib_t ilib;
} tSplashScreen;

int img_lib_attach(img_lib_t *ilib);
int img_load_file(img_lib_t ilib, const char *path, const img_decode_callouts_t *callouts, img_t *img);

int displaySplashScreen(const char *file);
int stopSplashScreen(void);
static void usage(void);
static unsigned char getKeycode(unsigned char *msg);

static int ejectHandlerIpcHandle = -1;
static char *imageFile = "";
static int showTime;
static unsigned char lastMsg[256];

int main(int argc, char *argv[])
{
    char buf[256];
    int opt;
    int i;
    int timed = 0;
    int steady = 0;
    int keycode = 0;

    while ((opt = getopt(argc, argv, "vhst:k:")) != -1)
    {
        switch (opt)
        {
        case 't':
            showTime = atoi(optarg);
            timed = 1;
            break;
        case 'k':
            keycode = atoi(optarg);
            break;
        case 'h':
            usage();
            return 0;
        case 's':
            steady = 1;
            break;
        case 'v':
            printf("Version %1.1f\n", VERSION);
            return 1;
        case ':':
            printf("error: -%c without value\n\n", optopt);
            usage();
            return 1;
        case '?':
            usage();
            return 1;
        }
    }

    for (i = optind; i < argc; i++)
        imageFile = argv[i];

    if (showTime < 0)
    {
        puts("negative value. abort");
        usage();
        return -1;
    }

    if (imageFile == "")
    {
        puts("no image given. abort");
        usage();
        return -1;
    }

    if (open(imageFile, O_RDONLY) < 0)
    {
        puts("image not found");
        return -1;
    }

    stopSplashScreen();
    if (displaySplashScreen(imageFile) < 0)
        return -1;

    if (timed != 1)
    {
        if (steady == 1)
            return 0;

        ejectHandlerIpcHandle = open("/dev/ipc/ch8", O_RDONLY);
        if (ejectHandlerIpcHandle == -1)
            return -1;

        do
        {
            if (keycode == 0)
                puts("press any key");
            else
                printf("press key with keycode %d\n", keycode);
            read(ejectHandlerIpcHandle, buf, sizeof(buf));
        } while (keycode != 0 && getKeycode((unsigned char *)buf) != keycode);

        stopSplashScreen();
    }
    else
    {
        printf("wait for %d seconds\n", showTime);
        sleep(showTime);
        stopSplashScreen();
    }
    return 0;
}

static int img_load_file_to_surface(tSplashScreen *splash, const char *file, gf_surface_t dst, int x, int y)
{
    gf_surface_t surface;
    gf_context_t context;
    int err;

    if (splash == NULL)
        return -1;

    img_t img = {{{NULL, 0}}, 0, 0, 0, 0, NULL, 0, {0}};
    img.format = IMG_FMT_PKHE_ARGB8888;
    img.flags |= IMG_FORMAT;

    err = img_load_file(splash->ilib, file, NULL, &img);
    if (err != 0)
    {
        fprintf(stderr, "img_load_file(%s) failed: %d\n", file, err);
        return -1;
    }

    err = gf_surface_attach(&surface, splash->dev, img.w, img.h, img.access.direct.stride, GF_FORMAT_BGRA8888, NULL,
                            img.access.direct.data, 0);
    if (err != 0)
    {
        fprintf(stderr, "gf_surface_attach() failed: %d\n", err);
    }
    else
    {
        gf_context_create(&context);
        gf_context_set_surface(context, dst);
        gf_draw_begin(context);
        gf_draw_blit2(context, surface, NULL, 0, 0, img.w - 1, img.h - 1, 0, 0);
        gf_draw_finish(context);
        gf_draw_end(context);
        gf_context_free(context);
        gf_surface_free(surface);
    }
    free(img.access.direct.data);
    return err;
}

static int showImage(tSplashScreen *splash, const char *file)
{
    gf_context_t context;
    gf_surface_t surface;

    if (splash == NULL)
        return -1;

    gf_context_create(&context);
    if (gf_surface_create(&surface, splash->dev, splash->displayInfo.xres, splash->displayInfo.yres, GF_FORMAT_BGRA8888,
                          NULL, GF_SURFACE_CREATE_SHAREABLE) != 0)
    {
        fprintf(stderr, "failed to create surface\n");
        return -1;
    }

    gf_context_set_surface(context, surface);
    gf_draw_begin(context);
    gf_context_set_fgcolor(context, 0);
    gf_draw_rect(context, 0, 0, splash->displayInfo.xres - 1, splash->displayInfo.yres - 1);
    gf_draw_end(context);

    if (img_load_file_to_surface(splash, file, surface, 0, 0) != 0)
    {
        fprintf(stderr, "failed to load image %s\n", file);
        return -1;
    }

    gf_context_set_surface(context, splash->surface);
    gf_draw_begin(context);
    gf_draw_blit2(context, surface, NULL, 0, 0, splash->displayInfo.xres - 1, splash->displayInfo.yres - 1, 0, 0);
    gf_draw_finish(context);
    gf_draw_end(context);
    gf_context_free(context);
    gf_surface_free(surface);
    return 0;
}

int displaySplashScreen(const char *file)
{
    tSplashScreen splash;
    tLmgrSurfaceData surfaceData;
    gf_context_t context = NULL;
    gf_surface_t vfb;
    const int numCids = NUM_CIDS;
    int cids[numCids];

    cids[0] = SPLASH_CID;
    cids[1] = 16;
    cids[2] = 19;

    if (gf_dev_attach(&splash.dev, NULL, &splash.devInfo) != 0)
    {
        fprintf(stderr, "gf_dev_attach() failed\n");
        return -1;
    }

    if (gf_display_attach(&splash.display, splash.dev, 0, &splash.displayInfo) != 0)
    {
        fprintf(stderr, "gf_display_attach() failed\n");
        return -1;
    }

    if (img_lib_attach(&splash.ilib) != 0)
    {
        fprintf(stderr, "img_lib_attach() failed\n");
        return -1;
    }

    if (lmgrHMIConnect() != LMGR_OK)
    {
        fprintf(stderr, "lmgrHMIConnect failed\n");
        return -1;
    }

    if (lmgrRegisterDisplayable(cids[0], splash.displayInfo.xres, splash.displayInfo.yres, 2) != LMGR_OK)
    {
        fprintf(stderr, "lmgrRegisterDisplayable failed\n");
        return -1;
    }

    if (lmgrGetVfb(cids[0], &surfaceData) != LMGR_OK)
    {
        fprintf(stderr, "lmgrGetVfb failed\n");
        return -1;
    }

    gf_context_create(&context);
    gf_surface_attach_by_sid(&vfb, splash.dev, surfaceData.sid);
    splash.surface = vfb;
    showImage(&splash, file);

    if (lmgrUpdateVfb(cids[0]) != LMGR_OK)
    {
        fprintf(stderr, "lmgrUpdateVfb failed\n");
        return -1;
    }

    if (lmgrShowDisplayables(cids, numCids, 0) != LMGR_OK)
    {
        puts("An error occured while talking to the layer manager.");
        return 1;
    }

    lmgrHMIDisconnect();
    return 0;
}

int stopSplashScreen(void)
{
    const int numCids = NUM_CIDS;
    int cids[numCids];

    cids[0] = SPLASH_CID;
    cids[1] = 16;
    cids[2] = 19;

    if (lmgrHMIConnect() != LMGR_OK)
    {
        fprintf(stderr, "lmgrHMIConnect failed\n");
        return -1;
    }

    lmgrUnregisterDisplayable(SPLASH_CID);

    if (lmgrShowDisplayables(cids, numCids, 0) != LMGR_OK)
    {
        puts("An error occured while talking to the layer manager.");
        return 1;
    }

    lmgrHMIDisconnect();
    return -1;
}

static void usage(void)
{
    printf("\tshowScreen VERSION %1.1f\n", VERSION);
    puts("\t======================");
    puts("\tWithout option showScreen displays png images until any key is pressed\n");
    puts("\tuse: showScreen [-s] [-k] [-t showtime ] <image.png>");
    puts("\t\t-s\t\t: steady, image remains on screen, not blocking");
    puts("\t\t-t showtime\t: image remains until timer expires, blocking");
    puts("\t\t-k keycode\t: waits for given keycode, blocking");
    puts("\t\t\t\t\te.g. return 13 (0xd), tuner 15 (0xf), nav 4 (0x4)");
}

static int getKeyGroup(unsigned char mode)
{
    switch (mode)
    {
    case 0:
    case 1:
    case 4:
        return 0;
    case 2:
    case 3:
        return 2;
    case 5:
        return 1;
    }
    return 255;
}

static unsigned char getKeycode(unsigned char *msg)
{
    int keycode = 255;
    unsigned char keys[3][4][8][2] = {
        {
            {{1, 0x0f}, {1, 0x01}, {1, 0x02}, {1, 0x03}, {1, 0x04}, {1, 0x05}, {1, 0x06}, {1, 0x07}},
            {{1, 0x0e}, {1, 0x08}, {1, 0x09}, {1, 0x0a}, {1, 0x0b}, {1, 0x0c}, {1, 0x0d}, {1, 0x10}},
            {{1, 0x11}, {1, 0x20}, {1, 0x21}, {1, 0x3d}, {1, 0x3e}, {1, 0x3f}, {1, 0x40}, {1, 0x41}},
            {{1, 0x42}, {1, 0x43}, {1, 0x44}, {1, 0x45}, {1, 0x46}, {0, 0x00}, {0, 0x00}, {0, 0x00}},
        },
        {
            {{1, 0x0f}, {1, 0x01}, {1, 0x02}, {1, 0x03}, {1, 0x04}, {1, 0x05}, {1, 0x06}, {1, 0x07}},
            {{1, 0x0e}, {1, 0x08}, {1, 0x09}, {1, 0x0a}, {1, 0x0b}, {1, 0x0c}, {1, 0x0d}, {1, 0x10}},
            {{1, 0x11}, {1, 0x20}, {1, 0x21}, {0, 0x00}, {0, 0x00}, {1, 0x4f}, {0, 0x00}, {0, 0x00}},
            {{0, 0x00}, {1, 0x43}, {1, 0x44}, {1, 0x50}, {1, 0x51}, {1, 0x52}, {0, 0x00}, {0, 0x00}},
        },
        {
            {{3, 0x0f}, {3, 0x01}, {2, 0x4e}, {2, 0x0f}, {2, 0x0a}, {2, 0x0e}, {2, 0x01}, {3, 0x4e}},
            {{3, 0x0e}, {0, 0x08}, {0, 0x09}, {3, 0x0a}, {0, 0x0b}, {0, 0x0c}, {0, 0x0d}, {0, 0x10}},
            {{3, 0x11}, {0, 0x20}, {0, 0x21}, {0, 0x00}, {0, 0x00}, {0, 0x00}, {0, 0x00}, {0, 0x00}},
            {{0, 0x00}, {0, 0x43}, {2, 0x4e}, {0, 0x00}, {0, 0x00}, {2, 0x11}, {0, 0x00}, {0, 0x00}},
        },
    };
    int i;
    int bit;

    for (i = 0; i < 4; i++)
    {
        unsigned char cur = msg[i];
        unsigned char old = lastMsg[i];

        if (cur != old)
        {
            for (bit = 0; bit < 8; bit++)
            {
                unsigned char mask = 1 << bit;

                if (((cur & mask) != 0) != ((old & mask) != 0))
                {
                    int group = getKeyGroup(msg[17]);

                    if (group != 255)
                        keycode = keys[group][i][bit][1];
                }
            }
        }
    }

    memcpy(lastMsg, msg, sizeof(lastMsg));
    return keycode;
}
