/*
 * Decompiled with CFR 0.152.
 */
package java.io;

import com.ibm.oti.util.IdentityHashtable;
import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.EmulatedFields;
import java.io.EmulatedFieldsForDumping;
import java.io.Externalizable;
import java.io.IOException;
import java.io.InvalidClassException;
import java.io.NotActiveException;
import java.io.NotSerializableException;
import java.io.ObjectOutput;
import java.io.ObjectStreamClass;
import java.io.ObjectStreamConstants;
import java.io.ObjectStreamException;
import java.io.ObjectStreamField;
import java.io.OutputStream;
import java.io.StreamCorruptedException;
import java.lang.reflect.AccessibleObject;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.security.AccessController;
import java.security.Permission;
import java.security.PrivilegedAction;

public class ObjectOutputStream
extends OutputStream
implements ObjectOutput,
ObjectStreamConstants {
    private int nestedLevels;
    private DataOutputStream output;
    private boolean enableReplace;
    private DataOutputStream primitiveTypes;
    private ByteArrayOutputStream primitiveTypesBuffer;
    private IdentityHashtable objectsWritten;
    private int currentHandle;
    private Object currentObject;
    private ObjectStreamClass currentClass;
    private int protocolVersion;
    private StreamCorruptedException nestedException;
    private EmulatedFieldsForDumping currentPutField;
    private boolean subclassOverridingImplementation;
    private IdentityHashtable writeReplaceCache;

    protected ObjectOutputStream() throws IOException, SecurityException {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission((Permission)ObjectStreamConstants.SUBCLASS_IMPLEMENTATION_PERMISSION);
        }
        this.subclassOverridingImplementation = true;
    }

    public ObjectOutputStream(OutputStream outputStream) throws IOException {
        this.output = outputStream instanceof DataOutputStream ? (DataOutputStream)outputStream : new DataOutputStream((OutputStream)outputStream);
        this.enableReplace = false;
        this.protocolVersion = 2;
        this.subclassOverridingImplementation = false;
        this.writeReplaceCache = new IdentityHashtable();
        this.resetState();
        this.nestedException = new StreamCorruptedException();
        this.primitiveTypes = this.output;
        this.writeStreamHeader();
        this.primitiveTypes = null;
    }

    protected void annotateClass(Class clazz) throws IOException {
    }

    protected void annotateProxyClass(Class clazz) throws IOException {
    }

    private void checkWritePrimitiveTypes() throws IOException {
        if (this.primitiveTypes == null) {
            this.primitiveTypesBuffer = new ByteArrayOutputStream((int)128);
            this.primitiveTypes = new DataOutputStream((OutputStream)this.primitiveTypesBuffer);
        }
    }

    public void close() throws IOException {
        this.flush();
        this.output.close();
    }

    private void computePutField() {
        this.currentPutField = new EmulatedFieldsForDumping((ObjectStreamClass)this.currentClass);
    }

    public void defaultWriteObject() throws IOException {
        if (this.currentObject == null) {
            throw new NotActiveException();
        }
        this.writeFieldValues((Object)this.currentObject, (ObjectStreamClass)this.currentClass);
    }

    protected void drain() throws IOException {
        if (this.primitiveTypes == null) {
            return;
        }
        int n = 0;
        byte[] byArray = this.primitiveTypesBuffer.toByteArray();
        while (n < byArray.length) {
            int n2;
            int n3 = n2 = byArray.length - n > 1024 ? 1024 : byArray.length - n;
            if (n2 < 256) {
                this.output.writeByte((int)119);
                this.output.writeByte((int)((byte)n2));
            } else {
                this.output.writeByte((int)122);
                this.output.writeInt((int)n2);
            }
            this.output.write((byte[])byArray, (int)n, (int)n2);
            n += n2;
        }
        this.primitiveTypes = null;
        this.primitiveTypesBuffer = null;
    }

    private Integer dumpCycle(Object object) throws IOException {
        Integer n = this.registeredObjectHandleFor((Object)object);
        if (n != null) {
            this.writeCyclicReference((Integer)n);
            return n;
        }
        return null;
    }

    protected boolean enableReplaceObject(boolean bl) throws SecurityException {
        SecurityManager securityManager;
        if (bl && (securityManager = System.getSecurityManager()) != null) {
            securityManager.checkPermission((Permission)ObjectStreamConstants.SUBSTITUTION_PERMISSION);
        }
        boolean bl2 = this.enableReplace;
        this.enableReplace = bl;
        return bl2;
    }

    public void flush() throws IOException {
        this.drain();
        this.output.flush();
    }

    private static native boolean getFieldBool(Object var0, Class var1, String var2);

    private static native byte getFieldByte(Object var0, Class var1, String var2);

    private static native char getFieldChar(Object var0, Class var1, String var2);

    private static native double getFieldDouble(Object var0, Class var1, String var2);

    private static native float getFieldFloat(Object var0, Class var1, String var2);

    private static native int getFieldInt(Object var0, Class var1, String var2);

    private static native long getFieldLong(Object var0, Class var1, String var2);

    private static native Object getFieldObj(Object var0, Class var1, String var2, String var3);

    private static native short getFieldShort(Object var0, Class var1, String var2);

    private int nextHandle() {
        return this.currentHandle++;
    }

    public PutField putFields() throws IOException {
        if (this.currentObject != null) {
            if (this.currentPutField == null) {
                this.computePutField();
            }
            return this.currentPutField;
        }
        throw new NotActiveException();
    }

    private Integer registeredObjectHandleFor(Object object) {
        return (Integer)this.objectsWritten.get((Object)object);
    }

    private Integer registerObjectWritten(Object object) {
        Integer n = new Integer((int)this.nextHandle());
        this.registerObjectWritten((Object)object, (Integer)n);
        return n;
    }

    private void registerObjectWritten(Object object, Integer n) {
        this.objectsWritten.put((Object)object, (Object)n);
    }

    protected Object replaceObject(Object object) throws IOException {
        return object;
    }

    public void reset() throws IOException {
        this.drain();
        this.output.writeByte((int)121);
        this.resetState();
    }

    private void resetSeenObjects() {
        this.objectsWritten = new IdentityHashtable();
        this.currentHandle = 0x7E0000;
    }

    private void resetState() {
        this.resetSeenObjects();
        this.nestedLevels = 0;
    }

    public void useProtocolVersion(int n) throws IOException {
        this.protocolVersion = n;
    }

    public void write(byte[] byArray) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.write((byte[])byArray);
    }

    public void write(byte[] byArray, int n, int n2) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.write((byte[])byArray, (int)n, (int)n2);
    }

    public void write(int n) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.write((int)n);
    }

    public void writeBoolean(boolean bl) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeBoolean((boolean)bl);
    }

    public void writeByte(int n) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeByte((int)n);
    }

    public void writeBytes(String string) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeBytes((String)string);
    }

    public void writeChar(int n) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeChar((int)n);
    }

    public void writeChars(String string) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeChars((String)string);
    }

    private Integer writeClassDesc(ObjectStreamClass objectStreamClass, boolean bl) throws IOException {
        if (objectStreamClass == null) {
            this.writeNull();
            return null;
        }
        Integer n = null;
        if (!bl) {
            n = this.dumpCycle((Object)objectStreamClass);
        }
        if (n == null) {
            Class clazz = objectStreamClass.forClass();
            n = this.registerObjectWritten((Object)objectStreamClass);
            if (Proxy.isProxyClass((Class)clazz)) {
                this.output.writeByte((int)125);
                Class[] classArray = clazz.getInterfaces();
                this.output.writeInt((int)classArray.length);
                int n2 = 0;
                while (n2 < classArray.length) {
                    this.output.writeUTF((String)classArray[n2].getName());
                    ++n2;
                }
                this.annotateProxyClass((Class)clazz);
                this.output.writeByte((int)120);
                Class clazz2 = java.lang.reflect.Proxy.class;
                this.writeClassDescForClass((Class)clazz2);
                return n;
            }
            this.output.writeByte((int)114);
            if (this.protocolVersion == 1) {
                this.writeNewClassDesc((ObjectStreamClass)objectStreamClass);
            } else {
                this.primitiveTypes = this.output;
                this.writeClassDescriptor((ObjectStreamClass)objectStreamClass);
                this.primitiveTypes = null;
            }
            this.annotateClass((Class)clazz);
            this.drain();
            this.output.writeByte((int)120);
            this.writeClassDesc((ObjectStreamClass)objectStreamClass.getSuperclass(), (boolean)false);
        }
        return n;
    }

    private Integer writeClassDescForClass(Class clazz) throws IOException {
        return this.writeClassDesc((ObjectStreamClass)ObjectStreamClass.lookup((Class)clazz), (boolean)false);
    }

    private void writeCyclicReference(Integer n) throws IOException {
        this.output.writeByte((int)113);
        this.output.writeInt((int)n.intValue());
    }

    public void writeDouble(double d) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeDouble((double)d);
    }

    private void writeFieldDescriptors(ObjectStreamClass objectStreamClass, boolean bl) throws IOException {
        Class clazz = objectStreamClass.forClass();
        ObjectStreamField[] objectStreamFieldArray = (ObjectStreamField[])null;
        int n = 0;
        if (!bl && clazz != ObjectStreamClass.STRINGCLASS) {
            objectStreamFieldArray = objectStreamClass.fields();
            n = objectStreamFieldArray.length;
        }
        this.output.writeShort((int)n);
        int n2 = 0;
        while (n2 < n) {
            ObjectStreamField objectStreamField = objectStreamFieldArray[n2];
            this.output.writeByte((int)objectStreamField.getTypeCode());
            this.output.writeUTF((String)objectStreamField.getName());
            if (!objectStreamField.isPrimitive()) {
                this.writeObject((Object)objectStreamField.getTypeString());
            }
            ++n2;
        }
    }

    public void writeFields() throws IOException {
        if (this.currentPutField == null) {
            throw new NotActiveException();
        }
        this.writeFieldValues((EmulatedFieldsForDumping)this.currentPutField);
    }

    private void writeFieldValues(EmulatedFieldsForDumping emulatedFieldsForDumping) throws IOException {
        EmulatedFields emulatedFields = emulatedFieldsForDumping.emulatedFields();
        EmulatedFields.ObjectSlot[] objectSlotArray = emulatedFields.slots();
        int n = 0;
        while (n < objectSlotArray.length) {
            EmulatedFields.ObjectSlot objectSlot = objectSlotArray[n];
            Object object = objectSlot.getFieldValue();
            Class clazz = objectSlot.getField().getType();
            if (clazz == Integer.TYPE) {
                this.output.writeInt((int)(object != null ? ((Integer)object).intValue() : 0));
            } else if (clazz == Byte.TYPE) {
                this.output.writeByte((int)(object != null ? (int)((Byte)object).byteValue() : 0));
            } else if (clazz == Character.TYPE) {
                this.output.writeChar((int)(object != null ? (int)((Character)object).charValue() : 0));
            } else if (clazz == Short.TYPE) {
                this.output.writeShort((int)(object != null ? (int)((Short)object).shortValue() : 0));
            } else if (clazz == Boolean.TYPE) {
                this.output.writeBoolean((boolean)(object != null ? ((Boolean)object).booleanValue() : false));
            } else if (clazz == Long.TYPE) {
                this.output.writeLong((long)(object != null ? ((Long)object).longValue() : 0L));
            } else if (clazz == Float.TYPE) {
                this.output.writeFloat((float)(object != null ? ((Float)object).floatValue() : 0.0f));
            } else if (clazz == Double.TYPE) {
                this.output.writeDouble((double)(object != null ? ((Double)object).doubleValue() : 0.0));
            } else {
                this.writeObject((Object)object);
            }
            ++n;
        }
    }

    private void writeFieldValues(Object object, ObjectStreamClass objectStreamClass) throws IOException {
        ObjectStreamField[] objectStreamFieldArray = objectStreamClass.fields();
        Class clazz = objectStreamClass.forClass();
        int n = 0;
        while (n < objectStreamFieldArray.length) {
            block14: {
                try {
                    ObjectStreamField objectStreamField = objectStreamFieldArray[n];
                    if (objectStreamField.isPrimitive()) {
                        switch (objectStreamField.getTypeCode()) {
                            case 'B': {
                                this.output.writeByte((int)ObjectOutputStream.getFieldByte((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'C': {
                                this.output.writeChar((int)ObjectOutputStream.getFieldChar((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'D': {
                                this.output.writeDouble((double)ObjectOutputStream.getFieldDouble((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'F': {
                                this.output.writeFloat((float)ObjectOutputStream.getFieldFloat((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'I': {
                                this.output.writeInt((int)ObjectOutputStream.getFieldInt((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'J': {
                                this.output.writeLong((long)ObjectOutputStream.getFieldLong((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'S': {
                                this.output.writeShort((int)ObjectOutputStream.getFieldShort((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            case 'Z': {
                                this.output.writeBoolean((boolean)ObjectOutputStream.getFieldBool((Object)object, (Class)clazz, (String)objectStreamField.getName()));
                                break block14;
                            }
                            default: {
                                throw new IOException((String)Msg.getString((String)"K00d5", (char)objectStreamField.getTypeCode()));
                            }
                        }
                    }
                    Object object2 = ObjectOutputStream.getFieldObj((Object)object, (Class)clazz, (String)objectStreamField.getName(), (String)objectStreamField.getTypeString());
                    this.writeObject((Object)object2);
                }
                catch (NoSuchFieldError noSuchFieldError) {
                    throw new InvalidClassException((String)objectStreamClass.getName());
                }
            }
            ++n;
        }
    }

    public void writeFloat(float f) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeFloat((float)f);
    }

    private void writeHierarchy(Object object, ObjectStreamClass objectStreamClass) throws IOException, NotActiveException {
        if (object != null) {
            if (objectStreamClass.getSuperclass() != null) {
                this.writeHierarchy((Object)object, (ObjectStreamClass)objectStreamClass.getSuperclass());
            }
            this.currentObject = object;
            this.currentClass = objectStreamClass;
            boolean bl = false;
            Class clazz = objectStreamClass.forClass();
            try {
                Method method = ObjectStreamClass.getPrivateWriteObjectMethod((Class)clazz);
                if (method != null) {
                    AccessController.doPrivileged((PrivilegedAction)new PriviAction((AccessibleObject)method));
                    try {
                        method.invoke((Object)object, (Object[])new Object[]{this});
                        bl = true;
                    }
                    catch (InvocationTargetException invocationTargetException) {
                        Throwable throwable = invocationTargetException.getTargetException();
                        if (throwable instanceof RuntimeException) {
                            throw (RuntimeException)throwable;
                        }
                        if (throwable instanceof Error) {
                            throw (Error)throwable;
                        }
                        throw (IOException)throwable;
                    }
                    catch (IllegalAccessException illegalAccessException) {
                        throw new RuntimeException((String)illegalAccessException.toString());
                    }
                }
                if (bl) {
                    this.drain();
                    this.output.writeByte((int)120);
                }
                this.defaultWriteObject();
            }
            finally {
                this.currentObject = null;
                this.currentClass = null;
                this.currentPutField = null;
            }
        } else {
            throw new NotActiveException();
        }
    }

    public void writeInt(int n) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeInt((int)n);
    }

    public void writeLong(long l) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeLong((long)l);
    }

    /*
     * Enabled force condition propagation
     * Lifted jumps to return sites
     */
    private Integer writeNewArray(Object object, Class clazz, Class clazz2) throws IOException {
        this.output.writeByte((int)117);
        this.writeClassDescForClass((Class)clazz);
        Integer n = this.registerObjectWritten((Object)object);
        if (clazz2.isPrimitive()) {
            if (clazz2 == Integer.TYPE) {
                int[] nArray = (int[])object;
                this.output.writeInt((int)nArray.length);
                int n2 = 0;
                while (n2 < nArray.length) {
                    this.output.writeInt((int)nArray[n2]);
                    ++n2;
                }
                return n;
            } else if (clazz2 == Byte.TYPE) {
                byte[] byArray = (byte[])object;
                this.output.writeInt((int)byArray.length);
                this.output.write((byte[])byArray, (int)0, (int)byArray.length);
                return n;
            } else if (clazz2 == Character.TYPE) {
                char[] cArray = (char[])object;
                this.output.writeInt((int)cArray.length);
                int n3 = 0;
                while (n3 < cArray.length) {
                    this.output.writeChar((int)cArray[n3]);
                    ++n3;
                }
                return n;
            } else if (clazz2 == Short.TYPE) {
                short[] sArray = (short[])object;
                this.output.writeInt((int)sArray.length);
                int n4 = 0;
                while (n4 < sArray.length) {
                    this.output.writeShort((int)sArray[n4]);
                    ++n4;
                }
                return n;
            } else if (clazz2 == Boolean.TYPE) {
                boolean[] blArray = (boolean[])object;
                this.output.writeInt((int)blArray.length);
                int n5 = 0;
                while (n5 < blArray.length) {
                    this.output.writeBoolean((boolean)blArray[n5]);
                    ++n5;
                }
                return n;
            } else if (clazz2 == Long.TYPE) {
                long[] lArray = (long[])object;
                this.output.writeInt((int)lArray.length);
                int n6 = 0;
                while (n6 < lArray.length) {
                    this.output.writeLong((long)lArray[n6]);
                    ++n6;
                }
                return n;
            } else if (clazz2 == Float.TYPE) {
                float[] fArray = (float[])object;
                this.output.writeInt((int)fArray.length);
                int n7 = 0;
                while (n7 < fArray.length) {
                    this.output.writeFloat((float)fArray[n7]);
                    ++n7;
                }
                return n;
            } else {
                if (clazz2 != Double.TYPE) throw new InvalidClassException((String)Msg.getString((String)"K00d7", (Object)clazz.getName()));
                double[] dArray = (double[])object;
                this.output.writeInt((int)dArray.length);
                int n8 = 0;
                while (n8 < dArray.length) {
                    this.output.writeDouble((double)dArray[n8]);
                    ++n8;
                }
            }
            return n;
        } else {
            Object[] objectArray = (Object[])object;
            this.output.writeInt((int)objectArray.length);
            int n9 = 0;
            while (n9 < objectArray.length) {
                this.writeObject((Object)objectArray[n9]);
                ++n9;
            }
        }
        return n;
    }

    private Integer writeNewClass(Class clazz) throws IOException {
        this.output.writeByte((int)118);
        this.writeClassDesc((ObjectStreamClass)ObjectStreamClass.lookupStreamClass((Class)clazz), (boolean)false);
        return this.registerObjectWritten((Object)clazz);
    }

    private void writeNewClassDesc(ObjectStreamClass objectStreamClass) throws IOException {
        this.output.writeUTF((String)objectStreamClass.getName());
        this.output.writeLong((long)objectStreamClass.getSerialVersionUID());
        byte by = objectStreamClass.getFlags();
        boolean bl = false;
        bl = ObjectStreamClass.isExternalizable((Class)objectStreamClass.forClass());
        if (this.protocolVersion != 1 && bl) {
            by = (byte)(by | 8);
        }
        this.output.writeByte((int)by);
        this.writeFieldDescriptors((ObjectStreamClass)objectStreamClass, (boolean)bl);
    }

    protected void writeClassDescriptor(ObjectStreamClass objectStreamClass) throws IOException {
        this.writeNewClassDesc((ObjectStreamClass)objectStreamClass);
    }

    private void writeNewException(Exception exception) throws IOException {
        this.output.writeByte((int)123);
        this.resetSeenObjects();
        this.writeObjectInternal((Object)exception, (boolean)false, (boolean)false, (boolean)false);
        this.resetSeenObjects();
    }

    private void checkSerializable(Class clazz, boolean bl) throws IOException {
        boolean bl2 = ObjectStreamClass.isSerializable((Class)clazz);
        if (!bl && !bl2) {
            throw new NotSerializableException((String)clazz.getName());
        }
    }

    private Integer writeNewObject(Object object, Class clazz, boolean bl) throws IOException {
        EmulatedFieldsForDumping emulatedFieldsForDumping = this.currentPutField;
        this.currentPutField = null;
        boolean bl2 = ObjectStreamClass.isExternalizable((Class)clazz);
        this.checkSerializable((Class)clazz, (boolean)bl2);
        this.output.writeByte((int)115);
        this.writeClassDescForClass((Class)clazz);
        Integer n = this.registerObjectWritten((Object)object);
        this.currentObject = object;
        this.currentClass = ObjectStreamClass.lookup((Class)clazz);
        try {
            if (bl2) {
                boolean bl3;
                boolean bl4 = bl3 = this.protocolVersion == 1;
                if (bl3) {
                    this.primitiveTypes = this.output;
                }
                ((Externalizable)object).writeExternal((ObjectOutput)this);
                if (bl3) {
                    this.primitiveTypes = null;
                } else {
                    this.drain();
                    this.output.writeByte((int)120);
                }
            } else {
                this.writeHierarchy((Object)object, (ObjectStreamClass)this.currentClass);
            }
        }
        finally {
            this.currentObject = null;
            this.currentClass = null;
            this.currentPutField = emulatedFieldsForDumping;
        }
        return n;
    }

    private Integer writeNewString(String string) throws IOException {
        long l = this.output.countUTFBytes((String)string);
        if (l <= 65535L) {
            this.output.writeByte((int)116);
            this.output.writeShort((int)((short)((int)l)));
        } else {
            this.output.writeByte((int)124);
            this.output.writeLong((long)l);
        }
        this.output.writeUTFBytes((String)string, (long)l);
        return this.registerObjectWritten((Object)string);
    }

    private void writeNull() throws IOException {
        this.output.writeByte((int)112);
    }

    public final void writeObject(Object object) throws IOException {
        this.writeObject((Object)object, (boolean)false);
    }

    private void writeObject(Object object, boolean bl) throws IOException {
        boolean bl2;
        boolean bl3 = bl2 = this.primitiveTypes == this.output;
        if (bl2) {
            this.primitiveTypes = null;
        }
        if (this.subclassOverridingImplementation && !bl) {
            this.writeObjectOverride((Object)object);
        } else {
            try {
                this.drain();
                this.writeObjectInternal((Object)object, (boolean)bl, (boolean)true, (boolean)true);
                if (bl2) {
                    this.primitiveTypes = this.output;
                }
            }
            catch (IOException iOException) {
                if (this.nestedLevels == 0 && iOException != this.nestedException) {
                    try {
                        this.writeNewException((Exception)iOException);
                    }
                    catch (IOException iOException2) {
                        this.nestedException.fillInStackTrace();
                        throw this.nestedException;
                    }
                }
                throw iOException;
            }
        }
    }

    private Integer writeObjectInternal(Object object, boolean bl, boolean bl2, boolean bl3) throws IOException {
        if (object == null) {
            this.writeNull();
            return null;
        }
        Integer n = null;
        if (!bl && (n = this.dumpCycle((Object)object)) != null) {
            return n;
        }
        Class clazz = object.getClass();
        ++this.nestedLevels;
        try {
            Object object2;
            Object object3;
            if (clazz == ObjectStreamClass.CLASSCLASS) {
                Integer n2 = this.writeNewClass((Class)((Class)object));
                return n2;
            }
            if (clazz == ObjectStreamClass.OBJECTSTREAMCLASSCLASS) {
                Integer n3 = this.writeClassDesc((ObjectStreamClass)((ObjectStreamClass)object), (boolean)bl);
                return n3;
            }
            if (bl2 && (object3 = this.writeReplaceCache.get((Object)clazz)) != this) {
                if (object3 == null) {
                    object2 = ObjectStreamClass.methodWriteReplace((Class)clazz);
                    if (object2 == null) {
                        this.writeReplaceCache.put((Object)clazz, (Object)this);
                        object3 = null;
                    } else {
                        boolean bl4 = ObjectStreamClass.isExternalizable((Class)clazz);
                        this.checkSerializable((Class)clazz, (boolean)bl4);
                        AccessController.doPrivileged((PrivilegedAction)new PriviAction((AccessibleObject)object2));
                        this.writeReplaceCache.put((Object)clazz, (Object)object2);
                        object3 = object2;
                    }
                }
                if (object3 != null) {
                    try {
                        object2 = ((Method)object3).invoke((Object)object, null);
                    }
                    catch (IllegalAccessException illegalAccessException) {
                        object2 = object;
                    }
                    catch (InvocationTargetException invocationTargetException) {
                        Throwable throwable = invocationTargetException.getTargetException();
                        if (throwable instanceof ObjectStreamException) {
                            throw (ObjectStreamException)throwable;
                        }
                        if (throwable instanceof Error) {
                            throw (Error)throwable;
                        }
                        throw (RuntimeException)throwable;
                    }
                    if (object2 != object) {
                        Integer n4 = this.writeObjectInternal((Object)object2, (boolean)false, (boolean)false, (boolean)bl3);
                        if (n4 != null) {
                            this.registerObjectWritten((Object)object, (Integer)n4);
                        }
                        Integer n5 = n4;
                        return n5;
                    }
                }
            }
            if (this.enableReplace && bl3 && (object3 = this.replaceObject((Object)object)) != object) {
                object2 = this.writeObjectInternal((Object)object3, (boolean)false, (boolean)bl2, (boolean)false);
                if (object2 != null) {
                    this.registerObjectWritten((Object)object, (Integer)object2);
                }
                Integer object4 = (Integer)object2;
                return object4;
            }
            if (clazz == ObjectStreamClass.STRINGCLASS) {
                Integer n6 = this.writeNewString((String)((String)object));
                return n6;
            }
            if (clazz.isArray()) {
                Integer n7 = this.writeNewArray((Object)object, (Class)clazz, (Class)clazz.getComponentType());
                return n7;
            }
            Integer n8 = this.writeNewObject((Object)object, (Class)clazz, (boolean)bl);
            return n8;
        }
        finally {
            --this.nestedLevels;
        }
    }

    protected void writeObjectOverride(Object object) throws IOException {
        throw new IOException();
    }

    public void writeShort(int n) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeShort((int)n);
    }

    protected void writeStreamHeader() throws IOException {
        this.output.writeShort((int)-21267);
        this.output.writeShort((int)5);
    }

    public void writeUTF(String string) throws IOException {
        this.checkWritePrimitiveTypes();
        this.primitiveTypes.writeUTF((String)string);
    }

    public static abstract class PutField {
        public abstract void put(String var1, boolean var2);

        public abstract void put(String var1, char var2);

        public abstract void put(String var1, byte var2);

        public abstract void put(String var1, short var2);

        public abstract void put(String var1, int var2);

        public abstract void put(String var1, long var2);

        public abstract void put(String var1, float var2);

        public abstract void put(String var1, double var2);

        public abstract void put(String var1, Object var2);

        public abstract void write(ObjectOutput var1) throws IOException;
    }
}

