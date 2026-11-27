// 
// Decompiled by Procyon v0.6.0
// 

package java.security;

import java.security.cert.CertificateException;
import java.io.InputStream;
import java.io.ByteArrayInputStream;
import java.security.cert.CertificateFactory;
import java.io.ObjectInputStream;
import java.io.IOException;
import java.security.cert.CertificateEncodingException;
import java.io.ObjectOutputStream;
import java.lang.reflect.InvocationTargetException;
import java.util.Hashtable;
import java.security.cert.Certificate;
import java.io.Serializable;

public final class UnresolvedPermission extends Permission implements Serializable
{
    private static final long serialVersionUID = -4821973115467008846L;
    private transient Certificate[] certificates;
    private String type;
    private String actions;
    private String name;
    static Class[] constructorArgs;
    
    static {
        Class clazz$0 = java.lang.String.class;
        final Class clazz = clazz$0;
        UnresolvedPermission.constructorArgs = new Class[] { clazz, clazz };
    }
    
    public UnresolvedPermission(final String type, final String name, final String actions, final Certificate[] certificates) {
        super(type);
        this.name = name;
        this.certificates = certificates;
        this.type = type;
        this.actions = actions;
    }
    
    public boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof UnresolvedPermission)) {
            return false;
        }
        final UnresolvedPermission unresolvedPermission = (UnresolvedPermission)o;
        if (!this.type.equals(unresolvedPermission.type) || !this.name.equals(unresolvedPermission.name) || !this.actions.equals(unresolvedPermission.actions)) {
            return false;
        }
        if (this.certificates == null && unresolvedPermission.certificates == null) {
            return true;
        }
        if (this.certificates.length != unresolvedPermission.certificates.length) {
            return false;
        }
        final Hashtable hashtable = new Hashtable();
        for (int i = 0; i < this.certificates.length; ++i) {
            hashtable.put(this.certificates[i], this.certificates[i]);
        }
        for (int j = 0; j < unresolvedPermission.certificates.length; ++j) {
            if (hashtable.get(unresolvedPermission.certificates[j]) == null) {
                return false;
            }
        }
        return true;
    }
    
    public boolean implies(final Permission permission) {
        return false;
    }
    
    public PermissionCollection newPermissionCollection() {
        return new UnresolvedPermissionCollection();
    }
    
    public String getActions() {
        return "";
    }
    
    public int hashCode() {
        return this.toString().hashCode();
    }
    
    public String toString() {
        return "(unresolved " + this.type + " " + this.name + " " + this.actions + ")";
    }
    
    Permission resolve(final ClassLoader classLoader) {
        try {
            final Class forName = Class.forName(this.type, true, classLoader);
            boolean b = true;
            Hashtable hashtable = null;
            if (forName.getSigners() != null) {
                final Certificate[] array = (Certificate[])forName.getSigners();
                hashtable = new Hashtable(array.length * 3 / 2);
                for (int i = 0; i < array.length; ++i) {
                    if (array[i] != null) {
                        hashtable.put(array[i], array[i]);
                    }
                }
                if (hashtable.size() == 0) {
                    hashtable = null;
                }
            }
            if (this.certificates != null) {
                if (hashtable == null) {
                    for (int j = 0; j < this.certificates.length; ++j) {
                        if (this.certificates[j] != null) {
                            b = false;
                            break;
                        }
                    }
                }
                else {
                    for (int k = 0; k < this.certificates.length; ++k) {
                        if (this.certificates[k] != null && !hashtable.containsKey(this.certificates[k])) {
                            b = false;
                            break;
                        }
                    }
                }
            }
            if (b) {
                return (Permission)forName.getConstructor(UnresolvedPermission.constructorArgs).newInstance(new Object[] { this.name, this.actions });
            }
        }
        catch (final ClassNotFoundException ex) {}
        catch (final NoSuchMethodException ex2) {}
        catch (final InstantiationException ex3) {}
        catch (final InvocationTargetException ex4) {}
        catch (final IllegalAccessException ex5) {}
        return null;
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        int length = 0;
        if (this.certificates != null) {
            length = this.certificates.length;
        }
        objectOutputStream.writeInt(length);
        for (int i = 0; i < length; ++i) {
            objectOutputStream.writeUTF(this.certificates[i].getType());
            try {
                final byte[] encoded = this.certificates[i].getEncoded();
                objectOutputStream.writeInt(encoded.length);
                objectOutputStream.write(encoded);
            }
            catch (final CertificateEncodingException ex) {
                objectOutputStream.writeInt(0);
            }
        }
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        final int int1 = objectInputStream.readInt();
        if (int1 > 0) {
            this.certificates = new Certificate[int1];
            for (int i = 0; i < int1; ++i) {
                final String utf = objectInputStream.readUTF();
                final int int2 = objectInputStream.readInt();
                if (int2 > 0) {
                    final byte[] array = new byte[int2];
                    objectInputStream.readFully(array);
                    try {
                        this.certificates[i] = CertificateFactory.getInstance(utf).generateCertificate(new ByteArrayInputStream(array));
                    }
                    catch (final CertificateException ex) {}
                }
            }
        }
    }
}
