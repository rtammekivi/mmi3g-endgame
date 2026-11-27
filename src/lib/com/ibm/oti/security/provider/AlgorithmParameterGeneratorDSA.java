// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import com.ibm.oti.util.SHAOutputStream;
import java.security.spec.DSAParameterSpec;
import java.util.Random;
import java.security.InvalidParameterException;
import com.ibm.oti.util.Msg;
import java.security.spec.InvalidParameterSpecException;
import java.security.NoSuchAlgorithmException;
import java.security.InvalidAlgorithmParameterException;
import java.security.spec.AlgorithmParameterSpec;
import java.math.BigInteger;
import java.security.AlgorithmParameters;
import java.security.SecureRandom;
import java.security.AlgorithmParameterGeneratorSpi;

public class AlgorithmParameterGeneratorDSA extends AlgorithmParameterGeneratorSpi
{
    private int size;
    private SecureRandom random;
    private AlgorithmParameters generatedParameters;
    static final BigInteger p_512;
    static final BigInteger q_512;
    static final BigInteger g_512;
    static final BigInteger p_768;
    static final BigInteger q_768;
    static final BigInteger g_768;
    static final BigInteger p_1024;
    static final BigInteger q_1024;
    static final BigInteger g_1024;
    private static final BigInteger TWO;
    private static final int g = 160;
    private static final BigInteger twoRaisedTog;
    private static final int PRIME_CERTAINTY_EXP = 80;
    
    static {
        p_512 = new BigInteger("fca682ce8e12caba26efccf7110e526db078b05edecbcd1eb4a208f3ae1617ae01f35b91a47e6df63413c5e12ed0899bcd132acd50d99151bdc43ee737592e17", 16);
        q_512 = new BigInteger("962eddcc369cba8ebb260ee6b6a126d9346e38c5", 16);
        g_512 = new BigInteger("678471b27a9cf44ee91a49c5147db1a9aaf244f05a434d6486931d2d14271b9e35030b71fd73da179069b32e2935630e1c2062354d0da20a6c416e50be794ca4", 16);
        p_768 = new BigInteger("e9e642599d355f37c97ffd3567120b8e25c9cd43e927b3a9670fbec5d890141922d2c3b3ad2480093799869d1e846aab49fab0ad26d2ce6a22219d470bce7d777d4a21fbe9c270b57f607002f3cef8393694cf45ee3688c11a8c56ab127a3daf", 16);
        q_768 = new BigInteger("9cdbd84c9f1ac2f38d0f80f42ab952e7338bf511", 16);
        g_768 = new BigInteger("30470ad5a005fb14ce2d9dcd87e38bc7d1b1c5facbaecbe95f190aa7a31d23c4dbbcbe06174544401a5b2c020965d8c2bd2171d3668445771f74ba084d2029d83c1c158547f3a9f1a2715be23d51ae4d3e5a1f6a7064f316933a346d3f529252", 16);
        p_1024 = new BigInteger("fd7f53811d75122952df4a9c2eece4e7f611b7523cef4400c31e3f80b6512669455d402251fb593d8d58fabfc5f5ba30f6cb9b556cd7813b801d346ff26660b76b9950a5a49f9fe8047b1022c24fbba9d7feb7c61bf83b57e7c6a8a6150f04fb83f6d3c51ec3023554135a169132f675f3ae2b61d72aeff22203199dd14801c7", 16);
        q_1024 = new BigInteger("9760508f15230bccb292b982a2eb840bf0581cf5", 16);
        g_1024 = new BigInteger("f7e1a085d69b3ddecbbcab5c36b857b97994afbbfa3aea82f9574c0b3d0782675159578ebad4594fe67107108180b449167123e84c281613b7cf09328cc8a6e13c167a8b547c8d28e0a3ae1e2bb3a675916ea37f0bfa213562f1fb627a01243bcca4f1bea8519089a883dfe15ae59f06928b665e807b552564014c3bfecf492a", 16);
        TWO = BigInteger.valueOf(2L);
        twoRaisedTog = AlgorithmParameterGeneratorDSA.TWO.pow(160);
    }
    
    public AlgorithmParameterGeneratorDSA() {
        this.size = 1024;
    }
    
    protected AlgorithmParameters engineGenerateParameters() {
        if (this.generatedParameters == null) {
            this.generateParameters();
        }
        return this.generatedParameters;
    }
    
    protected void engineInit(final AlgorithmParameterSpec algorithmParameterSpec, final SecureRandom random) throws InvalidAlgorithmParameterException {
        this.random = random;
        this.initFromSpec(algorithmParameterSpec);
    }
    
