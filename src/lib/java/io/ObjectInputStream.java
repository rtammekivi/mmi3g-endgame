// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import java.lang.reflect.Constructor;
import java.lang.reflect.Modifier;
import java.lang.reflect.Proxy;
import com.ibm.oti.vm.VM;
import java.lang.reflect.Array;
import java.lang.reflect.Method;
import java.lang.reflect.InvocationTargetException;
import java.security.PrivilegedAction;
import java.security.AccessController;
import java.lang.reflect.AccessibleObject;
import com.ibm.oti.util.PriviAction;
import java.util.Iterator;
import java.util.ArrayList;
import com.ibm.oti.util.Msg;
import java.security.Permission;
import com.ibm.oti.util.IdentityHashtable;
import java.util.Hashtable;

public class ObjectInputStream extends InputStream implements ObjectInput, ObjectStreamConstants
{
    private static InputStream emptyStream;
    private boolean hasPushbackTC;
    private byte pushbackTC;
    private int nestedLevels;
    private int currentHandle;
    private DataInputStream input;
    private DataInputStream primitiveTypes;
    private InputStream primitiveData;
    private boolean enableResolve;
    private Hashtable objectsRead;
    private Object currentObject;
    private ObjectStreamClass currentClass;
    private InputValidationDesc[] validations;
    private boolean subclassOverridingImplementation;
    private ClassLoader callerClassLoader;
    private boolean mustResolve;
    private Integer descriptorHandle;
    private IdentityHashtable readResolveCache;
    
    static {
        ObjectInputStream.emptyStream = new ByteArrayInputStream(new byte[0]);
    }
    
