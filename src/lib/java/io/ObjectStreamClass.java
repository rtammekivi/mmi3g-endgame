// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import java.lang.reflect.Method;
import java.lang.reflect.Constructor;
import com.ibm.oti.util.Sorter;
import java.security.NoSuchAlgorithmException;
import java.security.MessageDigest;
import com.ibm.oti.util.Msg;
import java.lang.reflect.Modifier;
import java.util.Vector;
import java.security.PrivilegedAction;
import java.security.AccessController;
import java.lang.reflect.AccessibleObject;
import com.ibm.oti.util.PriviAction;
import java.lang.reflect.Field;
import java.lang.ref.WeakReference;
import java.util.WeakHashMap;

public class ObjectStreamClass implements Serializable
{
    static final long serialVersionUID = -6120832682080437368L;
    private static final String UID_FIELD_NAME = "serialVersionUID";
    private static final int CLASS_MODIFIERS_MASK;
    private static final Class[] READ_PARAM_TYPES;
    private static final Class[] WRITE_PARAM_TYPES;
    static final Class[] EMPTY_CONSTRUCTOR_PARAM_TYPES;
    private static final Class VOID_CLASS;
    public static final ObjectStreamField[] NO_FIELDS;
    static final Class ARRAY_OF_FIELDS;
    private static final String CLINIT_NAME = "<clinit>";
    private static final int CLINIT_MODIFIERS = 8;
    private static final String CLINIT_SIGNATURE = "()V";
    private static final Class SERIALIZABLE;
    private static final Class EXTERNALIZABLE;
    static final Class STRINGCLASS;
    static final Class CLASSCLASS;
    static final Class OBJECTSTREAMCLASSCLASS;
    private static final WeakHashMap classesAndDescriptors;
    private String className;
    private WeakReference resolvedClass;
    private long svUID;
    private byte flags;
    private ObjectStreamClass superclass;
    private ObjectStreamField[] fields;
    private ObjectStreamField[] loadFields;
    
    static {
        oneTimeInitialization();
        CLASS_MODIFIERS_MASK = 1553;
        READ_PARAM_TYPES = new Class[1];
        WRITE_PARAM_TYPES = new Class[1];
        final Class[] read_PARAM_TYPES = ObjectStreamClass.READ_PARAM_TYPES;
        final int n = 0;
        Class clazz$0 = java.io.ObjectInputStream.class;
        read_PARAM_TYPES[n] = clazz$0;
        final Class[] write_PARAM_TYPES = ObjectStreamClass.WRITE_PARAM_TYPES;
        final int n2 = 0;
        Class clazz$2 = java.io.ObjectOutputStream.class;
        write_PARAM_TYPES[n2] = clazz$2;
        EMPTY_CONSTRUCTOR_PARAM_TYPES = new Class[0];
        VOID_CLASS = Void.TYPE;
        NO_FIELDS = new ObjectStreamField[0];
        try {
            ARRAY_OF_FIELDS = Class.forName("[Ljava.io.ObjectStreamField;");
        }
        catch (final ClassNotFoundException ex3) {
            throw new RuntimeException();
        }
        Class clazz$3 = java.io.Serializable.class;
        SERIALIZABLE = clazz$3;
        Class clazz$4 = java.io.Externalizable.class;
        EXTERNALIZABLE = clazz$4;
        Class clazz$5 = java.lang.String.class;
        STRINGCLASS = clazz$5;
        Class clazz$6 = java.lang.Class.class;
        CLASSCLASS = clazz$6;
        Class clazz$7 = java.io.ObjectStreamClass.class;
        OBJECTSTREAMCLASSCLASS = clazz$7;
        classesAndDescriptors = new WeakHashMap();
    }
    
    private static native void oneTimeInitialization();
    
    ObjectStreamClass() {
    }
    
