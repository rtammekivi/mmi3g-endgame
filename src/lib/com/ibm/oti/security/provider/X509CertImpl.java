/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.security.provider;

import com.ibm.oti.security.provider.ASN1OID;
import com.ibm.oti.security.provider.UnparsedX509PublicKey;
import com.ibm.oti.security.provider.X500Principal;
import com.ibm.oti.security.provider.X509Certificate;
import com.ibm.oti.security.provider.X509Extension;
import com.ibm.oti.util.ASN1Decoder;
import com.ibm.oti.util.ASN1Encoder;
import com.ibm.oti.util.ASN1Exception;
import com.ibm.oti.util.Msg;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.math.BigInteger;
import java.security.InvalidKeyException;
import java.security.KeyFactory;
import java.security.NoSuchAlgorithmException;
import java.security.NoSuchProviderException;
import java.security.Principal;
import java.security.PrivateKey;
import java.security.Provider;
import java.security.PublicKey;
import java.security.Security;
import java.security.Signature;
import java.security.SignatureException;
import java.security.cert.CertificateEncodingException;
import java.security.cert.CertificateException;
import java.security.cert.CertificateExpiredException;
import java.security.cert.CertificateNotYetValidException;
import java.security.spec.InvalidKeySpecException;
import java.security.spec.KeySpec;
import java.security.spec.X509EncodedKeySpec;
import java.util.Date;
import java.util.Enumeration;
import java.util.HashSet;
import java.util.Hashtable;
import java.util.Set;

public class X509CertImpl {
    byte[] encoded;
    int originalOffsetIntoRawBytes;
    ASN1Decoder.Node tbsNode;
    int version;
    BigInteger serialNumber;
    X500Principal issuer;
    X500Principal subject;
    Date notBefore;
    Date notAfter;
    String sigAlgOID;
    byte[] sigAlgParams;
    byte[] rawSignature;
    String signatureName;
    String signatureProviderName;
    String subjectAlgOID;
    ASN1Decoder.Node subjectPublicKeyASN1DER;
    PublicKey subjectPublicKey;
    boolean[] subjectUniqueID;
    boolean[] issuerUniqueID;
    Hashtable extensions;
    static final String extendedKeyUsageOID = "2.5.29.37";
    static final String subjectAltNamesOID = "2.5.29.17";
    static final String issuerAltNamesOID = "2.5.29.18";
    public static final Hashtable OID_DATABASE = new Hashtable((int)5);
    private static final String OID_BasicConstraints = "2.5.29.19";
    private static final String OID_KeyUsage = "2.5.29.15";
    private static final String[] SUPPORTED_CRITICAL_EXTENSIONS;
    protected static final ASN1Decoder.TypeMapper X509_MAPPER;
    static final Hashtable KEYALGORITHM_OID;
    static final Hashtable SIGNALGORITHM_OID;

    static {
        OID_DATABASE.put((Object)"1.2.840.113549.1.1.2", (Object)"MD2withRSA");
        OID_DATABASE.put((Object)"1.2.840.113549.1.1.4", (Object)"MD5withRSA");
        OID_DATABASE.put((Object)"1.2.840.113549.1.1.5", (Object)"SHA1withRSA");
        OID_DATABASE.put((Object)"1.2.840.10040.4.3", (Object)"SHA1withDSA");
        OID_DATABASE.put((Object)"1.3.14.3.2.26", (Object)"SHA");
        OID_DATABASE.put((Object)"1.2.840.113549.2.5", (Object)"MD5");
        OID_DATABASE.put((Object)"1.2.840.113549.1.1.1", (Object)"RSA");
        OID_DATABASE.put((Object)"1.2.840.10040.4.1", (Object)"DSA");
        OID_DATABASE.put((Object)"1.3.14.3.2.12", (Object)"DSA");
        OID_DATABASE.put((Object)"1.2.840.10046.2.1", (Object)"DiffieHellman");
        SUPPORTED_CRITICAL_EXTENSIONS = new String[]{OID_BasicConstraints, OID_KeyUsage};
        X509_MAPPER = new ASN1Decoder.TypeMapper(){

            public int map(int n, int n2, int n3) {
                switch (n) {
                    case 1: 
                    case 2: {
                        return 2;
                    }
                    case 0: 
                    case 3: {
                        return 16;
                    }
                }
                return n;
            }
        };
        KEYALGORITHM_OID = new Hashtable((int)7);
        KEYALGORITHM_OID.put((Object)"RSA", (Object)"1.2.840.113549.1.1.1");
        KEYALGORITHM_OID.put((Object)"DSA", (Object)"1.2.840.10040.4.1");
        KEYALGORITHM_OID.put((Object)"DiffieHellman", (Object)"1.2.840.10046.2.1");
        SIGNALGORITHM_OID = new Hashtable((int)7);
        SIGNALGORITHM_OID.put((Object)"MD2withRSA", (Object)"1.2.840.113549.1.1.2");
        SIGNALGORITHM_OID.put((Object)"MD5withRSA", (Object)"1.2.840.113549.1.1.4");
        SIGNALGORITHM_OID.put((Object)"SHA1withRSA", (Object)"1.2.840.113549.1.1.5");
        SIGNALGORITHM_OID.put((Object)"SHA1withDSA", (Object)"1.2.840.10040.4.3");
    }