    protected ObjectInputStream() throws IOException, SecurityException {
        this.primitiveData = ObjectInputStream.emptyStream;
        this.mustResolve = true;
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission(ObjectStreamConstants.SUBCLASS_IMPLEMENTATION_PERMISSION);
        }
        this.subclassOverridingImplementation = true;
    }
    
    public ObjectInputStream(final InputStream inputStream) throws StreamCorruptedException, IOException {
        this.primitiveData = ObjectInputStream.emptyStream;
        this.mustResolve = true;
        this.input = (DataInputStream)((inputStream instanceof DataInputStream) ? inputStream : new DataInputStream(inputStream));
        this.primitiveTypes = new DataInputStream(this);
        this.enableResolve = false;
        this.subclassOverridingImplementation = false;
        this.readResolveCache = new IdentityHashtable();
        this.resetState();
        this.nestedLevels = 0;
        this.primitiveData = this.input;
        this.readStreamHeader();
        this.primitiveData = ObjectInputStream.emptyStream;
    }
    
    public int available() throws IOException {
        this.checkReadPrimitiveTypes();
        return this.primitiveData.available();
    }
    
    private void checkReadPrimitiveTypes() throws IOException {
        if (this.primitiveData == this.input || this.primitiveData.available() > 0) {
            return;
        }
        while (true) {
            int read = 0;
            if (this.hasPushbackTC) {
                this.hasPushbackTC = false;
            }
            else {
                read = this.input.read();
                this.pushbackTC = (byte)read;
            }
            switch (this.pushbackTC) {
                case 119: {
                    this.primitiveData = new ByteArrayInputStream(this.readBlockData());
                    return;
                }
                case 122: {
                    this.primitiveData = new ByteArrayInputStream(this.readBlockDataLong());
                    return;
                }
                case 121: {
                    this.resetState();
                    continue;
                }
                default: {
                    if (read != -1) {
                        this.pushbackTC();
                    }
                }
            }
        }
    }
    
    public void close() throws IOException {
        this.input.close();
    }
    
    public void defaultReadObject() throws IOException, ClassNotFoundException, NotActiveException {
        if (this.currentObject != null || !this.mustResolve) {
            this.readFieldValues(this.currentObject, this.currentClass);
            return;
        }
        throw new NotActiveException();
    }
    
    protected boolean enableResolveObject(final boolean enableResolve) throws SecurityException {
        if (enableResolve) {
            final SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkPermission(ObjectStreamConstants.SUBSTITUTION_PERMISSION);
            }
        }
        final boolean enableResolve2 = this.enableResolve;
        this.enableResolve = enableResolve;
        return enableResolve2;
    }
    
    private boolean inSamePackage(final Class clazz, final Class clazz2) {
        final String name = clazz.getName();
        final String name2 = clazz2.getName();
        final int lastIndex = name.lastIndexOf(46);
        final int lastIndex2 = name2.lastIndexOf(46);
        return lastIndex == lastIndex && (lastIndex < 0 || name.substring(0, lastIndex).equals(name2.substring(0, lastIndex2)));
    }
    
    private static native Object newInstance(final Class p0, final Class p1);
    
    private int nextHandle() {
        return this.currentHandle++;
    }
    
    private byte nextTC() throws IOException {
        if (this.hasPushbackTC) {
            this.hasPushbackTC = false;
        }
        else {
            this.pushbackTC = this.input.readByte();
        }
        return this.pushbackTC;
    }
    
    private void pushbackTC() throws IOException {
        this.hasPushbackTC = true;
    }
    
    public int read() throws IOException {
        this.checkReadPrimitiveTypes();
        return this.primitiveData.read();
    }
    
    public int read(final byte[] array, final int n, final int n2) throws IOException {
        if (array == null) {
            throw new NullPointerException();
        }
        if (n < 0 || n > array.length || n2 < 0 || n2 > array.length - n) {
            throw new ArrayIndexOutOfBoundsException();
        }
        if (n2 == 0) {
            return 0;
        }
        this.checkReadPrimitiveTypes();
        return this.primitiveData.read(array, n, n2);
    }
    
    private byte[] readBlockData() throws IOException {
        final byte[] array = new byte[this.input.readByte() & 0xFF];
        this.input.readFully(array);
        return array;
    }
    
    private byte[] readBlockDataLong() throws IOException {
        final byte[] array = new byte[this.input.readInt()];
        this.input.readFully(array);
        return array;
    }
    
    public boolean readBoolean() throws IOException {
        return this.primitiveTypes.readBoolean();
    }
    
    public byte readByte() throws IOException {
        return this.primitiveTypes.readByte();
    }
    
    public char readChar() throws IOException {
        return this.primitiveTypes.readChar();
    }
    
    private void discardData() throws ClassNotFoundException, IOException {
        this.primitiveData = ObjectInputStream.emptyStream;
        final boolean mustResolve = this.mustResolve;
        this.mustResolve = false;
        while (true) {
            final byte nextTC = this.nextTC();
            if (nextTC == 120) {
                break;
            }
            this.readContent(nextTC);
        }
        this.mustResolve = mustResolve;
    }
    
    private ObjectStreamClass readClassDesc() throws ClassNotFoundException, IOException {
        final byte nextTC = this.nextTC();
        switch (nextTC) {
            case 114: {
                return this.readNewClassDesc(false);
            }
            case 125: {
                final ObjectStreamClass lookup = ObjectStreamClass.lookup(this.readNewProxyClassDesc());
                lookup.setLoadFields(new ObjectStreamField[0]);
                this.registerObjectRead(lookup, new Integer(this.nextHandle()));
                lookup.setSuperclass(this.readClassDesc());
                return lookup;
            }
            case 113: {
                return (ObjectStreamClass)this.readCyclicReference();
            }
            case 112: {
                return null;
            }
            default: {
                throw new StreamCorruptedException(Msg.getString("K00d2", Integer.toHexString(nextTC & 0xFF)));
            }
        }
    }
    
    private Object readContent(final byte b) throws ClassNotFoundException, IOException {
        switch (b) {
            case 119: {
                return this.readBlockData();
            }
            case 122: {
                return this.readBlockDataLong();
            }
            case 118: {
                return this.readNewClass(false);
            }
            case 114: {
                return this.readNewClassDesc(false);
            }
            case 117: {
                return this.readNewArray(false);
            }
            case 115: {
                return this.readNewObject(false);
            }
            case 116: {
                return this.readNewString(false);
            }
            case 124: {
                return this.readNewLongString(false);
            }
            case 113: {
                return this.readCyclicReference();
            }
            case 112: {
                return null;
            }
            case 123: {
                throw new WriteAbortedException(Msg.getString("K00d3"), this.readException());
            }
            case 121: {
                this.resetState();
                return null;
            }
            default: {
                throw new StreamCorruptedException(Msg.getString("K00d2", Integer.toHexString(b & 0xFF)));
            }
        }
    }
    
    private Object readNonPrimitiveContent(final boolean b) throws ClassNotFoundException, IOException {
        this.checkReadPrimitiveTypes();
        if (this.primitiveData.available() > 0) {
            final OptionalDataException ex = new OptionalDataException();
            ex.length = this.primitiveData.available();
            throw ex;
        }
        while (true) {
            final byte nextTC = this.nextTC();
            switch (nextTC) {
                case 118: {
                    return this.readNewClass(b);
                }
                case 114: {
                    return this.readNewClassDesc(b);
                }
                case 117: {
                    return this.readNewArray(b);
                }
                case 115: {
                    return this.readNewObject(b);
                }
                case 116: {
                    return this.readNewString(b);
                }
                case 124: {
                    return this.readNewLongString(b);
                }
                case 113: {
                    return this.readCyclicReference();
                }
                case 112: {
                    return null;
                }
                case 123: {
                    throw new WriteAbortedException(Msg.getString("K00d3"), this.readException());
                }
                case 121: {
                    this.resetState();
                    continue;
                }
                case 120: {
                    this.pushbackTC();
                    final OptionalDataException ex2 = new OptionalDataException();
                    ex2.eof = true;
                    throw ex2;
                }
                default: {
                    throw new StreamCorruptedException(Msg.getString("K00d2", Integer.toHexString(nextTC & 0xFF)));
                }
            }
        }
    }
    
    private Object readCyclicReference() throws InvalidObjectException, IOException {
        return this.registeredObjectRead(this.readNewHandle());
    }
    
    public double readDouble() throws IOException {
        return this.primitiveTypes.readDouble();
    }
    
    private Exception readException() throws WriteAbortedException, OptionalDataException, ClassNotFoundException, IOException {
        this.resetSeenObjects();
        final Exception ex = (Exception)this.readObject();
        this.resetSeenObjects();
        return ex;
    }
    
    private void readFieldDescriptors(final ObjectStreamClass objectStreamClass) throws ClassNotFoundException, IOException {
        final short short1 = this.input.readShort();
        final ObjectStreamField[] loadFields = new ObjectStreamField[short1];
        objectStreamClass.setLoadFields(loadFields);
        for (short n = 0; n < short1; ++n) {
            final char c = (char)this.input.readByte();
            final String utf = this.input.readUTF();
            String value;
            if (ObjectStreamClass.isPrimitiveType(c)) {
                value = String.valueOf(c);
            }
            else {
                value = (String)this.readObject();
            }
            loadFields[n] = new ObjectStreamField(value, utf);
        }
    }
    
    public GetField readFields() throws IOException, ClassNotFoundException, NotActiveException {
        if (this.currentObject != null) {
            final EmulatedFieldsForLoading emulatedFieldsForLoading = new EmulatedFieldsForLoading(this.currentClass);
            this.readFieldValues(emulatedFieldsForLoading);
            return emulatedFieldsForLoading;
        }
        throw new NotActiveException();
    }
    
    private void readFieldValues(final EmulatedFieldsForLoading emulatedFieldsForLoading) throws OptionalDataException, InvalidClassException, IOException {
        final EmulatedFields.ObjectSlot[] slots = emulatedFieldsForLoading.emulatedFields().slots();
        for (int i = 0; i < slots.length; ++i) {
            slots[i].defaulted = false;
            final Class type = slots[i].field.getType();
            if (type == Integer.TYPE) {
                slots[i].fieldValue = new Integer(this.input.readInt());
            }
            else if (type == Byte.TYPE) {
                slots[i].fieldValue = new Byte(this.input.readByte());
            }
            else if (type == Character.TYPE) {
                slots[i].fieldValue = new Character(this.input.readChar());
            }
            else if (type == Short.TYPE) {
                slots[i].fieldValue = new Short(this.input.readShort());
            }
            else if (type == Boolean.TYPE) {
                slots[i].fieldValue = new Boolean(this.input.readBoolean());
            }
            else if (type == Long.TYPE) {
                slots[i].fieldValue = new Long(this.input.readLong());
            }
            else if (type == Float.TYPE) {
                slots[i].fieldValue = new Float(this.input.readFloat());
            }
            else if (type == Double.TYPE) {
                slots[i].fieldValue = new Double(this.input.readDouble());
            }
            else {
                try {
                    slots[i].fieldValue = this.readObject();
                }
                catch (final ClassNotFoundException ex) {
                    throw new InvalidClassException(ex.toString());
                }
            }
        }
    }
    
    private void readFieldValues(final Object o, final ObjectStreamClass objectStreamClass) throws OptionalDataException, ClassNotFoundException, IOException {
        final ObjectStreamField[] loadFields = objectStreamClass.getLoadFields();
        final Class forClass = objectStreamClass.forClass();
        if (forClass == null && this.mustResolve) {
            throw new ClassNotFoundException(objectStreamClass.getName());
        }
        for (int i = 0; i < loadFields.length; ++i) {
            final ObjectStreamField objectStreamField = loadFields[i];
            if (objectStreamField.isPrimitive()) {
                try {
                    switch (objectStreamField.getTypeCode()) {
                        case 'B': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readByte());
                            continue;
                        }
                        case 'C': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readChar());
                            continue;
                        }
                        case 'D': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readDouble());
                            continue;
                        }
                        case 'F': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readFloat());
                            continue;
                        }
                        case 'I': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readInt());
                            continue;
                        }
                        case 'J': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readLong());
                            continue;
                        }
                        case 'S': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readShort());
                            continue;
                        }
                        case 'Z': {
                            setField(o, forClass, objectStreamField.getName(), this.input.readBoolean());
                            continue;
                        }
                        default: {
                            throw new StreamCorruptedException(Msg.getString("K00d5", objectStreamField.getTypeCode()));
                        }
                    }
                }
                catch (final NoSuchFieldError noSuchFieldError) {
                    continue;
                }
            }
            final String name = objectStreamField.getName();
            boolean b = false;
            final ObjectStreamField field = objectStreamClass.getField(name);
            if (this.mustResolve && field == null) {
                b = true;
                this.mustResolve = false;
            }
            final Object object = this.readObject();
            if (b) {
                this.mustResolve = true;
            }
            if (field != null && object != null) {
                final Class type = field.getType();
                final Class class1 = object.getClass();
                if (!type.isAssignableFrom(class1)) {
                    throw new ClassCastException(Msg.getString("K00d4", new String[] { type.toString(), class1.toString(), String.valueOf(objectStreamClass.getName()) + "." + name }));
                }
                try {
                    objSetField(o, forClass, name, field.getTypeString(), object);
                }
                catch (final NoSuchFieldError noSuchFieldError2) {}
            }
        }
    }
    
    public float readFloat() throws IOException {
        return this.primitiveTypes.readFloat();
    }
    
    public void readFully(final byte[] array) throws IOException {
        this.primitiveTypes.readFully(array);
    }
    
    public void readFully(final byte[] array, final int n, final int n2) throws IOException {
        this.primitiveTypes.readFully(array, n, n2);
    }
    
    private void readHierarchy(final Object o, final ObjectStreamClass objectStreamClass) throws IOException, ClassNotFoundException, NotActiveException {
        if (o == null && this.mustResolve) {
            throw new NotActiveException();
        }
        final ArrayList list = new ArrayList(32);
        for (ObjectStreamClass superclass = objectStreamClass; superclass != null; superclass = superclass.getSuperclass()) {
            list.add(0, superclass);
        }
        final Iterator iterator = list.iterator();
        while (iterator.hasNext()) {
            this.readObjectForClass(o, (ObjectStreamClass)iterator.next());
        }
    }
    
    private void readObjectForClass(final Object currentObject, final ObjectStreamClass currentClass) throws IOException, ClassNotFoundException, NotActiveException {
        this.currentObject = currentObject;
        this.currentClass = currentClass;
        final boolean b = (currentClass.getFlags() & 0x1) > 0;
        final Class forClass = currentClass.forClass();
        Method privateReadObjectMethod;
        if (forClass == null || !this.mustResolve) {
            privateReadObjectMethod = null;
        }
        else {
            privateReadObjectMethod = ObjectStreamClass.getPrivateReadObjectMethod(forClass);
        }
        try {
            Label_0171: {
                if (privateReadObjectMethod != null) {
                    AccessController.doPrivileged(new PriviAction(privateReadObjectMethod));
                    try {
                        privateReadObjectMethod.invoke(currentObject, new Object[] { this });
                        break Label_0171;
                    }
                    catch (final InvocationTargetException ex) {
                        final Throwable targetException = ex.getTargetException();
                        if (targetException instanceof ClassNotFoundException) {
                            throw (ClassNotFoundException)targetException;
                        }
                        if (targetException instanceof RuntimeException) {
                            throw (RuntimeException)targetException;
                        }
                        if (targetException instanceof Error) {
                            throw (Error)targetException;
                        }
                        throw (IOException)targetException;
                    }
                    catch (final IllegalAccessException ex2) {
                        throw new RuntimeException(ex2.toString());
                    }
                }
                this.defaultReadObject();
            }
            if (b) {
                this.discardData();
            }
        }
        finally {
            this.currentObject = null;
            this.currentClass = null;
        }
        this.currentObject = null;
        this.currentClass = null;
    }
    
    public int readInt() throws IOException {
        return this.primitiveTypes.readInt();
    }
    
    public String readLine() throws IOException {
        return this.primitiveTypes.readLine();
    }
    
    public long readLong() throws IOException {
        return this.primitiveTypes.readLong();
    }
    
    private Object readNewArray(final boolean b) throws OptionalDataException, ClassNotFoundException, IOException {
        final ObjectStreamClass classDesc = this.readClassDesc();
        if (classDesc == null) {
            throw new InvalidClassException(Msg.getString("K00d1"));
        }
        final Integer n = new Integer(this.nextHandle());
        final int int1 = this.input.readInt();
        final Class componentType = classDesc.forClass().getComponentType();
        Object o = Array.newInstance(componentType, int1);
        if (!b) {
            this.registerObjectRead(o, n);
        }
        if (componentType.isPrimitive()) {
            if (componentType == Integer.TYPE) {
                final int[] array = (int[])o;
                for (int i = 0; i < int1; ++i) {
                    array[i] = this.input.readInt();
                }
            }
            else if (componentType == Byte.TYPE) {
                this.input.readFully((byte[])o, 0, int1);
            }
            else if (componentType == Character.TYPE) {
                final char[] array2 = (char[])o;
                for (int j = 0; j < int1; ++j) {
                    array2[j] = this.input.readChar();
                }
            }
            else if (componentType == Short.TYPE) {
                final short[] array3 = (short[])o;
                for (int k = 0; k < int1; ++k) {
                    array3[k] = this.input.readShort();
                }
            }
            else if (componentType == Boolean.TYPE) {
                final boolean[] array4 = (boolean[])o;
                for (int l = 0; l < int1; ++l) {
                    array4[l] = this.input.readBoolean();
                }
            }
            else if (componentType == Long.TYPE) {
                final long[] array5 = (long[])o;
                for (int n2 = 0; n2 < int1; ++n2) {
                    array5[n2] = this.input.readLong();
                }
            }
            else if (componentType == Float.TYPE) {
                final float[] array6 = (float[])o;
                for (int n3 = 0; n3 < int1; ++n3) {
                    array6[n3] = this.input.readFloat();
                }
            }
            else {
                if (componentType != Double.TYPE) {
                    throw new ClassNotFoundException(Msg.getString("K00d7", classDesc.getName()));
                }
                final double[] array7 = (double[])o;
                for (int n4 = 0; n4 < int1; ++n4) {
                    array7[n4] = this.input.readDouble();
                }
            }
        }
        else {
            final Object[] array8 = (Object[])o;
            for (int n5 = 0; n5 < int1; ++n5) {
                array8[n5] = this.readObject();
            }
        }
        if (this.enableResolve) {
            o = this.resolveObject(o);
            this.registerObjectRead(o, n);
        }
        return o;
    }
    
    private Class readNewClass(final boolean b) throws ClassNotFoundException, IOException {
        final ObjectStreamClass classDesc = this.readClassDesc();
        if (classDesc != null) {
            final Integer n = new Integer(this.nextHandle());
            final Class forClass = classDesc.forClass();
            if (forClass != null && !b) {
                this.registerObjectRead(forClass, n);
            }
            return forClass;
        }
        throw new InvalidClassException(Msg.getString("K00d1"));
    }
    
    private ObjectStreamClass readNewClassDesc(final boolean b) throws ClassNotFoundException, IOException {
        this.primitiveData = this.input;
        final Integer descriptorHandle = this.descriptorHandle;
        this.descriptorHandle = new Integer(this.nextHandle());
        final ObjectStreamClass classDescriptor = this.readClassDescriptor();
        if (this.descriptorHandle != null && !b) {
            this.registerObjectRead(classDescriptor, this.descriptorHandle);
        }
        this.descriptorHandle = descriptorHandle;
        this.primitiveData = ObjectInputStream.emptyStream;
        try {
            classDescriptor.setClass(this.resolveClass(classDescriptor));
            this.verifySUID(classDescriptor);
        }
        catch (final ClassNotFoundException ex) {
            if (this.mustResolve) {
                throw ex;
            }
        }
        final ObjectStreamField[] loadFields = classDescriptor.getLoadFields();
        final ClassLoader classLoader = (classDescriptor.forClass() == null) ? this.callerClassLoader : classDescriptor.forClass().getClassLoader();
        for (int i = 0; i < loadFields.length; ++i) {
            loadFields[i].resolve(classLoader);
        }
        this.discardData();
        classDescriptor.setSuperclass(this.readClassDesc());
        return classDescriptor;
    }
    
    private Class readNewProxyClassDesc() throws ClassNotFoundException, IOException {
        final int int1 = this.input.readInt();
        final String[] array = new String[int1];
        for (int i = 0; i < int1; ++i) {
            array[i] = this.input.readUTF();
        }
        final Class resolveProxyClass = this.resolveProxyClass(array);
        this.discardData();
        return resolveProxyClass;
    }
    
    protected ObjectStreamClass readClassDescriptor() throws IOException, ClassNotFoundException {
        if (this.descriptorHandle == null) {
            throw new NotActiveException();
        }
        final ObjectStreamClass objectStreamClass = new ObjectStreamClass();
        objectStreamClass.setName(this.input.readUTF());
        objectStreamClass.setSerialVersionUID(this.input.readLong());
        objectStreamClass.setFlags(this.input.readByte());
        this.registerObjectRead(objectStreamClass, this.descriptorHandle);
        this.descriptorHandle = null;
        this.readFieldDescriptors(objectStreamClass);
        return objectStreamClass;
    }
    
    protected Class resolveProxyClass(final String[] array) throws IOException, ClassNotFoundException {
        final ClassLoader nonBootstrapClassLoader = VM.getNonBootstrapClassLoader();
        final Class[] array2 = new Class[array.length];
        for (int i = 0; i < array.length; ++i) {
            array2[i] = Class.forName(array[i], false, nonBootstrapClassLoader);
        }
        try {
            return Proxy.getProxyClass(nonBootstrapClassLoader, array2);
        }
        catch (final IllegalArgumentException ex) {
            throw new ClassNotFoundException(ex.toString(), ex);
        }
    }
    
    private Integer readNewHandle() throws IOException {
        return new Integer(this.input.readInt());
    }
    
    private Object readNewObject(final boolean b) throws OptionalDataException, ClassNotFoundException, IOException {
        final ObjectStreamClass classDesc = this.readClassDesc();
        if (classDesc == null) {
            throw new InvalidClassException(Msg.getString("K00d1"));
        }
        final Integer n = new Integer(this.nextHandle());
        final boolean b2 = (classDesc.getFlags() & 0x4) > 0;
        final boolean b3 = (classDesc.getFlags() & 0x2) > 0;
        final Class forClass = classDesc.forClass();
        Object o = null;
        Object currentObject;
        if (forClass != null) {
            Class superclass = forClass;
            if (b3) {
                while (superclass != null & ObjectStreamClass.isSerializable(superclass)) {
                    superclass = superclass.getSuperclass();
                }
            }
            Constructor declaredConstructor;
            try {
                declaredConstructor = superclass.getDeclaredConstructor(ObjectStreamClass.EMPTY_CONSTRUCTOR_PARAM_TYPES);
            }
            catch (final NoSuchMethodException ex) {
                declaredConstructor = null;
            }
            if (declaredConstructor == null) {
                throw new InvalidClassException(superclass.getName(), Msg.getString("K00dc"));
            }
            final int modifiers = declaredConstructor.getModifiers();
            if (Modifier.isPrivate(modifiers) || (b2 && !Modifier.isPublic(modifiers))) {
                throw new InvalidClassException(superclass.getName(), Msg.getString("K00dc"));
            }
            if (!Modifier.isPublic(modifiers) && !Modifier.isProtected(modifiers) && !this.inSamePackage(superclass, forClass)) {
                throw new InvalidClassException(superclass.getName(), Msg.getString("K00dc"));
            }
            currentObject = newInstance(forClass, superclass);
            if (!b) {
                this.registerObjectRead(currentObject, n);
            }
            o = currentObject;
        }
        else {
            currentObject = null;
        }
        try {
            this.currentObject = currentObject;
            this.currentClass = classDesc;
            if (b2) {
                final boolean b4 = (classDesc.getFlags() & 0x8) > 0;
                if (!b4) {
                    this.primitiveData = this.input;
                }
                if (this.mustResolve) {
                    ((Externalizable)currentObject).readExternal(this);
                }
                if (b4) {
                    this.discardData();
                }
                else {
                    this.primitiveData = ObjectInputStream.emptyStream;
                }
            }
            else {
                this.readHierarchy(currentObject, classDesc);
            }
        }
        finally {
            this.currentObject = null;
            this.currentClass = null;
        }
        this.currentObject = null;
        this.currentClass = null;
        if (forClass != null) {
            Object value = this.readResolveCache.get(forClass);
            if (value != this) {
                if (value == null) {
                    final Method methodReadResolve = ObjectStreamClass.methodReadResolve(forClass);
                    if (methodReadResolve == null) {
                        this.readResolveCache.put(forClass, this);
                        value = null;
                    }
                    else {
                        AccessController.doPrivileged(new PriviAction(methodReadResolve));
                        this.readResolveCache.put(forClass, methodReadResolve);
                        value = methodReadResolve;
                    }
                }
                if (value != null) {
                    try {
                        currentObject = ((Method)value).invoke(currentObject, null);
                    }
                    catch (final IllegalAccessException ex2) {}
                    catch (final InvocationTargetException ex3) {
                        final Throwable targetException = ex3.getTargetException();
                        if (targetException instanceof ObjectStreamException) {
                            throw (ObjectStreamException)targetException;
                        }
                        if (targetException instanceof Error) {
                            throw (Error)targetException;
                        }
                        throw (RuntimeException)targetException;
                    }
                }
            }
        }
        if (currentObject != null && this.enableResolve) {
            currentObject = this.resolveObject(currentObject);
        }
        if (o != currentObject && !b) {
            this.registerObjectRead(currentObject, n);
        }
        return currentObject;
    }
    
    private Object readNewString(final boolean b) throws IOException {
        Object o = this.input.readUTF();
        if (this.enableResolve) {
            o = this.resolveObject(o);
        }
        final int nextHandle = this.nextHandle();
        if (!b) {
            this.registerObjectRead(o, new Integer(nextHandle));
        }
        return o;
    }
    
    private Object readNewLongString(final boolean b) throws IOException {
        Object o = this.input.decodeUTF((int)this.input.readLong());
        if (this.enableResolve) {
            o = this.resolveObject(o);
        }
        final int nextHandle = this.nextHandle();
        if (!b) {
            this.registerObjectRead(o, new Integer(nextHandle));
        }
        return o;
    }
    
    public final Object readObject() throws OptionalDataException, ClassNotFoundException, IOException {
        return this.readObject(false);
    }
    
    private Object readObject(final boolean b) throws OptionalDataException, ClassNotFoundException, IOException {
        final boolean b2 = this.primitiveData == this.input;
        if (b2) {
            this.primitiveData = ObjectInputStream.emptyStream;
        }
        if (this.subclassOverridingImplementation && !b) {
            return this.readObjectOverride();
        }
        Object nonPrimitiveContent;
        try {
            if (++this.nestedLevels == 1) {
                this.callerClassLoader = VM.getNonBootstrapClassLoader();
            }
            nonPrimitiveContent = this.readNonPrimitiveContent(b);
            if (b2) {
                this.primitiveData = this.input;
            }
        }
        finally {
            final int nestedLevels = this.nestedLevels - 1;
            this.nestedLevels = nestedLevels;
            if (nestedLevels == 0) {
                this.callerClassLoader = null;
            }
        }
        if (--this.nestedLevels == 0) {
            this.callerClassLoader = null;
        }
        if (this.nestedLevels == 0 && this.validations != null) {
            try {
                for (int i = 0; i < this.validations.length; ++i) {
                    this.validations[i].validator.validateObject();
                }
            }
            finally {
                this.validations = null;
            }
            this.validations = null;
        }
        return nonPrimitiveContent;
    }
    
    protected Object readObjectOverride() throws OptionalDataException, ClassNotFoundException, IOException {
        throw new IOException();
    }
    
    public short readShort() throws IOException {
        return this.primitiveTypes.readShort();
    }
    
    protected void readStreamHeader() throws IOException, StreamCorruptedException {
        if (this.input.readShort() == -21267 && this.input.readShort() == 5) {
            return;
        }
        throw new StreamCorruptedException();
    }
    
    public int readUnsignedByte() throws IOException {
        return this.primitiveTypes.readUnsignedByte();
    }
    
    public int readUnsignedShort() throws IOException {
        return this.primitiveTypes.readUnsignedShort();
    }
    
    public String readUTF() throws IOException {
        return this.primitiveTypes.readUTF();
    }
    
    private Object registeredObjectRead(final Integer n) throws InvalidObjectException {
        return this.objectsRead.get(n);
    }
    
    private void registerObjectRead(final Object o, final Integer n) {
        this.objectsRead.put(n, o);
    }
    
    public synchronized void registerValidation(final ObjectInputValidation validator, final int priority) throws NotActiveException, InvalidObjectException {
        if (validator == null) {
            throw new InvalidObjectException(Msg.getString("K00d9"));
        }
        if (this.currentObject != null) {
            final InputValidationDesc inputValidationDesc = new InputValidationDesc();
            inputValidationDesc.validator = validator;
            inputValidationDesc.priority = priority;
            if (this.validations == null) {
                (this.validations = new InputValidationDesc[1])[0] = inputValidationDesc;
            }
            else {
                int n;
                for (n = 0; n < this.validations.length && priority < this.validations[n].priority; ++n) {}
                final InputValidationDesc[] validations = this.validations;
                final int length = validations.length;
                System.arraycopy(validations, 0, (Object)(this.validations = new InputValidationDesc[length + 1]), 0, n);
                System.arraycopy(validations, n, (Object)this.validations, n + 1, length - n);
                this.validations[n] = inputValidationDesc;
            }
            return;
        }
        throw new NotActiveException();
    }
    
    private void resetSeenObjects() {
        this.objectsRead = new Hashtable();
        this.currentHandle = 8257536;
        this.primitiveData = ObjectInputStream.emptyStream;
    }
    
    private void resetState() {
        this.resetSeenObjects();
        this.hasPushbackTC = false;
        this.pushbackTC = 0;
    }
    
    protected Class resolveClass(final ObjectStreamClass objectStreamClass) throws IOException, ClassNotFoundException {
        return Class.forName(objectStreamClass.getName(), true, this.callerClassLoader);
    }
    
    protected Object resolveObject(final Object o) throws IOException {
        return o;
    }
    
    private static native void setField(final Object p0, final Class p1, final String p2, final byte p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final char p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final double p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final float p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final int p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final long p3) throws NoSuchFieldError;
    
    private static native void objSetField(final Object p0, final Class p1, final String p2, final String p3, final Object p4) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final short p3) throws NoSuchFieldError;
    
    private static native void setField(final Object p0, final Class p1, final String p2, final boolean p3) throws NoSuchFieldError;
    
    public int skipBytes(final int n) throws IOException {
        long skip;
        for (int i = 0; i < n; i += (int)skip) {
            this.checkReadPrimitiveTypes();
            skip = this.primitiveData.skip(n - i);
            if (skip == 0L) {
                return i;
            }
        }
        return n;
    }
    
    private void verifySUID(final ObjectStreamClass objectStreamClass) throws InvalidClassException {
        final ObjectStreamClass lookupStreamClass = ObjectStreamClass.lookupStreamClass(objectStreamClass.forClass());
        if (objectStreamClass.getSerialVersionUID() != lookupStreamClass.getSerialVersionUID()) {
            throw new InvalidClassException(objectStreamClass.getName(), Msg.getString("K00da", objectStreamClass, lookupStreamClass));
        }
    }
    
    public abstract static class GetField
    {
        public abstract ObjectStreamClass getObjectStreamClass();
        
        public abstract boolean defaulted(final String p0) throws IOException, IllegalArgumentException;
        
        public abstract boolean get(final String p0, final boolean p1) throws IOException, IllegalArgumentException;
        
        public abstract char get(final String p0, final char p1) throws IOException, IllegalArgumentException;
        
        public abstract byte get(final String p0, final byte p1) throws IOException, IllegalArgumentException;
        
        public abstract short get(final String p0, final short p1) throws IOException, IllegalArgumentException;
        
        public abstract int get(final String p0, final int p1) throws IOException, IllegalArgumentException;
        
        public abstract long get(final String p0, final long p1) throws IOException, IllegalArgumentException;
        
        public abstract float get(final String p0, final float p1) throws IOException, IllegalArgumentException;
        
        public abstract double get(final String p0, final double p1) throws IOException, IllegalArgumentException;
        
        public abstract Object get(final String p0, final Object p1) throws IOException, IllegalArgumentException;
    }
    
    class InputValidationDesc
    {
        ObjectInputValidation validator;
        int priority;
    }
}