    private static ObjectStreamClass addToCache(final Class class1, final boolean b) {
        final ObjectStreamClass objectStreamClass = new ObjectStreamClass();
        ObjectStreamClass.classesAndDescriptors.put(class1, objectStreamClass);
        objectStreamClass.setName(class1.getName());
        objectStreamClass.setClass(class1);
        final Class superclass = class1.getSuperclass();
        if (superclass != null) {
            objectStreamClass.setSuperclass(lookup(superclass));
        }
        Field[] array = null;
        if (b) {
            array = class1.getDeclaredFields();
            objectStreamClass.setSerialVersionUID(computeSerialVersionUID(class1, array));
        }
        final boolean serializable = isSerializable(class1);
        if (serializable && !class1.isArray()) {
            if (array == null) {
                array = class1.getDeclaredFields();
            }
            objectStreamClass.buildFieldDescriptors(array);
        }
        else {
            objectStreamClass.setFields(new ObjectStreamField[0]);
        }
        byte flags = 0;
        if (isExternalizable(class1)) {
            flags |= 0x4;
        }
        else if (serializable) {
            flags |= 0x2;
        }
        if (getPrivateWriteObjectMethod(class1) != null) {
            flags |= 0x1;
        }
        objectStreamClass.setFlags(flags);
        return objectStreamClass;
    }
    
   	void buildFieldDescriptors(Field[] declaredFields) {
   		// We could find the field ourselves in the collection, but calling
   		// reflect is easier. Optimize if needed.
   		final Field f = ObjectStreamClass.fieldSerialPersistentFields(this
   				.forClass());
   		// If we could not find the emulated fields, we'll have to compute
   		// dumpable fields from reflect fields
   		boolean useReflectFields = f == null; // Assume we will compute the
   												// fields to dump based on the
   												// reflect fields
   
   		if (!useReflectFields) {
   			// The user declared a collection of emulated fields. Use them.
   			AccessController.doPrivileged(new PriviAction(f)); // We have to be
   																// able to fetch
   																// its value,
   																// even if it is
   																// private
   			try {
   				fields = (ObjectStreamField[]) f.get(null); // static field,
   															// pass null
   			} catch (IllegalAccessException ex) {
   				// WARNING - what should we do if we have no access ? This
   				// should not happen.
   				throw new RuntimeException();
   			}
   		} else {
   			// Compute collection of dumpable fields based on reflect fields
   			java.util.Vector serializableFields = new java.util.Vector(
   					declaredFields.length);
   			// Filter, we are only interested in fields that are serializable
   			for (int i = 0; i < declaredFields.length; i++) {
   				Field declaredField = declaredFields[i];
   				int modifiers = declaredField.getModifiers();
   				boolean shouldBeSerialized = !(Modifier.isStatic(modifiers) || Modifier
   						.isTransient(modifiers));
   				if (shouldBeSerialized) {
   					ObjectStreamField field = new ObjectStreamField(
   							declaredField.getName(), declaredField.getType());
   					serializableFields.addElement(field);
   				}
   			}
   
   			if (serializableFields.size() == 0) {
   				fields = NO_FIELDS; // If no serializable fields, share the
   									// special value so that users can test
   			} else {
   				// Now convert from Vector to array
   				fields = new ObjectStreamField[serializableFields.size()];
   				serializableFields.copyInto(fields);
   			}
   		}
   		ObjectStreamField.sortFields(fields);
   		// assign offsets
   		int primOffset = 0, objectOffset = 0;
   		for (int i = 0; i < fields.length; i++) {
   			Class type = fields[i].getType();
   			if (type.isPrimitive()) {
   				fields[i].offset = primOffset;
   				primOffset += primitiveSize(type);
   			} else {
   				fields[i].offset = objectOffset++;
   			}
   		}
   	}
    
