/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.security.provider;

import com.ibm.oti.util.ASN1Decoder;
import com.ibm.oti.util.ASN1Encoder;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.math.BigInteger;
import java.security.AlgorithmParametersSpi;
import java.security.spec.AlgorithmParameterSpec;
import java.security.spec.DSAParameterSpec;
import java.security.spec.InvalidParameterSpecException;

public class AlgorithmParametersDSA
extends AlgorithmParametersSpi {
    private static final String MSG_NOT_INITIALIZED = "Not Initialized";
    private static final String MSG_UNSUPPORTED_FORMAT = "Format not supported";
    private static final String SUPPORTED_FORMAT = "ASN.1";
    private boolean initialized = false;
    private DSAParameterSpec paramSpec;

    protected byte[] engineGetEncoded() throws IOException {
        if (!this.initialized) {
            throw new IOException(MSG_NOT_INITIALIZED);
        }
        BigInteger[] bigIntegerArray = new BigInteger[]{this.paramSpec.getP(), this.paramSpec.getQ(), this.paramSpec.getG()};
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        ASN1Encoder aSN1Encoder = new ASN1Encoder(byteArrayOutputStream);
        try {
            aSN1Encoder.writeIntegers(bigIntegerArray);
        }
        catch (IOException iOException) {
            throw new Error(iOException.toString());
        }
        return byteArrayOutputStream.toByteArray();
    }

    protected byte[] engineGetEncoded(String string) throws IOException {
        if (!this.initialized) {
            throw new IOException(MSG_NOT_INITIALIZED);
        }
        if (!string.toUpperCase().equals(SUPPORTED_FORMAT)) {
            throw new IOException(MSG_UNSUPPORTED_FORMAT);
        }
        return this.engineGetEncoded();
    }

    protected AlgorithmParameterSpec engineGetParameterSpec(Class clazz) throws InvalidParameterSpecException {
        if (!this.initialized) {
            throw new InvalidParameterSpecException(MSG_NOT_INITIALIZED);
        }
        if (clazz == null) {
            throw new NullPointerException();
        }
        Class clazz2 = java.security.spec.DSAParameterSpec.class;
        if (clazz != clazz2) {
            throw new InvalidParameterSpecException();
        }
        return this.paramSpec;
    }

    protected void engineInit(AlgorithmParameterSpec algorithmParameterSpec) throws InvalidParameterSpecException {
        try {
            this.paramSpec = (DSAParameterSpec)algorithmParameterSpec;
        }
        catch (ClassCastException classCastException) {
            throw new InvalidParameterSpecException();
        }
        this.initialized = true;
    }

    protected void engineInit(byte[] byArray) throws IOException {
        ByteArrayInputStream byteArrayInputStream = new ByteArrayInputStream(byArray);
        ASN1Decoder aSN1Decoder = new ASN1Decoder(byteArrayInputStream);
        try {
            ASN1Decoder.Node[] nodeArray = (ASN1Decoder.Node[])aSN1Decoder.readContents().data;
            BigInteger bigInteger = (BigInteger)nodeArray[0].data;
            BigInteger bigInteger2 = (BigInteger)nodeArray[1].data;
            BigInteger bigInteger3 = (BigInteger)nodeArray[2].data;
            this.paramSpec = new DSAParameterSpec(bigInteger, bigInteger2, bigInteger3);
            this.initialized = true;
        }
        catch (ClassCastException classCastException) {
            throw new IOException(MSG_UNSUPPORTED_FORMAT);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            throw new IOException(MSG_UNSUPPORTED_FORMAT);
        }
    }

    protected void engineInit(byte[] byArray, String string) throws IOException {
        if (string != null && !string.toUpperCase().equals(SUPPORTED_FORMAT)) {
            throw new IOException(MSG_UNSUPPORTED_FORMAT);
        }
        this.engineInit(byArray);
    }

    protected String engineToString() {
        return this.toString();
    }
}

