#include <stdbool.h>
#include "hbsrvstr.h"

int main(int argc, char *argv[])
{
    starter_cmd msg = { 2, 1, 0 };
    int fd;
    int cmd = 2;
    int package = -1;
    unsigned execute = 0;
    unsigned shutdown = 0;
    int getConfigId = 0;
    int getVersion = 0;
    int getInfo = 0;
    int getInfoBlk = 0;
    int waitAll = 0;
    int blocking = 0;
    int getCount = 0;
    int action = 0;
    int dumpStatus = -1;
    int c;
    package_info info;
    package_info *pInfo = 0;
    package_info *pInfoBlk = 0;
    package_info_blk infoBlk;
    interface_info iface;
    core_version version;
    char line[80];
    unsigned char status[100];
    char usage[] =
        "\nsrv-starterClient [options] - client for srv-starter\n"
        "                          \n"
        "-p  package     the number of package you will execute or stop                          \n"
        "-e  execute     execute the package                          \n"
        "-s  shutdown    shutdown the package                          \n"
        "-r  read        continuously read interface count                          \n"
        "-c  count       number of packages/processes                          \n"
        "-i  info        read current status info of packet -px once                          \n"
        "-I  Info        see -i Could be blocking using -b                          \n"
        "-v              get xml config file ID and version info                          \n"
        "-P              wait blocking for status change of any packet                          \n"
        "-b  blocking    read blocking status info of packet -px                          \n"
        "-h  help        shows this help \n\n";
    unsigned changedState;
    config_id configId;
    int packageCount;
    int interfaceCount;

    while ((c = getopt(argc, argv, "ceiIsp:rvPbh")) != -1) {
        switch (c) {
        case 'p':
            package = strtoul(optarg, &optarg, 0);
            break;
        case 'b':
            blocking = 1;
            break;
        case 'e':
            action = 1;
            execute = 1;
            cmd = 2;
            break;
        case 'P':
            waitAll = 1;
            break;
        case 'c':
            getCount = 1;
            break;
        case 'i':
            getInfo = 1;
            break;
        case 'I':
            getInfoBlk = 1;
            break;
        case 's':
            action = 1;
            shutdown = 1;
            cmd = 3;
            break;
        case 'v':
            getVersion = 1;
            getConfigId = 1;
            break;
        case 'r':
            action = 2;
            break;
        case 'h':
            printf(usage);
            exit(0);
        }
    }

    if (argc < 2) {
        printf(usage);
        exit(1);
    }
    if (package != -1 && !execute && !shutdown && !getInfo && !waitAll && !getInfoBlk) {
        puts("Error: command failed, -e for execute package OR -s for shutdown");
        exit(1);
    }
    if (execute & shutdown) {
        puts("Error: only 1 parameter permitted: -e for execute package OR -s for shutdown");
        exit(1);
    }
    if (package == -1 && (getInfo || getInfoBlk)) {
        puts("Error: command failed, must specifiy -p <num> for package info");
        exit(1);
    }

    fd = open("/dev/starter/start", O_RDWR);
    if (fd == -1) {
        puts("Error: starter not available");
        return 1;
    }

    switch (action) {
    case 1:
        msg.cmd = cmd;
        msg.action = action;
        msg.package = package;
        devctl(fd, DCMD_HBSRVSTR_COMMAND, &msg, sizeof(msg), 0);
        break;
    case 2:
        for (;;) {
            int n;
            int i;

            n = read(fd, status, sizeof(status));
            printf("Num interfaces = %d\n", n);
            for (i = 0; i < n; i++)
                printf("Interface %u: status = %u\n", i, status[i]);
            putchar('\n');
        }
    }

    if (getInfo) {
        info.requested = package;
        if (devctl(fd, DCMD_HBSRVSTR_GET_PACKAGE_INFO, &info, sizeof(info), 0) != 0) {
            puts("devctl error: DCMD_HBSRVSTR_GET_PACKAGE_INFO");
        } else {
            pInfo = &info;
            puts("** Package Info **");
            printf("Package[%u] Name: %s\n", package, pInfo->name);
            printf("[%u] Requested State: %s\n", package, stateNames[pInfo->requested]);
            printf("[%u] Package State: %s\n", package, stateNames[pInfo->state]);
            printf("[%u] Entry Action: %s %s\n", package, entryActionNames[pInfo->entryAction], pInfo->entryArg);
            printf("[%u] Exit Action: %s %s\n", package, entryActionNames[pInfo->exitAction], pInfo->exitArg);
            putchar('\n');
            unsigned index = 0;
            iface.package = package;
            iface.index = index;
            while (devctl(fd, DCMD_HBSRVSTR_GET_INTERFACE_INFO, &iface, sizeof(iface), 0) == 0) {
                printf("ProvidedInterface[%u]: %s\n", iface.package, iface.name);
                index++;
                printf("[%u] Interface State: %s\n", iface.package, interfaceStateNames[iface.index]);
                printf("[%u] Check Interval: %d\n", iface.package, iface.check.interval);
                putchar('\n');
                iface.package = package;
                iface.index = index;
            }
        }
    }

    if (getInfoBlk) {
        infoBlk.package = package;
        infoBlk.blocking = blocking;
        if (devctl(fd, DCMD_HBSRVSTR_GET_PACKAGE_INFO_BLK, &infoBlk, sizeof(infoBlk), 0) == 0) {
            pInfoBlk = (package_info *)&infoBlk;
            puts("** Package Info **");
            printf("Package[%u] Name: %s\n", package, pInfoBlk->name);
            printf("[%u] Requested State: %s\n", package, stateNames[pInfoBlk->requested]);
            printf("[%u] Package State: %s\n", package, stateNames[pInfoBlk->state]);
            printf("[%u] Entry Action: %s %s\n", package, entryActionNames[pInfoBlk->entryAction], pInfoBlk->entryArg);
            printf("[%u] Exit Action: %s %s\n", package, entryActionNames[pInfoBlk->exitAction], pInfoBlk->exitArg);
            putchar('\n');
        } else {
            puts("devctl error: DCMD_HBSRVSTR_GET_PACKAGE_INFO_BLK");
        }
    }

    if (waitAll) {
        if (devctl(fd, DCMD_HBSRVSTR_WAIT_ALL_PACKAGES, &changedState, sizeof(changedState), 0) != 0)
            puts("devctl error: DCMD_HBSRVSTR_WAIT_ALL_PACKAGES");
        else
            printf(" ** Package(s) have/has changed to '%s' **\n", stateNames[changedState]);
    }

    if (getConfigId) {
        devctl(fd, DCMD_HBSRVSTR_GET_CONFIG_ID, &configId, sizeof(configId), 0);
        printf("XML Config ID Major = 0x%X\n", configId.major);
        printf("XML Config ID Minor = 0x%X\n", configId.minor);
    }

    if (getVersion) {
        devctl(fd, DCMD_HBSRVSTR_GET_CORE_VERSION, &version, sizeof(version), 0);
        printf("SrvStarter Core Version Major = 0x%X\n", version.major);
        printf("SrvStarter Core Version Minor = 0x%X\n", version.minor);
    }

    if (getCount) {
        devctl(fd, DCMD_HBSRVSTR_GET_PACKAGE_COUNT, &packageCount, sizeof(packageCount), 0);
        devctl(fd, DCMD_HBSRVSTR_GET_INTERFACE_COUNT, &interfaceCount, sizeof(interfaceCount), 0);
        printf("Package Count = %d\n", packageCount);
        printf("Interface Count = %d\n", interfaceCount);
    }

    close(fd);

    if (dumpStatus == 1) {
        FILE *fp = fopen("/dev/starter/status", "r");
        if (fp) {
            while (fgets(line, sizeof(line), fp))
                printf(line);
            fclose(fp);
        }
    }
    return 0;
}
