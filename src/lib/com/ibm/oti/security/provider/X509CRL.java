/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.security.provider;

import com.ibm.oti.security.provider.ASN1OID;
import com.ibm.oti.security.provider.X500Principal;
import com.ibm.oti.security.provider.X509CRLEntry;
import com.ibm.oti.security.provider.X509Certificate;
import com.ibm.oti.security.provider.X509Extension;
import com.ibm.oti.util.ASN1Decoder;
import com.ibm.oti.util.ASN1Encoder;
import com.ibm.oti.util.ASN1Exception;
import java.io.InputStream;
import java.math.BigInteger;
import java.security.InvalidKeyException;
import java.security.NoSuchAlgorithmException;
import java.security.NoSuchProviderException;
import java.security.Principal;
import java.security.PublicKey;
import java.security.Signature;
import java.security.SignatureException;
import java.security.cert.CRL;
import java.security.cert.CRLException;
import java.security.cert.Certificate;
import java.util.Date;
import java.util.Enumeration;
import java.util.HashSet;
import java.util.Hashtable;
import java.util.Set;

public class X509CRL
extends java.security.cert.X509CRL {
    private byte[] encoded;
    private int originalOffsetIntoRawBytes;
    private ASN1Decoder.Node tbsNode;
    private int version;
    private String sigAlgOID;
    private byte[] sigAlgParams;
    private byte[] rawSignature;
    private String signatureName;
    private String signatureProviderName;
    private X500Principal issuer;
    private Date thisUpdate;
    private Date nextUpdate;
    private Hashtable revokedCertificates;
    private Hashtable extensions;
    private static final String[] SUPPORTED_CRITICAL_EXTENSIONS = new String[0];

    protected X509CRL() {
    }

    public byte[] getEncoded() throws CRLException {
        return this.encoded;
    }

    public Principal getIssuerDN() {
        return this.issuer;
    }

    public Date getNextUpdate() {
        return this.nextUpdate;
    }

    public java.security.cert.X509CRLEntry getRevokedCertificate(BigInteger bigInteger) {
        if (this.revokedCertificates != null) return (java.security.cert.X509CRLEntry)this.revokedCertificates.get((Object)bigInteger);
        return null;
    }

    public Set getRevokedCertificates() {
        if (this.revokedCertificates == null) {
            return null;
        }
        HashSet hashSet = new HashSet();
        Enumeration enumeration = this.revokedCertificates.elements();
        while (enumeration.hasMoreElements()) {
            hashSet.add((Object)enumeration.nextElement());
        }
        return hashSet;
    }

    public String getSigAlgName() {
        return this.signatureName;
    }

    public String getSigAlgOID() {
        return this.sigAlgOID;
    }

    public byte[] getSigAlgParams() {
        return this.sigAlgParams;
    }

    public byte[] getSignature() {
        return this.rawSignature;
    }

    public byte[] getTBSCertList() throws CRLException {
        byte[] byArray = new byte[this.tbsNode.endPosition - this.tbsNode.startPosition + 1];
        System.arraycopy((Object)this.encoded, (int)(this.tbsNode.startPosition - this.originalOffsetIntoRawBytes), (Object)byArray, (int)0, (int)byArray.length);
        return byArray;
    }

    public Date getThisUpdate() {
        return this.thisUpdate;
    }

    public int getVersion() {
        return this.version;
    }

    public void verify(PublicKey publicKey) throws CRLException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
        if (this.signatureProviderName != null) {
            this.verify((PublicKey)publicKey, (String)this.signatureProviderName);
            return;
        }
        if (this.signatureName == null) {
            throw new NoSuchAlgorithmException((String)this.sigAlgOID);
        }
        Signature signature = Signature.getInstance((String)this.signatureName);
        this.verify((PublicKey)publicKey, (Signature)signature);
    }

    public void verify(PublicKey publicKey, String string) throws CRLException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
        if (this.signatureName == null) {
            throw new NoSuchAlgorithmException((String)this.sigAlgOID);
        }
        Signature signature = Signature.getInstance((String)this.signatureName, (String)string);
        this.verify((PublicKey)publicKey, (Signature)signature);
    }

    private void verify(PublicKey publicKey, Signature signature) throws CRLException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
        signature.initVerify((PublicKey)publicKey);
        signature.update((byte[])this.getTBSCertList());
        boolean bl = signature.verify((byte[])this.getSignature());
        if (bl) return;
        throw new SignatureException();
    }

    public boolean isRevoked(Certificate certificate) {
        try {
            java.security.cert.X509Certificate x509Certificate = (java.security.cert.X509Certificate)certificate;
            java.security.cert.X509CRLEntry x509CRLEntry = this.getRevokedCertificate((BigInteger)x509Certificate.getSerialNumber());
            if (x509CRLEntry == null) return false;
            return true;
        }
        catch (ClassCastException classCastException) {
            return false;
        }
    }

    public boolean hasUnsupportedCriticalExtension() {
        Set set = this.getCriticalExtensionOIDs();
        if (set == null) {
            return false;
        }
        if (set.size() > SUPPORTED_CRITICAL_EXTENSIONS.length) {
            return true;
        }
        int n = 0;
        while (n < SUPPORTED_CRITICAL_EXTENSIONS.length) {
            set.remove((Object)SUPPORTED_CRITICAL_EXTENSIONS[n]);
            ++n;
        }
        if (set.size() == 0) return false;
        return true;
    }

    private Set getExtensionOIDs(boolean bl) {
        if (this.extensions == null) {
            return null;
        }
        HashSet hashSet = new HashSet();
        Enumeration enumeration = this.extensions.elements();
        while (enumeration.hasMoreElements()) {
            X509Extension x509Extension = (X509Extension)enumeration.nextElement();
            if (x509Extension.isCritical() != bl) continue;
            hashSet.add((Object)x509Extension.name());
        }
        return hashSet;
    }

    public Set getCriticalExtensionOIDs() {
        return this.getExtensionOIDs((boolean)true);
    }

    public Set getNonCriticalExtensionOIDs() {
        return this.getExtensionOIDs((boolean)false);
    }

    public byte[] getExtensionValue(String string) {
        if (this.extensions == null) {
            return null;
        }
        X509Extension x509Extension = (X509Extension)this.extensions.get((Object)string);
        if (x509Extension == null) {
            return null;
        }
        byte[] byArray = x509Extension.value();
        if (byArray == null) {
            byArray = new byte[]{};
        }
        ASN1Decoder.Node node = new ASN1Decoder.Node();
        node.type = 4;
        node.data = (Object)x509Extension.value();
        return ASN1Encoder.encodeNode((ASN1Decoder.Node)node);
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"X.509 CRL v");
        stringBuffer.append((int)this.getVersion());
        stringBuffer.append((String)"\n\tThis update: ");
        stringBuffer.append((Object)this.getThisUpdate());
        stringBuffer.append((String)"\n\tNext update: ");
        stringBuffer.append((Object)this.getNextUpdate());
        stringBuffer.append((String)"\n\tExtensions: ");
        stringBuffer.append((int)(this.extensions == null ? 0 : this.extensions.size()));
        stringBuffer.append((String)"\n");
        return stringBuffer.toString();
    }

    public static ASN1Decoder CRLDecoder(InputStream inputStream) {
        ASN1Decoder aSN1Decoder = new ASN1Decoder((InputStream)inputStream);
        ASN1Decoder.TypeMapper typeMapper = new ASN1Decoder.TypeMapper(){

            public int map(int n, int n2, int n3) {
                if (n != 0) return n;
                return 16;
            }
        };
        aSN1Decoder.configureTypeRedirection((int)2, (ASN1Decoder.TypeMapper)typeMapper);
        return aSN1Decoder;
    }

    private void configureRevokedCertificates(ASN1Decoder.Node node, byte[] byArray) throws CRLException {
        ASN1Decoder.Node[] nodeArray = (ASN1Decoder.Node[])node.data;
        this.revokedCertificates = new Hashtable();
        int n = 0;
        while (n < nodeArray.length) {
            ASN1Decoder.Node node2 = nodeArray[n];
            X509CRLEntry x509CRLEntry = X509CRLEntry.X509CRLEntryFromASN1Object((ASN1Decoder.Node)node2, (byte[])byArray);
            this.revokedCertificates.put((Object)x509CRLEntry.getSerialNumber(), (Object)x509CRLEntry);
            ++n;
        }
    }

    private void configureExtensions(ASN1Decoder.Node node) {
        ASN1Decoder.Node[] nodeArray = (ASN1Decoder.Node[])node.data;
        ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])nodeArray[0].data;
        this.extensions = new Hashtable();
        int n = 0;
        while (n < nodeArray2.length) {
            ASN1Decoder.Node node2 = nodeArray2[n];
            ASN1Decoder.Node[] nodeArray3 = (ASN1Decoder.Node[])node2.data;
            boolean bl = false;
            if (nodeArray3.length > 2) {
                bl = ((Boolean)nodeArray3[1].data).booleanValue();
            }
            ASN1OID aSN1OID = new ASN1OID((int[])((int[])nodeArray3[0].data));
            byte[] byArray = (byte[])nodeArray3[nodeArray3.length - 1].data;
            X509Extension x509Extension = new X509Extension((ASN1OID)aSN1OID, (byte[])byArray, (boolean)bl);
            this.extensions.put((Object)x509Extension.name(), (Object)x509Extension);
            ++n;
        }
    }

    private void configureSignature(ASN1Decoder.Node[] nodeArray) {
        ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])nodeArray[1].data;
        ASN1Decoder.BitString bitString = (ASN1Decoder.BitString)nodeArray[2].data;
        this.rawSignature = bitString.data;
        this.sigAlgOID = ASN1OID.OIDToString((int[])((int[])nodeArray2[0].data));
        String[] stringArray = new String[1];
        this.signatureName = X509Certificate.getAlias((String)"Alg.Alias.Signature.", (String)this.sigAlgOID, (String[])stringArray);
        this.signatureProviderName = stringArray[0];
        if (nodeArray2.length <= 1) return;
        ASN1Decoder.Node node = nodeArray2[1];
        if (node.type == 5) return;
        this.sigAlgParams = new byte[node.endPosition - node.startPosition + 1];
        System.arraycopy((Object)this.encoded, (int)(node.startPosition - this.originalOffsetIntoRawBytes), (Object)this.sigAlgParams, (int)0, (int)this.sigAlgParams.length);
    }

    static CRL CRLFromASN1Object(ASN1Decoder.Node node, byte[] byArray) throws CRLException {
        try {
            int n;
            Object object;
            X509CRL x509CRL = new X509CRL();
            ASN1Decoder.Node[] nodeArray = (ASN1Decoder.Node[])node.data;
            int n2 = node.startPosition;
            int n3 = node.endPosition;
            if (n2 == 0 && n3 == byArray.length - 1) {
                x509CRL.encoded = byArray;
            } else {
                x509CRL.encoded = new byte[n3 - n2 + 1];
                System.arraycopy((Object)byArray, (int)n2, (Object)x509CRL.encoded, (int)0, (int)x509CRL.encoded.length);
            }
            x509CRL.originalOffsetIntoRawBytes = n2;
            x509CRL.configureSignature((ASN1Decoder.Node[])nodeArray);
            ASN1Decoder.Node node2 = nodeArray[0];
            ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])node2.data;
            x509CRL.tbsNode = node2;
            if (nodeArray2[0].type == 2) {
                object = (BigInteger)nodeArray2[0].data;
                x509CRL.version = ((BigInteger)object).intValue() + 1;
                n = 0;
            } else {
                x509CRL.version = 2;
                n = -1;
            }
            object = new X500Principal((ASN1Decoder.Node)nodeArray2[n + 2]);
            x509CRL.issuer = (X500Principal)object;
            ASN1Decoder.Node node3 = nodeArray2[n + 3];
            x509CRL.thisUpdate = (Date)node3.data;
            if (nodeArray2.length <= n + 4) {
                return x509CRL;
            }
            node3 = nodeArray2[n + 4];
            if (node3.type == 23 || node3.type == 24) {
                x509CRL.nextUpdate = (Date)node3.data;
            } else {
                --n;
            }
            if (nodeArray2.length <= n + 5) {
                return x509CRL;
            }
            ASN1Decoder.Node node4 = nodeArray2[n + 5];
            if (node4.originalType == 16) {
                x509CRL.configureRevokedCertificates((ASN1Decoder.Node)node4, (byte[])byArray);
            } else {
                --n;
            }
            if (nodeArray2.length <= n + 6) {
                return x509CRL;
            }
            ASN1Decoder.Node node5 = nodeArray2[n + 6];
            if (node5.originalType != 0) return x509CRL;
            x509CRL.configureExtensions((ASN1Decoder.Node)node5);
            return x509CRL;
        }
        catch (ClassCastException classCastException) {
            throw new CRLException();
        }
    }

    static CRL CRLFromASN1Object(InputStream inputStream) throws CRLException {
        try {
            ASN1Decoder aSN1Decoder = X509CRL.CRLDecoder((InputStream)inputStream);
            aSN1Decoder.collectBytes((boolean)true);
            ASN1Decoder.Node node = aSN1Decoder.readContents();
            return (X509CRL)X509CRL.CRLFromASN1Object((ASN1Decoder.Node)node, (byte[])aSN1Decoder.collectedBytes());
        }
        catch (ASN1Exception aSN1Exception) {
            throw new CRLException();
        }
        catch (ClassCastException classCastException) {
            throw new CRLException();
        }
    }
}