   	private static long computeSerialVersionUID(Class cl, Field[] fields) {
   		// First we should try to fetch the static slot
   		// 'static final long serialVersionUID'. If it is defined,
   		// return it. If not defined, we really need to compute SUID
   		// using SHAOutputStream
   
   		for (int i = 0; i < fields.length; i++) {
   			final Field field = fields[i];
   			if (Long.TYPE == field.getType()) {
   				int modifiers = field.getModifiers();
   				if (Modifier.isStatic(modifiers) && Modifier.isFinal(modifiers)) {
   					if (UID_FIELD_NAME.equals(field.getName())) {
   						// We need to be able to see it even if we have no
   						// visibility.
   						// That is why we set accessible first (new API in
   						// reflect 1.2)
   						AccessController.doPrivileged(new PriviAction(field));
   						try {
   							return field.getLong(null); // Static field,
   														// parameter is ignored
   						} catch (IllegalAccessException iae) {
   							throw new RuntimeException(com.ibm.oti.util.Msg
   									.getString("K0071", iae.toString())); //$NON-NLS-1$
   						}
   					}
   				}
   			}
   		}
   
   		java.security.MessageDigest digest;
   		try {
   			digest = java.security.MessageDigest.getInstance("SHA"); //$NON-NLS-1$
   		} catch (java.security.NoSuchAlgorithmException e) {
   			throw new Error(e.toString());
   		}
   		ByteArrayOutputStream sha = new ByteArrayOutputStream();
   		try {
   			DataOutputStream output = new DataOutputStream(sha);
   			output.writeUTF(cl.getName());
   			int classModifiers = CLASS_MODIFIERS_MASK & cl.getModifiers();
   			// Workaround for 1F9LOQO. Arrays are ABSTRACT in JDK, but that is
   			// not in the spec.
   			// Since we want to be compatible for X-loading, we have to pretend
   			// we have the same shape
   			boolean isArray = cl.isArray();
   			if (isArray) {
   				classModifiers |= Modifier.ABSTRACT;
   			}
   			// Required for JDK UID compatibility
   			if (cl.isInterface() && !Modifier.isPublic(classModifiers))
   				classModifiers &= ~Modifier.ABSTRACT;
   			output.writeInt(classModifiers);
   
   			// Workaround for 1F9LOQO. In JDK1.2 arrays implement Cloneable and
   			// Serializable
   			// but not in JDK 1.1.7. So, JDK 1.2 "pretends" arrays have no
   			// interfaces when
   			// computing SHA-1 to be compatible.
   			if (!isArray) {
   				// ------------------ Interface information
   				Class[] interfaces = cl.getInterfaces();
   				if (interfaces.length > 1) { // Only attempt to sort if
   												// really needed (saves object
   												// creation, etc)
   					// Sort them
   					Sorter.Comparator interfaceComparator = new Sorter.Comparator() {
   						public int compare(Object interface1, Object interface2) {
   							return ((Class) interface1).getName().compareTo(
   									((Class) interface2).getName());
   						}
   					};
   					Sorter.sort(interfaces, interfaceComparator);
   				}
   
   				// Dump them
   				for (int i = 0; i < interfaces.length; i++)
   					output.writeUTF(interfaces[i].getName());
   			}
   
   			// ------------------ Field information
   
   			if (fields.length > 1) {// Only attempt to sort if really needed
   									// (saves object creation, etc)
   				// Sort them
   				Sorter.Comparator fieldComparator = new Sorter.Comparator() {
   					public int compare(Object field1, Object field2) {
   						return ((Field) field1).getName().compareTo(
   								((Field) field2).getName());
   					}
   				};
   				Sorter.sort(fields, fieldComparator);
   			}
   
   			// Dump them
   			for (int i = 0; i < fields.length; i++) {
   				Field field = fields[i];
   				int modifiers = field.getModifiers();
   				boolean skip = Modifier.isPrivate(modifiers)
   						&& (Modifier.isTransient(modifiers) || Modifier
   								.isStatic(modifiers));
   				if (!skip) {
   					// write name, modifier & "descriptor" of all but private
   					// static and private transient
   					output.writeUTF(field.getName());
   					output.writeInt(modifiers);
   					output
   							.writeUTF(descriptorForFieldSignature(getFieldSignature(field)));
   				}
   			}
   
   			// Normally constructors come before methods (because <init> <
   			// anyMethodName).
   			// However, <clinit> is an exception. Besides, reflect will not let
   			// us get to it.
   			if (hasClinit(cl)) {
   				// write name, modifier & "descriptor"
   				output.writeUTF(CLINIT_NAME);
   				output.writeInt(CLINIT_MODIFIERS);
   				output.writeUTF(CLINIT_SIGNATURE);
   			}
   
   			// ------------------ Constructor information
   			Constructor[] constructors = cl.getDeclaredConstructors();
   			if (constructors.length > 1) {// Only attempt to sort if really
   											// needed (saves object creation,
   											// etc)
   				// Sort them
   				Sorter.Comparator constructorComparator = new Sorter.Comparator() {
   					public int compare(Object constructor1, Object constructor2) {
   						// All constructors have same name, so we sort based on
   						// signature
   						return (getConstructorSignature((Constructor) constructor1)
   								.compareTo(getConstructorSignature((Constructor) constructor2)));
   					}
   				};
   				Sorter.sort(constructors, constructorComparator);
   			}
   
   			// Dump them
   			for (int i = 0; i < constructors.length; i++) {
   				Constructor constructor = constructors[i];
   				int modifiers = constructor.getModifiers();
   				boolean isPrivate = Modifier.isPrivate(modifiers);
   				if (!isPrivate) {
   					// write name, modifier & "descriptor" of all but private
   					// ones
   					output.writeUTF("<init>"); // constructor.getName() returns //$NON-NLS-1$
   												// the constructor name as
   												// typed, not the VM name
   					output.writeInt(modifiers);
   					output
   							.writeUTF(descriptorForSignature(getConstructorSignature(constructor)));
   				}
   			}
   
   			// ------------------ Method information
   			Method[] methods = cl.getDeclaredMethods();
   			if (methods.length > 1) {// Only attempt to sort if really needed
   										// (saves object creation, etc)
   				// Sort them
   				Sorter.Comparator methodComparator = new Sorter.Comparator() {
   					public int compare(Object method1, Object method2) {
   						int result = ((Method) method1).getName().compareTo(
   								((Method) method2).getName());
   						if (result == 0) {
   							// same name, signature will tell which one comes
   							// first
   							return (getMethodSignature((Method) method1)
   									.compareTo(getMethodSignature((Method) method2)));
   						}
   						return result;
   					}
   				};
   				Sorter.sort(methods, methodComparator);
   			}
   
   			// Dump them
   			for (int i = 0; i < methods.length; i++) {
   				Method method = methods[i];
   				int modifiers = method.getModifiers();
   				boolean isPrivate = Modifier.isPrivate(modifiers);
   				if (!isPrivate) {
   					// write name, modifier & "descriptor" of all but private
   					// ones
   					output.writeUTF(method.getName());
   					output.writeInt(modifiers);
   					output
   							.writeUTF(descriptorForSignature(getMethodSignature(method)));
   				}
   			}
   		} catch (IOException e) {
   			throw new RuntimeException(com.ibm.oti.util.Msg.getString("K0072", //$NON-NLS-1$
   					e.toString()));
   		}
   
   		// now compute the UID based on the SHA
   		byte[] hash = digest.digest(sha.toByteArray());
   		return littleEndianLongAt(hash, 0);
   
   	}
    
