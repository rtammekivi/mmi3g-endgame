/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import de.audi.atip.log.LogChannel;
import de.audi.atip.storage.StorageAccess;
import de.audi.atip.storage.StorageListener;
import de.audi.atip.storage.StorageManager;
import de.audi.atip.storage.StorageProvider;
import de.audi.atip.storage.StorageVisitor;

public class AccessLogProxy
implements StorageAccess,
StorageManager,
StorageProvider {
    private final Object target;
    private final LogChannel ch;
    private final String label;
    private final int level;

    public AccessLogProxy(Object object, LogChannel logChannel, int n, String string) {
        this.target = object;
        this.ch = logChannel;
        this.label = string;
        this.level = n;
    }

    public boolean getBoolean(int[] nArray) {
        this.ch.log(this.level, 2033077, (Object)nArray, (Object)this.label);
        boolean bl = ((StorageAccess)this.target).getBoolean(nArray);
        this.ch.log(this.level, 2033078, bl, (Object)this.label);
        return bl;
    }

    public byte getByte(int[] nArray) {
        this.ch.log(this.level, 2033079, (Object)nArray, (Object)this.label);
        byte by = ((StorageAccess)this.target).getByte(nArray);
        this.ch.log(this.level, 2033080, (Object)this.label, (long)by);
        return by;
    }

    public short getShort(int[] nArray) {
        this.ch.log(this.level, 2033081, (Object)nArray, (Object)this.label);
        short s = ((StorageAccess)this.target).getShort(nArray);
        this.ch.log(this.level, 2033082, (Object)this.label, (long)s);
        return s;
    }

    public char getChar(int[] nArray) {
        this.ch.log(this.level, 2033083, (Object)nArray, (Object)this.label);
        char c = ((StorageAccess)this.target).getChar(nArray);
        this.ch.log(this.level, 2033084, (Object)this.label, c);
        return c;
    }

    public int getInt(int[] nArray) {
        this.ch.log(this.level, 2033085, (Object)nArray, (Object)this.label);
        int n = ((StorageAccess)this.target).getInt(nArray);
        this.ch.log(this.level, 2033086, (Object)this.label, (long)n);
        return n;
    }

    public long getLong(int[] nArray) {
        this.ch.log(this.level, 2033087, (Object)nArray, (Object)this.label);
        long l = ((StorageAccess)this.target).getLong(nArray);
        this.ch.log(this.level, 2033088, (Object)this.label, l);
        return l;
    }

    public float getFloat(int[] nArray) {
        this.ch.log(this.level, 2033089, (Object)nArray, (Object)this.label);
        float f = ((StorageAccess)this.target).getFloat(nArray);
        this.ch.log(this.level, 2033090, (Object)this.label, (double)f);
        return f;
    }

    public double getDouble(int[] nArray) {
        this.ch.log(this.level, 2033091, (Object)nArray, (Object)this.label);
        double d = ((StorageAccess)this.target).getDouble(nArray);
        this.ch.log(this.level, 2033092, (Object)this.label, d);
        return d;
    }

    public Object get(int[] nArray) {
        this.ch.log(this.level, 2033093, (Object)nArray, (Object)this.label);
        Object object = ((StorageAccess)this.target).get(nArray);
        this.ch.log(this.level, 2033094, (Object)this.label, object);
        return object;
    }

    public void set(int[] nArray, Object object) {
        this.ch.log(this.level, 2033095, (Object)nArray, object, (Object)this.label);
        ((StorageAccess)this.target).set(nArray, object);
        this.ch.log(this.level, 2033096, (Object)this.label);
    }

    public void setBoolean(int[] nArray, boolean bl) {
        this.ch.log(this.level, 2033097, bl, (Object)nArray, (Object)this.label);
        ((StorageAccess)this.target).setBoolean(nArray, bl);
        this.ch.log(this.level, 2033098, (Object)this.label);
    }

    public void setByte(int[] nArray, byte by) {
        this.ch.log(this.level, 2033099, (Object)nArray, (Object)this.label, (long)by);
        ((StorageAccess)this.target).setByte(nArray, by);
        this.ch.log(this.level, 2033100, (Object)this.label);
    }

    public void setChar(int[] nArray, char c) {
        this.ch.log(this.level, 2033101, (Object)nArray, (Object)this.label, c);
        ((StorageAccess)this.target).setChar(nArray, c);
        this.ch.log(this.level, 2033102, (Object)this.label);
    }

    public void setDouble(int[] nArray, double d) {
        this.ch.log(this.level, 2033103, (Object)nArray, (Object)this.label, d);
        ((StorageAccess)this.target).setDouble(nArray, d);
        this.ch.log(this.level, 2033104, (Object)this.label);
    }

    public void setFloat(int[] nArray, float f) {
        this.ch.log(this.level, 2033105, (Object)nArray, (Object)this.label, (double)f);
        ((StorageAccess)this.target).setFloat(nArray, f);
        this.ch.log(this.level, 2033106, (Object)this.label);
    }

    public void setInt(int[] nArray, int n) {
        this.ch.log(this.level, 2033107, (Object)nArray, (Object)this.label, (long)n);
        ((StorageAccess)this.target).setInt(nArray, n);
        this.ch.log(this.level, 2033108, (Object)this.label);
    }

    public void setLong(int[] nArray, long l) {
        this.ch.log(this.level, 2033109, (Object)nArray, (Object)this.label, l);
        ((StorageAccess)this.target).setLong(nArray, l);
        this.ch.log(this.level, 2033110, (Object)this.label);
    }

    public void setShort(int[] nArray, short s) {
        this.ch.log(this.level, 2033111, (Object)nArray, (Object)this.label, (long)s);
        ((StorageAccess)this.target).setShort(nArray, s);
        this.ch.log(this.level, 2033112, (Object)this.label);
    }

    public void delete(int[] nArray) {
        this.ch.log(this.level, 2033113, (Object)nArray, (Object)this.label);
        ((StorageAccess)this.target).delete(nArray);
        this.ch.log(this.level, 2033114, (Object)this.label);
    }

    public boolean exists(int[] nArray) {
        this.ch.log(this.level, 2033115, (Object)nArray, (Object)this.label);
        boolean bl = ((StorageAccess)this.target).exists(nArray);
        this.ch.log(this.level, 2033116, bl, (Object)this.label);
        return bl;
    }

    public int getAttributes(int[] nArray) {
        this.ch.log(this.level, 2033117, (Object)nArray, (Object)this.label);
        int n = ((StorageAccess)this.target).getAttributes(nArray);
        this.ch.log(this.level, 2033118, (Object)this.label, (long)n);
        return n;
    }

    public String getString(int[] nArray) {
        this.ch.log(this.level, 2033119, (Object)nArray, (Object)this.label);
        String string = ((StorageAccess)this.target).getString(nArray);
        this.ch.log(this.level, 2033120, (Object)this.label, (Object)string);
        return string;
    }

    public int[] getKeys(int[] nArray) {
        this.ch.log(this.level, 2033121, (Object)nArray, (Object)this.label);
        int[] nArray2 = ((StorageAccess)this.target).getKeys(nArray);
        this.ch.log(this.level, 2033122, (Object)this.label, (Object)nArray2);
        return nArray2;
    }

    public boolean[] getBooleanArray(int[] nArray) {
        this.ch.log(this.level, 2033123, (Object)nArray, (Object)this.label);
        boolean[] blArray = ((StorageAccess)this.target).getBooleanArray(nArray);
        this.ch.log(this.level, 2033124, (Object)this.label, (Object)blArray);
        return blArray;
    }

    public byte[] getByteArray(int[] nArray) {
        this.ch.log(this.level, 2033125, (Object)nArray, (Object)this.label);
        byte[] byArray = ((StorageAccess)this.target).getByteArray(nArray);
        this.ch.log(this.level, 2033126, (Object)this.label, (Object)byArray);
        return byArray;
    }

    public int[] getIntArray(int[] nArray) {
        this.ch.log(this.level, 2033127, (Object)nArray, (Object)this.label);
        int[] nArray2 = ((StorageAccess)this.target).getIntArray(nArray);
        this.ch.log(this.level, 2033128, (Object)this.label, (Object)nArray2);
        return nArray2;
    }

    public int[] getIntSet(int[] nArray, int n) {
        this.ch.log(this.level, 2033129, (Object)nArray, (Object)this.label, (long)n);
        int[] nArray2 = ((StorageAccess)this.target).getIntSet(nArray, n);
        this.ch.log(this.level, 2033130, (Object)this.label, (Object)nArray2);
        return nArray2;
    }

    public long[] getLongArray(int[] nArray) {
        this.ch.log(this.level, 2033131, (Object)nArray, (Object)this.label);
        long[] lArray = ((StorageAccess)this.target).getLongArray(nArray);
        this.ch.log(this.level, 2033132, (Object)this.label, (Object)lArray);
        return lArray;
    }

    public String[] getStringArray(int[] nArray) {
        this.ch.log(this.level, 2033133, (Object)nArray, (Object)this.label);
        String[] stringArray = ((StorageAccess)this.target).getStringArray(nArray);
        this.ch.log(this.level, 2033134, (Object)this.label, (Object)stringArray);
        return stringArray;
    }

    public String[] getStringSet(int[] nArray, int n) {
        this.ch.log(this.level, 2033135, (Object)nArray, (Object)this.label, (long)n);
        String[] stringArray = ((StorageAccess)this.target).getStringSet(nArray, n);
        this.ch.log(this.level, 2033134, (Object)this.label, (Object)stringArray);
        return stringArray;
    }

    public Object[] getObjectSet(int[] nArray, int n) {
        this.ch.log(this.level, 2033136, (Object)nArray, (Object)this.label, (long)n);
        Object[] objectArray = ((StorageAccess)this.target).getObjectSet(nArray, n);
        this.ch.log(this.level, 2033137, (Object)this.label, (Object)objectArray);
        return objectArray;
    }

    public void setString(int[] nArray, String string) {
        this.ch.log(this.level, 2033138, (Object)nArray, (Object)string, (Object)this.label);
        ((StorageAccess)this.target).setString(nArray, string);
        this.ch.log(this.level, 2033139, (Object)this.label);
    }

    public void setBooleanArray(int[] nArray, boolean[] blArray) {
        this.ch.log(this.level, 2033140, (Object)nArray, (Object)blArray, (Object)this.label);
        ((StorageAccess)this.target).setBooleanArray(nArray, blArray);
        this.ch.log(this.level, 2033141, (Object)this.label);
    }

    public void setByteArray(int[] nArray, byte[] byArray) {
        this.ch.log(this.level, 2033142, (Object)nArray, (Object)byArray, (Object)this.label);
        ((StorageAccess)this.target).setByteArray(nArray, byArray);
        this.ch.log(this.level, 2033143, (Object)this.label);
    }

    public void setIntArray(int[] nArray, int[] nArray2) {
        this.ch.log(this.level, 2033144, (Object)nArray, (Object)nArray2, (Object)this.label);
        ((StorageAccess)this.target).setIntArray(nArray, nArray2);
        this.ch.log(this.level, 2033145, (Object)this.label);
    }

    public void setIntSet(int[] nArray, int n, int[] nArray2) {
        this.ch.log(this.level, 2033146, (Object)nArray, (Object)nArray2, (Object)this.label, (long)n);
        ((StorageAccess)this.target).setIntSet(nArray, n, nArray2);
        this.ch.log(this.level, 2033147, (Object)this.label);
    }

    public void setLongArray(int[] nArray, long[] lArray) {
        this.ch.log(this.level, 2033148, (Object)nArray, (Object)lArray, (Object)this.label);
        ((StorageAccess)this.target).setLongArray(nArray, lArray);
        this.ch.log(this.level, 2033149, (Object)this.label);
    }

    public void setStringArray(int[] nArray, String[] stringArray) {
        this.ch.log(this.level, 2033150, (Object)nArray, (Object)stringArray, (Object)this.label);
        ((StorageAccess)this.target).setStringArray(nArray, stringArray);
        this.ch.log(this.level, 2033151, (Object)this.label);
    }

    public void setStringSet(int[] nArray, int n, String[] stringArray) {
        this.ch.log(this.level, 2033152, (Object)nArray, (Object)stringArray, (Object)this.label, (long)n);
        ((StorageAccess)this.target).setStringSet(nArray, n, stringArray);
        this.ch.log(this.level, 2033151, (Object)this.label);
    }

    public void setObjectSet(int[] nArray, int n, Object[] objectArray) {
        this.ch.log(this.level, 2033153, (Object)nArray, (Object)objectArray, (Object)this.label, (long)n);
        ((StorageAccess)this.target).setObjectSet(nArray, n, objectArray);
        this.ch.log(this.level, 2033154, (Object)this.label);
    }

    public void secWrite(int[] nArray, Object object, Object object2) {
        this.ch.log(this.level, 2033155, (Object)nArray, object, object2, (Object)this.label);
        ((StorageAccess)this.target).secWrite(nArray, object, object2);
        this.ch.log(this.level, 2033156, (Object)this.label);
    }

    public byte[] exportData(int[] nArray) {
        this.ch.log(this.level, 2033157, (Object)nArray, (Object)this.label);
        byte[] byArray = ((StorageAccess)this.target).exportData(nArray);
        this.ch.log(this.level, 2033158, (Object)this.label, (Object)byArray);
        return byArray;
    }

    public void importData(int[] nArray, byte[] byArray) {
        this.ch.log(this.level, 2033159, (Object)nArray, (Object)byArray, (Object)this.label);
        ((StorageAccess)this.target).importData(nArray, byArray);
        this.ch.log(this.level, 2033160, (Object)this.label);
    }

    public void setAttribute(int[] nArray, int n, boolean bl) {
        this.ch.log(this.level, 2033161, bl, (Object)nArray, (Object)this.label, (long)n);
        ((StorageAccess)this.target).setAttribute(nArray, n, bl);
        this.ch.log(this.level, 2033162, (Object)this.label);
    }

    public boolean isNode(int[] nArray) {
        this.ch.log(this.level, 2033163, (Object)nArray, (Object)this.label);
        boolean bl = ((StorageAccess)this.target).isNode(nArray);
        this.ch.log(this.level, 2033164, bl, (Object)this.label);
        return bl;
    }

    public void addNode(int[] nArray) {
        this.ch.log(this.level, 2033165, (Object)nArray, (Object)this.label);
        ((StorageAccess)this.target).addNode(nArray);
        this.ch.log(this.level, 2033166, (Object)this.label);
    }

    public void removeNode(int[] nArray) {
        this.ch.log(this.level, 2033167, (Object)nArray, (Object)this.label);
        ((StorageAccess)this.target).removeNode(nArray);
        this.ch.log(this.level, 2033168, (Object)this.label);
    }

    public int[] getChildren(int[] nArray) {
        this.ch.log(this.level, 2033169, (Object)nArray, (Object)this.label);
        int[] nArray2 = ((StorageAccess)this.target).getChildren(nArray);
        this.ch.log(this.level, 2033170, (Object)this.label, (Object)nArray2);
        return nArray2;
    }

    public void addStorageListener(StorageListener storageListener, int[] nArray) {
        this.ch.log(this.level, 2033171, (Object)storageListener, (Object)nArray, (Object)this.label);
        ((StorageAccess)this.target).addStorageListener(storageListener, nArray);
        this.ch.log(this.level, 2033172, (Object)this.label);
    }

    public void addStorageListener(StorageListener storageListener) {
        this.ch.log(this.level, 2033173, (Object)storageListener, (Object)this.label);
        ((StorageAccess)this.target).addStorageListener(storageListener);
        this.ch.log(this.level, 2033172, (Object)this.label);
    }

    public void removeStorageListener(StorageListener storageListener) {
        this.ch.log(this.level, 2033174, (Object)storageListener, (Object)this.label);
        ((StorageAccess)this.target).removeStorageListener(storageListener);
        this.ch.log(this.level, 2033175, (Object)this.label);
    }

    public boolean getBoolean(int[] nArray, boolean bl) {
        this.ch.log(this.level, 2033176, bl, (Object)nArray, (Object)this.label);
        boolean bl2 = ((StorageManager)this.target).getBoolean(nArray, bl);
        this.ch.log(this.level, 2033078, bl2, (Object)this.label);
        return bl2;
    }

    public byte getByte(int[] nArray, byte by) {
        this.ch.log(this.level, 2033177, (Object)nArray, (Object)this.label, (long)by);
        byte by2 = ((StorageManager)this.target).getByte(nArray, by);
        this.ch.log(this.level, 2033080, (Object)this.label, (long)by2);
        return by2;
    }

    public short getShort(int[] nArray, short s) {
        this.ch.log(this.level, 2033178, (Object)nArray, (Object)this.label, (long)s);
        short s2 = ((StorageManager)this.target).getShort(nArray, s);
        this.ch.log(this.level, 2033082, (Object)this.label, (long)s2);
        return s2;
    }

    public char getChar(int[] nArray, char c) {
        this.ch.log(this.level, 2033179, (Object)nArray, (Object)this.label, c);
        char c2 = ((StorageManager)this.target).getChar(nArray, c);
        this.ch.log(this.level, 2033084, (Object)this.label, c2);
        return c2;
    }

    public int getInt(int[] nArray, int n) {
        this.ch.log(this.level, 2033180, (Object)nArray, (Object)this.label, (long)n);
        int n2 = ((StorageManager)this.target).getInt(nArray, n);
        this.ch.log(this.level, 2033086, (Object)this.label, (long)n2);
        return n2;
    }

    public long getLong(int[] nArray, long l) {
        this.ch.log(this.level, 2033181, (Object)nArray, (Object)this.label, l);
        long l2 = ((StorageManager)this.target).getLong(nArray, l);
        this.ch.log(this.level, 2033088, (Object)this.label, l2);
        return l2;
    }

    public float getFloat(int[] nArray, float f) {
        this.ch.log(this.level, 2033182, (Object)nArray, (Object)this.label, (double)f);
        float f2 = ((StorageManager)this.target).getFloat(nArray, f);
        this.ch.log(this.level, 2033090, (Object)this.label, (double)f2);
        return f2;
    }

    public double getDouble(int[] nArray, double d) {
        this.ch.log(this.level, 2033183, (Object)nArray, (Object)this.label, d);
        double d2 = ((StorageManager)this.target).getDouble(nArray, d);
        this.ch.log(this.level, 2033092, (Object)this.label, d2);
        return d2;
    }

    public Object get(int[] nArray, Object object) {
        this.ch.log(this.level, 2033184, (Object)nArray, object, (Object)this.label);
        Object object2 = ((StorageManager)this.target).get(nArray, object);
        this.ch.log(this.level, 2033094, (Object)this.label, object2);
        return object2;
    }

    public String getString(int[] nArray, String string) {
        this.ch.log(this.level, 2033185, (Object)nArray, (Object)string, (Object)this.label);
        String string2 = ((StorageManager)this.target).getString(nArray, string);
        this.ch.log(this.level, 2033120, (Object)this.label, (Object)string2);
        return string2;
    }

    public boolean[] getBooleanArray(int[] nArray, boolean[] blArray) {
        this.ch.log(this.level, 2033186, (Object)nArray, (Object)blArray, (Object)this.label);
        boolean[] blArray2 = ((StorageManager)this.target).getBooleanArray(nArray, blArray);
        this.ch.log(this.level, 2033124, (Object)this.label, (Object)blArray2);
        return blArray2;
    }

    public byte[] getByteArray(int[] nArray, byte[] byArray) {
        this.ch.log(this.level, 2033187, (Object)nArray, (Object)byArray, (Object)this.label);
        byte[] byArray2 = ((StorageManager)this.target).getByteArray(nArray, byArray);
        this.ch.log(this.level, 2033126, (Object)this.label, (Object)byArray2);
        return byArray2;
    }

    public int[] getIntArray(int[] nArray, int[] nArray2) {
        this.ch.log(this.level, 2033188, (Object)nArray, (Object)nArray2, (Object)this.label);
        int[] nArray3 = ((StorageManager)this.target).getIntArray(nArray, nArray2);
        this.ch.log(this.level, 2033128, (Object)this.label, (Object)nArray3);
        return nArray3;
    }

    public int[] getIntSet(int[] nArray, int n, int[] nArray2) {
        this.ch.log(this.level, 2033189, (Object)nArray, (Object)nArray2, (Object)this.label, (long)n);
        int[] nArray3 = ((StorageManager)this.target).getIntSet(nArray, n, nArray2);
        this.ch.log(this.level, 2033130, (Object)this.label, (Object)nArray3);
        return nArray3;
    }

    public long[] getLongArray(int[] nArray, long[] lArray) {
        this.ch.log(this.level, 2033190, (Object)nArray, (Object)lArray, (Object)this.label);
        long[] lArray2 = ((StorageManager)this.target).getLongArray(nArray, lArray);
        this.ch.log(this.level, 2033132, (Object)this.label, (Object)lArray2);
        return lArray2;
    }

    public String[] getStringArray(int[] nArray, String[] stringArray) {
        this.ch.log(this.level, 2033191, (Object)nArray, (Object)stringArray, (Object)this.label);
        String[] stringArray2 = ((StorageManager)this.target).getStringArray(nArray, stringArray);
        this.ch.log(this.level, 2033192, (Object)this.label, (Object)stringArray2);
        return stringArray2;
    }

    public String[] getStringSet(int[] nArray, int n, String[] stringArray) {
        this.ch.log(this.level, 2033193, (Object)nArray, (Object)stringArray, (Object)this.label, (long)n);
        String[] stringArray2 = ((StorageManager)this.target).getStringSet(nArray, n, stringArray);
        this.ch.log(this.level, 2033134, (Object)this.label, (Object)stringArray2);
        return stringArray2;
    }

    public Object[] getObjectSet(int[] nArray, int n, Object[] objectArray) {
        this.ch.log(this.level, 2033194, (Object)nArray, (Object)objectArray, (Object)this.label, (long)n);
        Object[] objectArray2 = ((StorageManager)this.target).getObjectSet(nArray, n, objectArray);
        this.ch.log(this.level, 2033137, (Object)this.label, (Object)objectArray2);
        return objectArray2;
    }

    public boolean hasAttribute(int[] nArray, int n) {
        this.ch.log(this.level, 2033195, (Object)nArray, (Object)this.label, (long)n);
        boolean bl = ((StorageManager)this.target).hasAttribute(nArray, n);
        this.ch.log(this.level, 2033196, bl, (Object)this.label);
        return bl;
    }

    public boolean nodeExists(int[] nArray) {
        this.ch.log(this.level, 2033197, (Object)nArray, (Object)this.label);
        boolean bl = ((StorageManager)this.target).nodeExists(nArray);
        this.ch.log(this.level, 2033198, bl, (Object)this.label);
        return bl;
    }

    public boolean keyExists(int[] nArray) {
        this.ch.log(this.level, 2033199, (Object)nArray, (Object)this.label);
        boolean bl = ((StorageManager)this.target).keyExists(nArray);
        this.ch.log(this.level, 2033200, bl, (Object)this.label);
        return bl;
    }

    public void visitStorageTree(StorageVisitor storageVisitor, int[] nArray) {
        this.ch.log(this.level, 2033201, (Object)storageVisitor, (Object)nArray, (Object)this.label);
        ((StorageManager)this.target).visitStorageTree(storageVisitor, nArray);
        this.ch.log(this.level, 2033202, (Object)this.label);
    }

    public void visitStorageTree(StorageVisitor storageVisitor) {
        this.ch.log(this.level, 2033203, (Object)storageVisitor, (Object)this.label);
        ((StorageManager)this.target).visitStorageTree(storageVisitor);
        this.ch.log(this.level, 2033202, (Object)this.label);
    }

    public void start() {
        this.ch.log(this.level, 2033204, (Object)this.label);
        ((StorageProvider)this.target).start();
        this.ch.log(this.level, 2033205, (Object)this.label);
    }

    public void stop() {
        this.ch.log(this.level, 2033206, (Object)this.label);
        ((StorageProvider)this.target).stop();
        this.ch.log(this.level, 2033207, (Object)this.label);
    }

    public void flush() {
        this.ch.log(this.level, 2033208, (Object)this.label);
        ((StorageAccess)this.target).flush();
        this.ch.log(this.level, 2033209, (Object)this.label);
    }

    public void allowFlush(boolean bl) {
        this.ch.log(this.level, 2033210, (Object)this.label, (Object)(bl ? "true" : "false"));
        ((StorageAccess)this.target).allowFlush(bl);
        this.ch.log(this.level, 2033211, (Object)this.label);
    }
}