    protected X509CertImpl() {
    }

    public void checkValidity() throws CertificateExpiredException, CertificateNotYetValidException {
        this.checkValidity((Date)new Date());
    }

    public void checkValidity(Date date) throws CertificateExpiredException, CertificateNotYetValidException {
        if (date.getTime() < this.notBefore.getTime()) {
            String string = Msg.getString((String)"K0328");
            throw new CertificateNotYetValidException((String)string);
        }
        if (date.getTime() <= this.notAfter.getTime()) return;
        String string = Msg.getString((String)"K0329");
        throw new CertificateExpiredException((String)string);
    }

    public int getBasicConstraints() {
        if (this.extensions == null) {
            return -1;
        }
        X509Extension x509Extension = (X509Extension)this.extensions.get((Object)OID_BasicConstraints);
        if (x509Extension == null) {
            return -1;
        }
        byte[] byArray = x509Extension.value();
        if (byArray == null) {
            return -1;
        }
        ASN1Decoder aSN1Decoder = new ASN1Decoder((InputStream)new ByteArrayInputStream((byte[])byArray));
        try {
            ASN1Decoder.Node node = aSN1Decoder.readContents();
            ASN1Decoder.Node node2 = node.subnode((int)0);
            boolean bl = false;
            if (node2 == null) {
                return -1;
            }
            if (node2.type == 1) {
                bl = ((Boolean)node2.data).booleanValue();
            }
            if (!bl) {
                return -1;
            }
            ASN1Decoder.Node node3 = node.subnode((int)Integer.MAX_VALUE);
            if (node3 == null) {
                return -1;
            }
            if (node3.type == 2) return ((BigInteger)node3.data).intValue();
            return -2;
        }
        catch (ASN1Exception aSN1Exception) {
            return -1;
        }
        catch (ClassCastException classCastException) {
            return -1;
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {}
        return -1;
    }

    public Principal getIssuerDN() {
        return this.issuer;
    }

    public boolean[] getIssuerUniqueID() {
        return this.issuerUniqueID;
    }

    public boolean[] getKeyUsage() {
        if (this.extensions == null) {
            return null;
        }
        X509Extension x509Extension = (X509Extension)this.extensions.get((Object)OID_KeyUsage);
        if (x509Extension == null) {
            return null;
        }
        byte[] byArray = x509Extension.value();
        if (byArray == null) {
            return null;
        }
        if (byArray.length < 1) {
            return null;
        }
        ASN1Decoder aSN1Decoder = new ASN1Decoder((InputStream)new ByteArrayInputStream((byte[])byArray));
        try {
            ASN1Decoder.Node node = aSN1Decoder.readContents();
            if (node.type != 3) {
                return null;
            }
            ASN1Decoder.BitString bitString = (ASN1Decoder.BitString)node.data;
            boolean[] blArray = new boolean[bitString.bitLength()];
            int n = 0;
            while (n < blArray.length) {
                blArray[n] = bitString.bitAt((int)n);
                ++n;
            }
            return blArray;
        }
        catch (ASN1Exception aSN1Exception) {
            return null;
        }
        catch (ClassCastException classCastException) {
            return null;
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {}
        return null;
    }

    public Date getNotAfter() {
        return this.notAfter;
    }

    public Date getNotBefore() {
        return this.notBefore;
    }

    public BigInteger getSerialNumber() {
        return this.serialNumber;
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

    public Principal getSubjectDN() {
        return this.subject;
    }

    public boolean[] getSubjectUniqueID() {
        return this.subjectUniqueID;
    }

    public byte[] getTBSCertificate() throws CertificateEncodingException {
        byte[] byArray = new byte[this.tbsNode.endPosition - this.tbsNode.startPosition + 1];
        System.arraycopy((Object)this.encoded, (int)(this.tbsNode.startPosition - this.originalOffsetIntoRawBytes), (Object)byArray, (int)0, (int)byArray.length);
        return byArray;
    }

    public int getVersion() {
        return this.version;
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

    public byte[] getEncoded() throws CertificateEncodingException {
        return this.encoded;
    }

    public PublicKey getPublicKey() {
        return this.subjectPublicKey;
    }

    private byte[] getSubjectPublicKeyInfoAsBytes() {
        byte[] byArray = new byte[this.subjectPublicKeyASN1DER.endPosition - this.subjectPublicKeyASN1DER.startPosition + 1];
        System.arraycopy((Object)this.encoded, (int)(this.subjectPublicKeyASN1DER.startPosition - this.originalOffsetIntoRawBytes), (Object)byArray, (int)0, (int)byArray.length);
        return byArray;
    }

    private byte[] getSubjectPublicKeyBitStringAsBytes() {
        ASN1Decoder.Node[] nodeArray = (ASN1Decoder.Node[])this.subjectPublicKeyASN1DER.data;
        ASN1Decoder.Node node = nodeArray[1];
        ASN1Decoder.BitString bitString = (ASN1Decoder.BitString)node.data;
        return bitString.data;
    }

    public void verify(PublicKey publicKey) throws CertificateException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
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

    public void verify(PublicKey publicKey, String string) throws CertificateException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
        if (this.signatureName == null) {
            throw new NoSuchAlgorithmException((String)this.sigAlgOID);
        }
        Signature signature = Signature.getInstance((String)this.signatureName, (String)string);
        this.verify((PublicKey)publicKey, (Signature)signature);
    }

    private void verify(PublicKey publicKey, Signature signature) throws CertificateException, NoSuchAlgorithmException, InvalidKeyException, NoSuchProviderException, SignatureException {
        signature.initVerify((PublicKey)publicKey);
        signature.update((byte[])this.getTBSCertificate());
        boolean bl = signature.verify((byte[])this.getSignature());
        if (bl) return;
        throw new SignatureException();
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)"X.509 Certificate v");
        stringBuffer.append((int)this.getVersion());
        stringBuffer.append((String)"\nSubjectDN: ");
        stringBuffer.append((Object)this.getSubjectDN());
        stringBuffer.append((String)"\n\tNot Before: ");
        stringBuffer.append((Object)this.getNotBefore());
        stringBuffer.append((String)"\n\tNot After: ");
        stringBuffer.append((Object)this.getNotAfter());
        stringBuffer.append((String)"\nIssuerDN: ");
        stringBuffer.append((Object)this.getIssuerDN());
        stringBuffer.append((String)"\nSerialNumber: ");
        stringBuffer.append((String)this.getSerialNumber().toString((int)16));
        stringBuffer.append((String)"\nSigAlgName: ");
        stringBuffer.append((String)this.getSigAlgName());
        stringBuffer.append((String)", SigAlgOID: ");
        stringBuffer.append((String)this.getSigAlgOID());
        return stringBuffer.toString();
    }

    private void configureSignature(ASN1Decoder.Node[] nodeArray) {
        ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])nodeArray[1].data;
        ASN1Decoder.BitString bitString = (ASN1Decoder.BitString)nodeArray[2].data;
        this.rawSignature = bitString.data;
        this.sigAlgOID = ASN1OID.OIDToString((int[])((int[])nodeArray2[0].data));
        String[] stringArray = new String[1];
        this.signatureName = X509CertImpl.getAlias((String)"Alg.Alias.Signature.", (String)this.sigAlgOID, (String[])stringArray);
        this.signatureProviderName = stringArray[0];
        ASN1Decoder.Node node = null;
        if (nodeArray2.length > 1) {
            node = nodeArray2[1];
        }
        if (node == null) return;
        if (node.type == 5) return;
        this.sigAlgParams = new byte[node.endPosition - node.startPosition + 1];
        System.arraycopy((Object)this.encoded, (int)(node.startPosition - this.originalOffsetIntoRawBytes), (Object)this.sigAlgParams, (int)0, (int)this.sigAlgParams.length);
    }

    static String getAlias(String string, String string2, String[] stringArray) {
        String string3 = String.valueOf((Object)string) + string2;
        String string4 = null;
        Provider[] providerArray = Security.getProviders();
        int n = 0;
        while (n < providerArray.length) {
            Provider provider = providerArray[n];
            string4 = (String)provider.get((Object)string3);
            if (string4 != null) {
                if (stringArray == null) return string4;
                stringArray[0] = provider.getName();
                return string4;
            }
            ++n;
        }
        return (String)X509Certificate.OID_DATABASE.get((Object)string2);
    }

    private void configureSubjectPublicKeyInfo(ASN1Decoder.Node[] nodeArray, int n) throws NoSuchAlgorithmException, NoSuchProviderException, InvalidKeySpecException {
        ASN1Decoder.Node node = nodeArray[n + 6];
        ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])node.data;
        ASN1Decoder.Node node2 = nodeArray2[0];
        ASN1Decoder.Node[] nodeArray3 = (ASN1Decoder.Node[])node2.data;
        this.subjectAlgOID = ASN1OID.OIDToString((int[])((int[])nodeArray3[0].data));
        this.subjectPublicKeyASN1DER = node;
        String string = X509CertImpl.getAlias((String)"Alg.Alias.KeyFactory.", (String)this.subjectAlgOID, null);
        byte[] byArray = this.getSubjectPublicKeyInfoAsBytes();
        this.subjectPublicKey = this.createPublicKeyUsingProviders((String)string, (byte[])byArray);
        if (this.subjectPublicKey != null) {
            return;
        }
        UnparsedX509PublicKey unparsedX509PublicKey = new UnparsedX509PublicKey((byte[])byArray);
        unparsedX509PublicKey.algorithm = string == null ? this.subjectAlgOID : string;
        this.subjectPublicKey = unparsedX509PublicKey;
    }

    protected PublicKey createPublicKeyUsingProviders(String string, byte[] byArray) throws NoSuchAlgorithmException, NoSuchProviderException, InvalidKeySpecException {
        KeyFactory keyFactory = null;
        try {
            if (string != null) {
                keyFactory = KeyFactory.getInstance((String)string);
            }
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {}
        if (keyFactory == null) return null;
        X509EncodedKeySpec x509EncodedKeySpec = new X509EncodedKeySpec((byte[])byArray);
        return keyFactory.generatePublic((KeySpec)x509EncodedKeySpec);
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

    private boolean[] computeUniqueID(ASN1Decoder.Node node) {
        byte[] byArray = node.data instanceof ASN1Decoder.BitString ? ((ASN1Decoder.BitString)node.data).data : ((BigInteger)node.data).toByteArray();
        boolean[] blArray = new boolean[byArray.length << 3];
        int n = 0;
        while (n < byArray.length << 3) {
            blArray[n] = (byArray[n / 8] & 128 >> n % 8) != 0;
            ++n;
        }
        return blArray;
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

    private void configureOptionalParts(ASN1Decoder.Node[] nodeArray, int n) {
        int n2 = n + 7;
        while (n2 < nodeArray.length) {
            ASN1Decoder.Node node = nodeArray[n2];
            ++n2;
            switch (node.originalType) {
                case 1: {
                    this.issuerUniqueID = this.computeUniqueID((ASN1Decoder.Node)node);
                    break;
                }
                case 2: {
                    this.subjectUniqueID = this.computeUniqueID((ASN1Decoder.Node)node);
                    break;
                }
                case 3: {
                    this.configureExtensions((ASN1Decoder.Node)node);
                    break;
                }
            }
        }
    }

    public static X509CertImpl certificateFromASN1Object(byte[] byArray) throws CertificateException {
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream((byte[])byArray);
        return X509CertImpl.certificateFromASN1Object((InputStream)byteArrayInputStream);
    }

    public static X509CertImpl certificateFromASN1Object(ASN1Decoder.Node node, byte[] byArray) throws CertificateException {
        X509CertImpl x509CertImpl = new X509CertImpl();
        final class PrinFactory
        implements PrincipalFactory {
            PrinFactory() {
            }

            public X500Principal getInstance(ASN1Decoder.Node node) {
                return new X500Principal((ASN1Decoder.Node)node);
            }
        }
        return X509CertImpl.certificateFromASN1Object((ASN1Decoder.Node)node, (byte[])byArray, (X509CertImpl)x509CertImpl, (PrincipalFactory)new PrinFactory());
    }

    public static X509CertImpl certificateFromASN1Object(ASN1Decoder.Node node, byte[] byArray, X509CertImpl x509CertImpl, PrincipalFactory principalFactory) throws CertificateException {
        try {
            X500Principal x500Principal;
            X500Principal x500Principal2;
            int n;
            ASN1Decoder.Node[] nodeArray;
            Object object;
            ASN1Decoder.Node[] nodeArray2 = (ASN1Decoder.Node[])node.data;
            int n2 = node.startPosition;
            int n3 = node.endPosition;
            if (n2 == 0 && n3 == byArray.length - 1) {
                x509CertImpl.encoded = byArray;
            } else {
                x509CertImpl.encoded = new byte[n3 - n2 + 1];
                System.arraycopy((Object)byArray, (int)n2, (Object)x509CertImpl.encoded, (int)0, (int)x509CertImpl.encoded.length);
            }
            x509CertImpl.originalOffsetIntoRawBytes = n2;
            x509CertImpl.configureSignature((ASN1Decoder.Node[])nodeArray2);
            ASN1Decoder.Node node2 = nodeArray2[0];
            ASN1Decoder.Node[] nodeArray3 = (ASN1Decoder.Node[])node2.data;
            x509CertImpl.tbsNode = node2;
            if (nodeArray3[0].originalType == 0) {
                ASN1Decoder.Node[] nodeArray4 = (ASN1Decoder.Node[])nodeArray3[0].data;
                BigInteger bigInteger = (BigInteger)nodeArray4[0].data;
                x509CertImpl.version = bigInteger.intValue() + 1;
                n = 0;
            } else {
                x509CertImpl.version = 1;
                n = -1;
            }
            x509CertImpl.serialNumber = (BigInteger)nodeArray3[n + 1].data;
            ASN1Decoder.Node node3 = nodeArray3[n + 4];
            nodeArray = (ASN1Decoder.Node[])node3.data;
            x509CertImpl.notBefore = (Date)nodeArray[0].data;
            x509CertImpl.notAfter = (Date)nodeArray[1].data;
            x509CertImpl.issuer = x500Principal2 = principalFactory.getInstance((ASN1Decoder.Node)nodeArray3[n + 3]);
            x509CertImpl.subject = x500Principal = principalFactory.getInstance((ASN1Decoder.Node)nodeArray3[n + 5]);
            x509CertImpl.configureSubjectPublicKeyInfo((ASN1Decoder.Node[])nodeArray3, (int)n);
            x509CertImpl.configureOptionalParts((ASN1Decoder.Node[])nodeArray3, (int)n);
            return x509CertImpl;
        }
        catch (ClassCastException classCastException) {
            throw new CertificateException();
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {
            throw new CertificateException();
        }
        catch (NoSuchProviderException noSuchProviderException) {
            throw new CertificateException();
        }
        catch (InvalidKeySpecException invalidKeySpecException) {
            throw new CertificateException();
        }
    }

    public static X509CertImpl certificateFromASN1Object(InputStream inputStream) throws CertificateException {
        try {
            ASN1Decoder aSN1Decoder = new ASN1Decoder((InputStream)inputStream);
            aSN1Decoder.configureTypeRedirection((int)2, (ASN1Decoder.TypeMapper)X509_MAPPER);
            aSN1Decoder.collectBytes((boolean)true);
            ASN1Decoder.Node node = aSN1Decoder.readContents();
            if (node != null) return X509CertImpl.certificateFromASN1Object((ASN1Decoder.Node)node, (byte[])aSN1Decoder.collectedBytes());
            throw new CertificateException();
        }
        catch (ASN1Exception aSN1Exception) {
            throw new CertificateException();
        }
    }

    public static X509CertImpl certificateFromData(PublicKey publicKey, String string, Date date, Date date2) throws CertificateException {
        try {
            X500Principal x500Principal;
            X500Principal x500Principal2;
            X509CertImpl x509CertImpl = new X509CertImpl();
            x509CertImpl.encoded = null;
            x509CertImpl.subjectPublicKey = publicKey;
            x509CertImpl.notBefore = date;
            x509CertImpl.notAfter = date2;
            x509CertImpl.version = 1;
            x509CertImpl.serialNumber = new BigInteger((String)String.valueOf((long)(x509CertImpl.notBefore.getTime() / 1000L)));
            if (string == null) return x509CertImpl;
            x509CertImpl.issuer = x500Principal2 = new X500Principal((String)string);
            x509CertImpl.subject = x500Principal = new X500Principal((String)string);
            return x509CertImpl;
        }
        catch (ClassCastException classCastException) {
            throw new CertificateException((String)classCastException.getMessage());
        }
    }

    public byte[] getSignedAndEncoded(String string, PrivateKey privateKey) throws CertificateException {
        try {
            int n = -1;
            Object[] objectArray = new Object[-1 + 7];
            objectArray[n + 1] = this.serialNumber;
            Object[] objectArray2 = new Object[2];
            String string2 = (String)SIGNALGORITHM_OID.get((Object)string);
            objectArray2[0] = (Object)ASN1OID.stringToIntOID((String)string2);
            objectArray2[1] = null;
            objectArray[n + 2] = objectArray2;
            objectArray[n + 3] = new ASN1Decoder.Data((byte[])this.issuer.getEncoded());
            Object[] objectArray3 = new Object[]{new ASN1Decoder.UTCTime((Date)this.notBefore), new ASN1Decoder.UTCTime((Date)this.notAfter)};
            objectArray[n + 4] = objectArray3;
            objectArray[n + 5] = new ASN1Decoder.Data((byte[])this.subject.getEncoded());
            objectArray[n + 6] = new ASN1Decoder.Data((byte[])this.subjectPublicKey.getEncoded());
            ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            ASN1Encoder aSN1Encoder = new ASN1Encoder((OutputStream)byteArrayOutputStream);
            aSN1Encoder.writeObject((Object)objectArray);
            Signature signature = Signature.getInstance((String)string);
            signature.initSign((PrivateKey)privateKey);
            signature.update((byte[])byteArrayOutputStream.toByteArray());
            Object[] objectArray4 = new Object[2];
            string2 = (String)SIGNALGORITHM_OID.get((Object)string);
            objectArray4[0] = (Object)ASN1OID.stringToIntOID((String)string2);
            objectArray4[1] = null;
            ASN1Decoder.BitString bitString = new ASN1Decoder.BitString((int)0, (byte[])signature.sign());
            Object[] objectArray5 = new Object[]{new ASN1Decoder.Data((byte[])byteArrayOutputStream.toByteArray()), objectArray4, bitString};
            ByteArrayOutputStream byteArrayOutputStream2 = new ByteArrayOutputStream();
            ASN1Encoder aSN1Encoder2 = new ASN1Encoder((OutputStream)byteArrayOutputStream2);
            aSN1Encoder2.writeObject((Object)objectArray5);
            return byteArrayOutputStream2.toByteArray();
        }
        catch (ASN1Exception aSN1Exception) {
            throw new CertificateException((String)aSN1Exception.getMessage());
        }
        catch (InvalidKeyException invalidKeyException) {
            throw new CertificateException((String)invalidKeyException.getMessage());
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {
            throw new CertificateException((String)noSuchAlgorithmException.getMessage());
        }
        catch (SignatureException signatureException) {
            throw new CertificateException((String)signatureException.getMessage());
        }
    }

    public void setIssuerDN(Principal principal) {
        this.issuer = new X500Principal((String)principal.getName());
    }

    public void setSubjectDN(Principal principal) {
        this.subject = new X500Principal((String)principal.getName());
    }

    public static interface PrincipalFactory {
        public X500Principal getInstance(ASN1Decoder.Node var1);
    }
}

