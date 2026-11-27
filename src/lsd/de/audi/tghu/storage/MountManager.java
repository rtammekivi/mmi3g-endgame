// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.storage;

import java.util.Iterator;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.storage.StorageProvider;
import org.osgi.framework.ServiceReference;
import de.audi.atip.storage.MissingStorageProviderException;
import java.util.ArrayList;
import java.util.List;
import java.util.StringTokenizer;
import org.osgi.framework.BundleContext;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.storage.AccessLogProxy;
import de.audi.tghu.storage.Const;

class MountManager
{
    private MountNode root;
    private LogChannel ch;
    private BundleContext bc;
    
    static int[] parseAddress(final String s) {
        final StringTokenizer stringTokenizer = new StringTokenizer(s, "/");
        final int countTokens = stringTokenizer.countTokens();
        final int[] array = new int[countTokens];
        for (int i = 0; i < countTokens; ++i) {
            array[i] = Integer.parseInt(stringTokenizer.nextToken());
        }
        return array;
    }
    
    static int[] unifyAddress(int[] root, final boolean b, final boolean b2, final boolean b3) {
        if (root == null) {
            root = Const.ROOT;
        }
        return root;
    }
    
    MountManager(final BundleContext bc, final LogChannel ch, final String s) {
        if (ch == null) {
            throw new IllegalArgumentException("provided LogChannel must not be null!");
        }
        this.ch = ch;
        this.bc = bc;
        this.root = null;
        this.readStorageProviderList(s);
    }
    
    void stop() {
        this.ch = null;
        this.bc = null;
        this.root = null;
    }
    
    List getPaths() {
        final ArrayList list = new ArrayList();
        if (this.root != null) {
            this.root.collectMountPoints(list);
        }
        return list;
    }
    
    int[] getMatchingMountPath(final int[] array) throws MissingStorageProviderException {
        final MountService resolve = this.resolve(array);
        if (resolve != null) {
            return resolve.getPath();
        }
        this.ch.log(10000, "internal error: no matching StorageProvider found; path=\"%1\" (not even matched /-DefaultProvider?)", array);
        throw new MissingStorageProviderException(array);
    }
    
    int[] getMatchingMountPath(int[] nArray, boolean bl, boolean bl2, boolean bl3) throws MissingStorageProviderException {
        int[] nArray2 = MountManager.unifyAddress(nArray, bl, bl2, bl3);
        int[] nArray3 = this.getMatchingMountPath(nArray2);
        return nArray3;
    }
    
    SplitAddress getSplitAddress(int[] nArray, boolean bl, boolean bl2, boolean bl3) {
        int[] nArray2 = MountManager.unifyAddress(nArray, bl, bl2, bl3);
        return new SplitAddress(nArray2);
    }
    
    SplitAddress getSplitAddress(final int[] array, final int[] array2) {
        return new SplitAddress(array, array2);
    }
    
    private MountNode getMountNode(final int[] array) {
        if (this.root != null) {
            return this.root.get(array, 0);
        }
        return null;
    }
    
    public void flushAll() {
        if (this.root != null) {
            this.root.flushAll();
        }
    }
    
    private MountService resolve(final int[] array) {
        if (this.root != null) {
            return this.root.resolve(array, 0, null);
        }
        return null;
    }
    
    private void addMountNode(final int[] array, final ServiceReference serviceReference) {
        if (this.root == null) {
            this.root = new MountNode(0, null);
        }
        this.root.add(array, 0, (serviceReference != null) ? new MountService(array, serviceReference) : new MountService(array));
    }
    
    private void setServiceReference(final MountNode mountNode, final int[] array, final ServiceReference serviceReference) {
        if (mountNode.getMountService() != null) {
            mountNode.getMountService().setServiceReference(serviceReference);
        }
        else {
            mountNode.setMountService(new MountService(array, serviceReference));
        }
    }
    
    StorageProvider getStorageProvider(final int[] array) {
        final MountNode mountNode = this.getMountNode(array);
        final MountService mountService = (mountNode != null) ? mountNode.getMountService() : null;
        return (mountService != null) ? mountService.getServiceObject() : null;
    }
    