    private void initFromSpec(final AlgorithmParameterSpec algorithmParameterSpec) throws InvalidAlgorithmParameterException {
        AlgorithmParameters instance;
        try {
            instance = AlgorithmParameters.getInstance("DSA");
        }
        catch (final NoSuchAlgorithmException ex) {
            this.generatedParameters = null;
            return;
        }
        try {
            instance.init(algorithmParameterSpec);
        }
        catch (final InvalidParameterSpecException ex2) {
            throw new InvalidAlgorithmParameterException();
        }
        this.generatedParameters = instance;
    }
    
    protected void engineInit(final int size, final SecureRandom random) {
        if (size < 512 || size > 1024 || size % 64 != 0) {
            throw new InvalidParameterException(Msg.getString("K0191"));
        }
        this.size = size;
        this.random = random;
        this.generatedParameters = null;
    }
    
    private BigInteger generate_g(final BigInteger bigInteger, final BigInteger bigInteger2) {
        final BigInteger divide = bigInteger.subtract(BigInteger.ONE).divide(bigInteger2);
        BigInteger mod;
        do {
            BigInteger bigInteger3;
            do {
                bigInteger3 = new BigInteger(bigInteger.bitLength(), this.random);
            } while (bigInteger3.compareTo(bigInteger) >= 0 || bigInteger3.compareTo(BigInteger.ONE) <= 0);
            mod = bigInteger3.multiply(divide).mod(bigInteger);
        } while (mod.compareTo(BigInteger.ONE) == 0);
        return mod;
    }
    
    void setParameters(final BigInteger bigInteger, final BigInteger bigInteger2, final BigInteger bigInteger3) {
        try {
            this.initFromSpec(new DSAParameterSpec(bigInteger, bigInteger2, bigInteger3));
        }
        catch (final InvalidAlgorithmParameterException ex) {
            throw new RuntimeException(ex.toString());
        }
    }
    
    private byte[] xor(final byte[] array, final byte[] array2) {
        final byte[] array3 = new byte[array.length];
        for (int i = 0; i < array3.length; ++i) {
            array3[i] = (byte)(array[i] ^ array2[i]);
        }
        return array3;
    }
    
    protected void generateParameters() {
        final int size = this.size;
        final int n = (size - 1) / 160;
        final int n2 = size - 1 - 160 * n;
        final BigInteger pow = AlgorithmParameterGeneratorDSA.TWO.pow(size - 1);
        final BigInteger pow2 = AlgorithmParameterGeneratorDSA.TWO.pow(n2);
        BigInteger setBit = null;
        BigInteger subtract = null;
    Block_5:
        while (true) {
            BigInteger bigInteger;
            do {
                final byte[] array = new byte[20];
                this.random.nextBytes(array);
                bigInteger = new BigInteger(1, array);
                final SHAOutputStream shaOutputStream = new SHAOutputStream();
                shaOutputStream.write(array, 0, array.length);
                final byte[] hashAsBytes = shaOutputStream.getHashAsBytes();
                final BigInteger mod = bigInteger.add(BigInteger.ONE).mod(AlgorithmParameterGeneratorDSA.twoRaisedTog);
                shaOutputStream.reset();
                final byte[] byteArray = mod.toByteArray();
                shaOutputStream.write(byteArray, 0, byteArray.length);
                setBit = new BigInteger(1, this.xor(hashAsBytes, shaOutputStream.getHashAsBytes())).setBit(0).setBit(159);
            } while (!setBit.isProbablePrime(80));
            int i = 0;
            BigInteger bigInteger2 = AlgorithmParameterGeneratorDSA.TWO;
            do {
                final BigInteger[] array2 = new BigInteger[n + 1];
                final BigInteger add = bigInteger.add(bigInteger2);
                for (int j = 0; j <= n; ++j) {
                    array2[j] = add.add(BigInteger.valueOf(j)).mod(AlgorithmParameterGeneratorDSA.twoRaisedTog);
                }
                BigInteger add2 = array2[0];
                for (int k = 1; k < n; ++k) {
                    add2 = add2.add(array2[k].shiftLeft(160 * k));
                }
                final BigInteger add3 = add2.add(array2[n].mod(pow2).shiftLeft(160 * n)).add(pow);
                subtract = add3.subtract(add3.mod(AlgorithmParameterGeneratorDSA.TWO.multiply(setBit)).subtract(BigInteger.ONE));
                if (subtract.compareTo(pow) >= 0 && subtract.isProbablePrime(80)) {
                    break Block_5;
                }
                ++i;
                bigInteger2 = bigInteger2.add(bigInteger2).add(BigInteger.valueOf(n)).add(BigInteger.ONE);
            } while (i != 4096);
        }
        this.setParameters(subtract, setBit, this.generate_g(subtract, setBit));
    }
}
