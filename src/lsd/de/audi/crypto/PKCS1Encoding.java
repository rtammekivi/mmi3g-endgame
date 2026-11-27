/*
 * Decompiled with CFR 0.152.
 */
package de.audi.crypto;

import de.audi.crypto.RSAEngine;
import de.audi.crypto.RSAKeyParameters;
import java.security.SecureRandom;

public class PKCS1Encoding {
    private static final int HEADER_LENGTH = 10;
    private SecureRandom random;
    private RSAEngine engine;
    private boolean forEncryption;
    private boolean forPrivateKey;
    private boolean useStrictLength;

    public PKCS1Encoding(RSAEngine rSAEngine) {
        this.engine = rSAEngine;
        this.useStrictLength = this.useStrict();
    }

    private boolean useStrict() {
        return true;
    }

    public RSAEngine getUnderlyingCipher() {
        return this.engine;
    }

    public void init(boolean bl, RSAKeyParameters rSAKeyParameters) {
        this.random = new SecureRandom();
        this.engine.init(bl, rSAKeyParameters);
        this.forPrivateKey = rSAKeyParameters.isPrivate();
        this.forEncryption = bl;
    }

    public int getInputBlockSize() {
        int n = this.engine.getInputBlockSize();
        if (this.forEncryption) {
            return n - 10;
        }
        return n;
    }

    public int getOutputBlockSize() {
        int n = this.engine.getOutputBlockSize();
        if (this.forEncryption) {
            return n;
        }
        return n - 10;
    }

    public byte[] processBlock(byte[] byArray, int n, int n2) {
        if (this.forEncryption) {
            return this.encodeBlock(byArray, n, n2);
        }
        return this.decodeBlock(byArray, n, n2);
    }

    private byte[] encodeBlock(byte[] byArray, int n, int n2) {
        byte[] byArray2 = new byte[this.engine.getInputBlockSize()];
        int i;
        if (this.forPrivateKey) {
            byArray2[0] = 1;
            for (i = 1; i != byArray2.length - n2 - 1; ++i) {
                byArray2[i] = -1;
            }
        } else {
            this.random.nextBytes(byArray2);
            byArray2[0] = 2;
            for (i = 1; i != byArray2.length - n2 - 1; ++i) {
                while (byArray2[i] == 0) {
                    byArray2[i] = (byte)this.random.nextInt();
                }
            }
        }
        byArray2[byArray2.length - n2 - 1] = 0;
        System.arraycopy((Object)byArray, n, (Object)byArray2, byArray2.length - n2, n2);
        return this.engine.processBlock(byArray2, 0, byArray2.length);
    }

    private byte[] decodeBlock(final byte[] array, final int n, final int n2) {
        final byte[] processBlock = this.engine.processBlock(array, n, n2);
        if (processBlock.length < this.getOutputBlockSize()) {
            throw new RuntimeException("block truncated");
        }
        final byte b = processBlock[0];
        if (b != 1 && b != 2) {
            throw new RuntimeException("unknown block type");
        }
        if (this.useStrictLength && processBlock.length != this.engine.getOutputBlockSize()) {
            throw new RuntimeException("block incorrect size");
        }
        int i;
        for (i = 1; i != processBlock.length; ++i) {
            final byte b2 = processBlock[i];
            if (b2 == 0) {
                break;
            }
            if (b == 1 && b2 != -1) {
                throw new RuntimeException("block padding incorrect");
            }
        }
        if (++i >= processBlock.length || i < 10) {
            throw new RuntimeException("no data in block");
        }
        final byte[] array2 = new byte[processBlock.length - i];
        System.arraycopy(processBlock, i, array2, 0, array2.length);
        return array2;
    }
}

