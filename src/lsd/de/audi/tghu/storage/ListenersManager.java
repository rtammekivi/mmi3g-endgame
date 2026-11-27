/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.StorageProvider;
import de.audi.atip.storage.StorageUtils;
import de.audi.tghu.storage.ListenerLogProxy;
import de.audi.tghu.storage.MountManager;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;

class ListenersManager {
    private final HashMap listeners = new HashMap();
    private final HashMap addresses = new HashMap();
    private final HashMap registered = new HashMap();
    private MountManager mountManager;
    private LogChannel access;
    private LogChannel prov;
    private LogChannel stor;

    class ListenerRegistration {
        StorageListener listener;
        List addresses;
        List primaries;
        List proxies;

        ListenerRegistration(StorageListener storageListener) {
            this.listener = storageListener;
            this.addresses = new ArrayList();
            this.primaries = new ArrayList();
            this.proxies = new ArrayList();
        }

        void closeProxies() {
            Iterator iterator = this.proxies.iterator();
            while (iterator.hasNext()) {
                final ListenerLogProxy listenerLogProxy = (ListenerLogProxy)iterator.next();
                ListenersManager.this.stor.log(1000000, 2032919, listenerLogProxy.getMountPath());
                listenerLogProxy.close();
            }
            this.proxies.clear();
            iterator = this.primaries.iterator();
            while (iterator.hasNext()) {
                final ListenerLogProxy listenerLogProxy2 = (ListenerLogProxy)iterator.next();
                if (listenerLogProxy2 != null) {
                    ListenersManager.this.stor.log(1000000, 2032920, listenerLogProxy2.getMountPath());
                    listenerLogProxy2.close();
                }
            }
            this.primaries.clear();
            this.addresses.clear();
        }

        private void addPrimaryProxy(int[] nArray, MountManager.SplitAddress splitAddress) {
            try {
                this.addresses.add(nArray);
                this.primaries.add(new ListenerLogProxy(this.listener, splitAddress, ListenersManager.this.access, ListenersManager.this.prov));
                ListenersManager.this.stor.log(1000000, 2032921, (Object)"primary", (Object)splitAddress.getMountPath(), (Object)splitAddress.getReminder());
            }
            catch (MissingStorageProviderException missingStorageProviderException) {
                ListenersManager.this.stor.log(100000, 2032922, (Object)"primary", (Object)nArray, (Object)splitAddress.getMountPath());
            }
        }

        private void addMissingPrimaryProxy(int[] nArray) {
            this.addresses.add(nArray);
            this.primaries.add(null);
            ListenersManager.this.stor.log(100000, 2032923, (Object)this.listener);
        }

        private void addSecondaryProxy(int[] nArray, MountManager.SplitAddress splitAddress) {
            try {
                ListenerLogProxy listenerLogProxy = new ListenerLogProxy(this.listener, splitAddress, ListenersManager.this.access, ListenersManager.this.prov);
                this.proxies.add(listenerLogProxy);
                ListenersManager.this.stor.log(1000000, 2032921, (Object)"secondary", (Object)splitAddress.getMountPath(), (Object)splitAddress.getReminder());
            }
            catch (MissingStorageProviderException missingStorageProviderException) {
                ListenersManager.this.stor.log(100000, 2032922, (Object)"secondary", (Object)nArray, (Object)splitAddress.getMountPath());
            }
        }

        private void addSecondaryProxies(int[] nArray) {
            Iterator iterator = ListenersManager.this.mountManager.getPaths().iterator();
            while (iterator.hasNext()) {
                int[] nArray2 = (int[])(Object)iterator.next();
                if (StorageUtils.startsWith(nArray2, nArray) && nArray2.length > nArray.length) {
                    this.addSecondaryProxy(nArray, ListenersManager.this.mountManager.getSplitAddress(nArray2, nArray2));
                }
            }
        }

        void addAddress(int[] nArray) {
            this.addresses.add(nArray);
        }

        void attachStorageProvider(int[] nArray) {
            for (int i = 0; i < this.addresses.size(); ++i) {
                int[] nArray2 = (int[])(Object)this.addresses.get(i);
                if (StorageUtils.startsWith(nArray2, nArray)) {
                    ListenerLogProxy listenerLogProxy = (ListenerLogProxy)this.primaries.get(i);
                    if (listenerLogProxy == null || StorageUtils.startsWith(nArray, listenerLogProxy.getMountPath())) {
                        if (listenerLogProxy != null) {
                            listenerLogProxy.close();
                        }
                        this.primaries.set(i, new ListenerLogProxy(this.listener, ListenersManager.this.mountManager.getSplitAddress(nArray2, nArray), ListenersManager.this.access, ListenersManager.this.prov));
                        ListenersManager.this.stor.log(100000, 2032924, (Object)nArray, (Object)nArray2, (Object)this.listener);
                    }
                }
                else if (StorageUtils.startsWith(nArray, nArray2)) {
                    this.addSecondaryProxy(nArray2, ListenersManager.this.mountManager.getSplitAddress(nArray, nArray));
                    ListenersManager.this.stor.log(100000, 2032925, (Object)nArray, (Object)nArray2, (Object)this.listener);
                }
            }
        }

