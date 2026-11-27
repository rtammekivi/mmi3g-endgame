/*
 * Decompiled with CFR 0.152.
 */
package de.audi.crypto;

import de.audi.crypto.BlockCipher;
import de.audi.crypto.CipherParameters;

public class CBCBlockCipher
implements BlockCipher {
    private byte[] IV;
    private byte[] cbcV;
    private byte[] cbcNextV;
    private int blockSize;
    private BlockCipher cipher = null;
    private boolean encrypting;

    public CBCBlockCipher(BlockCipher blockCipher) {
        this.cipher = blockCipher;
        this.blockSize = blockCipher.getBlockSize();
        this.IV = new byte[this.blockSize];
        this.cbcV = new byte[this.blockSize];
        this.cbcNextV = new byte[this.blockSize];
    }

    public BlockCipher getUnderlyingCipher() {
        return this.cipher;
    }

    public void init(boolean bl, CipherParameters cipherParameters) throws IllegalArgumentException {
        this.encrypting = bl;
        this.reset();
        this.cipher.init(bl, cipherParameters);
    }

    public String getAlgorithmName() {
        return this.cipher.getAlgorithmName() + "/CBC";
    }

    public int getBlockSize() {
        return this.cipher.getBlockSize();
    }

    public int processBlock(byte[] byArray, int n, byte[] byArray2, int n2) throws IllegalStateException {
        return this.encrypting ? this.encryptBlock(byArray, n, byArray2, n2) : this.decryptBlock(byArray, n, byArray2, n2);
    }

    public void reset() {
        System.arraycopy((Object)this.IV, 0, (Object)this.cbcV, 0, this.IV.length);
        this.cipher.reset();
    }

    private int encryptBlock(final byte[] array, final int n, final byte[] array2, final int n2) throws IllegalStateException {
        if (n + this.blockSize > array.length) {
            throw new RuntimeException("input buffer too short");
        }
        for (int i = 0; i < this.blockSize; ++i) {
            this.cbcV[i] ^= array[n + i];
        }
        final int processBlock = this.cipher.processBlock(this.cbcV, 0, array2, n2);
        System.arraycopy(array2, n2, this.cbcV, 0, this.cbcV.length);
        return processBlock;
    }

    private int decryptBlock(byte[] byArray, int n, byte[] byArray2, int n2) throws IllegalStateException {
        if (n + this.blockSize > byArray.length) {
            throw new RuntimeException("input buffer too short");
        }
        System.arraycopy((Object)byArray, n, (Object)this.cbcNextV, 0, this.blockSize);
        int n3 = this.cipher.processBlock(byArray, n, byArray2, n2);
        for (int i = 0; i < this.blockSize; ++i) {
            byArray2[n2 + i] ^= this.cbcV[i];
        }
        byte[] byArray3 = this.cbcV;
        this.cbcV = this.cbcNextV;
        this.cbcNextV = byArray3;
        return n3;
    }
}

