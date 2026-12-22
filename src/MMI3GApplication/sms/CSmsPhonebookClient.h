#ifndef CSMSPHONEBOOKCLIENT_H
#define CSMSPHONEBOOKCLIENT_H

#include "CSmsPresentationController.h"

class CPhonebookName {
public:
    const CHBString &text() const __asm__("FUN_09073158");
};

class CPhonebookNameList {
public:
    const CPhonebookName &operator[](int i) const __asm__("FUN_0883c2e0");
    int count() const { return m_count; }

private:
    int m_count;
};

class CSmsPhonebookClient {
public:
    void dataChanged(const int &reason) __asm__("FUN_0896a01c");
    void responseNames(const CPhonebookNameList &names, const int &error) __asm__("FUN_0896a208");

private:
    int m_0[7];
    CSmsPresentationController *m_controller;
};

#endif
