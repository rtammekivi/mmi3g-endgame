// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.security.provider;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.security.spec.DSAParameterSpec;
import java.util.Arrays;
import java.io.InputStream;
import java.io.ByteArrayInputStream;
import com.ibm.oti.util.ASN1Exception;
import com.ibm.oti.util.ASN1Decoder;
import java.io.OutputStream;
import com.ibm.oti.util.ASN1Encoder;
import java.io.ByteArrayOutputStream;
import java.math.BigInteger;
import java.security.interfaces.DSAParams;

public class DSAPublicKey implements java.security.interfaces.DSAPublicKey
{
    static final String ENCODING_FORMAT = "X.509";
    private DSAParams parametersDSA;
    private BigInteger y;
    private byte[] encoded;
    static final int[] OID;
    static final int[] OIDalt;
    
    static {
        OID = new int[] { 1, 2, 840, 10040, 4, 1 };
        OIDalt = new int[] { 1, 3, 14, 3, 2, 12 };
    }
    
    public BigInteger getY() {
        return this.y;
    }
    
    public DSAParams getParams() {
        return this.parametersDSA;
    }
    
    public String getAlgorithm() {
        return "DSA";
    }
    
    byte[] keyToX509Encoding() throws ASN1Exception {
        final Object[] array = new Object[2];
        final Object[] array2 = new Object[2];
        array[0] = array2;
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        new ASN1Encoder(byteArrayOutputStream).writeObject(this.getY());
        array[1] = new ASN1Decoder.BitString(0, byteArrayOutputStream.toByteArray());
        array2[0] = DSAPublicKey.OID;
        if (this.parametersDSA != null) {
            array2[1] = new Object[] { this.parametersDSA.getP(), this.parametersDSA.getQ(), this.parametersDSA.getG() };
        }
        final ByteArrayOutputStream byteArrayOutputStream2 = new ByteArrayOutputStream();
        new ASN1Encoder(byteArrayOutputStream2).writeObject(array);
        return byteArrayOutputStream2.toByteArray();
    }
    
    public ASN1Decoder.Node toASN1Node() {
        final ASN1Decoder.Node node = new ASN1Decoder.Node();
        node.type = 16;
        final ASN1Decoder.Node[] data = new ASN1Decoder.Node[2];
        node.data = data;
        ASN1Decoder.Node[] array = null;
        if (this.parametersDSA != null) {
            final ASN1Decoder.Node node2 = new ASN1Decoder.Node();
            node2.type = 16;
            array = new ASN1Decoder.Node[3];
            node2.data = array;
            array[0] = new ASN1Decoder.Node();
            array[0].type = 2;
            array[0].data = this.parametersDSA.getP();
            array[1] = new ASN1Decoder.Node();
            array[1].type = 2;
            array[1].data = this.parametersDSA.getQ();
            array[2] = new ASN1Decoder.Node();
            array[2].type = 2;
            array[2].data = this.parametersDSA.getG();
        }
        data[0] = new ASN1Decoder.Node();
        data[0].type = 16;
        final ASN1Decoder.Node node3 = data[0];
        final ASN1Decoder.Node[] data2 = new ASN1Decoder.Node[2];
        node3.data = data2;
        data2[0] = new ASN1Decoder.Node();
        data2[0].type = 6;
        data2[0].data = DSAPublicKey.OID;
        data2[1] = new ASN1Decoder.Node();
        if (array != null) {
            data2[1].type = 16;
            data2[1].data = array;
        }
        else {
            data2[1].type = 5;
        }
        final ASN1Decoder.Node node4 = new ASN1Decoder.Node();
        node4.type = 2;
        node4.data = this.y;
        data[1] = new ASN1Decoder.Node();
        data[1].type = 3;
        data[1].data = new ASN1Decoder.BitString(0, ASN1Encoder.encodeNode(node4));
        return node;
    }
    
    static Object[] decodeX509(final byte[] array) throws ASN1Exception {
        final ASN1Decoder asn1Decoder = new ASN1Decoder(new ByteArrayInputStream(array));
        final Object[] array2 = new Object[2];
        try {
            final ASN1Decoder.Node[] array3 = (ASN1Decoder.Node[])asn1Decoder.readContents().data;
            final ASN1Decoder.Node[] array4 = (ASN1Decoder.Node[])array3[0].data;
            if (!Arrays.equals(DSAPublicKey.OID, (int[])array4[0].data) && !Arrays.equals(DSAPublicKey.OIDalt, (int[])array4[0].data)) {
                throw new ASN1Exception();
            }
            array2[1] = new ASN1Decoder(new ByteArrayInputStream(((ASN1Decoder.BitString)array3[1].data).data)).readContents().data;
            final ASN1Decoder.Node[] array5 = (ASN1Decoder.Node[])array4[1].data;
            if (array5 != null) {
                array2[0] = new DSAParameterSpec((BigInteger)array5[0].data, (BigInteger)array5[1].data, (BigInteger)array5[2].data);
            }
            return array2;
        }
        catch (final ClassCastException ex) {
            throw new ASN1Exception();
        }
        catch (final ArrayIndexOutOfBoundsException ex2) {
            throw new ASN1Exception();
        }
    }
    
    public byte[] getEncoded() {
        if (this.encoded == null) {
            try {
                this.encoded = this.keyToX509Encoding();
            }
            catch (final ASN1Exception ex) {}
        }
        return this.encoded;
    }
    
    public String getFormat() {
        return "X.509";
    }
    
    public DSAPublicKey(final DSAParams parametersDSA, final BigInteger y) {
        this.parametersDSA = parametersDSA;
        this.y = y;
    }
    
    public String toString() {
        final BigInteger p = this.parametersDSA.getP();
        final BigInteger q = this.parametersDSA.getQ();
        final BigInteger g = this.parametersDSA.getG();
        final StringBuffer sb = new StringBuffer();
        sb.append(this.getClass().getName());
        sb.append("\n\t");
        sb.append("Y: ");
        sb.append(this.getY().toString(16));
        sb.append("\n\t");
        sb.append("p: ");
        sb.append(p.toString(16));
        sb.append("\n\t");
        sb.append("q: ");
        sb.append(q.toString(16));
        sb.append("\n\t");
        sb.append("g: ");
        sb.append(g.toString(16));
        sb.append("\n");
        return sb.toString();
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.writeObject(this.getEncoded());
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        this.encoded = (byte[])objectInputStream.readObject();
        final Object[] decodeX509 = decodeX509(this.encoded);
        this.parametersDSA = (DSAParameterSpec)decodeX509[0];
        this.y = (BigInteger)decodeX509[1];
    }
    
    public DSAPublicKey(final byte[] encoded) throws IllegalArgumentException {
        this.encoded = encoded;
        try {
            final Object[] decodeX509 = decodeX509(encoded);
            this.parametersDSA = (DSAParameterSpec)decodeX509[0];
            this.y = (BigInteger)decodeX509[1];
        }
        catch (final ASN1Exception ex) {
            throw new IllegalArgumentException();
        }
    }
}
