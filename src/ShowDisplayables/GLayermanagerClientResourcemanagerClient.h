#ifndef GLAYERMANAGERCLIENTRESOURCEMANAGERCLIENT_H
#define GLAYERMANAGERCLIENTRESOURCEMANAGERCLIENT_H

#define FALSE 0
#define TRUE 1

int openCtrl(const char *deviceName);
int closeCtrl(int fileDescriptor);
int sendReceiveCtrl(int fileDescriptor, int dcmd, void *devData, unsigned int nBytes);

#endif