        void detachStorageProvider(final int[] array) {
            for (Iterator iterator = this.proxies.iterator(); iterator.hasNext(); ) {
                final ListenerLogProxy listenerLogProxy = (ListenerLogProxy)iterator.next();
                if (Arrays.equals(listenerLogProxy.getMountPath(), array)) {
                    listenerLogProxy.close();
                    iterator.remove();
                    ListenersManager.this.stor.log(100000, 2032926, array, this.listener);
                }
            }
            for (int i = 0; i < this.addresses.size(); ++i) {
                final ListenerLogProxy listenerLogProxy2 = (ListenerLogProxy)this.primaries.get(i);
                if (Arrays.equals(listenerLogProxy2.getMountPath(), array)) {
                    final int[] array2 = (int[])(Object)this.addresses.get(i);
                    if (listenerLogProxy2 != null) {
                        listenerLogProxy2.close();
                    }
                    if (array.length == 0) {
                        this.primaries.set(i, null);
                        ListenersManager.this.stor.log(100000, 2032927, this.listener);
                    }
                    else {
                        final int[] matchingMountPath = ListenersManager.this.mountManager.getMatchingMountPath(StorageUtils.subAddress(array, 0, array.length - 1));
                        this.primaries.set(i, new ListenerLogProxy(this.listener, ListenersManager.this.mountManager.getSplitAddress(array2, matchingMountPath), ListenersManager.this.access, ListenersManager.this.prov));
                        ListenersManager.this.stor.log(100000, 2032928, matchingMountPath, array2, this.listener);
                    }
                }
            }
        }
    }

    public ListenersManager(LogChannel logChannel, LogChannel logChannel2, LogChannel logChannel3, MountManager mountManager) {
        if (mountManager == null) {
            throw new IllegalArgumentException("'mountmgr' must not be null!");
        }
        if (logChannel == null) {
            throw new IllegalArgumentException("'logProvider' must not be null!");
        }
        if (logChannel2 == null) {
            throw new IllegalArgumentException("'logAccess' must not be null!");
        }
        if (logChannel3 == null) {
            throw new IllegalArgumentException("'logStorage' must not be null!");
        }
        this.access = logChannel2;
        this.prov = logChannel;
        this.stor = logChannel3;
        this.mountManager = mountManager;
    }

    public void stop() {
        this.listeners.clear();
        this.addresses.clear();
        this.mountManager = null;
        this.access = null;
        this.prov = null;
        this.stor = null;
    }

    private ListenerRegistration getRegistration(StorageListener storageListener) {
        return (ListenerRegistration)this.registered.get(storageListener);
    }

    private ListenerRegistration getRegistration(StorageListener storageListener, int[] nArray) {
        ListenerRegistration listenerRegistration = (ListenerRegistration)this.registered.get(storageListener);
        if (listenerRegistration == null) {
            listenerRegistration = new ListenerRegistration(storageListener);
            this.registered.put(storageListener, listenerRegistration);
        } else {
            this.access.log(100000, 2032929, (Object)nArray, (Object)storageListener);
        }
        return listenerRegistration;
    }

    public void addListener(StorageListener storageListener, int[] nArray) {
        ListenerRegistration listenerRegistration = this.getRegistration(storageListener, nArray);
        try {
            MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, false, false, false);
            StorageProvider storageProvider = splitAddress.getStorageProvider();
            int[] nArray2 = splitAddress.getReminder();
            listenerRegistration.addPrimaryProxy(nArray, splitAddress);
            if (!storageProvider.exists(nArray2) || storageProvider.isNode(nArray2)) {
                listenerRegistration.addSecondaryProxies(nArray);
            }
        }
        catch (MissingStorageProviderException missingStorageProviderException) {
            listenerRegistration.addMissingPrimaryProxy(nArray);
            listenerRegistration.addSecondaryProxies(nArray);
        }
        this.stor.log(1000000, 2032930, (Object)nArray, (Object)storageListener);
    }

    public void removeListener(StorageListener storageListener) {
        this.getRegistration(storageListener).closeProxies();
        this.registered.remove(storageListener);
        this.stor.log(1000000, 2032931, (Object)storageListener);
    }

    public void addStorageProvider(int[] nArray) {
        this.stor.log(1000000, 2032932, (Object)nArray);
        Iterator iterator = this.registered.values().iterator();
        while (iterator.hasNext()) {
            ((ListenerRegistration)iterator.next()).attachStorageProvider(nArray);
        }
    }

    public void removeStorageProvider(int[] nArray) {
        this.stor.log(1000000, 2032933, (Object)nArray);
        Iterator iterator = this.registered.values().iterator();
        while (iterator.hasNext()) {
            ((ListenerRegistration)iterator.next()).detachStorageProvider(nArray);
        }
    }
}
