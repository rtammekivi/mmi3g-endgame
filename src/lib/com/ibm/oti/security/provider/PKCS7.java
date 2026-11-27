// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import java.security.Principal;
import java.security.cert.CRLException;
import java.security.cert.CertificateException;
import java.util.Vector;
import java.util.Date;
import com.ibm.j9.bluez.crypto.CL3;
import java.util.Arrays;
import java.io.ByteArrayInputStream;
import com.ibm.oti.util.OIDDatabase;
import java.security.cert.X509Certificate;
import java.io.IOException;
import com.ibm.oti.util.ASN1Exception;
import java.util.Iterator;
import java.io.OutputStream;
import com.ibm.oti.util.ASN1Encoder;
import java.io.ByteArrayOutputStream;
import java.math.BigInteger;
import java.security.cert.CertificateEncodingException;
import java.security.cert.Certificate;
import java.util.List;
import java.io.InputStream;
import com.ibm.oti.util.ASN1Decoder;

public class PKCS7
{
    private ASN1Decoder decoder;
    private ASN1Decoder.Node contents;
    private byte[] encoded;
    static final int[] DATA_OID;
    static final int[] SIGNED_DATA_OID;
    static final int[] ENVELOPED_DATA_OID;
    static final int[] SIGNED_AND_ENVELOPED_DATA_OID;
    static final int[] DIGESTED_DATA_OID;
    static final int[] ENCRYPTED_DATA_OID;
    static final int[][] POSSIBLE_CONTENTS;
    
