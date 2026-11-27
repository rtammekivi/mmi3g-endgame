// 
// Decompiled by Procyon v0.6.0
// 

package com.ibm.oti.util;

import java.security.PrivilegedAction;
import java.security.AccessController;
import java.io.ByteArrayInputStream;
import java.util.Vector;
import java.io.UnsupportedEncodingException;
import java.math.BigInteger;
import java.util.Calendar;
import java.util.TimeZone;
import java.util.Date;
import java.io.IOException;
import java.io.InputStream;
import java.io.ByteArrayOutputStream;

public class ASN1Decoder
{
    private PositionedInputStream input;
    private int nesting;
    private int sequenceItem;
    private TypeMapper[] tagConfiguration;
    private boolean collectBytes;
    private ByteArrayOutputStream bytesCollected;
    public static final int END_OF_BER_CONTENTS = 0;
    public static final int BOOLEAN = 1;
    public static final int INTEGER = 2;
    public static final int BIT_STRING = 3;
    public static final int OCTET_STRING = 4;
    public static final int NULL = 5;
    public static final int OBJECT_IDENTIFIER = 6;
    public static final int SEQUENCE = 16;
    public static final int SET = 17;
    public static final int BMP_STRING = 30;
    public static final int NUMERIC_STRING = 18;
    public static final int PRINTABLE_STRING = 19;
    public static final int T61_STRING = 20;
    public static final int VIDEOTEXT_STRING = 21;
    public static final int IA5_STRING = 22;
    public static final int UTF_STRING = 12;
    public static final int UTC_TIME = 23;
    public static final int GENERALIZED_TIME = 24;
    public static final int CLASS_UNIVERSAL = 0;
    public static final int EXPLICIT = 160;
    public static final int LENGTH_UNKNOWN = -1;
    
    public ASN1Decoder(final InputStream inputStream) {
        this.nesting = 0;
        this.sequenceItem = 0;
        this.input = new PositionedInputStream(inputStream);
    }
    
    public ASN1Decoder(final InputStream inputStream, final boolean b) {
        this.nesting = 0;
        this.sequenceItem = 0;
        this.input = new PositionedInputStream(inputStream);
    }
    
