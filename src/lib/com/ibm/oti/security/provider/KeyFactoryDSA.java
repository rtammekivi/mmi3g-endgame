// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import java.security.InvalidKeyException;
import java.security.Key;
import java.security.spec.X509EncodedKeySpec;
import java.security.spec.DSAPublicKeySpec;
import java.security.PublicKey;
import java.math.BigInteger;
import com.ibm.oti.util.ASN1Exception;
import java.security.spec.InvalidKeySpecException;
import java.security.spec.PKCS8EncodedKeySpec;
import java.security.interfaces.DSAParams;
import java.security.spec.DSAParameterSpec;
import java.security.spec.DSAPrivateKeySpec;
import java.security.PrivateKey;
import java.security.spec.KeySpec;
import java.security.KeyFactorySpi;

public class KeyFactoryDSA extends KeyFactorySpi
{
    protected PrivateKey engineGeneratePrivate(final KeySpec keySpec) throws InvalidKeySpecException {
        if (keySpec instanceof DSAPrivateKeySpec) {
            final DSAPrivateKeySpec dsaPrivateKeySpec = (DSAPrivateKeySpec)keySpec;
            return new DSAPrivateKey(new DSAParameterSpec(dsaPrivateKeySpec.getP(), dsaPrivateKeySpec.getQ(), dsaPrivateKeySpec.getG()), dsaPrivateKeySpec.getX());
        }
        if (keySpec instanceof PKCS8EncodedKeySpec) {
            final byte[] encoded = ((PKCS8EncodedKeySpec)keySpec).getEncoded();
            try {
                final BigInteger[] decodePKCS8 = DSAPrivateKey.decodePKCS8(encoded);
                return new DSAPrivateKey(new DSAParameterSpec(decodePKCS8[0], decodePKCS8[1], decodePKCS8[2]), decodePKCS8[3]);
            }
            catch (final ASN1Exception ex) {
                throw new InvalidKeySpecException();
            }
        }
        throw new InvalidKeySpecException();
    }
    
    protected PublicKey engineGeneratePublic(final KeySpec keySpec) throws InvalidKeySpecException {
        if (keySpec instanceof DSAPublicKeySpec) {
            final DSAPublicKeySpec dsaPublicKeySpec = (DSAPublicKeySpec)keySpec;
            return new DSAPublicKey(new DSAParameterSpec(dsaPublicKeySpec.getP(), dsaPublicKeySpec.getQ(), dsaPublicKeySpec.getG()), dsaPublicKeySpec.getY());
        }
        if (keySpec instanceof X509EncodedKeySpec) {
            final byte[] encoded = ((X509EncodedKeySpec)keySpec).getEncoded();
            try {
                final Object[] decodeX509 = DSAPublicKey.decodeX509(encoded);
                return new DSAPublicKey((DSAParams)decodeX509[0], (BigInteger)decodeX509[1]);
            }
            catch (final ASN1Exception ex) {
                throw new InvalidKeySpecException();
            }
        }
        throw new InvalidKeySpecException();
    }
    
    protected KeySpec engineGetKeySpec(final Key key, final Class clazz) throws InvalidKeySpecException {
        boolean b = false;
        if (clazz == DSAPrivateKeySpec.class || clazz == PKCS8EncodedKeySpec.class) {
            b = true;
        }
        else if (clazz != DSAPublicKeySpec.class && clazz != X509EncodedKeySpec.class) {
            throw new InvalidKeySpecException();
        }
        final String format = key.getFormat();
        boolean b2;
        if ("PKCS#8".equals(format)) {
            b2 = true;
        }
        else if ("X.509".equals(format)) {
            b2 = false;
        }
        else {
            throw new InvalidKeySpecException();
        }
        if (b != b2) {
            throw new InvalidKeySpecException();
        }
        final byte[] encoded = key.getEncoded();
        try {
            if (b) {
                if (clazz == PKCS8EncodedKeySpec.class) {
                    return new PKCS8EncodedKeySpec(encoded);
                }
                final BigInteger[] decodePKCS8 = DSAPrivateKey.decodePKCS8(encoded);
                return new DSAPrivateKeySpec(decodePKCS8[3], decodePKCS8[0], decodePKCS8[1], decodePKCS8[2]);
            }
            if (clazz == X509EncodedKeySpec.class) {
                return new X509EncodedKeySpec(encoded);
            }
            final Object[] decodeX509 = DSAPublicKey.decodeX509(encoded);
            final DSAParameterSpec dsaParameterSpec = (DSAParameterSpec)decodeX509[0];
            return new DSAPublicKeySpec((BigInteger)decodeX509[1], dsaParameterSpec.getP(), dsaParameterSpec.getQ(), dsaParameterSpec.getG());
        }
        catch (final ASN1Exception ex) {
            throw new InvalidKeySpecException();
        }
    }
    
    protected Key engineTranslateKey(final Key key) throws InvalidKeyException {
        final String format = key.getFormat();
        boolean b;
        if ("PKCS#8".equals(format)) {
            b = true;
        }
        else {
            if (!"X.509".equals(format)) {
                throw new InvalidKeyException();
            }
            b = false;
        }
        final byte[] encoded = key.getEncoded();
        try {
            if (b) {
                final BigInteger[] decodePKCS8 = DSAPrivateKey.decodePKCS8(encoded);
                return new DSAPrivateKey(new DSAParameterSpec(decodePKCS8[0], decodePKCS8[1], decodePKCS8[2]), decodePKCS8[3]);
            }
            final Object[] decodeX509 = DSAPublicKey.decodeX509(encoded);
            return new DSAPublicKey((DSAParams)decodeX509[0], (BigInteger)decodeX509[1]);
        }
        catch (final ASN1Exception ex) {
            throw new InvalidKeyException();
        }
    }
}
