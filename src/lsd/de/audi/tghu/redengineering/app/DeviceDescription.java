/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

class DeviceDescription {
    short nBInstance;
    String deviceName = null;
    String swNumber = null;
    String swIndex = null;
    String hwIndex = null;
    String dateCompile = null;
    String dateDataSet = null;
    String manuCodIndex = null;
    String ecuHWNumber = null;
    String tranceiverVersion = null;
    String netservicesVersion = null;
    String netservisesRevision = null;
    int[] fblockList = new int[0];

    DeviceDescription(short s) {
        this.nBInstance = s;
    }

    int getNextStep() {
        if (this.netservicesVersion == null) {
            return 160;
        }
        if (this.dateCompile == null) {
            return 153;
        }
        if (this.ecuHWNumber == null) {
            return 145;
        }
        if (this.deviceName == null) {
            return 155;
        }
        return -1;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("DeviceName:");
        stringBuffer.append(this.deviceName);
        stringBuffer.append(" DeviceDescription: NetBlockInstance: ");
        stringBuffer.append(this.nBInstance);
        stringBuffer.append(" dateDataCompile: ");
        stringBuffer.append(this.dateCompile);
        stringBuffer.append(" dateDataSet: ");
        stringBuffer.append(this.dateDataSet);
        stringBuffer.append(" manuCodIndex: ");
        stringBuffer.append(this.manuCodIndex);
        stringBuffer.append(" ecuHWNumber: ");
        stringBuffer.append(this.ecuHWNumber);
        stringBuffer.append(" tranceiverVersion: ");
        stringBuffer.append(this.tranceiverVersion);
        stringBuffer.append(" netservicesVersion: ");
        stringBuffer.append(this.netservicesVersion);
        stringBuffer.append(" netservisesRevision: ");
        stringBuffer.append(this.netservisesRevision);
        return stringBuffer.toString();
    }
}

