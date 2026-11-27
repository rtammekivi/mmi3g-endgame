// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import java.security.AlgorithmParameterGenerator;
import java.security.AlgorithmParameters;
import java.security.NoSuchAlgorithmException;
import java.security.spec.InvalidParameterSpecException;
import java.security.PrivateKey;
import java.security.PublicKey;
import java.security.KeyPair;
import com.ibm.oti.util.SHAOutputStream;
import java.security.InvalidAlgorithmParameterException;
import java.security.spec.DSAParameterSpec;
import java.security.spec.AlgorithmParameterSpec;
import java.security.InvalidParameterException;
import java.math.BigInteger;
import java.security.interfaces.DSAParams;
import java.security.SecureRandom;
import java.security.interfaces.DSAKeyPairGenerator;
import java.security.KeyPairGenerator;

public class KeyPairGeneratorDSA extends KeyPairGenerator implements DSAKeyPairGenerator
{
    protected int keySize;
    protected SecureRandom random;
    protected DSAParams params;
    private static final BigInteger TWO;
    private static final int PRIME_CERTAINTY = 8;
    
    static {
        TWO = BigInteger.valueOf(2L);
    }
    
    public KeyPairGeneratorDSA() {
        super("DSA");
        this.keySize = 512;
    }
    
    public void initialize(final DSAParams params, final SecureRandom random) throws InvalidParameterException {
        if (this.isDSAParamsValid(params)) {
            this.params = params;
            this.random = random;
            return;
        }
        throw new InvalidParameterException("K039c");
    }
    
    public void initialize(final AlgorithmParameterSpec algorithmParameterSpec, final SecureRandom secureRandom) throws InvalidAlgorithmParameterException {
        try {
            if (!(algorithmParameterSpec instanceof DSAParameterSpec)) {
                throw new InvalidAlgorithmParameterException();
            }
            this.initialize((DSAParams)algorithmParameterSpec, secureRandom);
        }
        catch (final InvalidParameterException ex) {
            throw new InvalidAlgorithmParameterException(ex.getMessage());
        }
    }
    
    public void initialize(final int keySize, final boolean b, final SecureRandom random) throws InvalidParameterException {
        if (keySize < 512 || keySize > 1024 || keySize % 64 != 0) {
            this.throwCorrectInvalidParameterException("K0191");
        }
        this.keySize = keySize;
        this.random = random;
        this.params = null;
        if (b) {
            this.doGenerateParameters();
        }
        else {
            switch (this.keySize) {
                case 512: {
                    this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_512, AlgorithmParameterGeneratorDSA.q_512, AlgorithmParameterGeneratorDSA.g_512);
                    return;
                }
                case 768: {
                    this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_768, AlgorithmParameterGeneratorDSA.q_768, AlgorithmParameterGeneratorDSA.g_768);
                    return;
                }
                case 1024: {
                    this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_1024, AlgorithmParameterGeneratorDSA.q_1024, AlgorithmParameterGeneratorDSA.g_1024);
                    return;
                }
                default: {
                    this.throwCorrectInvalidParameterException("K039b");
                    break;
                }
            }
        }
    }
    
    public void initialize(final int n, final SecureRandom secureRandom) throws InvalidParameterException {
        this.initialize(n, false, secureRandom);
    }
    
    protected BigInteger generatePrivateKey() {
        final int keySize = this.keySize;
        final int n = keySize - 1 - 160 * ((keySize - 1) / 160);
        final int n2 = 20;
        final byte[] array = new byte[20];
        this.random.nextBytes(array);
        final byte[] array2 = new byte[n2];
        this.random.nextBytes(array2);
        final byte[] byteArray = new BigInteger(1, array).add(new BigInteger(1, array2)).mod(KeyPairGeneratorDSA.TWO.pow(n)).toByteArray();
        final SHAOutputStream shaOutputStream = new SHAOutputStream();
        shaOutputStream.write(byteArray, 0, byteArray.length);
        return new BigInteger(1, shaOutputStream.getHashAsBytes()).mod(this.params.getQ());
    }
    
    protected BigInteger generatePublicKey(final BigInteger bigInteger) {
        return this.params.getG().modPow(bigInteger, this.params.getP());
    }
    
    public KeyPair generateKeyPair() {
        if (this.params == null) {
            this.generateParameters();
        }
        if (this.random == null) {
            this.random = new SecureRandom();
        }
        final BigInteger generatePrivateKey = this.generatePrivateKey();
        return new KeyPair(new DSAPublicKey(this.params, this.generatePublicKey(generatePrivateKey)), new DSAPrivateKey(this.params, generatePrivateKey));
    }
    
    protected void generateParameters() {
        switch (this.keySize) {
            case 512: {
                this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_512, AlgorithmParameterGeneratorDSA.q_512, AlgorithmParameterGeneratorDSA.g_512);
                return;
            }
            case 768: {
                this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_768, AlgorithmParameterGeneratorDSA.q_768, AlgorithmParameterGeneratorDSA.g_768);
                return;
            }
            case 1024: {
                this.params = new DSAParameterSpec(AlgorithmParameterGeneratorDSA.p_1024, AlgorithmParameterGeneratorDSA.q_1024, AlgorithmParameterGeneratorDSA.g_1024);
                return;
            }
            default: {
                this.doGenerateParameters();
            }
        }
    }
    
    protected void doGenerateParameters() {
        AlgorithmParameterGenerator algorithmParameterGenerator;
        try {
            algorithmParameterGenerator = AlgorithmParameterGenerator.getInstance("DSA");
        }
        catch (NoSuchAlgorithmException noSuchAlgorithmException) {
            throw new Error();
        }
        algorithmParameterGenerator.init(this.keySize, this.random);
        AlgorithmParameters algorithmParameters = algorithmParameterGenerator.generateParameters();
        try {
            this.params = (DSAParameterSpec)algorithmParameters.getParameterSpec(DSAParameterSpec.class);
        }
        catch (InvalidParameterSpecException invalidParameterSpecException) {
            throw new Error();
        }
    }
    
    private boolean isDSAParamsValid(final DSAParams dsaParams) {
        if (dsaParams == null) {
            return false;
        }
        boolean b = false;
        final BigInteger p = dsaParams.getP();
        for (int i = 512; i <= 1024; i += 64) {
            if (p.compareTo(KeyPairGeneratorDSA.TWO.pow(i - 1)) > 0 || p.compareTo(KeyPairGeneratorDSA.TWO.pow(i)) < 0) {
                b = true;
                break;
            }
        }
        if (!b) {
            return false;
        }
        if (!p.isProbablePrime(8)) {
            return false;
        }
        final BigInteger q = dsaParams.getQ();
        return p.subtract(BigInteger.ONE).mod(q).compareTo(BigInteger.ZERO) == 0 && q.compareTo(KeyPairGeneratorDSA.TWO.pow(159)) > 0 && q.compareTo(KeyPairGeneratorDSA.TWO.pow(160)) < 0 && q.isProbablePrime(8);
    }
    
    private void throwCorrectInvalidParameterException(final String s) {
        throw new InvalidParameterException(s);
    }
}