    private void readStorageProviderList(final String s) {
        if (s == null) {
            this.ch.log(100000, 2032934);
            return;
        }
        final StringTokenizer stringTokenizer = new StringTokenizer(s, ", ");
        String nextToken;
        int[] address;
        synchronized (this) {
            while (stringTokenizer.hasMoreTokens()) {
                nextToken = stringTokenizer.nextToken();
                if (nextToken.length() > 0) {
                    try {
                        address = parseAddress(nextToken);
                        this.ch.log(10000000, 2032935, nextToken, StorageUtils.addressToString(address));
                        this.addMountNode(unifyAddress(address, true, false, false), null);
                    }
                    catch (final NumberFormatException ex) {
                        this.ch.log(10000, 2032936, nextToken);
                    }
                }
            }
        }
    }
    
    public int[] getChildren(int[] nArray) {
        MountNode mountNode = this.getMountNode(nArray);
        if (mountNode == null) {
            return null;
        }
        List list = mountNode.collectMountPoints(new ArrayList(), 1);
        int[] nArray2 = new int[list.size()];
        for (int i = 0; i < list.size(); ++i) {
            int[] nArray3 = (int[])(Object)list.get(i);
            nArray2[i] = nArray3[nArray.length];
        }
        return nArray2;
    }
    
    public int[] addStorageProvider(final ServiceReference serviceReference) {
        final long bundleId = serviceReference.getBundle().getBundleId();
        final int[] array = (int[])(Object)serviceReference.getProperty("storageProvider.mountPath");
        if (array == null) {
            this.ch.log(10000, 2032937, "storageProvider.mountPath", bundleId);
            return null;
        }
        final int[] unifyAddress = unifyAddress(array, true, false, false);
        synchronized (this) {
            final MountNode mountNode = this.getMountNode(unifyAddress);
            if (mountNode != null) {
                this.setServiceReference(mountNode, unifyAddress, serviceReference);
            }
            else {
                this.addMountNode(unifyAddress, serviceReference);
            }
        }
        this.ch.log(1000000, 2032938, StorageUtils.addressToString(array), StorageUtils.addressToString(unifyAddress), bundleId);
        return unifyAddress;
    }
    
    public void removeStorageProvider(final int[] array) {
        synchronized (this) {
            final MountNode mountNode = this.getMountNode(array);
            if (mountNode == null || mountNode.getMountService() == null) {
                this.ch.log(100000, 2032939, StorageUtils.addressToString(array));
                return;
            }
            mountNode.removeService();
        }
        this.ch.log(1000000, 2032940, StorageUtils.addressToString(array));
    }
    
    final class MountService
    {
        private final int[] path;
        private ServiceReference serviceReference;
        private StorageProvider serviceObject;
        private final boolean listed;
        
        public MountService(final int[] path) {
            this.path = path;
            this.serviceReference = null;
            this.serviceObject = null;
            this.listed = true;
        }
        
        public MountService(final int[] path, final ServiceReference serviceReference) {
            this.path = path;
            this.serviceReference = serviceReference;
            this.serviceObject = null;
            this.listed = false;
        }
        
        public final boolean isListed() {
            return this.listed;
        }
        
        public final int[] getPath() {
            return this.path;
        }
        
        public final void setServiceReference(final ServiceReference serviceReference) {
            this.serviceReference = serviceReference;
        }
        
        public final boolean hasService() {
            return this.serviceReference != null;
        }
        
        public final StorageProvider getServiceObject() {
            if (this.serviceReference == null) {
                return null;
            }
            if (this.serviceObject == null) {
                try {
                    this.serviceObject = (StorageProvider)MountManager.this.bc.getService(this.serviceReference);
                }
                catch (final Exception ex) {
                    MountManager.this.ch.log(10000, 2032941, ex);
                    return null;
                }
                if (MountManager.this.ch.getCurrentLogThreshold() >= 10000000) {
                    this.serviceObject = new AccessLogProxy(this.serviceObject, MountManager.this.ch, 10000000, "StorageProvider");
                }
                this.serviceObject.start();
            }
            return this.serviceObject;
        }
        
        public final void ungetService() {
            if (this.serviceObject != null) {
                this.serviceObject.stop();
                MountManager.this.bc.ungetService(this.serviceReference);
                this.serviceObject = null;
            }
            this.setServiceReference(null);
        }
        
        public void flush() {
            this.getServiceObject().flush();
        }
    }
    
    final class SplitAddress
    {
        private int[] address;
        private int[] mountPath;
        private int[] reminder;
        private StorageProvider provider;
        
        SplitAddress(final int[] address) {
            this.address = address;
            this.mountPath = MountManager.this.getMatchingMountPath(address);
            this.reminder = null;
            this.provider = null;
        }
        
        SplitAddress(final int[] address, final int[] mountPath) {
            this.address = address;
            this.mountPath = mountPath;
            this.reminder = null;
            this.provider = null;
        }
        
