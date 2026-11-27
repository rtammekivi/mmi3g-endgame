// 
// Decompiled by Procyon v0.6.0
// 

package java.security;

import java.util.Arrays;
import com.ibm.oti.util.Msg;
import java.util.Vector;
import java.io.Serializable;

public abstract class Identity implements Principal, Serializable
{
    private static final long serialVersionUID = 3609922007826600659L;
    String name;
    PublicKey publicKey;
    Vector certificates;
    IdentityScope scope;
    String info;
    
    protected Identity() {
        this.certificates = new Vector();
    }
    
    public Identity(final String name) {
        this.name = name;
        this.certificates = new Vector();
    }
    
    public Identity(final String s, final IdentityScope scope) throws KeyManagementException {
        this(s);
        this.scope = scope;
        if (scope != null) {
            scope.addIdentity(this);
        }
    }
    
    public final IdentityScope getScope() {
        return this.scope;
    }
    
    public PublicKey getPublicKey() {
        return this.publicKey;
    }
    
    public void setPublicKey(final PublicKey publicKey) throws KeyManagementException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess("setIdentityPublicKey");
        }
        if (this.scope != null && this.scope.getIdentity(publicKey) != null) {
            throw new KeyManagementException(Msg.getString("K0194"));
        }
        this.publicKey = publicKey;
        this.certificates = new Vector();
    }
    
    public final String getName() {
        return this.name;
    }
    
    public String getInfo() {
        return this.info;
    }
    
    public void setInfo(final String info) {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess("setIdentityInfo");
        }
        this.info = info;
    }
    
    public Certificate[] certificates() {
        return (Certificate[])this.certificates.toArray(new Certificate[0]);
    }
    
    public void addCertificate(final Certificate certificate) throws KeyManagementException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess("addIdentityCertificate");
        }
        final PublicKey publicKey = certificate.getPublicKey();
        if (this.publicKey != null && !Arrays.equals(this.publicKey.getEncoded(), publicKey.getEncoded())) {
            throw new KeyManagementException(Msg.getString("K0195"));
        }
        this.publicKey = publicKey;
        this.certificates.add(certificate);
    }
    
    public void removeCertificate(final Certificate certificate) throws KeyManagementException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess("removeIdentityCertificate");
        }
        if (!this.certificates.contains(certificate)) {
            throw new KeyManagementException(Msg.getString("K0196"));
        }
        this.certificates.remove(certificate);
    }
    
    public final boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof Identity)) {
            return false;
        }
        final Identity identity = (Identity)o;
        return (((this.getName() == null) ? (identity.getName() == null) : this.getName().equals(identity.getName())) && ((this.getScope() == null) ? (identity.getScope() == null) : this.getScope().equals(identity.getScope()))) || this.identityEquals(identity);
    }
    
    protected boolean identityEquals(final Identity identity) {
        return identity != null && ((this.getName() == null) ? (identity.getName() == null) : this.getName().equals(identity.getName())) && ((this.getPublicKey() == null) ? (identity.getPublicKey() == null) : this.getPublicKey().equals(identity.getPublicKey()));
    }
    
    public String toString() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkSecurityAccess("printIdentity");
        }
        return "Name : " + this.getName() + "\nPublic key : " + this.publicKey;
    }
    
    public String toString(final boolean b) {
        String s = this.toString();
        if (b) {
            final StringBuffer sb = new StringBuffer();
            sb.append("\nGeneral information : ");
            sb.append(this.getInfo());
            sb.append("\nCertificates :\n");
            final Certificate[] certificates = this.certificates();
            for (int i = 0; i < certificates.length; ++i) {
                sb.append(certificates[i].toString(false));
            }
            s = String.valueOf(s) + sb.toString();
        }
        return s;
    }
    
    public int hashCode() {
        int hashCode = 0;
        if (this.name != null) {
            hashCode = this.name.hashCode();
        }
        if (this.publicKey != null) {
            hashCode ^= this.publicKey.hashCode();
        }
        if (this.scope != null) {
            hashCode ^= this.scope.hashCode();
        }
        return hashCode;
    }
}