    private static String descriptorForFieldSignature(final String s) {
        return s.replace('.', '/');
    }
    
    private static String descriptorForSignature(final String s) {
        return s.substring(s.indexOf("("));
    }
    
    static Field fieldSerialPersistentFields(final Class clazz) {
        try {
            final Field declaredField = clazz.getDeclaredField("serialPersistentFields");
            final int modifiers = declaredField.getModifiers();
            if (Modifier.isStatic(modifiers) && Modifier.isPrivate(modifiers) && Modifier.isFinal(modifiers) && declaredField.getType() == ObjectStreamClass.ARRAY_OF_FIELDS) {
                return declaredField;
            }
        }
        catch (final NoSuchFieldException ex) {}
        return null;
    }
    
    public Class forClass() {
        if (this.resolvedClass != null) {
            return (Class)this.resolvedClass.get();
        }
        return null;
    }
    
    static native String getConstructorSignature(final Constructor p0);
    
    public ObjectStreamField getField(final String s) {
        final ObjectStreamField[] fields = this.fields();
        for (int i = 0; i < fields.length; ++i) {
            final ObjectStreamField objectStreamField = fields[i];
            if (objectStreamField.getName().equals(s)) {
                return objectStreamField;
            }
        }
        return null;
    }
    
    ObjectStreamField[] fields() {
        if (this.fields == null) {
            final Class forClass = this.forClass();
            if (forClass != null && isSerializable(forClass) && !forClass.isArray()) {
                this.buildFieldDescriptors(forClass.getDeclaredFields());
            }
            else {
                this.setFields(new ObjectStreamField[0]);
            }
        }
        return this.fields;
    }
    
    public ObjectStreamField[] getFields() {
        return (ObjectStreamField[])this.fields().clone();
    }
    
    ObjectStreamField[] getLoadFields() {
        return this.loadFields;
    }
    
    private static native String getFieldSignature(final Field p0);
    
    byte getFlags() {
        return this.flags;
    }
    
    static native String getMethodSignature(final Method p0);
    
    public String getName() {
        return this.className;
    }
    
    public long getSerialVersionUID() {
        return this.svUID;
    }
    
    ObjectStreamClass getSuperclass() {
        return this.superclass;
    }
    
    private static native boolean hasClinit(final Class p0);
    
    static Method getPrivateReadObjectMethod(final Class clazz) {
        try {
            final Method declaredMethod = clazz.getDeclaredMethod("readObject", ObjectStreamClass.READ_PARAM_TYPES);
            if (Modifier.isPrivate(declaredMethod.getModifiers()) && declaredMethod.getReturnType() == ObjectStreamClass.VOID_CLASS) {
                return declaredMethod;
            }
        }
        catch (final NoSuchMethodException ex) {}
        return null;
    }
    
