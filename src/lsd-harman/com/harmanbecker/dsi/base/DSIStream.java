/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.base;

import com.harmanbecker.dsi.base.DSIElementBaseImpl;
import com.harmanbecker.dsi.base.DSIElementImpl;
import com.harmanbecker.dsi.base.DSIProperties;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.base.DSIStreamFactory;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.io.InterruptedIOException;
import java.io.StringWriter;
import java.net.SocketException;
import java.util.LinkedList;
import java.util.List;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import java.io.InputStream;
import java.io.OutputStream;
import de.audi.tghu.tuner.app.MemoryListHandler;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

public final class DSIStream {
    private static final short SID_MAGIC = 23130;
    public static final short SID_VERSION_101 = 257;
    public static final short SID_VERSION_102 = 258;
    public static final short SID_VERSION = 258;
    private static final short SID_END = -23131;
    public static final int DSI_MSG_LENGTH_MAX = 8192;
    public static final byte DSI_PACKETINDEX_WHOLEMSG = 1;
    public static final byte DSI_PACKETSUM_WHOLEMSG = 1;
    private static final int DSI_HEADER_LENGTH_102 = 32;
    private static final int DSI_HEADER_LENGTH_101 = 22;
    private static final int DSI_FOOTER_LENGTH = 2;
    private static final long INVALID_LONG = -1L;
    private static final int INVALID_INT = -1;
    private static final short INVALID_SHORT = -1;
    private static final byte INVALID_BYTE = -1;
    ByteArrayOutputStream outByteArray = null;
    DataOutputStream outPayload = null;
    byte packetIndex = 0;
    int payloadToSend = 0;
    int maxPacketLength = -1;
    private short sidVersion = (short)-1;
    private short componentType = (short)-1;
    private int instanceNumber = -1;
    private short processType = (short)-1;
    private short subType = (short)-1;
    private int handle = -1;
    private byte actPackage = (byte)-1;
    private byte sumPackage = (byte)-1;
    private long timestamp = -1L;
    private short reserved = (short)-1;
    private int sizeOfPayload = -1;
    private short nbrOfElements;
    private LinkedList dsiElements;
    private boolean hasMessageBeenRead;
    private byte[] readMessageDataWOHeader;
    private int seq;
    private ByteArrayOutputStream outByteArrayStreamElement;
    private DataOutputStream outDataStreamElement;
    private ByteArrayOutputStream payloadAsBinary;
    private DSIStreamFactory factory;
    private ByteArrayInputStream binPayload;
    private DataInputStream dinPayload;

    public final short getComponentType() {
        return this.componentType;
    }

    public final short getMagic() {
        return 23130;
    }

    public final short getVersion() {
        return 258;
    }

    public short getHeaderVersion() {
        return this.sidVersion;
    }

    public final int getInstanceNumber() {
        return this.instanceNumber;
    }

    public final short getProcessType() {
        return this.processType;
    }

    public final short getSubType() {
        return this.subType;
    }

    public final int getHandle() {
        return this.handle;
    }

    public final int getNumberOfElements() {
        return null == this.dsiElements ? 0 : this.dsiElements.size();
    }

    private void setComponentType(short s) {
        this.componentType = s;
    }

    private void setInstanceNumber(int n) {
        this.instanceNumber = n;
    }

    private void setProcessType(short s) throws DSIFatalException {
        if (0 != s && 2 != s && 1 != s && 3 != s && 4 != s) {
            throw new DSIFatalException("process type '" + s + "' out of range!");
        }
        this.processType = s;
    }

    private void setSubType(short s) {
        this.subType = s;
    }

    private void setHandle(int n) {
        this.handle = n;
    }

    public DSIStream(DSIStreamFactory dSIStreamFactory, int n) {
        this.factory = dSIStreamFactory;
        this.dsiElements = new LinkedList();
        this.outByteArrayStreamElement = null;
        this.outDataStreamElement = null;
        try {
            this.init((short)0, 0, (short)0, (short)0, 0);
        }
        catch (DSIFatalException dSIFatalException) {
            // empty catch block
        }
        this.hasMessageBeenRead = false;
        this.outByteArray = new ByteArrayOutputStream();
        this.outPayload = new DataOutputStream(this.outByteArray);
        this.payloadAsBinary = null;
        this.seq = n;
        this.maxPacketLength = DSIProperties.getPropertyMaxPacketLength();
        this.timestamp = System.currentTimeMillis();
    }

