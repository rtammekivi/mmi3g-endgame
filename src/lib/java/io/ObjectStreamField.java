// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import com.ibm.oti.util.Sorter;
import java.lang.ref.WeakReference;

public class ObjectStreamField implements Comparable
{
    private String name;
    private Object type;
    int offset;
    private String typeString;
    
    public ObjectStreamField(final String name, final Class clazz) {
        if (name != null && clazz != null) {
            this.name = name;
            this.type = new WeakReference(clazz);
            return;
        }
        throw new NullPointerException();
    }
    
    ObjectStreamField(final String s, final String name) {
        if (name != null) {
            this.name = name;
            this.typeString = s.replace('.', '/');
            return;
        }
        throw new NullPointerException();
    }
    
    public int compareTo(final Object o) {
        final ObjectStreamField objectStreamField = (ObjectStreamField)o;
        final boolean primitive = this.isPrimitive();
        if (primitive != objectStreamField.isPrimitive()) {
            return primitive ? -1 : 1;
        }
        return this.getName().compareTo(objectStreamField.getName());
    }
    
    public String getName() {
        return this.name;
    }
    
    public int getOffset() {
        return this.offset;
    }
    
    public Class getType() {
        if (this.type instanceof WeakReference) {
            return (Class)((WeakReference)this.type).get();
        }
        return (Class)this.type;
    }
    
    public char getTypeCode() {
        final Class type = this.getType();
        if (type == Integer.TYPE) {
            return 'I';
        }
        if (type == Byte.TYPE) {
            return 'B';
        }
        if (type == Character.TYPE) {
            return 'C';
        }
        if (type == Short.TYPE) {
            return 'S';
        }
        if (type == Boolean.TYPE) {
            return 'Z';
        }
        if (type == Long.TYPE) {
            return 'J';
        }
        if (type == Float.TYPE) {
            return 'F';
        }
        if (type == Double.TYPE) {
            return 'D';
        }
        if (type.isArray()) {
            return '[';
        }
        return 'L';
    }
    
    public String getTypeString() {
        if (this.typeString == null) {
            this.typeString = this.computeTypeString().intern();
        }
        return this.typeString;
    }
    
    private String computeTypeString() {
        final Class type = this.getType();
        if (type.isArray()) {
            return type.getName().replace('.', '/');
        }
        if (!this.isPrimitive()) {
            return ("L" + type.getName() + ';').replace('.', '/');
        }
        if (type == Integer.TYPE) {
            return "I";
        }
        if (type == Byte.TYPE) {
            return "B";
        }
        if (type == Character.TYPE) {
            return "C";
        }
        if (type == Short.TYPE) {
            return "S";
        }
        if (type == Boolean.TYPE) {
            return "Z";
        }
        if (type == Long.TYPE) {
            return "J";
        }
        if (type == Float.TYPE) {
            return "F";
        }
        if (type == Double.TYPE) {
            return "D";
        }
        throw new RuntimeException();
    }
    
    public boolean isPrimitive() {
        final Class type = this.getType();
        return type != null && type.isPrimitive();
    }
    
    protected void setOffset(final int offset) {
        this.offset = offset;
    }
    
    public String toString() {
        return String.valueOf(this.getClass().getName()) + '(' + this.getName() + ':' + this.getType() + ')';
    }
    
   	static void sortFields(ObjectStreamField[] fields) {
   		// Sort if necessary
   		if (fields.length > 1) {
   			Sorter.Comparator fieldDescComparator = new Sorter.Comparator() {
   				public int compare(Object o1, Object o2) {
   					ObjectStreamField f1 = (ObjectStreamField) o1;
   					ObjectStreamField f2 = (ObjectStreamField) o2;
   					return f1.compareTo(f2);
   				}
   			};
   			Sorter.sort(fields, fieldDescComparator);
   		}
   	}
    
    void resolve(final ClassLoader classLoader) {
        if (this.typeString.length() == 1) {
            switch (this.typeString.charAt(0)) {
                case 'I': {
                    this.type = Integer.TYPE;
                    return;
                }
                case 'B': {
                    this.type = Byte.TYPE;
                    return;
                }
                case 'C': {
                    this.type = Character.TYPE;
                    return;
                }
                case 'S': {
                    this.type = Short.TYPE;
                    return;
                }
                case 'Z': {
                    this.type = Boolean.TYPE;
                    return;
                }
                case 'J': {
                    this.type = Long.TYPE;
                    return;
                }
                case 'F': {
                    this.type = Float.TYPE;
                    return;
                }
                case 'D': {
                    this.type = Double.TYPE;
                    return;
                }
            }
        }
        String s = this.typeString.replace('/', '.');
        if (s.charAt(0) == 'L') {
            s = s.substring(1, s.length() - 1);
        }
        try {
            final Class forName = Class.forName(s, false, classLoader);
            if (forName.getClassLoader() == null) {
                this.type = forName;
            }
            else {
                this.type = new WeakReference(forName);
            }
        }
        catch (final ClassNotFoundException ex) {}
    }
}
