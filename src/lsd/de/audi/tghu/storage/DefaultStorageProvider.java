// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.storage;

import de.audi.atip.storage.StorageUtils;
import java.io.ObjectOutputStream;
import java.io.ObjectInputStream;
import java.io.BufferedInputStream;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.OutputStream;
import java.io.BufferedOutputStream;
import java.io.FileOutputStream;
import java.util.HashMap;
import java.util.Map;
import de.audi.atip.storage.NodeNotFoundException;
import de.audi.atip.storage.MissingStorageProviderException;
import de.audi.atip.storage.ValueMissingException;
import de.audi.atip.storage.IncompatibleTypeException;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.thread.ATIPThreadPool;
import java.util.HashSet;
import java.util.Iterator;
import java.io.IOException;
import de.audi.atip.log.LogChannel;
import java.util.Set;
import java.io.File;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.storage.StorageProvider;
import de.audi.tghu.storage.BaseStorageProvider;
import de.audi.tghu.storage.Statistic;

class DefaultStorageProvider extends BaseStorageProvider implements StorageProvider, Runnable, MessageListener
{
    private static final String flushPrio = "DefaultStorageProvider.FlushThread.Prio";
    private static final int FLUSH_INTERVAL = 30000;
    private static final boolean USE_CACHE = true;
    private static final String DIR_FILE_PREFIX = "Dir";
    private static final String VALUE_FILE_PREFIX = "Value";
    private boolean flushActive;
    private File physicalFile;
    private Node rootNode;
    private Set dirty;
    private LogChannel perf;
    private LogChannel def;
    
    public DefaultStorageProvider(final File physicalFile, final LogChannel def, final LogChannel perf) {
        this.physicalFile = physicalFile;
        this.def = def;
        this.perf = perf;
        this.flushActive = false;
    }
    
    public String toString() {
        return "DfltStorage: " + this.physicalFile;
    }
    
    public void allowFlush(final boolean b) {
    }
    
    public synchronized void flush() {
        this.def.log(10000000, 2032942);
        long l;
        long l2;
        if (this.dirty.size() > 0) {
            Node node;
            final Iterator iterator = this.dirty.iterator();
            while (iterator.hasNext()) {
                node = (Node)iterator.next();
                try {
                    node.writeFile(node.getValueFile(), node.value);
                }
                catch (final IOException ex) {
                    this.def.log(10000, 2032943, node);
                }
            }
            this.dirty.clear();
            this.def.log(10000000, 2032944);
        }
    }
    
    private synchronized void waitForSync(final String s) {
        try {
            this.wait(30000L);
        }
        catch (final InterruptedException ex) {
            this.def.log(10000000, 2032945, s);
            Thread.interrupted();
        }
    }
    
    public synchronized void start() {
        if (this.flushActive) {
            return;
        }
        this.dirty = new HashSet();
        if (!this.physicalFile.exists() || !this.physicalFile.isDirectory()) {
            this.def.log(10000, 2032946, this.physicalFile.getAbsolutePath());
            return;
        }
        this.rootNode = new Node(null, 0, this.physicalFile);
        int int1;
        try {
            int1 = Integer.parseInt(System.getProperty("DefaultStorageProvider.FlushThread.Prio"));
        }
        catch (final Exception ex) {
            int1 = 5;
        }
        ATIPThreadPool.getDefault().execute(this, int1);
        this.waitForSync("start flush thread");
    }
    
    private synchronized void shutdown() {
        if (this.flushActive) {
            this.flushActive = false;
            this.notify();
            this.waitForSync("stop flush thread");
        }
        this.flush();
    }
    
    public void stop() {
        this.shutdown();
        this.rootNode = null;
        super.stop();
    }
    
    public void addMessageDistributor(final MessageDistributor messageDistributor) {
    }
    
    public void processMessage(final int n) {
        if (5 == n) {
            this.def.log(100000, 2032947);
            this.shutdown();
        }
    }
    
    public void run() {
        try {
            this.flushActive = true;
            if (this.def != null) {
                this.def.log(10000000, 2032948);
            }
            synchronized (this) {
                this.notify();
            }
            Thread.currentThread().setName(Thread.currentThread().getName() + this.toString());
            while (this.flushActive) {
                this.waitForSync("flush thread");
                this.flush();
            }
        }
        finally {
            this.flushActive = false;
            if (this.def != null) {
                this.def.log(10000000, 2032949);
            }
            synchronized (this) {
                this.notify();
            }
        }
    }
    