    public void dispose() {
        this.reset();
        this.factory.dispose(this);
    }

    public final void init(short s, int n, short s2, short s3, int n2) throws DSIFatalException {
        this.dsiElements.clear();
        this.sizeOfPayload = -1;
        this.sidVersion = (short)258;
        this.actPackage = 1;
        this.sumPackage = 1;
        this.setComponentType(s);
        this.setInstanceNumber(n);
        this.setProcessType(s2);
        this.setSubType(s3);
        this.setHandle(n2);
    }

    public final void init(short s, int n, short s2, int n2, int n3) throws DSIFatalException {
        this.init(s, n, s2, (short)n2, n3);
    }

    private final void reset() {
        try {
            this.init((short)0, 0, (short)0, (short)0, 0);
        }
        catch (DSIFatalException dSIFatalException) {
            // empty catch block
        }
    }

    private void resetOutputStreamElement() {
        if (null == this.outByteArrayStreamElement) {
            this.outByteArrayStreamElement = new ByteArrayOutputStream();
            if (null == this.outDataStreamElement) {
                this.outDataStreamElement = new DataOutputStream(this.outByteArrayStreamElement);
            }
        } else {
            this.outByteArrayStreamElement.reset();
        }
    }

    public void addElement(DSIElementImpl dSIElementImpl) {
        this.dsiElements.add(dSIElementImpl);
    }

    public void addElement(DSIStreamElement dSIStreamElement) throws DSINonFatalException {
        if (null == dSIStreamElement) {
            throw new DSINonFatalException("failed adding element - element is null!");
        }
        this.resetOutputStreamElement();
        try {
            dSIStreamElement.encodePayload(this.outDataStreamElement);
            DSIElementImpl dSIElementImpl = new DSIElementImpl(dSIStreamElement.getComponentType(), dSIStreamElement.getElementType());
            dSIElementImpl.setPayloadData(this.outByteArrayStreamElement.toByteArray(), this.outByteArrayStreamElement.size());
            this.dsiElements.add(dSIElementImpl);
        }
        catch (IOException iOException) {
            throw new DSINonFatalException("failed adding element - " + iOException.getMessage());
        }
        catch (NullPointerException nullPointerException) {
            throw new DSINonFatalException("failed adding element - null element found in encoding element data!");
        }
    }

