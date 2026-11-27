/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.bluetooth.BluetoothApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothConstants;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Comparator;

public class DeviceAddressProfileMap {
    private HashMap map = new HashMap();
    private LogChannel logger;
    private BluetoothApplication btApp;

    public DeviceAddressProfileMap(BluetoothApplication bluetoothApplication, LogChannel logChannel) {
        this.logger = logChannel;
        this.btApp = bluetoothApplication;
    }

    public synchronized void addProfile(String string, int n, int n2) {
        this.logger.log(10000000, 721644);
        boolean bl = false;
        ArrayList arrayList = (ArrayList)this.map.get(string);
        if (arrayList == null) {
            this.logger.log(10000000, 721645, (Object)string);
            ProfileInfo profileInfo = new ProfileInfo(n, n2);
            arrayList = new ArrayList(4);
            this.map.put(string, arrayList);
            arrayList.add(profileInfo);
            this.logger.log(10000000, 721646, (long)n, (long)n2);
        } else {
            Iterator iterator;
            ProfileInfo profileInfo;
            iterator = arrayList.iterator();
            while (iterator.hasNext()) {
                profileInfo = (ProfileInfo)iterator.next();
                int n3 = profileInfo.getProfile();
                if (n3 == n) {
                    this.logger.log(10000000, 721647, (long)n, (long)n2);
                    profileInfo.setServiceActive(n2);
                    bl = true;
                }
            }
            if (!bl) {
                profileInfo = new ProfileInfo(n, n2);
                arrayList.add(profileInfo);
                this.logger.log(10000000, 721648, (long)n, (long)n2);
            }
        }
    }

    public synchronized List getProfiles(String string) {
        return (ArrayList)this.map.get(string);
    }

    public synchronized List getAllowedProfiles(String string) {
        List list = (List)this.map.get(string);
        if (list == null) {
            this.logger.log(10000000, 721649, (Object)string);
            return null;
        }
        List arrayList = new ArrayList(list.size());
        this.logger.log(10000000, 721650, (Object)list);
        this.logger.log(10000000, 721651, (Object)Integer.toBinaryString(BluetoothConstants.BT_ALLOWED_PROFILES_IN_TRUSTED_LIST));
        for (int i = 0; i < list.size(); ++i) {
            ProfileInfo profileInfo = (ProfileInfo)list.get(i);
            int n = profileInfo.getProfile();
            if ((BluetoothConstants.BT_ALLOWED_PROFILES_IN_TRUSTED_LIST & n) == n) {
                this.logger.log(10000000, 721652, (Object)Integer.toBinaryString(n));
                if (n == 1024) {
                    if (this.supportsProfile(string, 262144)) {
                        this.logger.log(10000000, 721653);
                        arrayList.add(profileInfo);
                        continue;
                    }
                    this.logger.log(10000000, 721654);
                    continue;
                }
                arrayList.add(profileInfo);
            }
        }
        Collections.sort(arrayList, this.btApp.getProfileSorter());
        return arrayList;
    }

