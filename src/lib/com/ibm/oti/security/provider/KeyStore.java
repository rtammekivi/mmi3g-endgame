// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import java.io.Serializable;
import java.security.SecureRandom;
import java.security.AccessController;
import java.security.PrivilegedAction;
import com.ibm.oti.util.PasswordProtectedInputStream;
import com.ibm.oti.util.Msg;
import java.io.DataInputStream;
import java.security.NoSuchAlgorithmException;
import java.security.UnrecoverableKeyException;
import java.util.Arrays;
import java.security.Key;
import java.util.Date;
import java.security.KeyStoreException;
import java.util.Enumeration;
import java.security.cert.CertificateException;
import java.io.InputStream;
import java.io.ByteArrayInputStream;
import java.security.cert.CertificateFactory;
import java.io.ObjectInputStream;
import java.security.cert.CertificateEncodingException;
import java.io.ObjectOutputStream;
import java.security.cert.Certificate;
import java.io.IOException;
import java.io.OutputStream;
import java.io.DataOutputStream;
import com.ibm.oti.util.SHAOutputStream;
import java.util.Hashtable;
import java.security.KeyStoreSpi;

public class KeyStore extends KeyStoreSpi
{
    static final int RANDOM_BYTES = 32;
    static final int KEYSTORE_MAGIC = 77;
    static final int KEYSTORE_VERSION = 2;
    static final int OLD_KEYSTORE_VERSION = 1;
    Hashtable database;
    
    private static byte[] digestPassword(final char[] array) {
        final SHAOutputStream shaOutputStream = new SHAOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(shaOutputStream);
        try {
            for (int i = 0; i < array.length; ++i) {
                dataOutputStream.write(array[i]);
            }
            dataOutputStream.flush();
            dataOutputStream.close();
        }
        catch (final IOException ex) {}
        return shaOutputStream.getHashAsBytes();
    }
    
    static void writeCertificate(final Certificate certificate, final ObjectOutputStream objectOutputStream) throws IOException, CertificateEncodingException {
        final byte[] encoded = certificate.getEncoded();
        objectOutputStream.writeObject(certificate.getType());
        objectOutputStream.writeObject(encoded);
    }
    
    static Certificate readCertificate(final ObjectInputStream objectInputStream) throws ClassNotFoundException, IOException, CertificateException {
        return CertificateFactory.getInstance((String)objectInputStream.readObject()).generateCertificate(new ByteArrayInputStream((byte[])objectInputStream.readObject()));
    }
    
    private static byte[] digestHeader(final long n, final byte[] array, final char[] array2) {
        final SHAOutputStream shaOutputStream = new SHAOutputStream();
        final DataOutputStream dataOutputStream = new DataOutputStream(shaOutputStream);
        try {
            dataOutputStream.writeLong(n);
            dataOutputStream.write(array);
            for (int i = 0; i < array2.length; ++i) {
                dataOutputStream.write(array2[i]);
            }
            dataOutputStream.flush();
            dataOutputStream.close();
        }
        catch (final IOException ex) {}
        return shaOutputStream.getHashAsBytes();
    }
    
    public KeyStore() {
        this.database = new Hashtable();
    }
    
    public Enumeration engineAliases() {
        return this.database.keys();
    }
    
    public boolean engineContainsAlias(final String s) {
        return this.database.containsKey(s);
    }
    
    public void engineDeleteEntry(final String s) throws KeyStoreException {
        this.database.remove(s);
    }
    
    public Certificate engineGetCertificate(final String s) {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        if (keyStoreEntry != null) {
            if (keyStoreEntry instanceof KeyStoreCertificate) {
                return ((KeyStoreCertificate)keyStoreEntry).cert;
            }
            if (keyStoreEntry instanceof KeyStoreKey) {
                return ((KeyStoreKey)keyStoreEntry).chain[0];
            }
        }
        return null;
    }
    
    public String engineGetCertificateAlias(final Certificate certificate) {
        final Enumeration keys = this.database.keys();
        while (keys.hasMoreElements()) {
            final String s = (String)keys.nextElement();
            final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
            Certificate cert = null;
            if (keyStoreEntry != null) {
                if (keyStoreEntry instanceof KeyStoreCertificate) {
                    cert = ((KeyStoreCertificate)keyStoreEntry).cert;
                }
                else if (keyStoreEntry instanceof KeyStoreKey) {
                    cert = ((KeyStoreKey)keyStoreEntry).chain[0];
                }
                if (cert != null && cert.equals(certificate)) {
                    return s;
                }
                continue;
            }
        }
        return null;
    }
    
    public Certificate[] engineGetCertificateChain(final String s) {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        if (keyStoreEntry != null && keyStoreEntry instanceof KeyStoreKey) {
            return ((KeyStoreKey)keyStoreEntry).chain;
        }
        return null;
    }
    
    public Date engineGetCreationDate(final String s) {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        if (keyStoreEntry != null) {
            return keyStoreEntry.creationDate;
        }
        return null;
    }
    
    public Key engineGetKey(final String s, final char[] array) throws NoSuchAlgorithmException, UnrecoverableKeyException {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        if (keyStoreEntry != null && keyStoreEntry instanceof KeyStoreKey) {
            final byte[] digestPassword = digestPassword(array);
            final KeyStoreKey keyStoreKey = (KeyStoreKey)keyStoreEntry;
            if (keyStoreKey.key instanceof Key) {
                if (Arrays.equals(digestPassword, keyStoreKey.digest)) {
                    return (Key)keyStoreKey.key;
                }
                throw new UnrecoverableKeyException();
            }
        }
        return null;
    }
    
    public boolean engineIsCertificateEntry(final String s) {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        return keyStoreEntry != null && keyStoreEntry instanceof KeyStoreCertificate;
    }
    
