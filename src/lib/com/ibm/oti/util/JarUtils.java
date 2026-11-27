// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.util;

import java.security.GeneralSecurityException;
import java.io.IOException;
import java.util.Iterator;
import java.util.Collection;
import java.math.BigInteger;
import java.security.Principal;
import java.util.Vector;
import com.ibm.oti.security.provider.X509CertificateChain;
import java.util.Arrays;
import java.security.MessageDigest;
import java.security.SignatureException;
import java.security.InvalidKeyException;
import java.security.NoSuchAlgorithmException;
import java.security.Signature;
import java.security.cert.CertificateException;
import java.security.cert.X509Certificate;
import java.io.ByteArrayInputStream;
import java.security.cert.CertificateFactory;
import com.ibm.oti.security.provider.PKCS7;
import java.security.cert.Certificate;
import java.io.InputStream;

public class JarUtils
{
    private JarUtils() {
    }
    
    public static Certificate[] verifySignature(final InputStream inputStream, final InputStream inputStream2) throws IOException, GeneralSecurityException {
        final Certificate[] array = null;
        final byte[] array2 = new byte[inputStream.available()];
        inputStream.read(array2, 0, array2.length);
        final byte[] array3 = new byte[inputStream2.available()];
        inputStream2.read(array3, 0, array3.length);
        inputStream.close();
        inputStream2.close();
        PKCS7 pkcs7;
        try {
            pkcs7 = new PKCS7(array3);
        }
        catch (final IllegalArgumentException ex) {
            return array;
        }
        final PKCS7.SignerInfo signerInfo = pkcs7.signedData().signerInfos()[0];
        final Principal issuer = signerInfo.getIssuer();
        final BigInteger serialNumber = signerInfo.getSerialNumber();
        X509Certificate x509Certificate = null;
        Collection generateCertificates;
        try {
            generateCertificates = CertificateFactory.getInstance("X.509").generateCertificates(new ByteArrayInputStream(array3));
            final Iterator iterator = generateCertificates.iterator();
            while (x509Certificate == null && iterator.hasNext()) {
                final X509Certificate x509Certificate2 = (X509Certificate)iterator.next();
                if (x509Certificate2.getIssuerDN().equals(issuer) && x509Certificate2.getSerialNumber().equals(serialNumber)) {
                    x509Certificate = x509Certificate2;
                    break;
                }
            }
            if (x509Certificate == null) {
                return array;
            }
        }
        catch (final CertificateException ex2) {
            return array;
        }
        Signature signature = null;
        final String signatureName = signerInfo.signatureName();
        try {
            if (signatureName != null) {
                signature = Signature.getInstance(signatureName);
            }
        }
        catch (final NoSuchAlgorithmException ex3) {}
        if (signature == null) {
            try {
                final String digestEncryptionAlgorithm = signerInfo.digestEncryptionAlgorithm();
                if (digestEncryptionAlgorithm == null) {
                    return array;
                }
                signature = Signature.getInstance(digestEncryptionAlgorithm);
            }
            catch (final NoSuchAlgorithmException ex4) {
                return array;
            }
        }
        try {
            signature.initVerify(x509Certificate.getPublicKey());
        }
        catch (final InvalidKeyException ex5) {
            return array;
        }
        final ASN1Decoder.Node[] authenticatedAttributes = signerInfo.authenticatedAttributes();
        Label_0355: {
            if (authenticatedAttributes.length > 0) {
                final ASN1Decoder.Node node = new ASN1Decoder.Node();
                node.type = 17;
                node.data = authenticatedAttributes;
                try {
                    signature.update(ASN1Encoder.encodeNode(node));
                    break Label_0355;
                }
                catch (final SignatureException ex6) {
                    return array;
                }
            }
            try {
                signature.update(array2);
            }
            catch (final SignatureException ex7) {
                return array;
            }
        }
        final byte[] contentMessageDigest = signerInfo.contentMessageDigest();
        if (contentMessageDigest != null) {
            try {
                if (!Arrays.equals(contentMessageDigest, MessageDigest.getInstance(signerInfo.digestAlgorithm()).digest(array2))) {
                    throw new SignatureException();
                }
            }
            catch (final NoSuchAlgorithmException ex8) {
                return array;
            }
        }
        if (!signature.verify(signerInfo.encryptedDigest())) {
            throw new SignatureException();
        }
        if (x509Certificate.hasUnsupportedCriticalExtension()) {
            return array;
        }
        final X509CertificateChain x509CertificateChain = new X509CertificateChain(x509Certificate, generateCertificates);
        final Vector vector = new Vector();
        final Iterator iterator2 = x509CertificateChain.iterator();
        while (iterator2.hasNext()) {
            vector.add(iterator2.next());
        }
        return (Certificate[])vector.toArray(new Certificate[0]);
    }
    
    public static byte[] getSignatureBlockBytes(final byte[] array, final Certificate[] array2, final String s, final String s2) throws IOException {
        return PKCS7.getASN1DEREncoded(array2, s, s2, array);
    }
}
