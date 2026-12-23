#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <spawn.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "vdev-medialaunch.h"

int net_free_index(int n)
{
    char path[50];

    do {
        memset(path, 0, 50);
        sprintf(path, "/dev/io-net/en%d", n++);
    } while (access(path, F_OK) == 0);
    n--;
    return n;
}

int get_ip_netmask(char *ifname, char *out);

int usb_net_mount(struct ml_dev *dev)
{
    char *argv[20];
    char *ip;
    char ifname[10];
    char buf[50];
    char path[20];
    char params[100];
    int retries = 50;
    int err;
    int argc;
    int wait;
    int ret = 0;
    int lan = 0;
    unsigned flags;
    struct inheritance inherit;
    struct stat64 st;
    pid_t pid;
    struct ml_cfg *cfg = dev->cfg;
    int left;

    if ((err = pthread_mutex_lock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_net_mount(): dev_attr_mutex lock failed %d <%s>", progname, err, strerror(err));
    if ((ret = net_add_pending(dev)) == 0) {
        memset(params, 0, 100);
        memset(buf, 0, 50);
        memset(&inherit, 0, sizeof(inherit));
        inherit.flags = SPAWN_SEARCH_PATH | SPAWN_NOZOMBIE;
        memset(ifname, 0, 10);
        flags = _MFLAG_OCB | _MOUNT_IMPLIED;
        argc = 0;
        if (drvopts != NULL && drvopts->qnx.set == 1) {
            snprintf(params, 100, drvopts->net.args);
        } else {
            sprintf(params, "vid=0x%x,did=0x%x,busnum=%d,devnum=%d,lan=%d,%s", dev->vid, dev->did, dev->busno,
                    dev->devno, lan = dev->unit = net_free_index(cfg->en_start),
                    cfg->args != NULL ? spaces_to_commas(cfg->args) : "speed=10,duplex=1");
        }
        ml_log(0x8000, 1, 4, "%s: Parameters to %s : %s", progname, cfg->driver, params);
        if (mount(cfg->driver, "/", flags, "io-net", params, -1) == -1) {
            ml_log(0x8000, 1, 2, "%s: usb_net_mount(): mount(): <%s> dll: <%s>", progname, cfg->driver,
                   strerror(errno));
            report_event(16, 3, dev, 0, "ADD_USB_ETH_IGN_%d_BUS_%d_DEV_%d", 7, dev->busno, dev->devno);
            ret = ENOENT;
        } else {
            ml_attr.net_free--;
            memset(params, 0, 60);
            sprintf(ifname, "en%d", lan);
            sprintf(path, "/dev/io-net/%s", ifname);
            while (stat64(path, &st) == -1 && --retries != 0) {
                wait = 100;
                left = wait;
                while (left = delay(left), left != 0)
                    ;
            }
            if (ml_attr.dhcp == 1) {
                argv[argc++] = "dhcp.client";
                argv[argc++] = "-d";
                argv[argc++] = "-u";
                argv[argc++] = "-b";
                argv[argc++] = "-i";
                argv[argc++] = ifname;
                argv[argc] = NULL;
                wait = 4000;
                left = wait;
                while (left = delay(left), left != 0)
                    ;
                if ((pid = spawn("dhcp.client", 0, NULL, &inherit, argv, NULL)) != -1) {
                    dev->pid = pid;
                    if ((ip = calloc(1, 34)) == NULL) {
                        ml_log(0x8000, 1, 1, "%s: get_IP_netMask(): calloc() - %s", progname, strerror(errno));
                        errno = ENOMEM;
                        return 1;
                    }
                    wait = 4000;
                    left = wait;
                    while (left = delay(left), left != 0)
                        ;
                    sprintf(params, "en%d:%s", lan,
                            get_ip_netmask(ifname, ip) == 1 ? "Unconfigured Interface" : ip);
                    if (ip != NULL) {
                        free(ip);
                        ip = NULL;
                    }
                } else {
                    ml_log(0x8000, 1, 2, "%s - dhcp.client failed : %s\n", progname, strerror(errno));
                    sprintf(params, "en%d:%s", lan, "Unconfigured Interface");
                }
            } else {
                memset(params, 0, 60);
                argv[argc++] = "ifconfig";
                argv[argc++] = ifname;
                argv[argc++] = cfg->ip;
                argv[argc++] = "netmask";
                argv[argc++] = cfg->netmask;
                argv[argc] = NULL;
                if ((pid = spawn("ifconfig", 0, NULL, &inherit, argv, NULL)) != -1) {
                    ml_log(0x8000, 5, 4, "%s - IP:<%s> Netmask:<%s>\n", progname, cfg->ip, cfg->netmask);
                    dev->pid = pid;
                    wait = 1000;
                    left = wait;
                    while (left = delay(left), left != 0)
                        ;
                } else {
                    ml_log(0x8000, 1, 2, "%s - IP configuration failed !\n", progname);
                }
                sprintf(params, "en%d:%s:%s", lan, cfg->ip, cfg->netmask);
            }
            if (add_mount(dev, 0, "N/W", ifname, params, 1) != 0)
                ml_log(0x8000, 1, 2, "%s: add_current_mount(): <%s>", progname, strerror(ret));
        }
    }
    if ((err = pthread_mutex_unlock(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 1, "%s: usb_net_mount() dev_attr_mutex unlock failed %d <%s>", progname, err,
               strerror(err));
    return ret;
}

int net_remove_pending(struct ml_dev *dev)
{
    struct ml_pending *p;

    TAILQ_FOREACH(p, &ml_attr.pending, link) {
        if (p->dev == dev) {
            TAILQ_REMOVE(&ml_attr.pending, p, link);
            if (p != NULL) {
                free(p);
                p = NULL;
            }
            ml_attr.net_pending--;
            return 1;
        }
    }
    return 0;
}

int usb_net_unmount(struct ml_dev *dev)
{
    char path[20];
    struct ml_client *c;
    struct ml_interest *n;
    int err;
    int ret = 0;

    if (ml_attr.net_ready == 0) {
        if ((ret = net_remove_pending(dev)) == 1)
            ml_log(0x8000, 1, 4, "%s: usb device pending configuration removed!", progname);
    } else {
        TAILQ_FOREACH(c, &clients, link) {
            TAILQ_FOREACH(n, &c->interests, link) {
                if (n->dev == dev) {
                    if ((err = add_removal_event(n, dev)) != 0)
                        ml_log(0x8000, 1, 2, "%s: add_removal_event failed! : <%s>", progname, strerror(err));
                }
            }
        }
        if (!(dev->flags & 0x10)) {
            ml_attr.net_free++;
            sprintf(path, "/dev/io-net/en%d", dev->unit);
            if (umount(path, _MOUNT_FORCE) == -1)
                ml_log(0x8000, 1, 1, "%s: Unmounting <%s> failed!", progname, path);
            if (dev->pid != 0)
                stop_driver(dev->pid);
            ret = 0;
        } else {
            ret = 1;
        }
    }
    return ret;
}

int get_ip_netmask(char *ifname, char *out)
{
    int sock;
    struct ifreq ifr;
    char addr[16];
    struct sockaddr_in *sin = NULL;
    int retries = 50;

    if (ifname == NULL || out == NULL)
        return -1;
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        ml_log(0x8000, 1, 1, "%s: socket(): %s", progname, strerror(errno));
        return 1;
    }
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ);
    do {
        if (ioctl(sock, SIOCGIFADDR, &ifr) == -1) {
            ml_log(0x8000, 1, 2, "%s: ioctl(): %s", progname, strerror(errno));
            return 1;
        }
        sin = (struct sockaddr_in *)&ifr.ifr_addr;
        if (inet_ntop(AF_INET, &sin->sin_addr, addr, 16) == NULL)
            ml_log(0x8000, 1, 2, "%s: Failed to get IP address assigned to interface: %s", progname, strerror(errno));
    } while (sin->sin_addr.s_addr == 0 && --retries != 0);
    strncpy(out, addr, 16);
    if (ioctl(sock, SIOCGIFNETMASK, &ifr) == -1) {
        ml_log(0x8000, 1, 2, "%s: ioctl(): %s", progname, strerror(errno));
        return 1;
    }
    sin = (struct sockaddr_in *)&ifr.ifr_addr;
    if (inet_ntop(AF_INET, &sin->sin_addr, addr, 16) == NULL)
        ml_log(0x8000, 1, 2, "%s: Failed to get IP address assigned to interface: %s", progname, strerror(errno));
    strcat(out, ":");
    strncat(out, addr, 16);
    return 0;
}
