// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.storage;

import de.audi.atip.thread.ATIPThreadPool;
import java.util.ArrayList;
import java.util.HashMap;
import de.audi.atip.storage.StorageUtils;
import de.audi.atip.storage.ValueMissingException;
import de.audi.atip.storage.ProviderFailedException;
import java.io.UnsupportedEncodingException;
import de.audi.atip.util.ByteArrayData;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.InputStream;
import java.io.ObjectInputStream;
import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.OutputStream;
import java.io.ObjectOutputStream;
import java.io.ByteArrayOutputStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import de.audi.atip.base.Framework;
import org.dsi.ifc.persistence.DSIPersistence;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.persistence.DSIPersistenceListener;
import de.audi.atip.storage.StorageProvider;
import de.audi.tghu.storage.BaseStorageProvider;
import de.audi.tghu.storage.Statistic;

public class DSIStorageProvider extends BaseStorageProvider implements StorageProvider, DSIPersistenceListener
{
    public static final long ALLOWED_DURATION = 5000L;
    public static final int ERRORCODE_TIMEOUT = 100;
    private static final String dsiDecoderName = "DSIDecoderThread";
    private static LogChannel log;
    private DSIPersistence provider;
    private RequestRegistry registry;
    private StorageWatchDog watchDog;
    private boolean dirtyFlag;
    
    public DSIStorageProvider() {
        this.provider = null;
        this.registry = new RequestRegistry();
        this.watchDog = new StorageWatchDog();
        this.dirtyFlag = false;
        setLogChannel(Framework.getLogChannel("Fw.Storage.Provider"));
    }
    
    public DSIStorageProvider(final DSIPersistence provider) {
        this.provider = null;
        this.registry = new RequestRegistry();
        this.watchDog = new StorageWatchDog();
        this.dirtyFlag = false;
        setLogChannel(Framework.getLogChannel("Fw.Storage.Provider"));
        this.setProvider(provider);
    }
    
    static void setLogChannel(final LogChannel log) {
        DSIStorageProvider.log = log;
    }
    
    void setProvider(final DSIPersistence provider) {
        this.provider = provider;
        try {
            provider.setNotification(this);
            provider.getVisibleSystemLanguages();
        }
        catch (final DSIFatalException ex) {
            ex.printStackTrace();
        }
        catch (final DSINonFatalException ex2) {
            ex2.printStackTrace();
        }
    }
    
    private boolean isDSIDecoderThread() {
        return Thread.currentThread().getName().startsWith("DSIDecoderThread");
    }
    
    private void checkRecursion() {
        if (this.isDSIDecoderThread()) {
            DSIStorageProvider.log.log(100000, 2032966, Thread.currentThread().getName());
        }
    }
    
    public void flush() {
        DSIStorageProvider.log.log(1000000, 2032967);
        try {
            if (this.dirtyFlag) {
                DSIStorageProvider.log.log(10000000, 2032968);
                this.provider.flushSQLDatabase();
                this.dirtyFlag = false;
            }
            else {
                DSIStorageProvider.log.log(10000000, 2032969);
            }
        }
        catch (final DSINonFatalException ex) {
            DSIStorageProvider.log.log(10000, 2032970, ex);
        }
        catch (final DSIFatalException ex2) {
            DSIStorageProvider.log.log(10000, 2032970, ex2);
        }
    }
    
    public void allowFlush(final boolean b) {
    }
    
    public void start() {
        this.watchDog.start();
    }
    
    public void stop() {
        this.watchDog.stop();
    }
    
