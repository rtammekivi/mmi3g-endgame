/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CDiagParameterC1Ev=0x08fd5a08 _ZN14CDiagParameterC1Eh=0x08fd5a54 _ZN14CDiagParameterC1Ej=0x08fd5af4 _ZN14CDiagParameterC1Eii=0x08fd5b1c _ZN14CDiagParameterC1ERKS_=0x08fd5c40 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZN15CDiagParametersC1ERKS_=0x08fd62fc _ZN15CDiagParametersD1Ev=0x086f1f08 _ZN15CRBDiagExecInfoC1E14CDiagParameterRK17CRBDiagServiceKeyi=0x093b64d8 _ZN15CRBDiagExecInfoD1Ev=0x093b6480 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c */
#include "CRBDiagBlockFactory.h"

unsigned char CRBDiagBlockFactory::receiveBlocks(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code)
{
    if (!blocks->count())
        return 0;
    unsigned id;
    unsigned char size = blocks->toUInt32(id);
    if (!size && m_services->unknown()) {
        CDiagParameter target;
        CDiagParameters *tail = createParameters(0, 0);
        tail->append(blocks->tailSize(), blocks->tail());
        CDiagParameters *head = createParameters(0, 0);
        head->append(blocks->headSize(), blocks->head());
        CRBDiagExecInfo execInfo(target, key, code);
        execInfo.setTail(*tail);
        execInfo.setHead(*head);
        delete head;
        delete tail;
        submit(blocks, m_services->unknown(), &execInfo);
        return 0;
    }
    for (unsigned char i = 0; i < size; i++, id >>= 8) {
        unsigned char length = size - i;
        const CRBDiagConnection *service = m_services->find(id, length);
        if (service->block()) {
            CDiagParameters *tail = createParameters(0, 0);
            tail->append(blocks->tailSize(), blocks->tail());
            CDiagParameters *head = createParameters(0, 0);
            head->append(blocks->headSize(), blocks->head());
            CDiagParameter target(id, (short)(size - i));
            CDiagByteOrder order(DIAG_BIG_ENDIAN);
            unsigned char bytes[12];
            target.serialize(bytes, order);
            for (unsigned char j = 0; j < (unsigned)target.size(); j++)
                head->append(bytes[j]);
            CRBDiagExecInfo execInfo(target, key, code);
            execInfo.setTail(*tail);
            execInfo.setHead(*head);
            delete head;
            delete tail;
            submit(blocks, service, &execInfo);
            return length;
        }
    }
    if (m_services->unknown()) {
        CDiagParameters *tail = createParameters(0, 0);
        tail->append(blocks->tailSize(), blocks->tail());
        CDiagParameters *head = createParameters(0, 0);
        head->append(blocks->headSize(), blocks->head());
        CDiagParameter target;
        CRBDiagExecInfo execInfo(target, key, code);
        execInfo.setTail(*tail);
        execInfo.setHead(*head);
        delete head;
        delete tail;
        submit(blocks, m_services->unknown(), &execInfo);
    }
    return 0;
}

unsigned char CRBDiagBlockFactory::receiveData(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code)
{
    if (blocks->totalSize() >= 4) {
        unsigned id = blocks->data()[0] << 24 | blocks->data()[1] << 16 | blocks->data()[2] << 8 | blocks->data()[3];
        const CRBDiagConnection *service = m_services->find(id, 4);
        if (service->block()) {
            CDiagParameter target(id);
            CDiagParameters *tail = createParameters(0, 0);
            tail->append(blocks->tailSize(), blocks->tail());
            CDiagParameters *head = createParameters(0, 0);
            head->append(blocks->headSize(), blocks->head());
            CRBDiagExecInfo execInfo(target, key, code);
            execInfo.setTail(*tail);
            execInfo.setHead(*head);
            delete head;
            delete tail;
            submit(blocks, service, &execInfo);
            return 4;
        }
    }
    if (blocks->totalSize() >= 3) {
        unsigned id = blocks->data()[0] << 16 | blocks->data()[1] << 8 | blocks->data()[2];
        const CRBDiagConnection *service = m_services->find(id, 3);
        if (service->block()) {
            CDiagParameter target(id, 3);
            CDiagParameters *tail = createParameters(0, 0);
            tail->append(blocks->tailSize(), blocks->tail());
            CDiagParameters *head = createParameters(0, 0);
            head->append(blocks->headSize(), blocks->head());
            CRBDiagExecInfo execInfo(target, key, code);
            execInfo.setTail(*tail);
            execInfo.setHead(*head);
            delete head;
            delete tail;
            submit(blocks, service, &execInfo);
            return 3;
        }
    }
    if (blocks->totalSize() >= 2) {
        unsigned id = blocks->data()[0] << 8 | blocks->data()[1];
        const CRBDiagConnection *service = m_services->find(id, 2);
        if (service->block()) {
            CDiagParameter target(id, 2);
            CDiagParameters *tail = createParameters(0, 0);
            tail->append(blocks->tailSize(), blocks->tail());
            CDiagParameters *head = createParameters(0, 0);
            head->append(blocks->headSize(), blocks->head());
            CRBDiagExecInfo execInfo(target, key, code);
            execInfo.setTail(*tail);
            execInfo.setHead(*head);
            delete head;
            delete tail;
            submit(blocks, service, &execInfo);
            return 2;
        }
    }
    if (blocks->totalSize() >= 1) {
        unsigned char id = blocks->data()[0];
        const CRBDiagConnection *service = m_services->find(id, 1);
        if (service->block()) {
            CDiagParameter target(id);
            CDiagParameters *tail = createParameters(0, 0);
            tail->append(blocks->tailSize(), blocks->tail());
            CDiagParameters *head = createParameters(0, 0);
            head->append(blocks->headSize(), blocks->head());
            CRBDiagExecInfo execInfo(target, key, code);
            execInfo.setTail(*tail);
            execInfo.setHead(*head);
            delete head;
            delete tail;
            submit(blocks, service, &execInfo);
            return 1;
        }
    }
    if (m_services->unknown()) {
        CDiagParameter target;
        CDiagParameters *tail = createParameters(0, 0);
        tail->append(blocks->tailSize(), blocks->tail());
        CDiagParameters *head = createParameters(0, 0);
        head->append(blocks->headSize(), blocks->head());
        CRBDiagExecInfo execInfo(target, key, code);
        execInfo.setTail(*tail);
        execInfo.setHead(*head);
        delete head;
        delete tail;
        submit(blocks, m_services->unknown(), &execInfo);
    }
    return 0;
}
