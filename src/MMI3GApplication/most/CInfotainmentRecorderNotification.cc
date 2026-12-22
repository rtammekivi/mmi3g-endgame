/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
#include "CInfotainmentRecorderDevImpl.h"

void CInfotainmentRecorderDevImpl::notificationSet(int functionId, int device, int internal)
{
    if (openConnection()) {
        switch (functionId) {
        case 512:
            m_fblock->m_function512.addClient(device);
            break;
        case 1026:
            m_fblock->m_function1026.addClient(device);
            break;
        case 1027:
            m_fblock->m_function1027.addClient(device);
            break;
        case 1028:
            m_fblock->m_function1028.addClient(device);
            break;
        case 1030:
            m_fblock->m_function1030.addClient(device);
            break;
        case 1031:
            m_fblock->m_function1031.addClient(device);
            break;
        case 1032:
            m_fblock->m_function1032.addClient(device);
            break;
        case 1033:
            m_fblock->m_function1033.addClient(device);
            break;
        case 1034:
            m_fblock->m_function1034.addClient(device);
            break;
        case 1035:
            m_fblock->m_function1035.addClient(device);
            break;
        case 1063:
            m_fblock->m_function1063.addClient(device);
            break;
        case 1054:
            m_fblock->m_function1054.addClient(device);
            break;
        case 1062:
            m_fblock->m_function1062.addClient(device);
            break;
        case 1052:
            m_fblock->m_function1052.addClient(device);
            break;
        case 1048:
            m_fblock->m_function1048.addClient(device);
            break;
        case 1050:
            m_fblock->m_function1050.addClient(device);
            break;
        case 1056:
            m_fblock->m_function1056.addClient(device);
            break;
        case 1049:
            m_fblock->m_function1049.addClient(device);
            break;
        case 1040:
            m_fblock->m_function1040.addClient(device);
            break;
        case 1041:
            m_fblock->m_function1041.addClient(device);
            break;
        case 1042:
            m_fblock->m_function1042.addClient(device);
            break;
        case 1043:
            m_fblock->m_function1043.addClient(device);
            break;
        case 1044:
            m_fblock->m_function1044.addClient(device);
            break;
        case 1045:
            m_fblock->m_function1045.addClient(device);
            break;
        case 1046:
            m_fblock->m_function1046.addClient(device);
            break;
        case 1047:
            m_fblock->m_function1047.addClient(device);
            break;
        case 1051:
            m_fblock->m_function1051.addClient(device);
            break;
        case 1057:
            m_fblock->m_function1057.addClient(device);
            break;
        case 1058:
            m_fblock->m_function1058.addClient(device);
            break;
        case 1059:
            m_fblock->m_function1059.addClient(device);
            break;
        case 1061:
            m_fblock->m_function1061.addClient(device);
            break;
        case 1280:
            m_fblock->m_function1280.addClient(device);
            break;
        case 1536:
            m_fblock->m_function1536.addClient(device);
            break;
        case 1538:
            m_fblock->m_function1538.addClient(device);
            break;
        case 1539:
            m_fblock->m_function1539.addClient(device);
            break;
        case 1540:
            m_fblock->m_function1540.addClient(device);
            break;
        case 1542:
            m_fblock->m_function1542.addClient(device);
            break;
        case 1545:
            m_fblock->m_function1545.addClient(device);
            break;
        case 1546:
            m_fblock->m_function1546.addClient(device);
            break;
        case 1547:
            m_fblock->m_function1547.addClient(device);
            break;
        }
        switch (functionId) {
        case 512:
        case 1026:
        case 1027:
        case 1028:
        case 1030:
        case 1031:
        case 1032:
        case 1033:
        case 1034:
        case 1035:
        case 1063:
        case 1054:
        case 1062:
        case 1052:
        case 1048:
        case 1050:
        case 1056:
        case 1049:
        case 1040:
        case 1041:
        case 1042:
        case 1043:
        case 1044:
        case 1045:
        case 1046:
        case 1047:
        case 1051:
        case 1057:
        case 1058:
        case 1059:
        case 1061:
        case 1536:
        case 1538:
        case 1539:
        case 1540:
        case 1542:
        case 1545:
        case 1546:
        case 1547:
            sendNotification(functionId, 1);
            break;
        }
        if (!internal)
            m_fblock->m_notificationControl.send();
    } else if (internal) {
        switch (functionId) {
        case 512:
            m_fblock->m_function512.setOpType(64);
            m_fblock->m_function512.send();
            break;
        case 1026:
            m_fblock->m_function1026.setOpType(64);
            m_fblock->m_function1026.send();
            break;
        case 1027:
            m_fblock->m_function1027.setOpType(64);
            m_fblock->m_function1027.send();
            break;
        case 1028:
            m_fblock->m_function1028.setOpType(64);
            m_fblock->m_function1028.send();
            break;
        case 1030:
            m_fblock->m_function1030.setOpType(64);
            m_fblock->m_function1030.send();
            break;
        case 1031:
            m_fblock->m_function1031.setOpType(64);
            m_fblock->m_function1031.send();
            break;
        case 1032:
            m_fblock->m_function1032.setOpType(64);
            m_fblock->m_function1032.send();
            break;
        case 1033:
            m_fblock->m_function1033.setOpType(64);
            m_fblock->m_function1033.send();
            break;
        case 1034:
            m_fblock->m_function1034.setOpType(64);
            m_fblock->m_function1034.send();
            break;
        case 1035:
            m_fblock->m_function1035.setOpType(64);
            m_fblock->m_function1035.send();
            break;
        case 1063:
            m_fblock->m_function1063.setOpType(64);
            m_fblock->m_function1063.send();
            break;
        case 1054:
            m_fblock->m_function1054.setOpType(64);
            m_fblock->m_function1054.send();
            break;
        case 1062:
            m_fblock->m_function1062.setOpType(64);
            m_fblock->m_function1062.send();
            break;
        case 1052:
            m_fblock->m_function1052.setOpType(64);
            m_fblock->m_function1052.send();
            break;
        case 1048:
            m_fblock->m_function1048.setOpType(64);
            m_fblock->m_function1048.send();
            break;
        case 1050:
            m_fblock->m_function1050.setOpType(64);
            m_fblock->m_function1050.send();
            break;
        case 1056:
            m_fblock->m_function1056.setOpType(64);
            m_fblock->m_function1056.send();
            break;
        case 1049:
            m_fblock->m_function1049.setOpType(64);
            m_fblock->m_function1049.send();
            break;
        case 1040:
            m_fblock->m_function1040.setOpType(64);
            m_fblock->m_function1040.send();
            break;
        case 1041:
            m_fblock->m_function1041.setOpType(64);
            m_fblock->m_function1041.send();
            break;
        case 1042:
            m_fblock->m_function1042.setOpType(64);
            m_fblock->m_function1042.send();
            break;
        case 1043:
            m_fblock->m_function1043.setOpType(64);
            m_fblock->m_function1043.send();
            break;
        case 1044:
            m_fblock->m_function1044.setOpType(64);
            m_fblock->m_function1044.send();
            break;
        case 1045:
            m_fblock->m_function1045.setOpType(64);
            m_fblock->m_function1045.send();
            break;
        case 1046:
            m_fblock->m_function1046.setOpType(64);
            m_fblock->m_function1046.send();
            break;
        case 1047:
            m_fblock->m_function1047.setOpType(64);
            m_fblock->m_function1047.send();
            break;
        case 1051:
            m_fblock->m_function1051.setOpType(64);
            m_fblock->m_function1051.send();
            break;
        case 1057:
            m_fblock->m_function1057.setOpType(64);
            m_fblock->m_function1057.send();
            break;
        case 1058:
            m_fblock->m_function1058.setOpType(64);
            m_fblock->m_function1058.send();
            break;
        case 1059:
            m_fblock->m_function1059.setOpType(64);
            m_fblock->m_function1059.send();
            break;
        case 1061:
            m_fblock->m_function1061.setOpType(64);
            m_fblock->m_function1061.send();
            break;
        case 1280:
            m_fblock->m_function1280.setOpType(64);
            m_fblock->m_function1280.send();
            break;
        case 1536:
            m_fblock->m_function1536.setOpType(64);
            m_fblock->m_function1536.send();
            break;
        case 1538:
            m_fblock->m_function1538.setOpType(64);
            m_fblock->m_function1538.send();
            break;
        case 1539:
            m_fblock->m_function1539.setOpType(64);
            m_fblock->m_function1539.send();
            break;
        case 1540:
            m_fblock->m_function1540.setOpType(64);
            m_fblock->m_function1540.send();
            break;
        case 1542:
            m_fblock->m_function1542.setOpType(64);
            m_fblock->m_function1542.send();
            break;
        case 1545:
            m_fblock->m_function1545.setOpType(64);
            m_fblock->m_function1545.send();
            break;
        case 1546:
            m_fblock->m_function1546.setOpType(64);
            m_fblock->m_function1546.send();
            break;
        case 1547:
            m_fblock->m_function1547.setOpType(64);
            m_fblock->m_function1547.send();
            break;
        }
    } else {
        m_fblock->m_notificationControl.setOpType(64);
        m_fblock->m_function1547.send();
    }
}