    private static byte[] serialize(final Object o) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final ObjectOutputStream objectOutputStream = new ObjectOutputStream(byteArrayOutputStream);
        objectOutputStream.writeObject(o);
        objectOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static Object deserialize(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return null;
        }
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        ObjectInputStream objectInputStream = new ObjectInputStream(byteArrayInputStream);
        return objectInputStream.readObject();
    }
    
    private static byte[] serializeLong(final long n) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        dataOutputStream.writeLong(n);
        dataOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static long deserializeLong(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return 0L;
        }
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        return dataInputStream.readLong();
    }
    
    private static byte[] serializeFloat(final float n) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        dataOutputStream.writeFloat(n);
        dataOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static float deserializeFloat(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return 0.0f;
        }
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        return dataInputStream.readFloat();
    }
    
    private static byte[] serializeDouble(final double n) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        dataOutputStream.writeDouble(n);
        dataOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static double deserializeDouble(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return 0.0;
        }
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        return dataInputStream.readDouble();
    }
    
    private static byte[] serializeBooleanArray(final boolean[] array) {
        final byte[] array2 = new byte[array.length];
        for (int i = 0; i < array.length; ++i) {
            array2[i] = (byte)(array[i] ? 1 : 0);
        }
        return array2;
    }
    
    private static byte[] serializeIntArray(final int[] array) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        for (int i = 0; i < array.length; ++i) {
            dataOutputStream.writeInt(array[i]);
        }
        dataOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static boolean[] deserializeBooleanArray(final byte[] array) {
        if (array == null) {
            return null;
        }
        final boolean[] array2 = new boolean[array.length];
        for (int i = 0; i < array2.length; ++i) {
            array2[i] = (array[i] != 0);
        }
        return array2;
    }
    
    private static int[] deserializeIntArray(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return null;
        }
        int[] nArray = new int[byArray.length / 4];
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        for (int i = 0; i < nArray.length; ++i) {
            nArray[i] = dataInputStream.readInt();
        }
        return nArray;
    }
    
    private static byte[] serializeLongArray(final long[] array) throws IOException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        for (int i = 0; i < array.length; ++i) {
            dataOutputStream.writeLong(array[i]);
        }
        dataOutputStream.flush();
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static long[] deserializeLongArray(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return null;
        }
        long[] lArray = new long[byArray.length / 8];
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        DataInputStream dataInputStream = new DataInputStream(byteArrayInputStream);
        for (int i = 0; i < lArray.length; ++i) {
            lArray[i] = dataInputStream.readLong();
        }
        return lArray;
    }
    
    private static byte[] serializeStringArray(final String[] array) throws IOException, UnsupportedEncodingException {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        ByteArrayData.write(byteArrayOutputStream, array);
        byteArrayOutputStream.flush();
        return byteArrayOutputStream.toByteArray();
    }
    
    private static String[] deserializeStringArray(byte[] byArray) throws IOException, ClassNotFoundException {
        if (byArray == null) {
            return null;
        }
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        return new ByteArrayData(byteArrayInputStream).getStringArray();
    }
    
    private Request getRequest(final int[] array) throws IllegalArgumentException {
        this.checkRecursion();
        return this.registry.getRequest(array);
    }
    
    private void releaseRequest(final Request request) {
        if (request != null) {
            this.registry.releaseRequest(request);
        }
    }
    
    public boolean getBoolean(final int[] array) throws UnsupportedOperationException {
        return this.getInt(array) != 0;
    }
    
    public byte getByte(final int[] array) throws UnsupportedOperationException {
        return (byte)this.getInt(array);
    }
    
    public char getChar(final int[] array) throws UnsupportedOperationException {
        return (char)this.getInt(array);
    }
    
    public short getShort(final int[] array) throws UnsupportedOperationException {
        return (short)this.getInt(array);
    }
    
    public int getInt(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032982, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032983, request.namespace, request.key);
                this.provider.readInt(request.namespace, request.key);
            }
            return request.getIntResult();
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public long getLong(final int[] array) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2032984, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeLong(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public float getFloat(final int[] array) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2032986, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeFloat(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public double getDouble(final int[] array) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2032987, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeDouble(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public String getString(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032988, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032989, request.namespace, request.key);
                this.provider.readString(request.namespace, request.key);
            }
            if (request.namespace == 0) {
                try {
                    return new String(request.getByteArrayResult(), "UTF-8");
                }
                catch (final UnsupportedEncodingException ex) {
                    throw new IllegalArgumentException("Data conversion from SIS failed!");
                }
            }
            return request.getStringResult();
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public boolean[] getBooleanArray(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032990, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeBooleanArray(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public byte[] getByteArray(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032991, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return request.getByteArrayResult();
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public int[] getIntArray(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032992, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeIntArray(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public int[] getIntSet(final int[] array, final int n) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        if (array[0] < 16) {
            throw new UnsupportedOperationException("int Set not supported for this namespace!");
        }
        DSIStorageProvider.log.log(100000000, 2032993, array, n);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032994, request.namespace, request.key, n);
                this.provider.readIntSet(request.namespace, request.key, n);
            }
            return request.getIntArrayResult();
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public long[] getLongArray(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032995, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeLongArray(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public Object[] getObjectSet(final int[] array, final int n) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        throw new UnsupportedOperationException("Object Set not supported");
    }
    
    public String[] getStringArray(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032996, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserializeStringArray(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public String[] getStringSet(final int[] array, final int n) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        if (array[0] < 16) {
            throw new UnsupportedOperationException("String Set not supported for this namespace!");
        }
        DSIStorageProvider.log.log(100000000, 2032997, array, n);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032998, request.namespace, request.key, n);
                this.provider.readStringSet(request.namespace, request.key, n);
            }
            return request.getStringArrayResult();
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public Object get(final int[] array) throws ValueMissingException, ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2032999, array);
        final Request request = this.getRequest(array);
        try {
            if (request.scheduleRead()) {
                DSIStorageProvider.log.log(10000000, 2032985, request.namespace, request.key);
                this.provider.readBuffer(request.namespace, request.key);
            }
            return deserialize(request.getByteArrayResult());
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final IOException ex3) {
            throw new ValueMissingException(array);
        }
        catch (final ClassNotFoundException ex4) {
            throw new ValueMissingException(array);
        }
        finally {
            this.releaseRequest(request);
        }
    }
    
    public void setBoolean(final int[] array, final boolean b) throws UnsupportedOperationException {
        this.setInt(array, b ? 1 : 0);
    }
    
    public void setByte(final int[] array, final byte b) throws UnsupportedOperationException {
        this.setInt(array, b);
    }
    
    public void setChar(final int[] array, final char c) throws UnsupportedOperationException {
        this.setInt(array, c);
    }
    
    public void setShort(final int[] array, final short n) throws UnsupportedOperationException {
        this.setInt(array, n);
    }
    
    public void setInt(final int[] array, final int n) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033000, array, n);
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(n)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033002, request.namespace, request.key, n);
            this.dirtyFlag = true;
            this.provider.writeInt(request.namespace, request.key, n);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
    }
    
    public void setLong(final int[] array, final long n) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2033003, array, n);
        final Request request = this.getRequest(array);
        byte[] serializeLong;
        try {
            serializeLong = serializeLong(n);
            if (serializeLong.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + n);
        }
        try {
            while (!request.scheduleWrite(serializeLong)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, n, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeLong);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setFloat(final int[] array, final float n) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2033006, array, n);
        byte[] serializeFloat;
        try {
            serializeFloat = serializeFloat(n);
            if (serializeFloat.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + n);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serializeFloat)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, n, request.namespace, (double)request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeFloat);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setDouble(final int[] array, final double n) throws UnsupportedOperationException {
        DSIStorageProvider.log.log(100000000, 2033007, array, n);
        final Request request = this.getRequest(array);
        byte[] serializeDouble;
        try {
            serializeDouble = serializeDouble(n);
            if (serializeDouble.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + n);
        }
        try {
            while (!request.scheduleWrite(serializeDouble)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, n, request.namespace, (double)request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeDouble);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setString(final int[] array, final String s) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033008, array, s);
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(s)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            Label_0205: {
                if (request.namespace == 0) {
                    try {
                        if (s.length() == 0) {
                            DSIStorageProvider.log.log(100000, 2033004);
                        }
                        DSIStorageProvider.log.log(10000000, 2033005, s, request.namespace, request.key);
                        this.dirtyFlag = true;
                        this.provider.writeBuffer(request.namespace, request.key, s.getBytes("UTF-8"));
                        break Label_0205;
                    }
                    catch (final UnsupportedEncodingException ex) {
                        throw new IllegalArgumentException("Data conversion for SIS failed! ( String data = " + s);
                    }
                }
                DSIStorageProvider.log.log(10000000, 2033009, s, request.namespace, request.key);
                this.dirtyFlag = true;
                this.provider.writeString(request.namespace, request.key, s);
            }
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setBooleanArray(final int[] array, final boolean[] array2) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033010, array, array2);
        final byte[] serializeBooleanArray = serializeBooleanArray(array2);
        if (serializeBooleanArray.length == 0) {
            DSIStorageProvider.log.log(100000, 2033004);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serializeBooleanArray)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeBooleanArray);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
    }
    
    public void setByteArray(final int[] array, final byte[] array2) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033011, array, array2);
        if (array2.length == 0) {
            DSIStorageProvider.log.log(100000, 2033004);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(array2)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, array2);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
    }
    
    public void setIntArray(final int[] array, final int[] array2) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033011, array, array2);
        byte[] serializeIntArray;
        try {
            serializeIntArray = serializeIntArray(array2);
            if (serializeIntArray.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + array2);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serializeIntArray)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeIntArray);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setIntSet(final int[] array, final int n, final int[] array2) throws ProviderFailedException, IllegalArgumentException {
        if (array[0] < 16) {
            throw new UnsupportedOperationException("int Set not supported for this namespace!");
        }
        DSIStorageProvider.log.log(100000000, 2033012, array, array2, n);
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(array2)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033013, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeIntSet(request.namespace, request.key, n, array2);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
    }
    
    public void setLongArray(final int[] array, final long[] array2) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033014, array, array2);
        byte[] serializeLongArray;
        try {
            serializeLongArray = serializeLongArray(array2);
            if (serializeLongArray.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long[] data = " + array2);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serializeLongArray)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeLongArray);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setObjectSet(final int[] array, final int n, final Object[] array2) throws ProviderFailedException, IllegalArgumentException {
        throw new UnsupportedOperationException("Object Set not supported");
    }
    
    public void setStringArray(final int[] array, final String[] array2) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033015, array, array2);
        byte[] serializeStringArray;
        try {
            serializeStringArray = serializeStringArray(array2);
            if (serializeStringArray.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + array2);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serializeStringArray)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serializeStringArray);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void setStringSet(final int[] array, final int n, final String[] array2) throws ProviderFailedException, IllegalArgumentException {
        if (array[0] < 16) {
            throw new UnsupportedOperationException("String Set not supported for this namespace!");
        }
        DSIStorageProvider.log.log(100000000, 2033016, array, array2, n);
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(array2)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033017, array2, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeStringSet(request.namespace, request.key, n, array2);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex) {
            throw new ProviderFailedException(array, ex);
        }
        catch (final DSIFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
    }
    
    public void set(final int[] array, final Object o) throws ProviderFailedException, IllegalArgumentException {
        DSIStorageProvider.log.log(100000000, 2033018, array, o);
        byte[] serialize;
        try {
            serialize = serialize(o);
            if (serialize.length == 0) {
                DSIStorageProvider.log.log(100000, 2033004);
            }
        }
        catch (final IOException ex) {
            throw new IllegalArgumentException("Data serialization failed! ( long data = " + o);
        }
        final Request request = this.getRequest(array);
        try {
            while (!request.scheduleWrite(serialize)) {
                DSIStorageProvider.log.log(100000000, 2033001, array);
            }
            this.watchDog.addToPendingQueue(request);
            DSIStorageProvider.log.log(10000000, 2033005, o, request.namespace, request.key);
            this.dirtyFlag = true;
            this.provider.writeBuffer(request.namespace, request.key, serialize);
            this.broadcast(array, 1);
        }
        catch (final DSINonFatalException ex2) {
            throw new ProviderFailedException(array, ex2);
        }
        catch (final DSIFatalException ex3) {
            throw new ProviderFailedException(array, ex3);
        }
    }
    
    public void delete(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("delete is not implemented!");
    }
    
    public void secWrite(final int[] array, final Object o, final Object o2) throws UnsupportedOperationException, ProviderFailedException, IllegalArgumentException {
        throw new UnsupportedOperationException("secWrite is not implemented!");
    }
    
    public byte[] exportData(final int[] array) throws UnsupportedOperationException, ProviderFailedException, IllegalArgumentException {
        throw new UnsupportedOperationException("exportData is not implemented!");
    }
    
    public void importData(final int[] array, final byte[] array2) throws UnsupportedOperationException, ProviderFailedException, IllegalArgumentException {
        throw new UnsupportedOperationException("importData is not implemented!");
    }
    
    public int getAttributes(final int[] array) throws ProviderFailedException, IllegalArgumentException {
        try {
            return this.getInt(array);
        }
        catch (final ValueMissingException ex) {
            return 0;
        }
    }
    
    public void setAttribute(final int[] array, final int n, final boolean b) throws ProviderFailedException, IllegalArgumentException {
        int attributes = this.getAttributes(array);
        if (b) {
            attributes |= n;
        }
        else {
            attributes &= ~n;
        }
        this.setInt(array, attributes);
        this.broadcast(array, 2);
    }
    
    public boolean exists(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("exists is not implemented!");
    }
    
    public void addNode(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("addNode is not implemented!");
    }
    
    public void removeNode(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("removeNode is not implemented!");
    }
    
    public int[] getChildren(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("getChildren is not implemented!");
    }
    
    public int[] getKeys(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("getKeys is not implemented!");
    }
    
    public boolean isNode(final int[] array) throws UnsupportedOperationException {
        throw new UnsupportedOperationException("isNode is not implemented!");
    }
    
    public void readArray(final int n, final long n2, final int[] array, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033019, n, n2, n3);
        DSIStorageProvider.log.log(10000000, 2033020, array);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            lookupRequest.done(n3, array);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void readBuffer(final int n, final long n2, final byte[] array, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033023, n, n2, n3);
        DSIStorageProvider.log.log(10000000, 2033024, array.length);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            lookupRequest.done(n3, array);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void readInt(final int n, final long n2, final int n3, final int n4) {
        DSIStorageProvider.log.log(10000000, 2033025, n, n2, n4);
        DSIStorageProvider.log.log(10000000, 2033020, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            lookupRequest.done(n4, n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void readIntSet(final int n, final long n2, final int[] array, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033026, n, n2, n3);
        DSIStorageProvider.log.log(10000000, 2033020, array);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            lookupRequest.done(n3, array);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void readString(final int n, final long n2, final String s, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033027, n, n2, n3);
        DSIStorageProvider.log.log(10000000, 2033020, s);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033028, n, n2);
            lookupRequest.done(n3, s);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033029, n, n2);
        }
    }
    
    public void readStringSet(final int n, final long n2, final String[] array, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033030, n, n2, n3);
        DSIStorageProvider.log.log(10000000, 2033020, array);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            lookupRequest.done(n3, array);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeArray(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033031, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeBuffer(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033032, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeInt(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033033, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeIntSet(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033034, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeString(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033035, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void writeStringSet(final int n, final long n2, final int n3) {
        DSIStorageProvider.log.log(10000000, 2033036, n, n2, n3);
        final Request lookupRequest = this.registry.lookupRequest(n, n2);
        if (lookupRequest != null) {
            DSIStorageProvider.log.log(100000000, 2033021, n, n2);
            this.watchDog.removeFromPendingQueue(lookupRequest);
            lookupRequest.doneWrite(n3);
        }
        else {
            DSIStorageProvider.log.log(10000000, 2033022, n, n2);
        }
    }
    
    public void updateDTCErrorMemoryStatus(final int n, final int n2) {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        DSIStorageProvider.log.log(100000, 2033037, s, n, n2);
    }
    
    public void flushSQLDatabase(final int n) {
        DSIStorageProvider.log.log(10000000, 2033038, n);
        if (n != 0) {
            DSIStorageProvider.log.log(10000, 2033039, n);
        }
    }
    
    public void getVisibleSystemLanguages(final String s) {
        DSIStorageProvider.log.log(1000000, 2033040, s);
        Framework.getLanguageManager().initAvailableLanguages(s);
    }
    
    public void updateActiveSQLDatabaseMedium(final int n, final int n2) {
    }
    
    public static class Request
    {
        static final int IDLE = 0;
        static final int READING = 1;
        static final int WRITING = 2;
        RequestRegistry registry;
        int[] address;
        int namespace;
        long key;
        int count;
        int references;
        int status;
        int reading;
        int writing;
        int intValue;
        String stringValue;
        byte[] byteArray;
        int[] intArray;
        String[] stringArray;
        int errorCode;
        Throwable error;
        long timestamp;
        boolean readDone;
        boolean writeDone;
        
        public Request() {
            this.references = 0;
            this.status = 0;
            this.reading = 0;
            this.writing = 0;
            this.error = null;
        }
        
        public String toString() {
            return "Request(" + StorageUtils.addressToString(this.address) + ", timeout: " + this.timestamp + ", errorCode: " + this.errorCode + ", status: " + this.status + ")";
        }
        
        private void reset() {
            this.status = 0;
            this.reading = 0;
            this.writing = 0;
            this.errorCode = 0;
            this.error = null;
            this.timestamp = System.currentTimeMillis();
            this.readDone = false;
            this.writeDone = false;
            this.intValue = 0;
            this.stringValue = null;
            this.byteArray = null;
            this.intArray = null;
            this.stringArray = null;
        }
        
        private boolean isReading() {
            return this.reading > 0;
        }
        
        private boolean isWriting() {
            return this.writing > 0;
        }
        
        private boolean isIdle() {
            return !this.isReading() && !this.isWriting();
        }
        
        Request init(final RequestRegistry requestRegistry, final int[] array, final int n, final long n2) throws IllegalArgumentException {
            return this.init(requestRegistry, array, n, n2, 1);
        }
        
        Request init(final RequestRegistry registry, final int[] address, final int namespace, final long key, final int count) throws IllegalArgumentException {
            this.registry = registry;
            this.address = address;
            this.namespace = namespace;
            this.key = key;
            this.count = count;
            this.reset();
            return this;
        }
        
        synchronized boolean scheduleRead() {
            if (this.isIdle()) {
                ++this.reading;
                this.timestamp = System.currentTimeMillis();
                DSIStorageProvider.log.log(100000000, 2032971);
                return true;
            }
            if (this.isReading()) {
                ++this.reading;
                DSIStorageProvider.log.log(100000000, 2032972);
                return false;
            }
            ++this.reading;
            this.readDone = true;
            DSIStorageProvider.log.log(100000000, 2032973);
            return false;
        }
        
        synchronized boolean scheduleWrite() {
            if (this.isIdle()) {
                ++this.writing;
                this.timestamp = System.currentTimeMillis();
                return true;
            }
            try {
                this.wait(1000L);
            }
            catch (final InterruptedException ex) {
                Thread.interrupted();
            }
            return false;
        }
        
        synchronized boolean scheduleWrite(final int intValue) {
            final boolean scheduleWrite = this.scheduleWrite();
            if (scheduleWrite) {
                this.intValue = intValue;
            }
            return scheduleWrite;
        }
        
        synchronized boolean scheduleWrite(final String stringValue) {
            final boolean scheduleWrite = this.scheduleWrite();
            if (scheduleWrite) {
                this.stringValue = stringValue;
            }
            return scheduleWrite;
        }
        
        synchronized boolean scheduleWrite(final byte[] byteArray) {
            final boolean scheduleWrite = this.scheduleWrite();
            if (scheduleWrite) {
                this.byteArray = byteArray;
            }
            return scheduleWrite;
        }
        
        synchronized boolean scheduleWrite(final int[] intArray) {
            final boolean scheduleWrite = this.scheduleWrite();
            if (scheduleWrite) {
                this.intArray = intArray;
            }
            return scheduleWrite;
        }
        
        synchronized boolean scheduleWrite(final String[] stringArray) {
            final boolean scheduleWrite = this.scheduleWrite();
            if (scheduleWrite) {
                this.stringArray = stringArray;
            }
            return scheduleWrite;
        }
        
        synchronized void leaveReading() {
            --this.reading;
            if (this.isIdle()) {
                this.reset();
                this.notifyAll();
            }
        }
        
        synchronized void leaveWriting() {
            --this.writing;
            if (this.isIdle()) {
                this.reset();
                this.notifyAll();
            }
        }
        
        long getTimeToWait() {
            return this.timestamp - System.currentTimeMillis() + 5000L + 1L;
        }
        
        synchronized void waitForResponse() throws ValueMissingException, ProviderFailedException {
            while (!this.readDone) {
                final long timeToWait = this.getTimeToWait();
                DSIStorageProvider.log.log(100000000, 2032974, timeToWait);
                if (timeToWait > 0L) {
                    try {
                        this.wait(timeToWait);
                        continue;
                    }
                    catch (final InterruptedException ex) {
                        Thread.interrupted();
                        continue;
                    }
                }
                else {
                    DSIStorageProvider.log.log(100000, 2032975, this);
                    throw new ProviderFailedException(this.address, 100);
                }
            }
            DSIStorageProvider.log.log(100000000, 2032976, this.errorCode);
            if (this.errorCode != 0) {
                if (this.errorCode == 1 || this.errorCode == 2) {
                    DSIStorageProvider.log.log(100000, 2032977, this);
                    throw new ValueMissingException(this.address);
                }
                DSIStorageProvider.log.log(100000, 2032978, this, this.errorCode);
                throw new ProviderFailedException(this.address, this.errorCode);
            }
        }
        
        int getIntResult() {
            try {
                this.waitForResponse();
                return this.intValue;
            }
            finally {
                this.leaveReading();
            }
        }
        
        String getStringResult() {
            try {
                this.waitForResponse();
                return this.stringValue;
            }
            finally {
                this.leaveReading();
            }
        }
        
        byte[] getByteArrayResult() {
            try {
                this.waitForResponse();
                return this.byteArray;
            }
            finally {
                this.leaveReading();
            }
        }
        
        int[] getIntArrayResult() {
            try {
                this.waitForResponse();
                return this.intArray;
            }
            finally {
                this.leaveReading();
            }
        }
        
        String[] getStringArrayResult() {
            try {
                this.waitForResponse();
                return this.stringArray;
            }
            finally {
                this.leaveReading();
            }
        }
        
        synchronized void done(final int errorCode) {
            if (this.isReading()) {
                this.readDone = true;
                this.errorCode = errorCode;
                final Statistic statistic = Statistic.getStatistic(this.namespace);
                if (errorCode == 0) {
                    statistic.countRead(System.currentTimeMillis() - this.timestamp);
                }
                else if (errorCode == 100) {
                    statistic.countReadTimeout();
                }
                else {
                    statistic.countRead(System.currentTimeMillis() - this.timestamp);
                    statistic.countReadError();
                }
                this.notifyAll();
            }
        }
        
        synchronized void doneWrite(final int errorCode) {
            if (this.isWriting()) {
                this.writeDone = true;
                this.errorCode = errorCode;
                final Statistic statistic = Statistic.getStatistic(this.namespace);
                if (errorCode == 0) {
                    statistic.countWrite(System.currentTimeMillis() - this.timestamp);
                }
                else if (errorCode == 100) {
                    statistic.countWriteTimeout();
                }
                else {
                    statistic.countWrite(System.currentTimeMillis() - this.timestamp);
                    statistic.countWriteError();
                }
                this.leaveWriting();
                this.registry.releaseRequest(this);
            }
        }
        
        void done(final int n, final int intValue) {
            this.intValue = intValue;
            this.done(n);
        }
        
        void done(final int n, final int[] intArray) {
            this.intArray = intArray;
            this.done(n);
        }
        
        void done(final int n, final String stringValue) {
            this.stringValue = stringValue;
            this.done(n);
        }
        
        void done(final int n, final String[] stringArray) {
            this.stringArray = stringArray;
            this.done(n);
        }
        
        void done(final int n, final byte[] byteArray) {
            this.byteArray = byteArray;
            this.done(n);
        }
    }
    
    public static class RequestRegistry
    {
        private static final long[] shift;
        private HashMap namespaces;
        private int requestCount;
        private int referenceCount;
        
        public RequestRegistry() {
            this.namespaces = new HashMap();
            this.requestCount = 0;
            this.referenceCount = 0;
        }
        
        static final int extractNamespace(final int[] array) {
            return array[0];
        }
        
        static final long extractKey(int[] nArray) {
            long l2 = 0L;
            int n = nArray.length;
            long l;
            if (n < 2 || n > 8) {
                throw new IllegalArgumentException("invalid path for DSI peristence: tree depth must be 2 to 4");
            }
            for (int i = 0; i < 6; ++i) {
                if (i < nArray.length - 2) {
                    l = nArray[i + 1];
                    if (l > 254L || l < 0L) {
                        throw new IllegalArgumentException("invalid path for DSI persistence: node ids only allowed from 0 to 254");
                    }
                } else {
                    l = 255L;
                }
                l2 |= (l & 0xFFL) << (int)shift[i];
            }
            l = nArray[n - 1];
            if (l > 65535L || l < 0L) {
                throw new IllegalArgumentException("invalid path for DSI persistence: end node names only allowed from 0 to 65535");
            }
            return l2 |= l;
        }
        
        public int getRequestCount() {
            return this.requestCount;
        }
        
        public int getReferenceCount() {
            return this.referenceCount;
        }
        
        private HashMap getNamespace(final int n) {
            HashMap hashMap = (HashMap)this.namespaces.get(new Integer(n));
            if (hashMap == null) {
                hashMap = new HashMap();
                this.namespaces.put(new Integer(n), hashMap);
            }
            return hashMap;
        }
        
        synchronized void releaseRequest(final Request request) {
            synchronized (this.namespaces) {
                --request.references;
                --this.referenceCount;
                if (request.references == 0) {
                    this.getNamespace(request.namespace).remove(new Long(request.key));
                    --this.requestCount;
                }
            }
        }
        
        Request lookupRequest(final int n, final long n2) {
            synchronized (this.namespaces) {
                return (Request)this.getNamespace(n).get(new Long(n2));
            }
        }
        
        Request lookupRequest(final int[] array) {
            return this.lookupRequest(extractNamespace(array), extractKey(array));
        }
        
        Request getRequest(final int[] array) {
            synchronized (this.namespaces) {
                final int namespace = extractNamespace(array);
                final long key = extractKey(array);
                Request request = this.lookupRequest(namespace, key);
                if (request == null) {
                    request = new Request().init(this, array, namespace, key);
                    this.getNamespace(namespace).put(new Long(key), request);
                    ++this.requestCount;
                }
                ++request.references;
                ++this.referenceCount;
                return request;
            }
        }
        
        static {
            shift = new long[] { 56L, 48L, 40L, 32L, 24L, 16L };
        }
    }
    
    public static class StorageWatchDog implements Runnable
    {
        private boolean active;
        private ArrayList pendingQueue;
        
        public StorageWatchDog() {
            this.active = false;
            this.pendingQueue = new ArrayList();
        }
        
        public synchronized int getPendingCount() {
            return this.pendingQueue.size();
        }
        
        public boolean isActive() {
            return this.active;
        }
        
        synchronized void addToPendingQueue(final Request request) {
            this.pendingQueue.add(request);
            this.notify();
        }
        
        synchronized void removeFromPendingQueue(final Request request) {
            this.pendingQueue.remove(request);
            this.notify();
        }
        
        public synchronized void stop() {
            this.active = false;
            this.notify();
        }
        
        public synchronized void start() {
            this.active = true;
            ATIPThreadPool.getDefault().execute(this);
        }
        
        public void run() {
            Thread.currentThread().setName(Thread.currentThread().getName() + "StorageWatchDog");
            this.active = true;
            while (this.active) {
                long timeToWait = 10000L;
                synchronized (this) {
                    if (!this.pendingQueue.isEmpty()) {
                        timeToWait = ((Request)this.pendingQueue.get(0)).getTimeToWait();
                        DSIStorageProvider.log.log(10000000, 2032979, timeToWait);
                    }
                    else {
                        DSIStorageProvider.log.log(10000000, 2032980, timeToWait);
                    }
                    if (timeToWait > 0L) {
                        try {
                            this.wait(timeToWait);
                        }
                        catch (final InterruptedException ex) {
                            Thread.interrupted();
                        }
                    }
                    else {
                        final Request request = (Request)this.pendingQueue.remove(0);
                        DSIStorageProvider.log.log(10000, 2032981, request.toString());
                        request.doneWrite(100);
                    }
                }
            }
        }
    }
}