    public synchronized boolean isAtLeastOneProfileActive(String string) {
        List list = (List)this.map.get(string);
        if (list == null || list.size() == 0) {
            return false;
        }
        int n = 0;
        Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            this.logger.log(10000000, 721655, (long)profileInfo.getProfile(), (long)profileInfo.getServiceActive(), (long)BluetoothConstants.BT_ALLOWED_PROFILES);
            if (!(profileInfo.getServiceActive() != 2 || (profileInfo.getProfile() & BluetoothConstants.BT_ALLOWED_PROFILES) != profileInfo.getProfile())) {
                if (profileInfo.getProfile() == 1024) {
                    n |= 1;
                }
                else {
                    if (profileInfo.getProfile() == 262144) {
                        n |= 2;
                    }
                    else {
                        n |= 4;
                    }
                }
            }
        }
        this.logger.log(10000000, 721656, (long)n);
        if (n == 4 || n == 3 || n == 7) {
            this.logger.log(10000000, 721657, (long)n);
            return true;
        }
        return false;
    }

    public synchronized boolean isHandset(String string) {
        List list = (List)this.map.get(string);
        if (list == null || list.size() == 0) {
            return false;
        }
        boolean bl = false;
        Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            if (profileInfo.getProfile() == 16) {
                this.logger.log(10000000, 721658, (Object)string);
                bl = true;
            }
        }
        return bl;
    }

    public synchronized boolean supportsProfile(String string, int n) {
        this.logger.log(10000000, 721659, (Object)string, (long)n);
        List list = (List)this.map.get(string);
        if (list == null || list.size() == 0) {
            return false;
        }
        Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            if (profileInfo.getProfile() == n) {
                this.logger.log(10000000, 721660, (Object)string, (long)n);
                return true;
            }
        }
        return false;
    }

    public synchronized boolean isAvrcpTargetConnected(String string) {
        this.logger.log(10000000, 721661);
        List list = (List)this.map.get(string);
        if (list == null || list.size() == 0) {
            return false;
        }
        Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            if (!(profileInfo.getProfile() != 262144 || profileInfo.getServiceActive() != 2)) {
                this.logger.log(10000000, 721662, (Object)string);
                return true;
            }
        }
        return false;
    }

    public synchronized boolean isAudioSourceConnected(String string) {
        this.logger.log(10000000, 721663);
        List list = (List)this.map.get(string);
        if (list == null || list.size() == 0) {
            return false;
        }
        Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            if (!(profileInfo.getProfile() != 1024 || profileInfo.getServiceActive() != 2)) {
                this.logger.log(10000000, 721664, (Object)string);
                return true;
            }
        }
        return false;
    }

    public synchronized boolean isConnected(final String s, final int n) {
        this.logger.log(10000000, 721665, s, n);
        final List list = (List)this.map.get(s);
        if (list == null || list.size() == 0) {
            return false;
        }
        final Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            final ProfileInfo profileInfo = (ProfileInfo)iterator.next();
            if (profileInfo.getProfile() == n && profileInfo.getServiceActive() == 2) {
                this.logger.log(10000000, 721666, s, n);
                return true;
            }
        }
        this.logger.log(10000000, 721667, s, n);
        return false;
    }

    public synchronized boolean isConnected(final int n) {
        this.logger.log(10000000, 721668, n);
        final Iterator iterator = this.map.keySet().iterator();
        String s;
        List list;
        while (iterator.hasNext()) {
            s = (String)iterator.next();
            list = (List)this.map.get(s);
            if (list != null) {
                if (list.size() == 0) {
                    continue;
                }
                final Iterator iterator2 = list.iterator();
                while (iterator2.hasNext()) {
                    final ProfileInfo profileInfo = (ProfileInfo)iterator2.next();
                    if (profileInfo.getServiceActive() == 2) {
                        if (n == -1 && n != 16) {
                            this.logger.log(10000000, 721669, s, BluetoothHelper.getProfileName(profileInfo.getProfile()));
                            return true;
                        }
                        if (profileInfo.getProfile() == n) {
                            this.logger.log(10000000, 721670, s, BluetoothHelper.getProfileName(n));
                            return true;
                        }
                    }
                }
            }
        }
        return false;
    }

    public synchronized List isProfileConnected(final int n) {
        this.logger.log(10000000, 721671, n);
        final List list = new ArrayList(5);
        final Iterator iterator = this.map.keySet().iterator();
        String s;
        List list2;
        while (iterator.hasNext()) {
            s = (String)iterator.next();
            list2 = (List)this.map.get(s);
            if (list2 != null) {
                if (list2.size() == 0) {
                    continue;
                }
                final Iterator iterator2 = list2.iterator();
                while (iterator2.hasNext()) {
                    final ProfileInfo profileInfo = (ProfileInfo)iterator2.next();
                    if (profileInfo.getServiceActive() == 2 && profileInfo.getProfile() == n) {
                        this.logger.log(10000000, 721672, s, BluetoothHelper.getProfileName(n));
                        list.add(s);
                    }
                }
            }
        }
        return list;
    }

    public synchronized boolean isAnyConnectedButNoHandset() {
        return this.isConnected(-1);
    }

    public synchronized void clear() {
        this.map.clear();
    }

    public synchronized String toString() {
        return this.map.toString();
    }
}

