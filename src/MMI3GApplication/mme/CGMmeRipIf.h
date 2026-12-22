#ifndef CGMMERIPIF_H
#define CGMMERIPIF_H

#pragma interface

#include "CHBTrace.h"
#include "CGMmeRipRequest.h"

struct CRipProgress {
    unsigned long long m_copyId;
    unsigned long long m_sourceFileId;
    unsigned long long m_destinationFileId;
    int m_timePos;
    int m_duration;
    unsigned long long m_bytePos;
    unsigned long long m_totalBytes;
    int m_percent;
};

struct CRipDestination {
    CRipDestination();

    unsigned long long m_mediaId;
    unsigned long long m_folderId;
    CHBString m_folderName;
    int m_folderMode;
};

struct CRipError {
    unsigned long long m_copyId;
    unsigned long long m_mediaId;
    unsigned long long m_fileId;
    unsigned long long m_folderId;
};

struct CRipEvent {
    unsigned long long m_sourceFileId;
    unsigned long long m_destinationFileId;
    unsigned long long m_copyId;
};

struct CRipNameTemplate {
    CHBString m_template;
    CHBString m_replacement;
};

class CRipMetadataList;

class CGMmeRipImpl;

class CGMmeRipIf {
public:
    CGMmeRipIf(CGMmeRipImpl *impl);
    virtual ~CGMmeRipIf();
    virtual void vf2();
    virtual void vf3();
    virtual void onProgress(const CRipProgress &progress);
    virtual void onDestination(const CRipDestination &destination);
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void onRipEvent(const int &type, const CRipEvent &event);
    virtual void onError(const int &type, const int &reason, const CRipError &error);

    void setDestinationById(const unsigned long long &folderId, const int &folderMode) __asm__("FUN_083df10c");
    void setDestinationByName(const unsigned long long &mediaId, const CHBString &folderName, const int &folderMode)
        __asm__("FUN_083df1a4");
    void ripSingleFile(const unsigned long long &fileId, const CHBString &filename, const int &startMode)
        __asm__("FUN_083df2ec");
    void ripTrackSession(const unsigned long long &sessionId, const int &startMode) __asm__("FUN_083df42c");
    void abortRipMultipleFiles(const CHBString &files) __asm__("FUN_083df59c");
    void setFileNameTemplate(const CHBString &nameTemplate, const CHBString &replacement) __asm__("FUN_083df734");
    void moveFile(const unsigned long long &fileId, const CHBString &destination) __asm__("FUN_083df7d0");
    void deleteMultipleFiles(const CHBString &files, const int &deleteMode) __asm__("FUN_083df904");
    void deleteFolder(const unsigned long long &folderId, const int &recursive, const int &recursiveMode,
                      const int &deleteMode) __asm__("FUN_083df9ac");
    void setMetadata(const unsigned long long &fileId, const CRipMetadataList &metadata) __asm__("FUN_083e09b0");
    void updateProgress(const CRipProgress &progress) __asm__("FUN_083dfb8c");
    void updateDestination(const CRipDestination &destination) __asm__("FUN_083dfc74");
    void notifyEncodeFormat(const unsigned long long &encodeFormat) __asm__("FUN_083dfce8");
    void notifyEncodingState(const int &state) __asm__("FUN_083dfd40");
    void notifyRipMode(const int &mode) __asm__("FUN_083dfc14");
    void notifyNameTemplate(const CRipNameTemplate &nameTemplate) __asm__("FUN_083dfda0");
    void invalidateAttribute(unsigned id) __asm__("FUN_0845b1f4");
    void responseSetMetadata(const int &isOk, const int &reason) __asm__("FUN_0845b358");
    void notifyError(const int &type, const int &reason, const CRipError &error) __asm__("FUN_083dfdfc");
    void notifyRipEvent(const int &type, const CRipEvent &event) __asm__("FUN_083dfe94");

private:
    char m_4[0xe4];
    CGMmeRipImpl *m_impl;
};

const char *ripFolderModeName(int mode) __asm__("FUN_08f74410");
const char *ripStartModeName(int mode) __asm__("FUN_08f7447c");
const char *ripRecursiveModeName(int mode) __asm__("FUN_08f746ac");
const char *ripDeleteModeName(int mode) __asm__("FUN_08f746f8");
const char *ripEventName(int type) __asm__("FUN_08f744f4");
const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");

#endif