    public synchronized Object get(final int[] array) {
        final long currentTimeMillis = System.currentTimeMillis();
        try {
            final Object access$400 = this.rootNode.resolveLeafAddress(array).getValue();
            Statistic.getStatistic(array[0]).countRead(System.currentTimeMillis() - currentTimeMillis);
            return access$400;
        }
        catch (final RuntimeException ex) {
            Statistic.getStatistic(array[0]).countReadError();
            throw ex;
        }
    }
    
    public boolean getBoolean(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Boolean)value).booleanValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Boolean.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public byte getByte(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Byte)value).byteValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Byte.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public char getChar(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Character)value).charValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Character.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public short getShort(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Short)value).shortValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Short.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public int getInt(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Integer)value).intValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Integer.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public long getLong(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Long)value).longValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Long.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public float getFloat(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Float)value).floatValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Float.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public double getDouble(final int[] array) {
        final Object value = this.get(array);
        try {
            return ((Double)value).doubleValue();
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), Double.class);
        }
        catch (final NullPointerException ex2) {
            throw new ValueMissingException(array);
        }
    }
    
    public String getString(final int[] array) {
        final Object value = this.get(array);
        try {
            return (String)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), String.class);
        }
    }
    
    public boolean[] getBooleanArray(final int[] array) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object value = this.get(array);
        try {
            return (boolean[])(Object)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), boolean[].class);
        }
    }
    
    public byte[] getByteArray(final int[] array) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object value = this.get(array);
        try {
            return (byte[])(Object)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), byte[].class);
        }
    }
    
    public int[] getIntArray(final int[] array) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object value = this.get(array);
        try {
            return (int[])(Object)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), int[].class);
        }
    }
    
    public int[] getIntSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final int[] array2 = new int[n];
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            array2[i] = this.getInt(array);
            ++array[n2];
        }
        array[n2] -= n;
        return array2;
    }
    
    public long[] getLongArray(final int[] array) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object value = this.get(array);
        try {
            return (long[])(Object)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), long[].class);
        }
    }
    
    public Object[] getObjectSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object[] array2 = new Object[n];
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            array2[i] = this.get(array);
            ++array[n2];
        }
        array[n2] -= n;
        return array2;
    }
    
    public String[] getStringArray(final int[] array) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final Object value = this.get(array);
        try {
            return (String[])(Object)value;
        }
        catch (final ClassCastException ex) {
            throw new IncompatibleTypeException(array, value.getClass(), int[].class);
        }
    }
    
    public String[] getStringSet(final int[] array, final int n) throws MissingStorageProviderException, NodeNotFoundException, ValueMissingException, IncompatibleTypeException {
        final String[] array2 = new String[n];
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            array2[i] = this.getString(array);
            ++array[n2];
        }
        array[n2] -= n;
        return array2;
    }
    
    public synchronized void set(final int[] array, final Object o) {
        final long currentTimeMillis = System.currentTimeMillis();
        try {
            this.rootNode.setValue(array, o);
            this.broadcast(array, 1);
            Statistic.getStatistic(array[0]).countWrite(System.currentTimeMillis() - currentTimeMillis);
        }
        catch (final RuntimeException ex) {
            Statistic.getStatistic(array[0]).countWriteError();
            throw ex;
        }
    }
    
    public void setBoolean(final int[] array, final boolean b) {
        this.set(array, new Boolean(b));
    }
    
    public void setByte(final int[] array, final byte b) {
        this.set(array, new Byte(b));
    }
    
    public void setChar(final int[] array, final char c) {
        this.set(array, new Character(c));
    }
    
    public void setShort(final int[] array, final short n) {
        this.set(array, new Short(n));
    }
    
    public void setInt(final int[] array, final int n) {
        this.set(array, new Integer(n));
    }
    
    public void setLong(final int[] array, final long n) {
        this.set(array, new Long(n));
    }
    
    public void setFloat(final int[] array, final float n) {
        this.set(array, new Float(n));
    }
    
    public void setDouble(final int[] array, final double n) {
        this.set(array, new Double(n));
    }
    
    public void setString(final int[] array, final String s) {
        this.set(array, s);
    }
    
    public void setBooleanArray(final int[] array, final boolean[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        this.set(array, array2);
    }
    
    public void setByteArray(final int[] array, final byte[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        this.set(array, array2);
    }
    
    public void setIntArray(final int[] array, final int[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        this.set(array, array2);
    }
    
    public void setIntSet(final int[] array, final int n, final int[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            this.setInt(array, array2[i]);
            ++array[n2];
        }
        array[n2] -= n;
    }
    
    public void setLongArray(final int[] array, final long[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        this.set(array, array2);
    }
    
    public void setObjectSet(final int[] array, final int n, final Object[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            this.set(array, array2[i]);
            ++array[n2];
        }
        array[n2] -= n;
    }
    
    public void setStringArray(final int[] array, final String[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        this.set(array, array2);
    }
    
    public void setStringSet(final int[] array, final int n, final String[] array2) throws MissingStorageProviderException, NodeNotFoundException, IncompatibleTypeException {
        final int n2 = array.length - 1;
        for (int i = 0; i < n; ++i) {
            this.set(array, array2[i]);
            ++array[n2];
        }
        array[n2] -= n;
    }
    
    public void secWrite(final int[] array, final Object o, final Object o2) {
        throw new UnsupportedOperationException();
    }
    
    public byte[] exportData(final int[] array) {
        throw new UnsupportedOperationException();
    }
    
    public void importData(final int[] array, final byte[] array2) {
        throw new UnsupportedOperationException();
    }
    
    public void setAttribute(final int[] array, final int n, final boolean b) {
        final Node access$600 = this.rootNode.resolveNodeAddress(array, 0);
        int n2 = access$600.getAttributes();
        if (b) {
            n2 = (n2 | n);
        }
        else {
            n2 = (n2 & ~n);
        }
        try {
            access$600.setAttributes(n2);
        }
        catch (final IOException ex) {
            this.def.log(1000, 2032950, array);
        }
        this.broadcast(array, 2);
    }
    
    public int getAttributes(final int[] array) {
        return this.rootNode.resolveNodeAddress(array, 0).getAttributes();
    }
    
    public boolean exists(final int[] array) {
        try {
            this.rootNode.resolve(array, 0);
            return true;
        }
        catch (final Exception ex) {
            return false;
        }
    }
    
    public boolean isNode(final int[] array) throws MissingStorageProviderException, NodeNotFoundException {
        try {
            this.rootNode.resolveNodeAddress(array, 0);
            return true;
        }
        catch (final Exception ex) {
            return false;
        }
    }
    
    public synchronized void addNode(final int[] array) {
        final Node access$1000 = this.rootNode.resolveParent(array, true);
        access$1000.createNodeFromFile(access$1000.getDirFile(array[array.length - 1]));
        this.broadcast(array, 3);
    }
    
    public synchronized void removeNode(final int[] array) {
        this.flush();
        final Node access$1000 = this.rootNode.resolveParent(array, false);
        try {
            access$1000.removeChildNode(array[array.length - 1]);
        }
        catch (final NullPointerException ex) {
            throw new NodeNotFoundException(array, array);
        }
        this.broadcast(array, 4);
    }
    
    public synchronized void delete(final int[] array) {
        this.flush();
        final Node access$1000 = this.rootNode.resolveParent(array, false);
        try {
            access$1000.removeChildLeaf(array[array.length - 1]);
        }
        catch (final NullPointerException ex) {
            throw new ValueMissingException(array);
        }
        this.broadcast(array, 5);
    }
    
    public int[] getChildren(final int[] array) {
        return this.rootNode.resolveNodeAddress(array, 0).getChildren();
    }
    
    public int[] getKeys(final int[] array) {
        this.flush();
        return this.rootNode.resolveNodeAddress(array, 0).getKeys();
    }
    
    private final class Node
    {
        private static final String NODE_DATA = "NODE_DATA";
        private final int id;
        private Object value;
        private int attributes;
        private final Node parent;
        private Map children;
        private final File dir;
        private final File attFile;
        private boolean initialized;
        
        Node(final Node parent, final int id, final File dir) {
            this.attributes = 0;
            this.id = id;
            this.value = null;
            this.parent = parent;
            this.dir = dir;
            this.children = new HashMap();
            this.initialized = false;
            this.attFile = new File(this.dir, "NODE_DATA");
            this.attributes = this.readAttributes();
            if (!this.dir.exists()) {
                this.dir.mkdir();
            }
        }
        
        Node(final Node node, final int n) {
            this(node, n, node.getDirFile(n));
        }
        
        Node(final Node parent, final int id, final Object o) {
            this.attributes = 0;
            this.id = id;
            this.parent = parent;
            this.value = o;
            this.dir = null;
            this.attFile = null;
            this.children = null;
            this.initialized = false;
            this.setValue(o);
        }
        
        private boolean isLeaf() {
            return this.dir == null;
        }
        
        private int getId() {
            return this.id;
        }
        
        private Object getValue() {
            return this.value;
        }
        
        private void setValue(final Object value) {
            this.value = value;
            DefaultStorageProvider.this.dirty.add(this);
        }
        
        private String getName() {
            if (this.isLeaf()) {
                return this.getValueFile().getAbsolutePath();
            }
            return this.dir.getAbsolutePath();
        }
        
        public String toString() {
            return "Node " + this.getName() + ".";
        }
        
        private File getValueFile(final int n) {
            return this.isLeaf() ? null : new File(this.getDirFile(), "Value" + n);
        }
        
        private File getDirFile(final int n) {
            return this.isLeaf() ? null : new File(this.getDirFile(), "Dir" + n);
        }
        
        private File getValueFile() {
            return this.isLeaf() ? this.parent.getValueFile(this.getId()) : null;
        }
        
        private File getDirFile() {
            return this.dir;
        }
        
        private Object readFile(final File file) {
            Object object = null;
            ObjectInputStream objectInputStream = null;
            try {
                objectInputStream = new ObjectInputStream(new BufferedInputStream(new FileInputStream(file)));
                object = objectInputStream.readObject();
            }
            catch (final FileNotFoundException ex) {
                return null;
            }
            catch (final IOException ex2) {
                DefaultStorageProvider.this.def.log(1000000, 2032954, file.getAbsolutePath(), ex2);
            }
            catch (final ClassNotFoundException ex3) {
                DefaultStorageProvider.this.def.log(10000, 2032955, file.getAbsolutePath(), ex3);
            }
            catch (final ClassCastException ex4) {
                DefaultStorageProvider.this.def.log(10000, 2032956, file.getAbsolutePath(), ex4);
            }
            finally {
                if (objectInputStream != null) {
                    try {
                        objectInputStream.close();
                    }
                    catch (final IOException ex5) {
                        DefaultStorageProvider.this.def.log(10000, 2032957, file.getAbsolutePath(), ex5);
                    }
                }
            }
            return object;
        }
        
        private void writeFile(final File file, final Object o) throws IOException {
            ObjectOutputStream objectOutputStream = null;
            try {
                objectOutputStream = new ObjectOutputStream(new BufferedOutputStream(new FileOutputStream(file)));
                objectOutputStream.writeObject(o);
            }
            catch (final IOException ex) {
                DefaultStorageProvider.this.def.log(10000, 2032960, file.getAbsolutePath(), ex);
                throw ex;
            }
            finally {
                if (objectOutputStream != null) {
                    objectOutputStream.close();
                }
            }
        }
        
        private Node getChild(final int n) {
            if (this.isLeaf()) {
                return null;
            }
            if (!this.initialized) {
                this.init();
            }
            return (Node)this.children.get(new Integer(n));
        }
        
        private void addChild(final Node node) {
            this.children.put(new Integer(node.getId()), node);
        }
        
        private void createNodeFromFile(final File file) {
            if (file.getName().startsWith("Dir")) {
                final int id = Integer.parseInt(file.getName().substring("Dir".length()));
                this.addChild(new Node(this, id, file));
            }
        }
        
        private void createLeafFromFile(final File file) {
            if (file.getName().startsWith("Value")) {
                final int id = Integer.parseInt(file.getName().substring("Value".length()));
                this.addChild(new Node(this, id, this.readFile(file)));
            }
        }
        
        private void init() {
            long l;
            long l2;
            if (this.isLeaf()) {
                return;
            }
            final File[] listFiles = this.dir.listFiles();
            for (int i = 0; i < listFiles.length; ++i) {
                if (listFiles[i].isDirectory()) {
                    this.createNodeFromFile(listFiles[i]);
                }
                else {
                    this.createLeafFromFile(listFiles[i]);
                }
            }
            this.initialized = true;
        }
        
        private void delete() {
            final File valueFile = this.getValueFile();
            if (!valueFile.delete()) {
                DefaultStorageProvider.this.def.log(100000, 2032962, valueFile.getAbsolutePath());
            }
        }
        
        private void removeChildNode(final int n) {
            this.getChild(n).remove();
            this.children.remove(new Integer(n));
        }
        
        private void removeChildLeaf(final int n) {
            this.getChild(n).delete();
            this.children.remove(new Integer(n));
        }
        
        private void remove() {
            if (this.isLeaf()) {
                return;
            }
            final Iterator iterator = this.children.values().iterator();
            Node node1;
            while (iterator.hasNext()) {
                (node1 = (Node)iterator.next()).remove();
            }
            this.children.clear();
            final File[] listFiles = this.dir.listFiles();
            for (int i = 0; i < listFiles.length; ++i) {
                if (!listFiles[i].delete()) {
                    DefaultStorageProvider.this.def.log(100000, 2032963, listFiles[i].getAbsolutePath());
                }
            }
            if (!this.dir.delete()) {
                DefaultStorageProvider.this.def.log(100000, 2032964, this.dir.getAbsolutePath());
            }
        }
        
        private void setAttributes(final int attributes) throws IOException {
            this.attributes = attributes;
            this.writeFile(this.attFile, new Integer(attributes));
        }
        
        private int readAttributes() {
            if (this.attFile.exists()) {
                final Object file = this.readFile(this.attFile);
                if (file != null && file instanceof Long) {
                    return ((Integer)file).intValue();
                }
            }
            return 0;
        }
        
        private int getAttributes() {
            return this.attributes;
        }
        
        private int[] getChildren() {
            if (this.isLeaf()) {
                return null;
            }
            if (!this.initialized) {
                this.init();
            }
            final int[] array = new int[this.children.size()];
            int n = 0;
            final Iterator iterator = this.children.values().iterator();
            while (iterator.hasNext()) {
                final Node node = (Node)iterator.next();
                if (!node.isLeaf()) {
                    array[n++] = node.getId();
                }
            }
            return StorageUtils.subAddress(array, 0, n);
        }
        
        private int[] getKeys() {
            if (this.isLeaf()) {
                return null;
            }
            if (!this.initialized) {
                this.init();
            }
            final int[] array = new int[this.children.size()];
            int n = 0;
            final Iterator iterator = this.children.values().iterator();
            while (iterator.hasNext()) {
                final Node node = (Node)iterator.next();
                if (node.isLeaf()) {
                    array[n++] = node.getId();
                }
            }
            return StorageUtils.subAddress(array, 0, n);
        }
        
        private Node resolve(final int[] array, final int n) {
            if (n == array.length) {
                return this;
            }
            final Node child = this.getChild(array[n]);
            if (child != null) {
                return child.resolve(array, n + 1);
            }
            throw new NodeNotFoundException(StorageUtils.subAddress(array, 0, n), array);
        }
        
        private Node resolveParent(int[] nArray, int n, boolean bl) {
            if (n == nArray.length - 1) {
                if (this.isLeaf()) {
                    throw new NodeNotFoundException(nArray, nArray);
                }
                return this;
            }
            Node node = this.getChild(nArray[n]);
            if (node == null && bl) {
                this.createNodeFromFile(this.getDirFile(nArray[n]));
                DefaultStorageProvider.this.broadcast(StorageUtils.subAddress(nArray, 0, n), 3);
                node = this.getChild(nArray[n]);
            }
            if (node != null) {
                if (node.isLeaf()) {
                    throw new NodeNotFoundException(StorageUtils.subAddress(nArray, 0, n), nArray);
                }
                return node.resolveParent(nArray, n + 1, bl);
            }
            throw new NodeNotFoundException(StorageUtils.subAddress(nArray, 0, n), nArray);
        }
        
        private Node resolveParent(final int[] array, final boolean b) {
            if (array.length == 0) {
                DefaultStorageProvider.this.def.log(10000, 2032965);
                throw new IllegalArgumentException("require leaf address; address=%1" + StorageUtils.addressToString(array));
            }
            return this.resolveParent(array, 0, b);
        }
        
        private Node resolveNodeAddress(final int[] array, final int n) {
            final Node resolve = this.resolve(array, n);
            if (resolve.isLeaf()) {
                throw new NodeNotFoundException(array, array);
            }
            return resolve;
        }
        
        private Node resolveLeafAddress(int[] nArray) {
            Node node = this.resolveParent(nArray, false);
            Node node2 = node.getChild(nArray[nArray.length - 1]);
            if (node2 == null || !node2.isLeaf()) {
                throw new ValueMissingException(nArray);
            }
            return node2;
        }
        
        private void setValue(final int[] array, final Object value) {
            final Node resolveParent = this.resolveParent(array, true);
            final Node child = resolveParent.getChild(array[array.length - 1]);
            if (child != null) {
                if (child.isLeaf()) {
                    child.setValue(value);
                } else {
                    throw new IncompatibleTypeException(array, value.getClass());
                }
            }
            else {
                resolveParent.addChild(new Node(resolveParent, array[array.length - 1], value));
            }
        }
    }
}