    public boolean engineIsKeyEntry(final String s) {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        return keyStoreEntry != null && keyStoreEntry instanceof KeyStoreKey;
    }
    
    public void engineLoad(final InputStream inputStream, final char[] array) throws IOException, NoSuchAlgorithmException, CertificateException {
        if (inputStream == null) {
            return;
        }
        final DataInputStream dataInputStream = new DataInputStream(inputStream);
        if (dataInputStream.readInt() != 77) {
            throw new IOException(Msg.getString("K00fd"));
        }
        final int int1 = dataInputStream.readInt();
        if (int1 != 2 && int1 != 1) {
            throw new IOException(Msg.getString("K00fd"));
        }
        final long long1 = dataInputStream.readLong();
        final byte[] array2 = new byte[32];
        dataInputStream.readFully(array2);
        final byte[] array3 = new byte[20];
        dataInputStream.readFully(array3);
        if (array != null && !Arrays.equals(array3, digestHeader(long1, array2, array))) {
            throw new IOException(Msg.getString("K00fe"));
        }
        ObjectInputStream objectInputStream;
        if (int1 == 1) {
            objectInputStream = new ObjectInputStream(new PasswordProtectedInputStream(inputStream, new String(array).getBytes()));
        }
        else {
            objectInputStream = new ObjectInputStream(inputStream);
        }
        try {
            final ObjectInputStream stream = objectInputStream;
            this.database = (Hashtable)AccessController.doPrivileged(new PrivilegedAction() {
                public Object run() {
                    try {
                        return stream.readObject();
                    }
                    catch (final Exception ex) {
                        return null;
                    }
                }
            });
            if (this.database == null) {
                throw new IOException("Error reading keystore");
            }
        }
        finally {
            objectInputStream.close();
        }
    }
    
    public void engineSetCertificateEntry(final String s, final Certificate certificate) throws KeyStoreException {
        final KeyStoreEntry keyStoreEntry = (KeyStoreEntry)this.database.get(s);
        if (keyStoreEntry != null && keyStoreEntry instanceof KeyStoreKey) {
            throw new KeyStoreException(Msg.getString("K0185"));
        }
        this.database.put(s, new KeyStoreCertificate(certificate));
    }
    
    public void engineSetKeyEntry(final String s, final byte[] array, final Certificate[] array2) throws KeyStoreException {
        this.database.put(s, new KeyStoreKey(array, array2));
    }
    
    public void engineSetKeyEntry(final String s, final Key key, final char[] array, final Certificate[] array2) throws KeyStoreException {
        final KeyStoreKey keyStoreKey = new KeyStoreKey(key, array2);
        keyStoreKey.digest = digestPassword(array);
        this.database.put(s, keyStoreKey);
    }
    
    public int engineSize() {
        return this.database.size();
    }
    
    public void engineStore(final OutputStream outputStream, final char[] array) throws IOException, NoSuchAlgorithmException, CertificateException {
        final DataOutputStream dataOutputStream = new DataOutputStream(outputStream);
        final long currentTimeMillis = System.currentTimeMillis();
        final byte[] array2 = new byte[32];
        new SecureRandom().nextBytes(array2);
        final byte[] digestHeader = digestHeader(currentTimeMillis, array2, array);
        dataOutputStream.writeInt(77);
        dataOutputStream.writeInt(2);
        dataOutputStream.writeLong(currentTimeMillis);
        dataOutputStream.write(array2);
        dataOutputStream.write(digestHeader);
        dataOutputStream.flush();
        final ObjectOutputStream objectOutputStream = new ObjectOutputStream(outputStream);
        objectOutputStream.writeObject(this.database);
        objectOutputStream.close();
    }
    
    static class KeyStoreKey extends KeyStoreEntry
    {
        Object key;
        Certificate[] chain;
        byte[] digest;
        
        KeyStoreKey(final byte[] array) {
            this(array, null);
        }
        
        KeyStoreKey(final Key key) {
            this(key, null);
        }
        
        KeyStoreKey(final Object key, final Certificate[] chain) {
            this.key = key;
            this.chain = chain;
        }
        
        private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException, CertificateEncodingException {
            objectOutputStream.writeObject(this.key);
            objectOutputStream.writeObject(this.digest);
            if (this.chain == null) {
                objectOutputStream.writeObject(this.chain);
            }
            else {
                objectOutputStream.writeObject(new Integer(this.chain.length));
                for (int i = 0; i < this.chain.length; ++i) {
                    KeyStore.writeCertificate(this.chain[i], objectOutputStream);
                }
            }
        }
        
        private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException, CertificateException {
            this.key = objectInputStream.readObject();
            this.digest = (byte[])objectInputStream.readObject();
            final Object object = objectInputStream.readObject();
            if (object != null) {
                final Integer n = (Integer)object;
                this.chain = new Certificate[n.intValue()];
                for (int i = 0; i < n.intValue(); ++i) {
                    this.chain[i] = KeyStore.readCertificate(objectInputStream);
                }
            }
        }
    }
    
    static class KeyStoreEntry implements Serializable
    {
        Date creationDate;
        
        KeyStoreEntry() {
            this.creationDate = new Date();
        }
    }
    
    static class KeyStoreCertificate extends KeyStoreEntry
    {
        Certificate cert;
        
        KeyStoreCertificate(final Certificate cert) {
            this.cert = cert;
        }
        
        private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException, CertificateEncodingException {
            KeyStore.writeCertificate(this.cert, objectOutputStream);
        }
        
        private void readObject(final ObjectInputStream objectInputStream) throws ClassNotFoundException, IOException, CertificateException {
            this.cert = KeyStore.readCertificate(objectInputStream);
        }
    }
}
