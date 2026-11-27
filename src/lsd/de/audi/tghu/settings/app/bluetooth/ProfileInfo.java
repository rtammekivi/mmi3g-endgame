/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;

public final class ProfileInfo {
    private int profile;
    private int serviceActive;

    ProfileInfo(int n, int n2) {
        this.profile = n;
        this.serviceActive = n2;
    }

    public int getProfile() {
        return this.profile;
    }

    public int getServiceActive() {
        return this.serviceActive;
    }

    public void setServiceActive(int n) {
        this.serviceActive = n;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(50);
        stringBuffer.append("profile: ");
        stringBuffer.append(BluetoothHelper.getProfileName(this.profile));
        stringBuffer.append(", ");
        stringBuffer.append("active state: ");
        stringBuffer.append(this.serviceActive);
        return stringBuffer.toString();
    }
}