    static Method getPrivateWriteObjectMethod(final Class clazz) {
        try {
            final Method declaredMethod = clazz.getDeclaredMethod("writeObject", ObjectStreamClass.WRITE_PARAM_TYPES);
            if (Modifier.isPrivate(declaredMethod.getModifiers()) && declaredMethod.getReturnType() == ObjectStreamClass.VOID_CLASS) {
                return declaredMethod;
            }
        }
        catch (final NoSuchMethodException ex) {}
        return null;
    }
    
    static boolean isExternalizable(final Class clazz) {
        return ObjectStreamClass.EXTERNALIZABLE.isAssignableFrom(clazz);
    }
    
    static boolean isPrimitiveType(final char c) {
        return c != '[' && c != 'L';
    }
    
    static boolean isSerializable(final Class clazz) {
        return ObjectStreamClass.SERIALIZABLE.isAssignableFrom(clazz);
    }
    
    private static long littleEndianLongAt(final byte[] array, final int n) {
        long n2 = 0L;
        for (int i = n + 7; i >= n; --i) {
            n2 = (n2 << 8) + (array[i] & 0xFF);
        }
        return n2;
    }
    
    public static ObjectStreamClass lookup(final Class clazz) {
        final boolean serializable = isSerializable(clazz);
        final boolean externalizable = isExternalizable(clazz);
        if (!serializable && !externalizable) {
            return null;
        }
        return lookupStreamClass(clazz, true);
    }
    
    static ObjectStreamClass lookupStreamClass(final Class clazz) {
        return lookupStreamClass(clazz, isSerializable(clazz) || isExternalizable(clazz));
    }
    
    private static synchronized ObjectStreamClass lookupStreamClass(final Class clazz, final boolean b) {
        final ObjectStreamClass objectStreamClass = (ObjectStreamClass)ObjectStreamClass.classesAndDescriptors.get(clazz);
        if (objectStreamClass != null) {
            return objectStreamClass;
        }
        return addToCache(clazz, b);
    }
    
    static Method methodReadResolve(final Class clazz) {
        Class superclass = clazz;
        while (superclass != null) {
            try {
                final Method declaredMethod = superclass.getDeclaredMethod("readResolve", null);
                if (superclass == clazz || (declaredMethod.getModifiers() & 0x2) == 0x0) {
                    return declaredMethod;
                }
                return null;
            }
            catch (final NoSuchMethodException ex) {
                superclass = superclass.getSuperclass();
            }
        }
        return null;
    }
    
    static Method methodWriteReplace(final Class clazz) {
        Class superclass = clazz;
        while (superclass != null) {
            try {
                final Method declaredMethod = superclass.getDeclaredMethod("writeReplace", null);
                if (superclass == clazz || (declaredMethod.getModifiers() & 0x2) == 0x0) {
                    return declaredMethod;
                }
                return null;
            }
            catch (final NoSuchMethodException ex) {
                superclass = superclass.getSuperclass();
            }
        }
        return null;
    }
    
    void setClass(final Class clazz) {
        this.resolvedClass = new WeakReference(clazz);
    }
    
    void setFields(final ObjectStreamField[] fields) {
        this.fields = fields;
    }
    
    void setLoadFields(final ObjectStreamField[] loadFields) {
        this.loadFields = loadFields;
    }
    
    void setFlags(final byte flags) {
        this.flags = flags;
    }
    
    void setName(final String className) {
        this.className = className;
    }
    
    void setSerialVersionUID(final long svUID) {
        this.svUID = svUID;
    }
    
    void setSuperclass(final ObjectStreamClass superclass) {
        this.superclass = superclass;
    }
    
    private int primitiveSize(final Class clazz) {
        if (clazz == Byte.TYPE || clazz == Boolean.TYPE) {
            return 1;
        }
        if (clazz == Short.TYPE || clazz == Character.TYPE) {
            return 2;
        }
        if (clazz == Integer.TYPE || clazz == Float.TYPE) {
            return 4;
        }
        if (clazz == Long.TYPE || clazz == Double.TYPE) {
            return 8;
        }
        return 0;
    }
    
    public String toString() {
        return String.valueOf(this.getName()) + ": static final long serialVersionUID =" + this.getSerialVersionUID() + "L;";
    }
}