void CInfotainmentRecorderDevImpl::notificationDelete(int functionId, int device, int internal)
{
    int clients = 0;
    if (openConnection()) {
        switch (functionId) {
        case 512:
            m_fblock->m_function512.removeClient(device);
            clients = m_fblock->m_function512.clientCount();
            break;
        case 1026:
            m_fblock->m_function1026.removeClient(device);
            clients = m_fblock->m_function1026.clientCount();
            break;
        case 1027:
            m_fblock->m_function1027.removeClient(device);
            clients = m_fblock->m_function1027.clientCount();
            break;
        case 1028:
            m_fblock->m_function1028.removeClient(device);
            clients = m_fblock->m_function1028.clientCount();
            break;
        case 1030:
            m_fblock->m_function1030.removeClient(device);
            clients = m_fblock->m_function1030.clientCount();
            break;
        case 1031:
            m_fblock->m_function1031.removeClient(device);
            clients = m_fblock->m_function1031.clientCount();
            break;
        case 1032:
            m_fblock->m_function1032.removeClient(device);
            clients = m_fblock->m_function1032.clientCount();
            break;
        case 1033:
            m_fblock->m_function1033.removeClient(device);
            clients = m_fblock->m_function1033.clientCount();
            break;
        case 1034:
            m_fblock->m_function1034.removeClient(device);
            clients = m_fblock->m_function1034.clientCount();
            break;
        case 1035:
            m_fblock->m_function1035.removeClient(device);
            clients = m_fblock->m_function1035.clientCount();
            break;
        case 1063:
            m_fblock->m_function1063.removeClient(device);
            clients = m_fblock->m_function1063.clientCount();
            break;
        case 1054:
            m_fblock->m_function1054.removeClient(device);
            clients = m_fblock->m_function1054.clientCount();
            break;
        case 1062:
            m_fblock->m_function1062.removeClient(device);
            clients = m_fblock->m_function1062.clientCount();
            break;
        case 1052:
            m_fblock->m_function1052.removeClient(device);
            clients = m_fblock->m_function1052.clientCount();
            break;
        case 1048:
            m_fblock->m_function1048.removeClient(device);
            clients = m_fblock->m_function1048.clientCount();
            break;
        case 1050:
            m_fblock->m_function1050.removeClient(device);
            clients = m_fblock->m_function1050.clientCount();
            break;
        case 1056:
            m_fblock->m_function1056.removeClient(device);
            clients = m_fblock->m_function1056.clientCount();
            break;
        case 1049:
            m_fblock->m_function1049.removeClient(device);
            clients = m_fblock->m_function1049.clientCount();
            break;
        case 1040:
            m_fblock->m_function1040.removeClient(device);
            clients = m_fblock->m_function1040.clientCount();
            break;
        case 1041:
            m_fblock->m_function1041.removeClient(device);
            clients = m_fblock->m_function1041.clientCount();
            break;
        case 1042:
            m_fblock->m_function1042.removeClient(device);
            clients = m_fblock->m_function1042.clientCount();
            break;
        case 1043:
            m_fblock->m_function1043.removeClient(device);
            clients = m_fblock->m_function1043.clientCount();
            break;
        case 1044:
            m_fblock->m_function1044.removeClient(device);
            clients = m_fblock->m_function1044.clientCount();
            break;
        case 1045:
            m_fblock->m_function1045.removeClient(device);
            clients = m_fblock->m_function1045.clientCount();
            break;
        case 1046:
            m_fblock->m_function1046.removeClient(device);
            clients = m_fblock->m_function1046.clientCount();
            break;
        case 1047:
            m_fblock->m_function1047.removeClient(device);
            clients = m_fblock->m_function1047.clientCount();
            break;
        case 1051:
            m_fblock->m_function1051.removeClient(device);
            clients = m_fblock->m_function1051.clientCount();
            break;
        case 1057:
            m_fblock->m_function1057.removeClient(device);
            clients = m_fblock->m_function1057.clientCount();
            break;
        case 1058:
            m_fblock->m_function1058.removeClient(device);
            clients = m_fblock->m_function1058.clientCount();
            break;
        case 1059:
            m_fblock->m_function1059.removeClient(device);
            clients = m_fblock->m_function1059.clientCount();
            break;
        case 1061:
            m_fblock->m_function1061.removeClient(device);
            clients = m_fblock->m_function1061.clientCount();
            break;
        case 1280:
            m_fblock->m_function1280.removeClient(device);
            clients = m_fblock->m_function1280.clientCount();
            break;
        case 1536:
            m_fblock->m_function1536.removeClient(device);
            clients = m_fblock->m_function1536.clientCount();
            break;
        case 1538:
            m_fblock->m_function1538.removeClient(device);
            clients = m_fblock->m_function1538.clientCount();
            break;
        case 1539:
            m_fblock->m_function1539.removeClient(device);
            clients = m_fblock->m_function1539.clientCount();
            break;
        case 1540:
            m_fblock->m_function1540.removeClient(device);
            clients = m_fblock->m_function1540.clientCount();
            break;
        case 1542:
            m_fblock->m_function1542.removeClient(device);
            clients = m_fblock->m_function1542.clientCount();
            break;
        case 1545:
            m_fblock->m_function1545.removeClient(device);
            clients = m_fblock->m_function1545.clientCount();
            break;
        case 1546:
            m_fblock->m_function1546.removeClient(device);
            clients = m_fblock->m_function1546.clientCount();
            break;
        case 1547:
            m_fblock->m_function1547.removeClient(device);
            clients = m_fblock->m_function1547.clientCount();
            break;
        }
        switch (functionId) {
        case 1280:
            if (clients == 0) {
            }
            break;
        case 512:
        case 1026:
        case 1027:
        case 1028:
        case 1030:
        case 1031:
        case 1032:
        case 1033:
        case 1034:
        case 1035:
        case 1063:
        case 1054:
        case 1062:
        case 1052:
        case 1048:
        case 1050:
        case 1056:
        case 1049:
        case 1040:
        case 1041:
        case 1042:
        case 1043:
        case 1044:
        case 1045:
        case 1046:
        case 1047:
        case 1051:
        case 1057:
        case 1058:
        case 1059:
        case 1061:
        case 1536:
        case 1538:
        case 1539:
        case 1540:
        case 1542:
        case 1545:
        case 1546:
        case 1547:
            if (clients == 0)
                sendNotification(functionId, 0);
            break;
        }
        if (!internal)
            m_fblock->m_notificationControl.send();
    } else if (internal) {
        switch (functionId) {
        case 512:
            m_fblock->m_function512.setOpType(64);
            m_fblock->m_function512.send();
            break;
        case 1026:
            m_fblock->m_function1026.setOpType(64);
            m_fblock->m_function1026.send();
            break;
        case 1027:
            m_fblock->m_function1027.setOpType(64);
            m_fblock->m_function1027.send();
            break;
        case 1028:
            m_fblock->m_function1028.setOpType(64);
            m_fblock->m_function1028.send();
            break;
        case 1030:
            m_fblock->m_function1030.setOpType(64);
            m_fblock->m_function1030.send();
            break;
        case 1031:
            m_fblock->m_function1031.setOpType(64);
            m_fblock->m_function1031.send();
            break;
        case 1032:
            m_fblock->m_function1032.setOpType(64);
            m_fblock->m_function1032.send();
            break;
        case 1033:
            m_fblock->m_function1033.setOpType(64);
            m_fblock->m_function1033.send();
            break;
        case 1034:
            m_fblock->m_function1034.setOpType(64);
            m_fblock->m_function1034.send();
            break;
        case 1035:
            m_fblock->m_function1035.setOpType(64);
            m_fblock->m_function1035.send();
            break;
        case 1063:
            m_fblock->m_function1063.setOpType(64);
            m_fblock->m_function1063.send();
            break;
        case 1054:
            m_fblock->m_function1054.setOpType(64);
            m_fblock->m_function1054.send();
            break;
        case 1062:
            m_fblock->m_function1062.setOpType(64);
            m_fblock->m_function1062.send();
            break;
        case 1052:
            m_fblock->m_function1052.setOpType(64);
            m_fblock->m_function1052.send();
            break;
        case 1048:
            m_fblock->m_function1048.setOpType(64);
            m_fblock->m_function1048.send();
            break;
        case 1050:
            m_fblock->m_function1050.setOpType(64);
            m_fblock->m_function1050.send();
            break;
        case 1056:
            m_fblock->m_function1056.setOpType(64);
            m_fblock->m_function1056.send();
            break;
        case 1049:
            m_fblock->m_function1049.setOpType(64);
            m_fblock->m_function1049.send();
            break;
        case 1040:
            m_fblock->m_function1040.setOpType(64);
            m_fblock->m_function1040.send();
            break;
        case 1041:
            m_fblock->m_function1041.setOpType(64);
            m_fblock->m_function1041.send();
            break;
        case 1042:
            m_fblock->m_function1042.setOpType(64);
            m_fblock->m_function1042.send();
            break;
        case 1043:
            m_fblock->m_function1043.setOpType(64);
            m_fblock->m_function1043.send();
            break;
        case 1044:
            m_fblock->m_function1044.setOpType(64);
            m_fblock->m_function1044.send();
            break;
        case 1045:
            m_fblock->m_function1045.setOpType(64);
            m_fblock->m_function1045.send();
            break;
        case 1046:
            m_fblock->m_function1046.setOpType(64);
            m_fblock->m_function1046.send();
            break;
        case 1047:
            m_fblock->m_function1047.setOpType(64);
            m_fblock->m_function1047.send();
            break;
        case 1051:
            m_fblock->m_function1051.setOpType(64);
            m_fblock->m_function1051.send();
            break;
        case 1057:
            m_fblock->m_function1057.setOpType(64);
            m_fblock->m_function1057.send();
            break;
        case 1058:
            m_fblock->m_function1058.setOpType(64);
            m_fblock->m_function1058.send();
            break;
        case 1059:
            m_fblock->m_function1059.setOpType(64);
            m_fblock->m_function1059.send();
            break;
        case 1061:
            m_fblock->m_function1061.setOpType(64);
            m_fblock->m_function1061.send();
            break;
        case 1280:
            m_fblock->m_function1280.setOpType(64);
            m_fblock->m_function1280.send();
            break;
        case 1536:
            m_fblock->m_function1536.setOpType(64);
            m_fblock->m_function1536.send();
            break;
        case 1538:
            m_fblock->m_function1538.setOpType(64);
            m_fblock->m_function1538.send();
            break;
        case 1539:
            m_fblock->m_function1539.setOpType(64);
            m_fblock->m_function1539.send();
            break;
        case 1540:
            m_fblock->m_function1540.setOpType(64);
            m_fblock->m_function1540.send();
            break;
        case 1542:
            m_fblock->m_function1542.setOpType(64);
            m_fblock->m_function1542.send();
            break;
        case 1545:
            m_fblock->m_function1545.setOpType(64);
            m_fblock->m_function1545.send();
            break;
        case 1546:
            m_fblock->m_function1546.setOpType(64);
            m_fblock->m_function1546.send();
            break;
        case 1547:
            m_fblock->m_function1547.setOpType(64);
            m_fblock->m_function1547.send();
            break;
        }
    } else {
        m_fblock->m_notificationControl.setOpType(64);
        m_fblock->m_function1547.send();
    }
}
