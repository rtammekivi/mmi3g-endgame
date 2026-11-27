/*
 * Decompiled with CFR 0.152.
 */
package java.io;

import java.io.IOException;
import java.io.ObjectStreamField;

class EmulatedFields {
    private ObjectSlot[] slotsToSerialize;
    private ObjectStreamField[] declaredFields;

    public EmulatedFields(ObjectStreamField[] objectStreamFieldArray, ObjectStreamField[] objectStreamFieldArray2) {
        this.buildSlots((ObjectStreamField[])objectStreamFieldArray);
        this.declaredFields = objectStreamFieldArray2;
    }

   	private void buildSlots(ObjectStreamField[] fields) {
   		slotsToSerialize = new ObjectSlot[fields.length];
   		for (int i = 0; i < fields.length; i++) {
   			ObjectSlot s = new ObjectSlot();
   			slotsToSerialize[i] = s;
   			s.field = fields[i];
   		}
   		// We assume the slots are already sorted in the right shape for dumping
   	}

    public boolean defaulted(String string) throws IOException, IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, null);
        if (objectSlot == null) throw new IllegalArgumentException();
        return objectSlot.defaulted;
    }

    private ObjectSlot findSlot(String string, Class clazz) {
        Object object;
        boolean bl = clazz != null && clazz.isPrimitive();
        int n = 0;
        while (n < this.slotsToSerialize.length) {
            object = this.slotsToSerialize[n];
            if (((ObjectSlot)object).field.getName().equals((Object)string)) {
                if (bl) {
                    if (((ObjectSlot)object).field.getType() == clazz) {
                        return (ObjectSlot)object;
                    }
                } else {
                    if (clazz == null) {
                        return (ObjectSlot)object;
                    }
                    if (((ObjectSlot)object).field.getType().isAssignableFrom((Class)clazz)) {
                        return (ObjectSlot)object;
                    }
                }
            }
            ++n;
        }
        if (this.declaredFields == null) return null;
        n = 0;
        while (n < this.declaredFields.length) {
            object = this.declaredFields[n];
            if (((ObjectStreamField)object).getName().equals((Object)string) && (bl ? ((ObjectStreamField)object).getType() == clazz : clazz == null || ((ObjectStreamField)object).getType().isAssignableFrom((Class)clazz))) {
                ObjectSlot objectSlot = new ObjectSlot();
                objectSlot.field = (ObjectStreamField)object;
                objectSlot.defaulted = true;
                return objectSlot;
            }
            ++n;
        }
        return null;
    }

    public byte get(String string, byte by) throws IOException, IllegalArgumentException {
        byte by2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Byte.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            by2 = by;
            return by2;
        }
        by2 = ((Byte)objectSlot.fieldValue).byteValue();
        return by2;
    }

    public char get(String string, char c) throws IOException, IllegalArgumentException {
        char c2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Character.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            c2 = c;
            return c2;
        }
        c2 = ((Character)objectSlot.fieldValue).charValue();
        return c2;
    }

    public double get(String string, double d) throws IOException, IllegalArgumentException {
        double d2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Double.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            d2 = d;
            return d2;
        }
        d2 = ((Double)objectSlot.fieldValue).doubleValue();
        return d2;
    }

    public float get(String string, float f) throws IOException, IllegalArgumentException {
        float f2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Float.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            f2 = f;
            return f2;
        }
        f2 = ((Float)objectSlot.fieldValue).floatValue();
        return f2;
    }

    public int get(String string, int n) throws IOException, IllegalArgumentException {
        int n2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Integer.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            n2 = n;
            return n2;
        }
        n2 = ((Integer)objectSlot.fieldValue).intValue();
        return n2;
    }

    public long get(String string, long l) throws IOException, IllegalArgumentException {
        long l2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Long.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            l2 = l;
            return l2;
        }
        l2 = ((Long)objectSlot.fieldValue).longValue();
        return l2;
    }

    public Object get(String string, Object object) throws IOException, IllegalArgumentException {
        Object object2;
        ObjectSlot objectSlot = this.findSlot((String)string, null);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.field.getType().isPrimitive()) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            object2 = object;
            return object2;
        }
        object2 = objectSlot.fieldValue;
        return object2;
    }

    public short get(String string, short s) throws IOException, IllegalArgumentException {
        short s2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Short.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            s2 = s;
            return s2;
        }
        s2 = ((Short)objectSlot.fieldValue).shortValue();
        return s2;
    }

    public boolean get(String string, boolean bl) throws IOException, IllegalArgumentException {
        boolean bl2;
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Boolean.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        if (objectSlot.defaulted) {
            bl2 = bl;
            return bl2;
        }
        bl2 = ((Boolean)objectSlot.fieldValue).booleanValue();
        return bl2;
    }

    public void put(String string, byte by) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Byte.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Byte((byte)by);
        objectSlot.defaulted = false;
    }

    public void put(String string, char c) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Character.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Character((char)c);
        objectSlot.defaulted = false;
    }

    public void put(String string, double d) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Double.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Double((double)d);
        objectSlot.defaulted = false;
    }

    public void put(String string, float f) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Float.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Float((float)f);
        objectSlot.defaulted = false;
    }

    public void put(String string, int n) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Integer.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Integer((int)n);
        objectSlot.defaulted = false;
    }

    public void put(String string, long l) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Long.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Long((long)l);
        objectSlot.defaulted = false;
    }

    public void put(String string, Object object) throws IllegalArgumentException {
        ObjectSlot objectSlot;
        Class clazz = null;
        if (object != null) {
            clazz = object.getClass();
        }
        if ((objectSlot = this.findSlot((String)string, (Class)clazz)) == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = object;
        objectSlot.defaulted = false;
    }

    public void put(String string, short s) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Short.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Short((short)s);
        objectSlot.defaulted = false;
    }

    public void put(String string, boolean bl) throws IllegalArgumentException {
        ObjectSlot objectSlot = this.findSlot((String)string, (Class)Boolean.TYPE);
        if (objectSlot == null) throw new IllegalArgumentException();
        objectSlot.fieldValue = new Boolean((boolean)bl);
        objectSlot.defaulted = false;
    }

    public ObjectSlot[] slots() {
        return this.slotsToSerialize;
    }

    static class ObjectSlot {
        ObjectStreamField field;
        Object fieldValue;
        boolean defaulted = true;

        ObjectSlot() {
        }

        public ObjectStreamField getField() {
            return this.field;
        }

        public Object getFieldValue() {
            return this.fieldValue;
        }
    }
}

