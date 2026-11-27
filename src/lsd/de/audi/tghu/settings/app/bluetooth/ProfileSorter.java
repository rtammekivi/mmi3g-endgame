/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import java.util.Comparator;

public class ProfileSorter
implements Comparator {
    public int compare(Object object, Object object2) {
        ProfileInfo profileInfo = (ProfileInfo)object;
        ProfileInfo profileInfo2 = (ProfileInfo)object2;
        return BluetoothHelper.getSortId(profileInfo.getProfile()) - BluetoothHelper.getSortId(profileInfo2.getProfile());
    }
}

