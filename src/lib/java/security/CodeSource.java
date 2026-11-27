/*
 * Decompiled with CFR 0.152.
 */
package java.security;

import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.Serializable;
import java.net.SocketPermission;
import java.net.URL;
import java.security.Permission;
import java.security.cert.Certificate;
import java.security.cert.CertificateEncodingException;
import java.security.cert.CertificateException;
import java.security.cert.CertificateFactory;
import java.util.Enumeration;
import java.util.Hashtable;

public class CodeSource
implements Serializable {
    private static final long serialVersionUID = 4977541819976013951L;
    private URL location;
    private transient Certificate[] certificates;
    private transient Hashtable certificatesSet;

    public CodeSource(URL uRL, Certificate[] certificateArray) {
        this.location = uRL;
        if (certificateArray == null) return;
        this.certificates = (Certificate[])certificateArray.clone();
        this.certificatesSet = new Hashtable((int)(certificateArray.length * 3 / 2));
        int n = 0;
        while (n < certificateArray.length) {
            if (certificateArray[n] != null) {
                this.certificatesSet.put((Object)certificateArray[n], (Object)"ignored");
            }
            ++n;
        }
        if (this.certificatesSet.size() != 0) return;
        this.certificatesSet = null;
    }

    public boolean equals(Object object) {
        if (this == object) {
            return true;
        }
        if (object == null) {
            return false;
        }
        if (this.getClass() != object.getClass()) {
            return false;
        }
        CodeSource codeSource = (CodeSource)object;
        URL uRL = this.getLocation();
        if (uRL == null ? codeSource.getLocation() != null : !uRL.equals((Object)codeSource.getLocation())) {
            return false;
        }
        if (this.certificatesSet == null) {
            if (codeSource.certificatesSet == null) return true;
            return false;
        }
        if (codeSource.certificatesSet == null) {
            return false;
        }
        if (this.certificatesSet.size() != codeSource.certificatesSet.size()) {
            return false;
        }
        Enumeration enumeration = this.certificatesSet.keys();
        while (enumeration.hasMoreElements()) {
            if (codeSource.certificatesSet.containsKey((Object)enumeration.nextElement())) continue;
            return false;
        }
        return true;
    }

    public int hashCode() {
        URL uRL = this.getLocation();
        if (uRL != null) return uRL.hashCode();
        return 1313;
    }

    public final Certificate[] getCertificates() {
        if (this.certificates != null) return (Certificate[])this.certificates.clone();
        return null;
    }

    public final URL getLocation() {
        return this.location;
    }

    public boolean implies(CodeSource codeSource) {
        Object object;
        if (codeSource == null) {
            return false;
        }
        if (this == codeSource) {
            return true;
        }
        if (this.certificatesSet != null) {
            if (codeSource.certificatesSet == null) {
                return false;
            }
            Enumeration enumeration = this.certificatesSet.keys();
            while (enumeration.hasMoreElements()) {
                if (codeSource.certificatesSet.containsKey((Object)enumeration.nextElement())) continue;
                return false;
            }
        }
        if ((object = this.getLocation()) == null) return true;
        URL uRL = codeSource.getLocation();
        if (uRL == null) {
            return false;
        }
        if (((URL)object).equals((Object)uRL)) {
            return true;
        }
        if (!((URL)object).getProtocol().equals((Object)uRL.getProtocol())) {
            return false;
        }
        if (((URL)object).getHost() != null) {
            if (uRL.getHost() == null) return false;
            if (!new SocketPermission((String)((URL)object).getHost(), (String)"resolve").implies((Permission)new SocketPermission((String)uRL.getHost(), (String)"resolve"))) {
                return false;
            }
        }
        if (((URL)object).getPort() != -1 && ((URL)object).getPort() != uRL.getPort()) {
            return false;
        }
        String string = ((URL)object).getFile();
        String string2 = uRL.getFile();
        if (string != null && !string.equals((Object)string2)) {
            if (string.endsWith((String)"/-")) {
                if (!string2.startsWith((String)string.substring((int)0, (int)(string.length() - 1)))) {
                    return false;
                }
            } else if (string.endsWith((String)"/*")) {
                if (!string2.startsWith((String)string.substring((int)0, (int)(string.length() - 1)))) return false;
                if (string2.indexOf((int)47, (int)string.length()) > 0) {
                    return false;
                }
            } else {
                if (string.endsWith((String)"/")) return false;
                if (!string2.equals((Object)(String.valueOf((Object)string) + "/"))) {
                    return false;
                }
            }
        }
        if (((URL)object).getRef() == null) return true;
        if (((URL)object).getRef().equals((Object)uRL.getRef())) return true;
        return false;
    }

    public String toString() {
        if (this.certificates == null) return "(" + this.location + " <no certificates>)";
        if (this.certificates.length != 0) return "(" + this.location + " " + this.certificates + ")";
        return "(" + this.location + " <no certificates>)";
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        if (this.certificates == null) {
            objectOutputStream.writeInt((int)0);
            return;
        }
        objectOutputStream.writeInt((int)this.certificates.length);
        int n = 0;
        while (n < this.certificates.length) {
            objectOutputStream.writeUTF((String)this.certificates[n].getType());
            try {
                byte[] byArray = this.certificates[n].getEncoded();
                objectOutputStream.writeInt((int)byArray.length);
                objectOutputStream.write((byte[])byArray);
            }
            catch (CertificateEncodingException certificateEncodingException) {
                objectOutputStream.writeInt((int)0);
            }
            ++n;
        }
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        int n = objectInputStream.readInt();
        if (n <= 0) return;
        this.certificates = new Certificate[n];
        int n2 = 0;
        while (n2 < n) {
            String string = objectInputStream.readUTF();
            int n3 = objectInputStream.readInt();
            if (n3 > 0) {
                byte[] byArray = new byte[n3];
                objectInputStream.readFully((byte[])byArray);
                try {
                    CertificateFactory certificateFactory = CertificateFactory.getInstance((String)string);
                    this.certificates[n2] = certificateFactory.generateCertificate((InputStream)new ByteArrayInputStream((byte[])byArray));
                }
                catch (CertificateException certificateException) {}
            }
            ++n2;
        }
        this.certificatesSet = new Hashtable((int)(this.certificates.length * 3 / 2));
        n2 = 0;
        while (n2 < this.certificates.length) {
            if (this.certificates[n2] != null) {
                this.certificatesSet.put((Object)this.certificates[n2], (Object)"ignored");
            }
            ++n2;
        }
        if (this.certificatesSet.size() != 0) return;
        this.certificatesSet = null;
    }
}