        int[] getAddress() {
            return this.address;
        }
        
        int[] getMountPath() {
            return this.mountPath;
        }
        
        int[] getReminder() {
            if (this.reminder == null) {
                this.reminder = new int[this.address.length - this.mountPath.length];
                System.arraycopy(this.address, this.mountPath.length, this.reminder, 0, this.reminder.length);
            }
            return this.reminder;
        }
        
        StorageProvider getStorageProvider() throws MissingStorageProviderException {
            if (this.provider == null) {
                this.provider = MountManager.this.getStorageProvider(this.mountPath);
                if (this.provider == null) {
                    throw new MissingStorageProviderException(this.mountPath, this.address);
                }
            }
            return this.provider;
        }
    }
    
    private static final class MountNode
    {
        final int id;
        MountNode parent;
        List children;
        MountService entry;
        
        MountNode(final int id, final MountNode parent) {
            this.id = id;
            this.parent = parent;
            this.children = null;
            this.entry = null;
        }
        
        public MountService getMountService() {
            return this.entry;
        }
        
        public void setMountService(final MountService entry) {
            this.entry = entry;
        }
        
        private List getChildren() {
            return this.children;
        }
        
        private MountNode getChild(final int n) {
            if (this.getChildren() != null) {
                for (int i = 0; i < this.getChildren().size(); ++i) {
                    if (n == ((MountNode)this.getChildren().get(i)).id) {
                        return (MountNode)this.getChildren().get(i);
                    }
                }
            }
            return null;
        }
        
        private boolean removeChild(final MountNode mountNode) {
            this.getChildren().remove(mountNode);
            return this.remove();
        }
        
        boolean remove() {
            if (this.entry == null && (this.getChildren() == null || this.getChildren().size() == 0)) {
                if (this.parent != null) {
                    return this.parent.removeChild(this);
                }
                return true;
            }
            return false;
        }
        
        public boolean removeService() {
            if (this.entry != null) {
                this.entry.ungetService();
                if (!this.entry.isListed()) {
                    this.entry = null;
                }
            }
            return this.remove();
        }
        
        private MountNode addChild(final int n) {
            if (this.getChildren() == null) {
                this.children = new ArrayList();
            }
            final MountNode mountNode = new MountNode(n, this);
            this.getChildren().add(mountNode);
            return mountNode;
        }
        
        public void add(final int[] array, final int n, final MountService mountService) {
            if (mountService != null) {
                if (n == array.length) {
                    this.setMountService(mountService);
                }
                else {
                    MountNode mountNode = this.getChild(array[n]);
                    if (mountNode == null) {
                        mountNode = this.addChild(array[n]);
                    }
                    mountNode.add(array, n + 1, mountService);
                }
            }
        }
        
        public MountNode get(final int[] array, final int n) {
            if (n == array.length) {
                return this;
            }
            final MountNode child = this.getChild(array[n]);
            return (child != null) ? child.get(array, n + 1) : null;
        }
        
        public MountService resolve(final int[] array, final int n, final MountService mountService) {
            final MountService mountService2 = (this.entry != null) ? this.entry : mountService;
            if (n == array.length) {
                return mountService2;
            }
            final MountNode child = this.getChild(array[n]);
            return (child != null) ? child.resolve(array, n + 1, mountService2) : mountService2;
        }
        
        public List collectMountPoints(final List list) {
            if (this.getChildren() != null) {
                final Iterator iterator = this.getChildren().iterator();
                while (iterator.hasNext()) {
                    ((MountNode)iterator.next()).collectMountPoints(list);
                }
            }
            if (this.getMountService() != null) {
                list.add(this.getMountService().getPath());
            }
            return list;
        }
        
        public List collectMountPoints(final List list, final int n) {
            if (n > 0 && this.getChildren() != null) {
                final Iterator iterator = this.getChildren().iterator();
                while (iterator.hasNext()) {
                    ((MountNode)iterator.next()).collectMountPoints(list, n - 1);
                }
            }
            if (n == 0 && this.getMountService() != null) {
                list.add(this.getMountService().getPath());
            }
            return list;
        }
        
        public void flushAll() {
            if (this.getMountService() != null) {
                this.getMountService().flush();
            }
            if (this.getChildren() != null) {
                final Iterator iterator = this.getChildren().iterator();
                while (iterator.hasNext()) {
                    ((MountNode)iterator.next()).flushAll();
                }
            }
        }
    }
}
