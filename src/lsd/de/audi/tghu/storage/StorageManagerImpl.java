/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.IncompatibleTypeException;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.NoSuchDataException;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageProvider;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.storage.StorageVisitor;
import de.audi.atip.storage.ValueMissingException;
import de.audi.tghu.storage.Const;
import de.audi.tghu.storage.ListenersManager;
import de.audi.tghu.storage.MountManager;

class StorageManagerImpl
implements StorageManager {
    private LogChannel ch;
    private LogChannel prov;
    private MountManager mountManager;
    private ListenersManager listenersManager;
    static StorageManagerImpl diag = null;
    boolean allowed = false;
    boolean pendingFlush = false;

    public StorageManagerImpl(MountManager mountManager, ListenersManager listenersManager, LogChannel logChannel, LogChannel logChannel2) {
        this.mountManager = mountManager;
        this.listenersManager = listenersManager;
        this.ch = logChannel2;
        this.prov = logChannel;
        diag = this;
    }

    public void stop() {
        this.mountManager = null;
        this.listenersManager = null;
        this.ch = null;
        this.prov = null;
    }

    MountManager getMountManager() {
        return this.mountManager;
    }

    public boolean hasAttribute(int[] nArray, int n) {
        return 0 != (this.getAttributes(nArray) & n);
    }

    public Object get(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        return splitAddress.getStorageProvider().get(splitAddress.getReminder());
    }

    public boolean getBoolean(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getBoolean(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return ((Boolean)object).booleanValue();
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.Boolean.class);
            }
        }
    }

    public byte getByte(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getByte(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            try {
                return (byte)storageProvider.getInt(nArray2);
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)Integer.TYPE, (Class)Byte.TYPE);
            }
        }
    }

    public char getChar(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getChar(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            try {
                return (char)storageProvider.getInt(nArray2);
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)Integer.TYPE, (Class)Character.TYPE);
            }
        }
    }

    public short getShort(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getShort(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            try {
                return (short)storageProvider.getInt(nArray2);
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)Integer.TYPE, (Class)Short.TYPE);
            }
        }
    }

    public int getInt(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getInt(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return ((Integer)object).intValue();
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.Integer.class);
            }
        }
    }

    public long getLong(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getLong(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return ((Long)object).longValue();
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.Long.class);
            }
        }
    }

    public float getFloat(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getFloat(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return ((Float)object).floatValue();
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.Float.class);
            }
        }
    }

    public double getDouble(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getDouble(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return ((Double)object).doubleValue();
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.Double.class);
            }
        }
    }

    public String getString(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getString(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            if (object instanceof String) {
                return (String)object;
            }
            throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)java.lang.String.class);
        }
    }

    public boolean[] getBooleanArray(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getBooleanArray(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return (boolean[])(Object)object;
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)boolean[].class);
            }
        }
    }

    public byte[] getByteArray(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getByteArray(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return (byte[])(Object)object;
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)byte[].class);
            }
        }
    }

    public int[] getIntArray(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getIntArray(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return (int[])(Object)object;
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)int[].class);
            }
        }
    }

    public int[] getIntSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            return storageProvider.getIntSet(reminder, n);
        }
        catch (final UnsupportedOperationException ex) {
            final int[] array2 = new int[n];
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                array2[i] = this.getInt(reminder);
                ++reminder[n2];
            }
            return array2;
        }
    }

    public long[] getLongArray(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getLongArray(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return (long[])(Object)object;
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)int[].class);
            }
        }
    }

    public Object[] getObjectSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            return storageProvider.getObjectSet(reminder, n);
        }
        catch (final UnsupportedOperationException ex) {
            final Object[] array2 = new Object[n];
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                array2[i] = this.get(reminder);
                ++reminder[n2];
            }
            return array2;
        }
    }

    public String[] getStringArray(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            return storageProvider.getStringArray(nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            Object object = storageProvider.get(nArray2);
            try {
                return (String[])(Object)object;
            }
            catch (ClassCastException classCastException) {
                throw new IncompatibleTypeException(nArray, (Class)object.getClass(), (Class)int[].class);
            }
        }
    }

    public String[] getStringSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            return storageProvider.getStringSet(reminder, n);
        }
        catch (final UnsupportedOperationException ex) {
            final String[] array2 = new String[n];
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                array2[i] = this.getString(reminder);
                ++reminder[n2];
            }
            return array2;
        }
    }

    public void set(int[] nArray, Object object) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        splitAddress.getStorageProvider().set(splitAddress.getReminder(), (Object)object);
    }

    public void setBoolean(int[] nArray, boolean bl) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setBoolean(nArray2, (boolean)bl);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)new Boolean((boolean)bl));
        }
    }

    public void setByte(int[] nArray, byte by) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setByte(nArray2, (byte)by);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.setInt(nArray2, (int)by);
        }
    }

    public void setChar(int[] nArray, char c) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setChar(nArray2, (char)c);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.setInt(nArray2, (int)c);
        }
    }

    public void setShort(int[] nArray, short s) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setShort(nArray2, (short)s);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.setInt(nArray2, (int)s);
        }
    }

    public void setInt(int[] nArray, int n) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setInt(nArray2, (int)n);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)new Integer((int)n));
        }
    }

    public void setLong(int[] nArray, long l) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setLong(nArray2, (long)l);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)new Long((long)l));
        }
    }

    public void setFloat(int[] nArray, float f) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setFloat(nArray2, (float)f);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)new Float((float)f));
        }
    }

    public void setDouble(int[] nArray, double d) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setDouble(nArray2, (double)d);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)new Double((double)d));
        }
    }

    public void setString(int[] nArray, String string) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setString(nArray2, (String)string);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)string);
        }
    }

    public void setBooleanArray(int[] nArray, boolean[] blArray) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setBooleanArray(nArray2, blArray);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)blArray);
        }
    }

    public void setByteArray(int[] nArray, byte[] byArray) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setByteArray(nArray2, byArray);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)byArray);
        }
    }

    public void setIntArray(int[] nArray, int[] nArray2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray3 = splitAddress.getReminder();
        try {
            storageProvider.setIntArray(nArray3, nArray2);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray3, (Object)nArray2);
        }
    }

    public void setIntSet(final int[] array, final int n, final int[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            storageProvider.setIntSet(reminder, n, array2);
        }
        catch (final UnsupportedOperationException ex) {
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                this.setInt(reminder, array2[i]);
                ++reminder[n2];
            }
        }
    }

    public void setLongArray(int[] nArray, long[] lArray) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setLongArray(nArray2, lArray);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)lArray);
        }
    }

    public void setObjectSet(final int[] array, final int n, final Object[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            storageProvider.setObjectSet(reminder, n, array2);
        }
        catch (final UnsupportedOperationException ex) {
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                this.set(reminder, array2[i]);
                ++reminder[n2];
            }
        }
    }

    public void setStringArray(int[] nArray, String[] stringArray) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)false, (boolean)true);
        StorageProvider storageProvider = splitAddress.getStorageProvider();
        int[] nArray2 = splitAddress.getReminder();
        try {
            storageProvider.setStringArray(nArray2, stringArray);
        }
        catch (UnsupportedOperationException unsupportedOperationException) {
            storageProvider.set(nArray2, (Object)stringArray);
        }
    }

    public void setStringSet(final int[] array, final int n, final String[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(array, false, false, true);
        final StorageProvider storageProvider = splitAddress.getStorageProvider();
        final int[] reminder = splitAddress.getReminder();
        try {
            storageProvider.setStringSet(reminder, n, array2);
        }
        catch (final UnsupportedOperationException ex) {
            final int n2 = reminder.length - 1;
            for (int i = 0; i < n; ++i) {
                this.setString(reminder, array2[i]);
                ++reminder[n2];
            }
        }
    }

    public void secWrite(int[] nArray, Object object, Object object2) {
        throw new UnsupportedOperationException((String)"secWrite is not supported, yet");
    }

    public byte[] exportData(int[] nArray) {
        throw new UnsupportedOperationException((String)"exportData is not supported, yet");
    }

    public void importData(int[] nArray, byte[] byArray) {
        throw new UnsupportedOperationException((String)"importData is not supported, yet");
    }

    public void setAttribute(int[] nArray, int n, boolean bl) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        splitAddress.getStorageProvider().setAttribute(splitAddress.getReminder(), (int)n, (boolean)bl);
    }

    public int getAttributes(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        return splitAddress.getStorageProvider().getAttributes(splitAddress.getReminder());
    }

    private boolean exists(int[] nArray, boolean bl, boolean bl2) {
        MountManager.SplitAddress splitAddress = null;
        try {
            splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)bl, (boolean)bl2, (boolean)true);
            StorageProvider storageProvider = splitAddress.getStorageProvider();
            int[] nArray2 = splitAddress.getReminder();
            boolean bl3 = storageProvider.exists(nArray2);
            if (bl3 && bl) {
                return storageProvider.isNode(nArray2);
            }
            if (bl3 && bl2) {
                return !storageProvider.isNode(nArray2);
            }
            return bl3;
        }
        catch (Exception exception) {
            this.prov.log((int)100000, (int)2033054, (Object)(bl ? "nodeExists" : (bl2 ? "keyExists" : "exists")), (Object)nArray, (Object)(splitAddress != null ? splitAddress.getMountPath() : null), (Throwable)exception);
            return false;
        }
    }

    public boolean exists(int[] nArray) {
        return this.exists(nArray, (boolean)false, (boolean)false);
    }

    public boolean nodeExists(int[] nArray) {
        return this.exists(nArray, (boolean)true, (boolean)false);
    }

    public boolean keyExists(int[] nArray) {
        return this.exists(nArray, (boolean)false, (boolean)true);
    }

    public boolean isNode(int[] nArray) throws MissingStorageProviderException, NodeNotFoundException {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        return splitAddress.getStorageProvider().isNode(splitAddress.getReminder());
    }

    public void addNode(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        splitAddress.getStorageProvider().addNode(splitAddress.getReminder());
    }

    public void removeNode(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        splitAddress.getStorageProvider().removeNode(splitAddress.getReminder());
    }

    public void delete(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)false, (boolean)true, (boolean)true);
        splitAddress.getStorageProvider().delete(splitAddress.getReminder());
    }

    public int[] getChildren(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        int[] nArray2 = splitAddress.getStorageProvider().getChildren(splitAddress.getReminder());
        int[] nArray3 = this.mountManager.getChildren(splitAddress.getAddress());
        if (nArray2 == null) {
            return nArray3;
        }
        if (nArray3 == null) {
            return nArray2;
        }
        return StorageUtils.appendAddresses(nArray2, nArray3);
    }

    public int[] getKeys(int[] nArray) {
        MountManager.SplitAddress splitAddress = this.mountManager.getSplitAddress(nArray, (boolean)true, (boolean)false, (boolean)true);
        return splitAddress.getStorageProvider().getKeys(splitAddress.getReminder());
    }

    public void visitStorageTree(StorageVisitor storageVisitor) {
        this.visitStorageTree((StorageVisitor)storageVisitor, Const.ROOT);
    }

    public void visitStorageTree(StorageVisitor storageVisitor, int[] nArray) {
        throw new UnsupportedOperationException((String)"visitStorageTree is not supported, yet");
    }

    public void addStorageListener(StorageListener storageListener) {
        this.addStorageListener((StorageListener)storageListener, Const.ROOT);
    }

    public void addStorageListener(StorageListener storageListener, int[] nArray) {
        this.listenersManager.addListener((StorageListener)storageListener, nArray);
    }

    public void removeStorageListener(StorageListener storageListener) {
        this.listenersManager.removeListener((StorageListener)storageListener);
    }

    public Object get(int[] nArray, Object object) {
        try {
            return this.get(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033055);
            return object;
        }
    }

    public boolean getBoolean(int[] nArray, boolean bl) {
        try {
            return this.getBoolean(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033056);
            return bl;
        }
    }

    public byte getByte(int[] nArray, byte by) {
        try {
            return this.getByte(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033057);
            return by;
        }
    }

    public char getChar(int[] nArray, char c) {
        try {
            return this.getChar(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033058);
            return c;
        }
    }

    public short getShort(int[] nArray, short s) {
        try {
            return this.getShort(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033059);
            return s;
        }
    }

    public int getInt(int[] nArray, int n) {
        try {
            return this.getInt(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033060);
            return n;
        }
    }

    public long getLong(int[] nArray, long l) {
        try {
            return this.getLong(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033061);
            return l;
        }
    }

    public float getFloat(int[] nArray, float f) {
        try {
            return this.getFloat(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033062);
            return f;
        }
    }

    public double getDouble(int[] nArray, double d) {
        try {
            return this.getDouble(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033063);
            return d;
        }
    }

    public String getString(int[] nArray, String string) {
        try {
            return this.getString(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033064);
            return string;
        }
    }

    public boolean[] getBooleanArray(int[] nArray, boolean[] blArray) {
        try {
            return this.getBooleanArray(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033065);
            return blArray;
        }
    }

    public byte[] getByteArray(int[] nArray, byte[] byArray) {
        try {
            return this.getByteArray(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033066);
            return byArray;
        }
    }

    public int[] getIntArray(int[] nArray, int[] nArray2) {
        try {
            return this.getIntArray(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033067);
            return nArray2;
        }
    }

    public int[] getIntSet(int[] nArray, int n, int[] nArray2) {
        try {
            return this.getIntSet(nArray, (int)n);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033068);
            return nArray2;
        }
    }

    public long[] getLongArray(int[] nArray, long[] lArray) {
        try {
            return this.getLongArray(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033069);
            return lArray;
        }
    }

    public Object[] getObjectSet(int[] nArray, int n, Object[] objectArray) {
        try {
            return this.getObjectSet(nArray, (int)n);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033070);
            return objectArray;
        }
    }

    public String[] getStringArray(int[] nArray, String[] stringArray) {
        try {
            return this.getStringArray(nArray);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033071);
            return stringArray;
        }
    }

    public String[] getStringSet(int[] nArray, int n, String[] stringArray) {
        try {
            return this.getStringSet(nArray, (int)n);
        }
        catch (NoSuchDataException noSuchDataException) {
            this.ch.log((int)100000, (int)2033072);
            return stringArray;
        }
    }

    public void flush() {
        this.ch.log((int)10000000, (int)2033073);
        if (this.allowed) {
            this.getMountManager().flushAll();
            this.ch.log((int)10000000, (int)2033074);
        } else {
            this.pendingFlush = true;
            this.ch.log((int)10000000, (int)2033075);
        }
    }

    public void allowFlush(boolean bl) {
        this.ch.log((int)10000000, (int)2033076, (boolean)bl);
        this.allowed = bl;
        if (this.pendingFlush) {
            this.getMountManager().flushAll();
            this.pendingFlush = false;
        }
    }

}

