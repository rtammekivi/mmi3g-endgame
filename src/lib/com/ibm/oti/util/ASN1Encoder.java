// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.util;

import java.io.UnsupportedEncodingException;
import java.util.Calendar;
import java.util.TimeZone;
import java.util.Date;
import java.math.BigInteger;
import java.io.IOException;
import java.io.ByteArrayOutputStream;
import java.io.OutputStream;

public class ASN1Encoder
{
    private OutputStream output;
    
    public ASN1Encoder(final OutputStream output) {
        this.output = output;
    }
    
    public static byte[] getEncoding(final Object o) {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final ASN1Encoder asn1Encoder = new ASN1Encoder(byteArrayOutputStream);
        try {
            asn1Encoder.writeObject(o);
        }
        catch (final ASN1Exception ex) {
            return null;
        }
        return byteArrayOutputStream.toByteArray();
    }
    
    private static void writeByte(final int n, final OutputStream outputStream) throws ASN1Exception {
        try {
            outputStream.write(n);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private static void writeBytes(final byte[] array, final OutputStream outputStream) throws ASN1Exception {
        try {
            outputStream.write(array);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private static void writeTagNumber(int n, final OutputStream outputStream) throws ASN1Exception {
        if (n == 16 || n == 17) {
            n |= 0x20;
        }
        writeByte(n, outputStream);
    }
    
    protected void writeTagNumber(final int n) throws ASN1Exception {
        writeTagNumber(n, this.output);
    }
    
    private static void writeInteger(final BigInteger bigInteger, final OutputStream outputStream) throws ASN1Exception {
        final byte[] byteArray = bigInteger.toByteArray();
        writeTagNumber(2, outputStream);
        writeLength(byteArray.length, outputStream);
        writeBytes(byteArray, outputStream);
    }
    
    private static void writeOctetString(final byte[] array, final OutputStream outputStream) throws ASN1Exception {
        writeTagNumber(4, outputStream);
        writeLength(array.length, outputStream);
        writeBytes(array, outputStream);
    }
    
    protected void writeOctetString(final byte[] array) throws ASN1Exception {
        writeOctetString(array, this.output);
    }
    
    private static void writeBitString(final ASN1Decoder.BitString bitString, final OutputStream outputStream) throws ASN1Exception {
        writeTagNumber(3, outputStream);
        writeLength(bitString.data.length + 1, outputStream);
        writeByte(bitString.unusedBits, outputStream);
        writeBytes(bitString.data, outputStream);
    }
    
    protected void writeBitString(final ASN1Decoder.BitString bitString) throws ASN1Exception {
        writeBitString(bitString, this.output);
    }
    
    private static void writeObjectIdentifier(final int[] array, final OutputStream outputStream) throws ASN1Exception {
        for (int i = 0; i < array.length; ++i) {
            if (array[i] < 0) {
                throw new ASN1Exception();
            }
        }
        if (array.length < 2) {
            throw new ASN1Exception();
        }
        if (array[1] > 39) {
            throw new ASN1Exception();
        }
        final short n = (short)(array[0] * 40 + array[1]);
        if (n > 255 || n < 0) {
            throw new ASN1Exception();
        }
        final short[] array2 = new short[array.length * 5];
        int j = 0;
        for (int k = array.length - 1; k > 1; --k) {
            final int n2 = array[k];
            array2[j++] = (short)(n2 & 0x7F);
            for (int l = n2 / 128; l > 0; l /= 128) {
                array2[j++] = (short)((l & 0x7F) + 128);
            }
        }
        array2[j] = n;
        writeTagNumber(6, outputStream);
        writeLength(j + 1, outputStream);
        while (j >= 0) {
            writeByte(array2[j--], outputStream);
        }
    }
    
    protected void writeObjectIdentifier(final int[] array) throws ASN1Exception {
        writeObjectIdentifier(array, this.output);
    }
    
    private static void writeLength(int i, final OutputStream outputStream) throws ASN1Exception {
        if (i < 128) {
            writeByte(i, outputStream);
            return;
        }
        final short[] array = new short[5];
        int n = 0;
        while (i > 0) {
            array[n++] = (short)(i & 0xFF);
            i >>>= 8;
        }
        writeByte(n | 0x80, outputStream);
        while (--n >= 0) {
            writeByte(array[n], outputStream);
        }
    }
    
    protected void writeLength(final int n) throws ASN1Exception {
        writeLength(n, this.output);
    }
    
    protected void writeInteger(final BigInteger bigInteger) throws ASN1Exception {
        writeInteger(bigInteger, this.output);
    }
    
    public void writeIntegers(final BigInteger[] array) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(128);
        for (int i = 0; i < array.length; ++i) {
            writeInteger(array[i], byteArrayOutputStream);
        }
        writeTagNumber(16, this.output);
        writeLength(byteArrayOutputStream.size(), this.output);
        try {
            byteArrayOutputStream.writeTo(this.output);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    protected void writeSequence(final Object[] array) throws ASN1Exception {
        writeSequence(array, this.output);
    }
    
    private static void writeSequence(final Object[] array, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        for (int i = 0; i < array.length; ++i) {
            writeObject(array[i], byteArrayOutputStream);
        }
        writeTagNumber(16, outputStream);
        writeLength(byteArrayOutputStream.size(), outputStream);
        try {
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    public void writeObject(final Object o) throws ASN1Exception {
        writeObject(o, this.output);
    }
    
    private static void writeObject(final Object o, final OutputStream outputStream) throws ASN1Exception {
        if (o == null) {
            writeTagNumber(5, outputStream);
            writeLength(0, outputStream);
            return;
        }
        if (o instanceof BigInteger) {
            writeInteger((BigInteger)o, outputStream);
            return;
        }
        if (o instanceof byte[]) {
            writeOctetString((byte[])o, outputStream);
            return;
        }
        if (o instanceof int[]) {
            writeObjectIdentifier((int[])o, outputStream);
            return;
        }
        if (o instanceof Object[]) {
            writeSequence((Object[])o, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.BitString) {
            writeBitString((ASN1Decoder.BitString)o, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.UTCTime) {
            writeUTCTime(((ASN1Decoder.UTCTime)o).utcTime, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.GeneralizedTime) {
            writeGeneralizedTime(((ASN1Decoder.GeneralizedTime)o).generalizedTime, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.Set) {
            writeSet(((ASN1Decoder.Set)o).sequence, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.Set2) {
            writeSet2(((ASN1Decoder.Set2)o).sequence, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.CertificateSet) {
            writeCertificateSet(((ASN1Decoder.CertificateSet)o).sequence, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.Explicit) {
            writeExplicit(((ASN1Decoder.Explicit)o).type, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.BMPString) {
            writeBMPString(((ASN1Decoder.BMPString)o).bmpString, outputStream);
            return;
        }
        if (o instanceof String) {
            writeUTF8String((String)o, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.Data) {
            writeBytes(((ASN1Decoder.Data)o).data, outputStream);
            return;
        }
        if (o instanceof ASN1Decoder.ImplicitSet) {
            writeImplicitSet(((ASN1Decoder.ImplicitSet)o).set, outputStream, ((ASN1Decoder.ImplicitSet)o).tag);
            return;
        }
        writeObjectTypeExtensions(o, outputStream);
        throw new ASN1Exception();
    }
    
    private static StringBuffer getDateString(final int[] array, final int n) {
        final StringBuffer sb = new StringBuffer();
        if (n > 4) {
            sb.append(array[0]);
        }
        else {
            if (array[0] < 10) {
                sb.append("0");
            }
            sb.append(array[0]);
        }
        for (int i = 1; i < array.length; ++i) {
            if (array[i] < 10) {
                sb.append("0");
            }
            sb.append(array[i]);
        }
        return sb;
    }
    
    private static void writeGeneralizedTime(final Date time, final OutputStream outputStream) throws ASN1Exception {
        final int[] array = new int[6];
        final Calendar instance = Calendar.getInstance(TimeZone.getTimeZone("GMT"));
        instance.setTime(time);
        array[0] = instance.get(1);
        array[1] = instance.get(2);
        array[2] = instance.get(5);
        array[3] = instance.get(2);
        array[4] = instance.get(12);
        array[5] = instance.get(13);
        final StringBuffer dateString = getDateString(array, 4);
        dateString.append("Z");
        writeTagNumber(24, outputStream);
        try {
            final byte[] bytes = dateString.toString().getBytes("ISO8859_1");
            writeLength(bytes.length, outputStream);
            writeBytes(bytes, outputStream);
        }
        catch (final UnsupportedEncodingException ex) {
            throw new RuntimeException(ex.getMessage());
        }
    }
    
    protected void writeGeneralizedTime(final Date date) throws ASN1Exception {
        writeGeneralizedTime(date, this.output);
    }
    
    private static void writePrintableString(final String s, final OutputStream outputStream) throws ASN1Exception {
        writeTagNumber(19, outputStream);
        try {
            final byte[] bytes = s.getBytes("ISO8859_1");
            writeLength(bytes.length, outputStream);
            writeBytes(bytes, outputStream);
        }
        catch (final UnsupportedEncodingException ex) {
            throw new RuntimeException(ex.getMessage());
        }
    }
    
    protected void writePrintableString(final String s) throws ASN1Exception {
        writePrintableString(s, this.output);
    }
    
    private static void writeUTF8String(final String s, final OutputStream outputStream) throws ASN1Exception {
        writeTagNumber(12, outputStream);
        try {
            final byte[] bytes = s.getBytes("UTF8");
            writeLength(bytes.length, outputStream);
            writeBytes(bytes, outputStream);
        }
        catch (final UnsupportedEncodingException ex) {
            throw new RuntimeException(ex.getMessage());
        }
    }
    
    protected void writeUTF8String(final String s) throws ASN1Exception {
        writeUTF8String(s, this.output);
    }
    
    private static void writeSet(final Object[] array, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        writeSequence(array, byteArrayOutputStream);
        writeTagNumber(17, outputStream);
        writeLength(byteArrayOutputStream.size(), outputStream);
        try {
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private static void writeCertificateSet(final Object[] array, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        for (int i = 0; i < array.length; ++i) {
            writeObject(array[i], byteArrayOutputStream);
        }
        writeTagNumber(160, outputStream);
        writeLength(byteArrayOutputStream.size(), outputStream);
        try {
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private static void writeSet2Save(final Object[] array, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        for (int i = 0; i < array.length; ++i) {
            writeObject(array[i], byteArrayOutputStream);
        }
        writeTagNumber(17, outputStream);
        writeLength(byteArrayOutputStream.size(), outputStream);
        try {
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private static void writeSet2(final Object[] array, final OutputStream outputStream) throws ASN1Exception {
        new ByteArrayOutputStream();
        final Object[] array2 = new Object[array.length];
        int n = 0;
        for (int i = 0; i < array.length; ++i) {
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            writeObject(array[i], byteArrayOutputStream);
            array2[i] = byteArrayOutputStream.toByteArray();
            n += byteArrayOutputStream.size();
        }
        final Object[] array3 = new Object[array2.length];
        for (int j = 0; j < array3.length; ++j) {
            byte[] array4 = null;
            int n2 = -1;
            for (int k = 0; k < array2.length; ++k) {
                final byte[] smallestEncoding = getSmallestEncoding(array4, (byte[])array2[k]);
                if (smallestEncoding != array4) {
                    array4 = smallestEncoding;
                    n2 = k;
                }
            }
            array2[n2] = null;
            array3[j] = array4;
        }
        writeTagNumber(17, outputStream);
        writeLength(n, outputStream);
        for (int l = 0; l < array3.length; ++l) {
            try {
                outputStream.write((byte[])array3[l]);
            }
            catch (final IOException ex) {}
        }
    }
    
    private static void writeImplicitSet(final ASN1Decoder.Set2 set2, final OutputStream outputStream, final int n) throws ASN1Exception {
        final Object[] sequence = set2.sequence;
        new ByteArrayOutputStream();
        final Object[] array = new Object[sequence.length];
        int n2 = 0;
        for (int i = 0; i < sequence.length; ++i) {
            final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
            writeObject(sequence[i], byteArrayOutputStream);
            array[i] = byteArrayOutputStream.toByteArray();
            n2 += byteArrayOutputStream.size();
        }
        final Object[] array2 = new Object[array.length];
        for (int j = 0; j < array2.length; ++j) {
            byte[] array3 = null;
            int n3 = -1;
            for (int k = 0; k < array.length; ++k) {
                final byte[] smallestEncoding = getSmallestEncoding(array3, (byte[])array[k]);
                if (smallestEncoding != array3) {
                    array3 = smallestEncoding;
                    n3 = k;
                }
            }
            array[n3] = null;
            array2[j] = array3;
        }
        writeTagNumber(160 + n, outputStream);
        writeLength(n2, outputStream);
        for (int l = 0; l < array2.length; ++l) {
            try {
                outputStream.write((byte[])array2[l]);
            }
            catch (final IOException ex) {}
        }
    }
    
    private static void writeBMPString(final String s, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        final byte[] array = null;
        byte[] bytes;
        try {
            bytes = s.getBytes("UnicodeBigUnmarked");
        }
        catch (final UnsupportedEncodingException ex) {
            throw new ASN1Exception(Msg.getString("K018f", ex));
        }
        writeTagNumber(30, outputStream);
        writeLength(bytes.length, outputStream);
        writeBytes(bytes, outputStream);
        try {
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex2) {
            throw new ASN1Exception(ex2.toString());
        }
    }
    
    protected void writeSet(final Object[] array) throws ASN1Exception {
        writeSet(array, this.output);
    }
    
    protected void writeSet2(final Object[] array) throws ASN1Exception {
        writeSet2(array, this.output);
    }
    
    protected void writeImplicitSet(final ASN1Decoder.Set2 set2, final int n) throws ASN1Exception {
        writeImplicitSet(set2, this.output, n);
    }
    
    protected void writeCertificateSet(final Object[] array) throws ASN1Exception {
        writeCertificateSet(array, this.output);
    }
    
    private static void writeUTCTime(final Date time, final OutputStream outputStream) throws ASN1Exception {
        final int[] array = new int[6];
        final Calendar instance = Calendar.getInstance(TimeZone.getTimeZone("GMT"));
        instance.setTime(time);
        array[0] = instance.get(1);
        if (array[0] >= 2000) {
            final int[] array2 = array;
            final int n = 0;
            array2[n] -= 2000;
        }
        else {
            final int[] array3 = array;
            final int n2 = 0;
            array3[n2] -= 1900;
        }
        array[1] = instance.get(2) + 1;
        array[2] = instance.get(5);
        array[3] = instance.get(11);
        array[4] = instance.get(12);
        array[5] = instance.get(13);
        final StringBuffer dateString = getDateString(array, 2);
        dateString.append("Z");
        writeTagNumber(23, outputStream);
        try {
            final byte[] bytes = dateString.toString().getBytes("ISO8859_1");
            writeLength(bytes.length, outputStream);
            writeBytes(bytes, outputStream);
        }
        catch (final UnsupportedEncodingException ex) {
            throw new RuntimeException(ex.getMessage());
        }
    }
    
    protected void writeUTCTime(final Date date) throws ASN1Exception {
        writeUTCTime(date, this.output);
    }
    
    private static void writeExplicit(final Object o, final OutputStream outputStream) throws ASN1Exception {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        writeObject(o, byteArrayOutputStream);
        try {
            writeTagNumber(160, outputStream);
            writeLength(byteArrayOutputStream.size(), outputStream);
            byteArrayOutputStream.writeTo(outputStream);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    public static byte[] encodeNode(final ASN1Decoder.Node node) {
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        try {
            encodeNode(node, byteArrayOutputStream);
        }
        catch (final ASN1Exception ex) {
            return null;
        }
        return byteArrayOutputStream.toByteArray();
    }
    
    private static void encodeNode(final ASN1Decoder.Node node, final OutputStream outputStream) throws ASN1Exception {
        if (node.originalType == -1) {
            node.originalType = node.type;
        }
        if (node.tagtype == 2) {
            writeTagNumber(node.originalType | 0xA0, outputStream);
            if (node.type != -1) {
                final ASN1Decoder.Node node2 = new ASN1Decoder.Node();
                node2.data = node.data;
                node2.isPrimitive = node.isPrimitive;
                node2.type = node.type;
                node2.originalType = node.type;
                node2.tagtype = 1;
                final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
                encodeNode(node2, byteArrayOutputStream);
                writeLength(byteArrayOutputStream.size(), outputStream);
                try {
                    outputStream.write(byteArrayOutputStream.toByteArray());
                }
                catch (final IOException ex) {}
            }
            else {
                writeLength(0, outputStream);
            }
            return;
        }
        if (node.type == 17) {
            final ASN1Decoder.Node[] array = (ASN1Decoder.Node[])node.data;
            final Object[] array2 = new Object[array.length];
            int n = 0;
            for (int i = 0; i < array.length; ++i) {
                final ByteArrayOutputStream byteArrayOutputStream2 = new ByteArrayOutputStream();
                encodeNode(array[i], byteArrayOutputStream2);
                array2[i] = byteArrayOutputStream2.toByteArray();
                n += byteArrayOutputStream2.size();
            }
            final Object[] array3 = new Object[array2.length];
            for (int j = 0; j < array3.length; ++j) {
                byte[] array4 = null;
                int n2 = -1;
                for (int k = 0; k < array2.length; ++k) {
                    final byte[] smallestEncoding = getSmallestEncoding(array4, (byte[])array2[k]);
                    if (smallestEncoding != array4) {
                        array4 = smallestEncoding;
                        n2 = k;
                    }
                }
                array2[n2] = null;
                array3[j] = array4;
            }
            writeTagNumber(17, outputStream);
            writeLength(n, outputStream);
            for (int l = 0; l < array3.length; ++l) {
                try {
                    outputStream.write((byte[])array3[l]);
                }
                catch (final IOException ex2) {}
            }
            return;
        }
        if (node.type == 16) {
            final ASN1Decoder.Node[] array5 = (ASN1Decoder.Node[])node.data;
            final Object[] array6 = new Object[array5.length];
            int n3 = 0;
            for (int n4 = 0; n4 < array5.length; ++n4) {
                final ByteArrayOutputStream byteArrayOutputStream3 = new ByteArrayOutputStream();
                encodeNode(array5[n4], byteArrayOutputStream3);
                array6[n4] = byteArrayOutputStream3.toByteArray();
                n3 += byteArrayOutputStream3.size();
            }
            writeTagNumber(16, outputStream);
            writeLength(n3, outputStream);
            for (int n5 = 0; n5 < array6.length; ++n5) {
                try {
                    outputStream.write((byte[])array6[n5]);
                }
                catch (final IOException ex3) {}
            }
            return;
        }
        if (node.type == 6) {
            writeObjectIdentifier((int[])node.data, outputStream);
            return;
        }
        if (node.type == 23) {
            writeUTCTime((Date)node.data, outputStream);
            return;
        }
        if (node.type == 4) {
            writeOctetString((byte[])node.data, outputStream);
            return;
        }
        if (node.type == 5) {
            writeTagNumber(5, outputStream);
            writeLength(0, outputStream);
            return;
        }
        if (node.type == 2) {
            writeInteger((BigInteger)node.data, outputStream);
            return;
        }
        if (node.type == 3) {
            writeBitString((ASN1Decoder.BitString)node.data, outputStream);
            return;
        }
        if (node.type == 19) {
            writePrintableString((String)node.data, outputStream);
            return;
        }
        if (node.type == 12) {
            writeUTF8String((String)node.data, outputStream);
            return;
        }
        throw new ASN1Exception();
    }
    
    private static byte[] getSmallestEncoding(final byte[] array, final byte[] array2) {
        if (array == null) {
            return array2;
        }
        if (array2 == null) {
            return array;
        }
        for (int i = 0; i != array.length; ++i) {
            if (i == array2.length) {
                return array;
            }
            if (array[i] < array2[i]) {
                return array;
            }
            if (array2[i] < array[i]) {
                return array2;
            }
        }
        return array2;
    }
    
    protected static void writeObjectTypeExtensions(final Object o, final OutputStream outputStream) throws ASN1Exception {
    }
}