    private int readByte() throws ASN1Exception {
        try {
            final int read = this.input.read();
            if (read < 0) {
                throw new ASN1Exception();
            }
            if (this.collectBytes) {
                this.bytesCollected.write(read);
            }
            return read & 0xFF;
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private Date parseUTCDate(final String s) {
        final int[] ymd = this.parseYMD(s, 2);
        if (ymd[0] <= 49) {
            final int[] array = ymd;
            final int n = 0;
            array[n] += 2000;
        }
        else {
            final int[] array2 = ymd;
            final int n2 = 0;
            array2[n2] += 1900;
        }
        return this.dateFromArray(s, ymd);
    }
    
    private Date parseGeneralizedDate(final String s) {
        return this.dateFromArray(s, this.parseYMD(s, 4));
    }
    
   	private Date dateFromArray(String dateString, int[] date) {
   		String timeZoneName = getTZ(dateString);
   		TimeZone tz = TimeZone.getTimeZone(timeZoneName);
   		Calendar cal = Calendar.getInstance(tz);
   		// -1 because 0 = january in this calendar
   		cal.set(date[0], date[1] - 1, date[2], date[3], date[4], date[5]);
   		cal.set(Calendar.MILLISECOND, 0);
   		return cal.getTime();
   	}
    
    private int[] parseYMD(final String s, final int n) {
        int n2 = 0;
        int n3 = n;
        final int[] array = new int[6];
        for (int i = 0; i < array.length; ++i) {
            if (i == 5) {
                final char char1 = s.charAt(n2);
                if (char1 < '0') {
                    break;
                }
                if (char1 > '9') {
                    break;
                }
            }
            array[i] = Integer.parseInt(s.substring(n2, n2 + n3));
            n2 += n3;
            n3 = 2;
        }
        return array;
    }
    
    private String getTZ(final String s) {
        String string = "GMT";
        if (s.charAt(s.length() - 1) != 'Z') {
            string = String.valueOf(string) + s.substring(s.length() - 5, s.length());
        }
        return string;
    }
    
    public void collectBytes(final boolean collectBytes) {
        this.collectBytes = collectBytes;
        if (collectBytes) {
            this.bytesCollected = new ByteArrayOutputStream(1024);
        }
        else {
            this.bytesCollected = null;
        }
    }
    
    public byte[] collectedBytes() {
        if (this.collectBytes) {
            return this.bytesCollected.toByteArray();
        }
        return null;
    }
    
    public Node readContents() throws ASN1Exception {
        final Node node = new Node();
        node.startPosition = this.input.currentPosition();
        this.readTag(node);
        this.computeTypeRedirection(node);
        switch (node.type) {
            case 16: {
                node.data = this.readSequence();
                break;
            }
            case 17: {
                node.data = this.readSet();
                break;
            }
            case 1: {
                node.data = this.readBoolean();
                break;
            }
            case 2: {
                node.data = this.readInteger();
                break;
            }
            case 5: {
                if (this.readByte() != 0) {
                    this.throwASN1Exception();
                    break;
                }
                break;
            }
            case 6: {
                node.data = this.readObjectIdentifier();
                break;
            }
            case 4: {
                node.data = this.readOctetString();
                break;
            }
            case 18: {
                node.data = this.readNumericString();
                break;
            }
            case 19: {
                node.data = this.readPrintableString();
                break;
            }
            case 30: {
                node.data = this.readBMPString();
                break;
            }
            case 22: {
                node.data = this.readIA5String();
                break;
            }
            case 12: {
                node.data = this.readUTFString();
                break;
            }
            case 20: {
                node.data = this.readT61String();
                break;
            }
            case 21: {
                node.data = this.readVideotextString();
                break;
            }
            case 3: {
                node.data = this.readBitString();
                break;
            }
            case 23: {
                node.data = this.readUTCTime();
                break;
            }
            case 24: {
                node.data = this.readGeneralizedTime();
                break;
            }
            case 0: {
                if (this.readLength() != 0) {
                    throw new ASN1Exception(Msg.getString("K0088"));
                }
                return null;
            }
            default: {
                throw new ASN1Exception(Msg.getString("K0089", node.type));
            }
        }
        node.endPosition = this.input.currentPosition() - 1;
        return node;
    }
    
    public Object readContentsToObject() throws ASN1Exception {
        final Node node = new Node();
        node.startPosition = this.input.currentPosition();
        this.readTag(node);
        this.computeTypeRedirection(node);
        switch (node.type) {
            case 16: {
                node.data = this.readSequenceToObject();
                break;
            }
            case 17: {
                node.data = this.readSetToObject();
                break;
            }
            case 1: {
                node.data = this.readBoolean();
                break;
            }
            case 2: {
                node.data = this.readInteger();
                break;
            }
            case 5: {
                if (this.readByte() != 0) {
                    this.throwASN1Exception();
                    break;
                }
                break;
            }
            case 6: {
                node.data = this.readObjectIdentifier();
                break;
            }
            case 4: {
                node.data = this.readOctetString();
                break;
            }
            case 18: {
                node.data = this.readNumericString();
                break;
            }
            case 19: {
                node.data = this.readPrintableString();
                break;
            }
            case 30: {
                node.data = this.readBMPString();
                break;
            }
            case 22: {
                node.data = this.readIA5String();
                break;
            }
            case 12: {
                node.data = this.readUTFString();
                break;
            }
            case 20: {
                node.data = this.readT61String();
                break;
            }
            case 21: {
                node.data = this.readVideotextString();
                break;
            }
            case 3: {
                node.data = this.readBitString();
                break;
            }
            case 23: {
                node.data = this.readUTCTimeToObject();
                break;
            }
            case 24: {
                node.data = this.readGeneralizedTimeToObject();
                break;
            }
            case 0: {
                if (this.readLength() != 0) {
                    throw new ASN1Exception(Msg.getString("K0088"));
                }
                return null;
            }
            default: {
                throw new ASN1Exception(Msg.getString("K0089", node.type));
            }
        }
        node.endPosition = this.input.currentPosition() - 1;
        return node.data;
    }
    
    private void readFully(final InputStream inputStream, final byte[] array) throws ASN1Exception {
        try {
            this.readFully(inputStream, array, 0, array.length);
        }
        catch (final IOException ex) {
            throw new ASN1Exception(ex.toString());
        }
    }
    
    private void readFully(final InputStream inputStream, final byte[] array, final int n, final int n2) throws IOException {
        int read;
        for (int i = 0, n3 = n2; i < n2; i += read, n3 -= read) {
            read = inputStream.read(array, n + i, n3);
            if (read <= 0) {
                throw new IOException(Msg.getString("K008a", new Object[] { Integer.toString(read), Integer.toString(n3), inputStream }));
            }
            if (this.collectBytes) {
                this.bytesCollected.write(array, n + i, read);
            }
        }
    }
    
    protected Date readUTCTime() throws ASN1Exception {
        return this.parseUTCDate(convertToString(this.readOctetString()));
    }
    
    protected UTCTime readUTCTimeToObject() throws ASN1Exception {
        return new UTCTime(this.parseUTCDate(convertToString(this.readOctetString())));
    }
    
    protected Date readGeneralizedTime() throws ASN1Exception {
        return this.parseGeneralizedDate(convertToString(this.readOctetString()));
    }
    
    protected GeneralizedTime readGeneralizedTimeToObject() throws ASN1Exception {
        return new GeneralizedTime(this.parseGeneralizedDate(convertToString(this.readOctetString())));
    }
    
    protected BigInteger readInteger() throws ASN1Exception {
        final byte[] array = new byte[this.readLength()];
        this.readFully(this.input, array);
        return new BigInteger(1, array);
    }
    
    protected Boolean readBoolean() throws ASN1Exception {
        if (this.readLength() != 1) {
            this.throwASN1Exception();
        }
        if (this.readByte() == 0) {
            return Boolean.FALSE;
        }
        return Boolean.TRUE;
    }
    
    protected int readLength() throws ASN1Exception {
        final int byte1 = this.readByte();
        if (byte1 < 128) {
            return byte1;
        }
        if (byte1 == 128) {
            return -1;
        }
        final int n = byte1 & 0x7F;
        int n2 = 0;
        for (int i = 0; i < n; ++i) {
            n2 = n2 * 256 + this.readByte();
        }
        if (n2 < 0) {
            this.throwASN1Exception();
        }
        return n2;
    }
    
    protected int[] readObjectIdentifier() throws ASN1Exception {
        final int[] array = new int[this.readLength()];
        for (int i = 0; i < array.length; ++i) {
            array[i] = this.readByte();
        }
        int n = array.length + 1;
        for (int j = 1; j < array.length; ++j) {
            if (array[j] >= 128) {
                --n;
            }
        }
        final int[] array2 = new int[n];
        array2[0] = array[0] / 40;
        array2[1] = array[0] % 40;
        int k = 1;
        int n2 = 2;
        while (k < array.length) {
            final int[] array3 = array2;
            final int n3 = n2;
            array3[n3] *= 128;
            if (array[k] < 128) {
                final int[] array4 = array2;
                final int n4 = n2;
                array4[n4] += array[k];
                ++n2;
            }
            else {
                final int[] array5 = array2;
                final int n5 = n2;
                array5[n5] += array[k] - 128;
            }
            ++k;
        }
        return array2;
    }
    
    protected byte[] readOctetString() throws ASN1Exception {
        final byte[] array = new byte[this.readLength()];
        this.readFully(this.input, array);
        return array;
    }
    
    protected String readNumericString() throws ASN1Exception {
        return convertToString(this.readOctetString());
    }
    
    protected String readPrintableString() throws ASN1Exception {
        return convertToString(this.readOctetString());
    }
    
    protected String readIA5String() throws ASN1Exception {
        return convertToString(this.readOctetString());
    }
    
    protected String readUTFString() throws ASN1Exception {
        String s;
        try {
            s = new String(this.readOctetString(), "UTF8");
        }
        catch (final UnsupportedEncodingException ex) {
            throw new ASN1Exception(Msg.getString("K0220", ex));
        }
        return s;
    }
    
    protected String readT61String() throws ASN1Exception {
        return convertToString(this.readOctetString());
    }
    
    protected String readVideotextString() throws ASN1Exception {
        return convertToString(this.readOctetString());
    }
    
    protected BitString readBitString() throws ASN1Exception {
        final int length = this.readLength();
        final int byte1 = this.readByte();
        final byte[] array = new byte[length - 1];
        this.readFully(this.input, array);
        return new BitString(byte1, array);
    }
    
    protected Node[] readSequence() throws ASN1Exception {
        final int length = this.readLength();
        int n = 0;
        final Vector vector = new Vector();
        ++this.nesting;
        int currentPosition;
        for (int sequenceItem = 1; n < length || length == -1; n += this.input.currentPosition() - currentPosition, ++sequenceItem) {
            currentPosition = this.input.currentPosition();
            this.sequenceItem = sequenceItem;
            final Node contents = this.readContents();
            if (length == -1 && contents == null) {
                break;
            }
            vector.addElement(contents);
        }
        --this.nesting;
        if (length != -1 && n != length) {
            this.throwASN1Exception();
        }
        final Node[] array = new Node[vector.size()];
        vector.copyInto(array);
        return array;
    }
    
    protected Object[] readSequenceToObject() throws ASN1Exception {
        final int length = this.readLength();
        int n = 0;
        final Vector vector = new Vector();
        ++this.nesting;
        int currentPosition;
        for (int sequenceItem = 1; n < length || length == -1; n += this.input.currentPosition() - currentPosition, ++sequenceItem) {
            currentPosition = this.input.currentPosition();
            this.sequenceItem = sequenceItem;
            final Object contentsToObject = this.readContentsToObject();
            if (length == -1 && contentsToObject == null) {
                break;
            }
            vector.addElement(contentsToObject);
        }
        --this.nesting;
        if (length != -1 && n != length) {
            this.throwASN1Exception();
        }
        final Object[] array = new Object[vector.size()];
        vector.copyInto(array);
        return array;
    }
    
    protected Node[] readSet() throws ASN1Exception {
        return this.readSequence();
    }
    
    protected Set readSetToObject() throws ASN1Exception {
        return new Set(this.readSequenceToObject());
    }
    
    protected BMPString readBMPString() throws ASN1Exception {
        final byte[] array = new byte[this.readLength()];
        this.readFully(this.input, array);
        String s;
        try {
            s = new String(array, "UnicodeBigUnmarked");
        }
        catch (final UnsupportedEncodingException ex) {
            throw new ASN1Exception(Msg.getString("K018f", ex));
        }
        return new BMPString(s);
    }
    
    protected Node[] readConstructed() throws ASN1Exception {
        return this.readSequence();
    }
    
    protected void readTag(final Node node) throws ASN1Exception {
        final int byte1 = this.readByte();
        node.elementClass = byte1 >> 6;
        node.isPrimitive = ((byte1 & 0x20) == 0x0);
        int n = byte1 & 0x1F;
        if (n == 31) {
            n = 0;
            int byte2;
            do {
                byte2 = this.readByte();
                n = n * 128 + (byte2 & 0x7F);
            } while ((byte2 & 0x80) != 0x0);
        }
        node.originalType = n;
        node.type = n;
    }
    
    public void configureTypeRedirection(final int n, final TypeMapper typeMapper) {
        if (this.tagConfiguration == null) {
            this.tagConfiguration = new TypeMapper[n + 5];
        }
        if (this.tagConfiguration.length <= n) {
            final TypeMapper[] tagConfiguration = this.tagConfiguration;
            this.tagConfiguration = new TypeMapper[n + 5];
            for (int i = 0; i < tagConfiguration.length; ++i) {
                this.tagConfiguration[i] = tagConfiguration[i];
            }
        }
        this.tagConfiguration[n] = typeMapper;
    }
    
    private void computeTypeRedirection(final Node node) {
        if (node.elementClass == 0 && this.nesting == 0) {
            return;
        }
        if (this.tagConfiguration == null) {
            if (node.type == 0) {
                try {
                    this.readLength();
                    this.readTag(node);
                }
                catch (final ASN1Exception ex) {}
            }
            return;
        }
        if (this.nesting >= this.tagConfiguration.length) {
            return;
        }
        final TypeMapper typeMapper = this.tagConfiguration[this.nesting];
        if (typeMapper == null) {
            return;
        }
        node.type = typeMapper.map(node.originalType, this.nesting, this.sequenceItem);
    }
    
    private void throwASN1Exception() throws ASN1Exception {
        throw new ASN1Exception(Msg.getString("K008b", this.input.currentPosition()));
    }
    
    public static Object getDecoded(final byte[] array) throws ASN1Exception {
        if (array == null) {
            throw new ASN1Exception(Msg.getString("K0190"));
        }
        return new ASN1Decoder(new ByteArrayInputStream(array)).readContentsToObject();
    }
    
    private static String convertToString(final byte[] array) {
        try {
            return new String(array, "ISO8859_1");
        }
        catch (final UnsupportedEncodingException ex) {
            throw new RuntimeException(ex.toString());
        }
    }
    
    public static class Set
    {
        public Object[] sequence;
        
        public Set(final Object[] sequence) {
            this.sequence = null;
            this.sequence = sequence;
        }
    }
    
    public static class Data
    {
        public byte[] data;
        
        public Data(final byte[] data) {
            this.data = null;
            this.data = data;
        }
    }
    
    public static class Node
    {
        public static final int TAG_IMPLICIT = 1;
        public static final int TAG_EXPLICIT = 2;
        public static final int LAST = Integer.MAX_VALUE;
        public Object data;
        public int originalType;
        public int tagtype;
        public int type;
        public boolean isPrimitive;
        int elementClass;
        public int startPosition;
        public int endPosition;
        private static String lineTerminator;
        
        static {
            Node.lineTerminator = null;
            Node.lineTerminator = (String)AccessController.doPrivileged(new PriviAction("line.separator"));
        }
        
        public Node() {
            this.originalType = -1;
            this.tagtype = 1;
        }
        
        public boolean isUniversal() {
            return this.elementClass == 0;
        }
        
        public boolean isApplication() {
            return this.elementClass == 1;
        }
        
        public boolean isContextSpecific() {
            return this.elementClass == 2;
        }
        
        public boolean isPrivate() {
            return this.elementClass == 3;
        }
        
        public Node subnode(int n) {
            try {
                final int length = ((Node[])this.data).length;
                if (n >= length) {
                    n = length - 1 - (Integer.MAX_VALUE - n);
                }
                return ((Node[])this.data)[n];
            }
            catch (final Exception ex) {
                return null;
            }
        }
        
        public Node subnodeWithOriginalType(final int n) {
            try {
                final Node[] array = (Node[])this.data;
                for (int i = 0; i < array.length; ++i) {
                    final Node node = array[i];
                    if (node.originalType == n) {
                        return node;
                    }
                }
            }
            catch (final Exception ex) {}
            return null;
        }
        
        public Object subnode(final int[] array) {
            try {
                Node node = ((Node[])this.data)[array[0]];
                for (int i = 1; i < array.length; ++i) {
                    node = ((Node[])node.data)[array[i]];
                }
                return node;
            }
            catch (final Exception ex) {
                return null;
            }
        }
        
        public String toString() {
            return this.toString(0);
        }
        
        private String toString(final int n) {
            if (this.type == 16 || this.type == 17) {
                final StringBuffer sb = new StringBuffer();
                final Node[] array = (Node[])this.data;
                if (this.type == 16) {
                    sb.append("[SEQUENCE]");
                }
                else {
                    sb.append("[SET]");
                }
                sb.append("(" + array.length + ") ... " + (this.endPosition - this.startPosition + 1));
                for (int i = 0; i < array.length; ++i) {
                    sb.append(Node.lineTerminator);
                    for (int j = 0; j < n + 2; ++j) {
                        sb.append(" ");
                    }
                    sb.append(array[i].toString(n + 2));
                }
                return sb.toString();
            }
            if (this.data == null) {
                return "NULL";
            }
            if (this.data instanceof BitString) {
                return "[BIT_STRING] " + getStringForByteArray(((BitString)this.data).data);
            }
            if (this.data instanceof byte[]) {
                return "[BIT_STRING] " + getStringForByteArray((byte[])this.data);
            }
            if (this.data instanceof int[]) {
                final StringBuffer sb2 = new StringBuffer();
                sb2.append("OID ");
                final int[] array2 = (int[])this.data;
                sb2.append(array2[0]);
                for (int k = 1; k < array2.length; ++k) {
                    sb2.append("." + array2[k]);
                }
                return sb2.toString();
            }
            return this.data.toString();
        }
        
        private static String getStringForByteArray(final byte[] array) {
            final StringBuffer sb = new StringBuffer();
            for (int i = 0; i < array.length; ++i) {
                sb.append(Integer.toHexString(array[i] >> 4 & 0xF));
                sb.append(Integer.toHexString(array[i] & 0xF));
                sb.append(" ");
            }
            return sb.toString().toUpperCase();
        }
    }
    
    public static class BitString
    {
        public int unusedBits;
        public byte[] data;
        
        public BitString(final int unusedBits, final byte[] data) {
            this.unusedBits = unusedBits;
            this.data = data;
        }
        
        public int bitLength() {
            return (this.data.length << 3) - this.unusedBits;
        }
        
        public boolean bitAt(final int n) {
            return ((this.data[n / 8] & 0xFF) >>> 7 - n % 8 & 0x1) == 0x1;
        }
    }
    
    public static class Set2
    {
        public Object[] sequence;
        
        public Set2(final Object[] sequence) {
            this.sequence = null;
            this.sequence = sequence;
        }
    }
    
    public static class UTCTime
    {
        public Date utcTime;
        
        public UTCTime(final Date utcTime) {
            this.utcTime = null;
            this.utcTime = utcTime;
        }
    }
    
    public static class Explicit
    {
        public Object type;
        
        public Explicit(final Object type) {
            this.type = null;
            this.type = type;
        }
    }
    
    public static class BMPString
    {
        public String bmpString;
        
        public BMPString(final String bmpString) {
            this.bmpString = null;
            this.bmpString = bmpString;
        }
    }
    
    public interface TypeMapper
    {
        int map(final int p0, final int p1, final int p2);
    }
    
    public static class ImplicitSet
    {
        public Set2 set;
        public int tag;
        
        public ImplicitSet(final Set2 set, final int tag) {
            this.set = null;
            this.tag = 0;
            this.set = set;
            this.tag = tag;
        }
    }
    
    public static class CertificateSet
    {
        public Object[] sequence;
        
        public CertificateSet(final Object[] sequence) {
            this.sequence = null;
            this.sequence = sequence;
        }
    }
    
    public static class GeneralizedTime
    {
        public Date generalizedTime;
        
        public GeneralizedTime(final Date generalizedTime) {
            this.generalizedTime = null;
            this.generalizedTime = generalizedTime;
        }
    }
}