    static {
        DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 1 };
        SIGNED_DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 2 };
        ENVELOPED_DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 3 };
        SIGNED_AND_ENVELOPED_DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 4 };
        DIGESTED_DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 5 };
        ENCRYPTED_DATA_OID = new int[] { 1, 2, 840, 113549, 1, 7, 6 };
        (POSSIBLE_CONTENTS = new int[6][])[0] = PKCS7.DATA_OID;
        PKCS7.POSSIBLE_CONTENTS[1] = PKCS7.SIGNED_DATA_OID;
        PKCS7.POSSIBLE_CONTENTS[2] = PKCS7.ENVELOPED_DATA_OID;
        PKCS7.POSSIBLE_CONTENTS[3] = PKCS7.SIGNED_AND_ENVELOPED_DATA_OID;
        PKCS7.POSSIBLE_CONTENTS[4] = PKCS7.DIGESTED_DATA_OID;
        PKCS7.POSSIBLE_CONTENTS[5] = PKCS7.ENCRYPTED_DATA_OID;
    }
    
    public static ASN1Decoder decoder(final InputStream inputStream) {
        final ASN1Decoder asn1Decoder = new ASN1Decoder(inputStream);
        asn1Decoder.configureTypeRedirection(1, new ASN1Decoder.TypeMapper() {
            public int map(final int n, final int n2, final int n3) {
                if (n == 0) {
                    return 16;
                }
                return n;
            }
        });
        asn1Decoder.configureTypeRedirection(3, new ASN1Decoder.TypeMapper() {
            public int map(final int n, final int n2, final int n3) {
                if (n == 0 || n == 1) {
                    return 17;
                }
                return n;
            }
        });
        asn1Decoder.configureTypeRedirection(4, new ASN1Decoder.TypeMapper() {
            public int map(final int n, final int n2, final int n3) {
                if (n == 0) {
                    return 16;
                }
                return n;
            }
        });
        asn1Decoder.configureTypeRedirection(5, new ASN1Decoder.TypeMapper() {
            public int map(final int n, final int n2, final int n3) {
                if (n == 0 && n3 == 4) {
                    return 17;
                }
                if (n == 0) {
                    return 16;
                }
                return n;
            }
        });
        asn1Decoder.configureTypeRedirection(6, X509CertImpl.X509_MAPPER);
        return asn1Decoder;
    }
    
    public static byte[] encodeCertList(final List list) throws ASN1Exception {
        final Object[] array = new Object[list.size()];
        int n = 0;
        final Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            try {
                array[n++] = new ASN1Decoder.Data(((Certificate)iterator.next()).getEncoded());
            }
            catch (final CertificateEncodingException ex) {
                return null;
            }
        }
        final Object[] array2 = { PKCS7.SIGNED_DATA_OID, new Object[] { new Object[] { BigInteger.ONE, new ASN1Decoder.Set2(new Object[0]), PKCS7.DATA_OID, new ASN1Decoder.CertificateSet(array), new ASN1Decoder.Set2(new Object[0]) } } };
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        new ASN1Encoder(byteArrayOutputStream).writeObject(array2);
        return byteArrayOutputStream.toByteArray();
    }
    
    public static byte[] getASN1DEREncoded(final Certificate[] array, final String s, final String s2, final byte[] array2) throws IOException {
        return getASN1DEREncoded(array, s, s2, array2, true, null, null);
    }
    
    public static byte[] getASN1DEREncoded(final Certificate[] array, final String s, final String s2, final byte[] array2, final boolean b, final byte[] array3, final ASN1Decoder.Set2 set2) throws IOException {
        final Object[] array4 = new Object[array.length];
        for (int i = 0; i < array.length; ++i) {
            try {
                array4[i] = new ASN1Decoder.Data(array[i].getEncoded());
            }
            catch (final CertificateEncodingException ex) {
                return null;
            }
        }
        final ASN1Decoder.CertificateSet set3 = new ASN1Decoder.CertificateSet(array4);
        final Object[] array5 = null;
        Object[] array6;
        if (b) {
            array6 = new Object[5];
        }
        else {
            array6 = new Object[4];
        }
        array6[0] = BigInteger.ONE;
        array6[1] = new ASN1Decoder.Set2(new Object[] { new Object[] { algorithmNameToOID(s), null } });
        final Object[] array7 = null;
        Object[] array8;
        if (array3 == null) {
            array8 = new Object[] { PKCS7.DATA_OID };
        }
        else {
            array8 = new Object[] { PKCS7.DATA_OID, new ASN1Decoder.Explicit(array3) };
        }
        array6[2] = array8;
        int n = 3;
        if (b) {
            array6[3] = set3;
            n = 4;
        }
        if (array != null && array.length > 0) {
            array6[n] = new ASN1Decoder.Set2(new Object[] { new ASN1Decoder.Data(SignerInfo.getASN1DEREncoded((X509Certificate)array[0], s, s2, array2, set2)) });
            final Object[] array9 = { PKCS7.SIGNED_DATA_OID, new Object[] { array6 } };
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            new ASN1Encoder(byteArrayOutputStream).writeObject(array9);
            return byteArrayOutputStream.toByteArray();
        }
        return null;
    }
    
    static int[] algorithmNameToOID(final String s) {
        return ASN1OID.stringToIntOID(OIDDatabase.getInstance().getFirstOIDForAlgorithm(s));
    }
    
    public PKCS7(final InputStream inputStream) {
        this.decoder = decoder(inputStream);
        try {
            this.decoder.collectBytes(true);
            this.contents = this.decoder.readContents();
            this.encoded = this.decoder.collectedBytes();
        }
        catch (final ASN1Exception ex) {
            throw new IllegalArgumentException();
        }
        if (!this.contentsIsPKCS7()) {
            throw new IllegalArgumentException();
        }
    }
    
    public PKCS7(final byte[] encoded) throws IllegalArgumentException {
        this.decoder = decoder(new ByteArrayInputStream(encoded));
        try {
            this.contents = this.decoder.readContents();
            this.encoded = encoded;
        }
        catch (final ASN1Exception ex) {
            throw new IllegalArgumentException();
        }
        if (!this.contentsIsPKCS7()) {
            throw new IllegalArgumentException();
        }
    }
    
    public boolean isSignedData() {
        try {
            final ASN1Decoder.Node subnode = this.contents.subnode(0);
            return subnode != null && Arrays.equals(PKCS7.SIGNED_DATA_OID, (int[])subnode.data);
        }
        catch (final ClassCastException ex) {
            return false;
        }
    }
    
    public SignedData signedData() {
        try {
            if (!this.isSignedData()) {
                return null;
            }
            return new SignedData((ASN1Decoder.Node)this.contents.subnode(new int[] { 1, 0 }), this.encoded);
        }
        catch (final ArrayIndexOutOfBoundsException ex) {
            return null;
        }
        catch (final ClassCastException ex2) {
            return null;
        }
    }
    
    public ASN1Decoder.Node contents() {
        return this.contents;
    }
    
    boolean contentsIsPKCS7() {
        final int[] array = null;
        int[] array2;
        try {
            final ASN1Decoder.Node subnode = this.contents.subnode(0);
            if (subnode == null) {
                return false;
            }
            array2 = (int[])subnode.data;
        }
        catch (final ClassCastException ex) {
            return false;
        }
        for (int i = 0; i < PKCS7.POSSIBLE_CONTENTS.length; ++i) {
            if (Arrays.equals(PKCS7.POSSIBLE_CONTENTS[i], array2)) {
                return true;
            }
        }
        return false;
    }
    
    public static ASN1Decoder.Set2 getSignedAttributes(final byte[] array, final String s) {
        byte[] array2 = null;
        if (s.equals("SHA")) {
            array2 = new byte[20];
            CL3.sha(null, array, 0, array.length, array2, 0);
        }
        else if (s.equals("MD5")) {
            array2 = new byte[16];
            CL3.md5(null, array, 0, array.length, array2, 0);
        }
        final Object[] array3 = new Object[2];
        final Object[] array4 = { PKCS7.DATA_OID };
        array3[0] = ASN1OID.stringToIntOID("1.2.840.113549.1.9.3");
        array3[1] = new ASN1Decoder.Set2(array4);
        final Object[] array5 = new Object[2];
        final Object[] array6 = { array2 };
        array5[0] = ASN1OID.stringToIntOID("1.2.840.113549.1.9.4");
        array5[1] = new ASN1Decoder.Set2(array6);
        final Object[] array7 = new Object[2];
        final Object[] array8 = { new ASN1Decoder.UTCTime(new Date()) };
        array7[0] = ASN1OID.stringToIntOID("1.2.840.113549.1.9.5");
        array7[1] = new ASN1Decoder.Set2(array8);
        return new ASN1Decoder.Set2(new Object[] { array3, array5, array7 });
    }
    
    public static byte[] encodeSignedAttributesForDigest(final ASN1Decoder.Set2 set2) {
        return ASN1Encoder.getEncoding(set2);
    }
    
    public static class SignedData
    {
        private ASN1Decoder.Node contents;
        private byte[] encoded;
        
        SignedData(final ASN1Decoder.Node contents, final byte[] encoded) {
            this.contents = contents;
            this.encoded = encoded;
        }
        
        public SignerInfo[] signerInfos() {
            try {
                final ASN1Decoder.Node[] array = (ASN1Decoder.Node[])this.contents.data;
                final ASN1Decoder.Node[] array2 = (ASN1Decoder.Node[])array[array.length - 1].data;
                final SignerInfo[] array3 = new SignerInfo[array2.length];
                for (int i = 0; i < array2.length; ++i) {
                    array3[i] = new SignerInfo(array2[i]);
                }
                return array3;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return null;
            }
            catch (final ClassCastException ex2) {
                return null;
            }
        }
        
        public Vector certificates() throws CertificateException {
            final Vector vector = new Vector();
            try {
                final ASN1Decoder.Node node = ((ASN1Decoder.Node[])this.contents.data)[3];
                if (node.originalType != 0) {
                    return vector;
                }
                final ASN1Decoder.Node[] array = (ASN1Decoder.Node[])node.data;
                for (int i = 0; i < array.length; ++i) {
                    vector.add(com.ibm.oti.security.provider.X509Certificate.certificateFromASN1Object(array[i], this.encoded));
                }
                return vector;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return vector;
            }
            catch (final ClassCastException ex2) {
                return vector;
            }
        }
        
        public Vector CRLs() throws CRLException {
            final Vector vector = new Vector();
            try {
                ASN1Decoder.Node node = ((ASN1Decoder.Node[])this.contents.data)[3];
                if (node.originalType != 1) {
                    node = ((ASN1Decoder.Node[])this.contents.data)[4];
                    if (node.originalType != 1) {
                        return vector;
                    }
                }
                final ASN1Decoder.Node[] array = (ASN1Decoder.Node[])node.data;
                for (int i = 0; i < array.length; ++i) {
                    vector.add(X509CRL.CRLFromASN1Object(array[i], this.encoded));
                }
                return vector;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return vector;
            }
            catch (final ClassCastException ex2) {
                return vector;
            }
        }
    }
    
    public static class SignerInfo
    {
        private ASN1Decoder.Node contents;
        private Principal issuer;
        private BigInteger serialNumber;
        private static final int[] ATTRIBUTE_MESSAGE_DIGEST;
        private ASN1Decoder.Set2 signedAttributes;
        private String digestAlgorithmName;
        private String encryptionAlgorithmName;
        private byte[] encryptedDigest;
        
        static {
            ATTRIBUTE_MESSAGE_DIGEST = new int[] { 1, 2, 840, 113549, 1, 9, 4 };
        }
        
        SignerInfo(final ASN1Decoder.Node contents) {
            this.issuer = null;
            this.serialNumber = null;
            this.signedAttributes = null;
            this.contents = contents;
        }
        
        public byte[] encryptedDigest() {
            try {
                ASN1Decoder.Node[] array;
                int n;
                for (array = (ASN1Decoder.Node[])this.contents.data, n = 0; array[n].type != 4; ++n) {}
                return (byte[])array[n].data;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return null;
            }
            catch (final ClassCastException ex2) {
                return null;
            }
        }
        
        public String digestEncryptionAlgorithm() {
            final int[] digestEncryptionAlgorithmOID = this.digestEncryptionAlgorithmOID();
            if (digestEncryptionAlgorithmOID == null) {
                return null;
            }
            return com.ibm.oti.security.provider.X509Certificate.getAlias("Alg.Alias.KeyFactory.", ASN1OID.OIDToString(digestEncryptionAlgorithmOID), null);
        }
        
        public String digestAlgorithm() {
            final int[] digestAlgorithmOID = this.digestAlgorithmOID();
            if (digestAlgorithmOID == null) {
                return null;
            }
            return com.ibm.oti.security.provider.X509Certificate.getAlias("Alg.Alias.MessageDigest.", ASN1OID.OIDToString(digestAlgorithmOID), null);
        }
        
        public int[] digestEncryptionAlgorithmOID() {
            try {
                ASN1Decoder.Node[] array;
                int n;
                for (array = (ASN1Decoder.Node[])this.contents.data, n = 0; array[n].type != 4; ++n) {}
                --n;
                return (int[])((ASN1Decoder.Node[])array[n].data)[0].data;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return null;
            }
            catch (final ClassCastException ex2) {
                return null;
            }
        }
        
        public int[] digestAlgorithmOID() {
            try {
                return (int[])((ASN1Decoder.Node[])((ASN1Decoder.Node[])this.contents.data)[2].data)[0].data;
            }
            catch (final ArrayIndexOutOfBoundsException ex) {
                return null;
            }
            catch (final ClassCastException ex2) {
                return null;
            }
        }
        
        public String signatureName() {
            final String digestAlgorithm = this.digestAlgorithm();
            final String digestEncryptionAlgorithm = this.digestEncryptionAlgorithm();
            if (digestAlgorithm == null || digestEncryptionAlgorithm == null) {
                return null;
            }
            return String.valueOf(digestAlgorithm) + "with" + digestEncryptionAlgorithm;
        }
        
        public ASN1Decoder.Node[] authenticatedAttributes() {
            final ASN1Decoder.Node subnodeWithOriginalType = this.contents.subnodeWithOriginalType(0);
            if (subnodeWithOriginalType == null || subnodeWithOriginalType.data == null) {
                return new ASN1Decoder.Node[0];
            }
            return (ASN1Decoder.Node[])subnodeWithOriginalType.data;
        }
        
        public byte[] contentMessageDigest() {
            final ASN1Decoder.Node[] authenticatedAttributes = this.authenticatedAttributes();
            for (int i = 0; i < authenticatedAttributes.length; ++i) {
                if (Arrays.equals((int[])authenticatedAttributes[i].subnode(0).data, SignerInfo.ATTRIBUTE_MESSAGE_DIGEST)) {
                    return (byte[])authenticatedAttributes[i].subnode(1).subnode(0).data;
                }
            }
            return null;
        }
        
        public Principal getIssuer() {
            if (this.issuer == null) {
                this.issuer = new X500Principal(this.contents.subnode(1).subnode(0));
            }
            return this.issuer;
        }
        
        public BigInteger getSerialNumber() {
            if (this.serialNumber == null) {
                this.serialNumber = (BigInteger)this.contents.subnode(1).subnode(1).data;
            }
            return this.serialNumber;
        }
        
        private SignerInfo(final X509Certificate x509Certificate, final String digestAlgorithmName, final String encryptionAlgorithmName, final byte[] encryptedDigest, final ASN1Decoder.Set2 signedAttributes) {
            this.issuer = null;
            this.serialNumber = null;
            this.signedAttributes = null;
            this.digestAlgorithmName = digestAlgorithmName;
            this.encryptionAlgorithmName = encryptionAlgorithmName;
            this.encryptedDigest = encryptedDigest;
            this.signedAttributes = signedAttributes;
            this.issuer = x509Certificate.getIssuerDN();
            this.serialNumber = x509Certificate.getSerialNumber();
        }
        
        private byte[] getEncoded() throws IOException {
            int n = 0;
            Object[] array;
            if (this.signedAttributes == null) {
                array = new Object[5];
            }
            else {
                array = new Object[6];
                n = 1;
            }
            array[0] = BigInteger.ONE;
            final Object[] array2 = new Object[2];
            if (!(this.issuer instanceof X500Principal)) {
                array2[0] = new ASN1Decoder.Data(new X500Principal(this.issuer.getName()).getEncoded());
            }
            else {
                array2[0] = new ASN1Decoder.Data(((X500Principal)this.issuer).getEncoded());
            }
            array2[1] = this.serialNumber;
            array[1] = array2;
            array[2] = new Object[] { PKCS7.algorithmNameToOID(this.digestAlgorithmName), null };
            if (this.signedAttributes != null) {
                array[3] = new ASN1Decoder.ImplicitSet(this.signedAttributes, 0);
            }
            array[3 + n] = new Object[] { PKCS7.algorithmNameToOID(this.encryptionAlgorithmName), null };
            array[4 + n] = this.encryptedDigest;
            return ASN1Encoder.getEncoding(array);
        }
        
        public static byte[] getASN1DEREncoded(final X509Certificate x509Certificate, final String s, final String s2, final byte[] array, final ASN1Decoder.Set2 set2) throws IOException {
            return new SignerInfo(x509Certificate, s, s2, array, set2).getEncoded();
        }
    }
}