    public void addElement(boolean bl) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(bl);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(byte by) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(by);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(byte[] byArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(byArray);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(short s) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(s);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(short[] sArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(sArray);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(int n) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(n);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(int[] nArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(nArray);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(long l) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(l);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(long[] lArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(lArray);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(double d) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(d);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(double[] dArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(dArray);
        this.addElement(dSIElementBaseImpl);
    }

    public void addElement(float f) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(f);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(float[] fArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(fArray);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(String string) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        if (null == string) {
            dSIElementBaseImpl.init("");
        } else {
            dSIElementBaseImpl.init(string);
        }
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(String[] stringArray) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        dSIElementBaseImpl.init(stringArray);
        this.addElement(dSIElementBaseImpl);
    }

    public final void addElement(List list) throws DSINonFatalException {
        DSIElementBaseImpl dSIElementBaseImpl = new DSIElementBaseImpl();
        int n = list.size();
        dSIElementBaseImpl.init((short)n);
        this.addElement(dSIElementBaseImpl);
        for (int i = 0; i < n; ++i) {
            this.addElement((DSIElementImpl)list.get(i));
        }
    }

    public final boolean getElementBoolean() throws IOException {
        return this.dinPayload.readBoolean();
    }

    public final boolean[] getElementBooleanArray() throws IOException {
        int n = this.dinPayload.readInt();
        boolean[] blArray = new boolean[n];
        for (int i = 0; i < n; ++i) {
            blArray[i] = this.dinPayload.readBoolean();
        }
        return blArray;
    }

    public final byte getElementByte() throws IOException {
        return this.dinPayload.readByte();
    }

    public final byte[] getElementByteArray() throws IOException {
        int n = this.dinPayload.readInt();
        byte[] byArray = new byte[n];
        this.dinPayload.read(byArray, 0, n);
        return byArray;
    }

    public final int getElementInt() throws IOException {
        return this.dinPayload.readInt();
    }

    public final int[] getElementIntArray() throws IOException {
        int n = this.dinPayload.readInt();
        int[] nArray = new int[n];
        for (int i = 0; i < n; ++i) {
            nArray[i] = this.dinPayload.readInt();
        }
        return nArray;
    }

    public final long getElementLong() throws IOException {
        return this.dinPayload.readLong();
    }

    public final long[] getElementLongArray() throws IOException {
        int n = this.dinPayload.readInt();
        long[] lArray = new long[n];
        for (int i = 0; i < n; ++i) {
            lArray[i] = this.dinPayload.readLong();
        }
        return lArray;
    }

    public final short getElementShort() throws IOException {
        return this.dinPayload.readShort();
    }

    public final short[] getElementShortArray() throws IOException {
        int n = this.dinPayload.readInt();
        short[] sArray = new short[n];
        for (int i = 0; i < n; ++i) {
            sArray[i] = this.dinPayload.readShort();
        }
        return sArray;
    }

    public final float getElementFloat() throws IOException {
        return this.dinPayload.readFloat();
    }

    public final float[] getElementFloatArray() throws IOException {
        int n = this.dinPayload.readInt();
        float[] fArray = new float[n];
        for (int i = 0; i < n; ++i) {
            fArray[i] = this.dinPayload.readFloat();
        }
        return fArray;
    }

    public final double getElementDouble() throws IOException {
        return this.dinPayload.readDouble();
    }

    public final double[] getElementDoubleArray() throws IOException {
        int n = this.dinPayload.readInt();
        double[] dArray = new double[n];
        for (int i = 0; i < n; ++i) {
            dArray[i] = this.dinPayload.readDouble();
        }
        return dArray;
    }

    public final String getElementString() throws IOException {
        return this.dinPayload.readUTF();
    }

    public final String[] getElementStringArray() throws IOException {
        int n = this.dinPayload.readInt();
        String[] stringArray = new String[n];
        for (int i = 0; i < n; ++i) {
            stringArray[i] = this.dinPayload.readUTF();
        }
        return stringArray;
    }

    public final byte[] getEncodedContent() throws DSINonFatalException, IOException {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        short s = this.sidVersion;
        this.sidVersion = (short) 257;
        if (false == encodeContent(dataOutputStream)) {
            this.sidVersion = s;
            throw new DSINonFatalException();
        }
        this.sidVersion = s;
        return byteArrayOutputStream.toByteArray();
    }

    public final boolean encodeContent(DataOutputStream dataOutputStream) throws DSINonFatalException, IOException {
        if (null != dataOutputStream) {
            int n;
            this.nbrOfElements = (short)this.dsiElements.size();
            if (258 == this.sidVersion) {
                if (0 == this.packetIndex) {
                    this.outByteArray.reset();
                    for (n = 0; n < this.nbrOfElements; ++n) {
                        DSIElementImpl.encodeElement((DSIElementImpl)this.dsiElements.get(n), this.outPayload);
                    }
                    this.payloadToSend = this.outByteArray.size();
                }
            } else {
                this.outByteArray.reset();
                for (n = 0; n < this.nbrOfElements; ++n) {
                    DSIElementImpl.encodeElement((DSIElementImpl)this.dsiElements.get(n), this.outPayload);
                }
                this.payloadToSend = 0;
            }
            if (null != this.outPayload) {
                n = this.outByteArray.size();
                byte[] byArray = this.outByteArray.toByteArray();
                if (258 == this.sidVersion) {
                    byte[] byArray2 = this.outByteArray.toByteArray();
                    int n2 = this.maxPacketLength - this.getHeaderSize() - 2;
                    byte by = 0;
                    if (0 != this.outByteArray.size() % n2) {
                        by = (byte)(this.outByteArray.size() / n2 + 1);
                    } else {
                        by = (byte)(this.outByteArray.size() / n2);
                    }
                    if (0 == by) {
                        by = (byte)(by + 1);
                    }
                    if (this.outByteArray.size() > n2) {
                        n = this.payloadToSend <= n2 ? this.payloadToSend : n2;
                        byArray = new byte[n];
                        System.arraycopy((Object)byArray2, (int)(this.packetIndex * n2), (Object)byArray, (int)0, (int)n);
                    } else {
                        n = this.outByteArray.size();
                        byArray = byArray2;
                    }
                    ++this.packetIndex;
                    this.setPacketIndex((byte)this.packetIndex);
                    this.setPacketSum((byte)by);
                    this.payloadToSend -= n;
                    if (0 >= this.payloadToSend) {
                        this.packetIndex = 0;
                    }
                }
                dataOutputStream.writeShort((int)23130);
                dataOutputStream.writeShort((int)258);
                dataOutputStream.writeShort((int)this.componentType);
                dataOutputStream.writeShort((int)this.instanceNumber);
                dataOutputStream.writeShort((int)this.processType);
                dataOutputStream.writeShort((int)this.subType);
                dataOutputStream.writeInt((int)this.handle);
                if (258 == this.sidVersion) {
                    dataOutputStream.writeByte((int)this.actPackage);
                    dataOutputStream.writeByte((int)this.sumPackage);
                    dataOutputStream.writeLong((long)this.timestamp);
                    dataOutputStream.writeShort((int)this.reserved);
                    dataOutputStream.writeInt((int)n);
                } else {
                    dataOutputStream.writeInt((int)(n + 2));
                    dataOutputStream.writeShort((int)this.nbrOfElements);
                }
                dataOutputStream.write(byArray);
                dataOutputStream.writeShort((int)-23131);
            }
            return 0 >= this.payloadToSend;
        }
        throw new DSINonFatalException((String)"encoding failed - reference to data output stream is null");
    }

    private String getHexString(final byte b) {
        int n = b;
        if (0 > n) {
            n += 256;
        }
        String s = Integer.toHexString(n).toUpperCase();
        if (2 > s.length()) {
            s = "0" + s;
        }
        return "0x" + s;
    }

    private String getHexString(final short n) {
        int n2 = n;
        if (0 > n2) {
            n2 += 65536;
        }
        String s = Integer.toHexString(n2).toUpperCase();
        if (4 > s.length()) {
            s = "0" + s;
        }
        return "0x" + s;
    }

    public final void decodeHeader(DataInputStream dataInputStream) throws IOException, DSINonFatalException {
        this.reset();
        if (null == dataInputStream) {
            return;
        }
        byte by = dataInputStream.readByte();
        if (90 != by) {
            throw new DSINonFatalException("decoding stream header failed - wrong magic part 1 (0x5A != " + this.getHexString(by) + ")");
        }
        byte by2 = dataInputStream.readByte();
        if (90 != by2) {
            throw new DSINonFatalException("decoding stream header failed - wrong magic part 2 (0x5A 0x5A != " + this.getHexString(by) + " " + this.getHexString(by2) + ")");
        }
        byte by3 = dataInputStream.readByte();
        if (1 != by3 && 1 != by3) {
            throw new DSINonFatalException("decoding stream header failed - wrong major version (needed : " + this.getHexString((short)258) + " or " + this.getHexString((short)257) + " - major version in stream is " + this.getHexString(by3) + ")");
        }
        byte by4 = dataInputStream.readByte();
        if (2 != by4 && 1 != by4) {
            throw new DSINonFatalException("decoding stream header failed - wrong minor version (needed : " + this.getHexString((short)258) + " or " + this.getHexString((short)257) + " - minor version in stream is " + this.getHexString(by4) + ")");
        }
        this.sidVersion = (short)((short)by3 << 8 | (short)by4);
        this.setComponentType(dataInputStream.readShort());
        this.setInstanceNumber(dataInputStream.readShort());
        this.processType = dataInputStream.readShort();
        this.subType = dataInputStream.readShort();
        this.handle = dataInputStream.readInt();
        if (258 == this.sidVersion) {
            this.actPackage = dataInputStream.readByte();
            this.sumPackage = dataInputStream.readByte();
            this.timestamp = dataInputStream.readLong();
            this.reserved = dataInputStream.readShort();
            this.sizeOfPayload = dataInputStream.readInt();
        } else {
            this.sizeOfPayload = dataInputStream.readInt();
            this.nbrOfElements = dataInputStream.readShort();
        }
    }

    public int getHeaderSize() {
        int n = 0;
        if (258 == this.sidVersion) {
            n = 32;
        } else {
            n = 22;
        }
        return n;
    }

    public static short getHeaderMagic() {
        return 23130;
    }

    public int getSizeOfPayload() {
        return this.sizeOfPayload;
    }

    public void setSizeOfPayload(int n) {
        this.sizeOfPayload = n;
    }

    public byte getPacketIndex() {
        return this.actPackage;
    }

    public void setPacketIndex(byte by) {
        this.actPackage = by;
    }

    public byte getPacketSum() {
        return this.sumPackage;
    }

    public void setPacketSum(byte by) {
        this.sumPackage = by;
    }

    public long getTimeStamp() {
        return this.timestamp;
    }

    public void setTimeStamp(long l) {
        this.timestamp = l;
    }

    public short getReserved() {
        return this.reserved;
    }

    public void decodePayload(DataInputStream dataInputStream) throws DSINonFatalException, IOException {
        byte[] byArray = new byte[this.sizeOfPayload];
        dataInputStream.read(byArray, 0, this.sizeOfPayload);
    }

    public final void decodeFooter(DataInputStream dataInputStream) throws DSINonFatalException, IOException {
        try {
            short s = dataInputStream.readShort();
            if (-23131 != s) {
                throw new DSINonFatalException(this.getShortInfo() + " decoding stream failed - wrong end magic");
            }
        }
        catch (EOFException eOFException) {
            throw new IOException(this.getShortInfo() + " decoding stream failed - no more data available!");
        }
    }

    public final void decodeContent(DataInputStream dataInputStream) throws DSINonFatalException, IOException {
        this.decodeHeader(dataInputStream);
        this.decodePayload(dataInputStream);
        this.decodeFooter(dataInputStream);
        this.reset();
    }

    public byte[] getMessageDataWOHeader() {
        return this.readMessageDataWOHeader;
    }

    public void setMessageDataWOHeader(byte[] byArray) {
        this.readMessageDataWOHeader = byArray;
    }

    public final void readMessage(DataInputStream dataInputStream) throws DSINonFatalException, IOException {
        try {
            this.decodeHeader((DataInputStream)dataInputStream);
            int n = 0;
            if (258 == this.sidVersion) {
                n = this.sizeOfPayload;
            } else {
                n = this.sizeOfPayload - 2;
            }
            this.readMessageDataWOHeader = new byte[n];
            int n2 = 0;
            int n3 = 0;
            do {
                ++n3;
            } while ((n2 += dataInputStream.read(this.readMessageDataWOHeader, n2, n - n2)) < n);
            dataInputStream.readShort();
            this.hasMessageBeenRead = true;
        }
        catch (IOException iOException) {
            if (iOException instanceof InterruptedIOException) {
                throw iOException;
            }
            if (iOException instanceof SocketException) {
                throw iOException;
            }
            if (iOException instanceof EOFException) {
                throw iOException;
            }
            throw new DSINonFatalException((String)"reading stream failed - payload to small");
        }
    }

    public final boolean decodeReadMessage() throws DSINonFatalException, DSIFatalException, IOException {
        boolean bl = true;
        if (this.hasMessageBeenRead) {
            this.binPayload = new ByteArrayInputStream(this.readMessageDataWOHeader);
            this.dinPayload = new DataInputStream(this.binPayload);
            this.readMessageDataWOHeader = null;
            this.hasMessageBeenRead = false;
        } else {
            bl = false;
        }
        return bl;
    }

    public final boolean isValid() {
        if (0 == this.componentType && 0 == this.processType) {
            return false;
        }
        return true;
    }

    public final String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("\ncomponent type       : ");
        stringWriter.write(String.valueOf(this.componentType));
        stringWriter.write("\ninstance number      : ");
        stringWriter.write(String.valueOf(this.instanceNumber));
        stringWriter.write("\nprocess type         : ");
        stringWriter.write(String.valueOf(this.processType));
        stringWriter.write("\nsub type             : ");
        stringWriter.write(String.valueOf(this.subType));
        stringWriter.write("\nhandle               : ");
        stringWriter.write(String.valueOf(this.handle));
        stringWriter.write("\npayloadsize          : ");
        stringWriter.write(String.valueOf(this.sizeOfPayload));
        stringWriter.write("\nsequence number      : ");
        stringWriter.write(String.valueOf(this.seq));
        if (null == this.dsiElements) {
            stringWriter.write("\nno elements");
        } else {
            stringWriter.write("\nnumber of elements   : ");
            stringWriter.write(String.valueOf(this.dsiElements.size()));
            for (int i = 0; i < this.dsiElements.size(); ++i) {
                stringWriter.write("\n element             : ");
                stringWriter.write(((DSIElementImpl)this.dsiElements.get(i)).toString());
            }
        }
        return stringWriter.toString();
    }

    public final String getShortInfo() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("[ct:");
        stringWriter.write(String.valueOf(this.componentType));
        stringWriter.write("/i:");
        stringWriter.write(String.valueOf(this.instanceNumber));
        stringWriter.write("/pt:");
        stringWriter.write(String.valueOf(this.processType));
        stringWriter.write("/st:");
        stringWriter.write(String.valueOf(this.subType));
        stringWriter.write("/h:");
        stringWriter.write(String.valueOf(this.handle));
        stringWriter.write("/n:");
        stringWriter.write(String.valueOf(this.sizeOfPayload));
        stringWriter.write("/sq:");
        stringWriter.write(String.valueOf(this.seq));
        stringWriter.write("]");
        return stringWriter.toString();
    }

    public void setPayload(byte[] byArray) {
        this.sizeOfPayload = byArray.length;
        this.payloadAsBinary = new ByteArrayOutputStream();
        try {
            this.payloadAsBinary.write(byArray);
        }
        catch (IOException iOException) {
            iOException.printStackTrace();
        }
    }

    public byte[] toByteArray() {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        DataOutputStream dataOutputStream = new DataOutputStream(byteArrayOutputStream);
        try {
            dataOutputStream.writeShort(this.getMagic());
            dataOutputStream.writeShort(this.getVersion());
            dataOutputStream.writeShort(this.getComponentType());
            dataOutputStream.writeShort((short)this.getInstanceNumber());
            dataOutputStream.writeShort(this.getProcessType());
            dataOutputStream.writeShort(this.getSubType());
            dataOutputStream.writeInt(this.getHandle());
            dataOutputStream.writeInt(this.getSizeOfPayload());
            byte[] byArray = this.getMessageDataWOHeader();
            if (null != byArray) {
                dataOutputStream.write(byArray);
            } else if (0 < this.getSizeOfPayload()) {
                System.err.println("error : (DSIStream::toByteArray) failed writing stream data to byte array!");
            }
            return byteArrayOutputStream.toByteArray();
        }
        catch (IOException iOException) {
            return null;
        }
    }

    public DataInputStream getPayloadDataInputStream() {
        return this.dinPayload;
    }

    public byte getActPackage() {
        return this.actPackage;
    }

    public byte getSumPackage() {
        return this.sumPackage;
    }

    protected boolean checkSize(int n) {
        if (null != this.outByteArray && this.outByteArray.size() > n) {
            return false;
        }
        if (null != this.outByteArrayStreamElement && this.outByteArrayStreamElement.size() > n) {
            return false;
        }
        if (null != this.payloadAsBinary && this.payloadAsBinary.size() > n) {
            return false;
        }
        return true;
    }

    protected String getStatus() {
        String string = "seq:" + this.seq + " / mem:" + (null == this.outByteArray ? 0 : this.outByteArray.size() / 1024) + "|" + (null == this.outByteArrayStreamElement ? 0 : this.outByteArrayStreamElement.size() / 1024) + "|" + (null == this.payloadAsBinary ? 0 : this.payloadAsBinary.size() / 1024) + " / check(8129):" + this.checkSize(8129);
        return string;
    }

    public String toStringAnalyse() {
        String string = "analyzing DSIStream - ";
        string = string + "elements:" + this.dsiElements.size() + " ";
        return string;
    }
}

