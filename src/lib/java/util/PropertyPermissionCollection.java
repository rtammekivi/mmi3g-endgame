/*
 * Decompiled with CFR 0.152.
 */
package java.util;

import java.io.IOException;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.io.ObjectStreamField;
import java.security.Permission;
import java.security.PermissionCollection;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.PropertyPermission;

class PropertyPermissionCollection
extends PermissionCollection {
    private static final long serialVersionUID = 7015263904581634791L;
    Hashtable permissions = new Hashtable(30);
    private static final ObjectStreamField[] serialPersistentFields;

    static {
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[2];
        Class clazz = java.util.Hashtable.class;
        objectStreamFieldArray[0] = new ObjectStreamField("permissions", clazz);
        objectStreamFieldArray[1] = new ObjectStreamField("all_allowed", Boolean.TYPE);
        serialPersistentFields = objectStreamFieldArray;
    }

    PropertyPermissionCollection() {
    }

    public void add(Permission permission) {
        if (!this.isReadOnly()) {
            Permission permission2 = (Permission)this.permissions.put(permission.getName(), permission);
            if (permission2 != null && !permission2.getActions().equals(permission.getActions())) {
                this.permissions.put(permission.getName(), new PropertyPermission(permission.getName(), "read,write"));
            }
        } else {
            throw new IllegalStateException();
        }
    }

    public Enumeration elements() {
        return this.permissions.elements();
    }

    public boolean implies(Permission permission) {
        Enumeration enumeration = this.elements();
        while (enumeration.hasMoreElements()) {
            if (!((Permission)enumeration.nextElement()).implies(permission)) continue;
            return true;
        }
        return permission.getActions().equals("read,write") && this.implies(new PropertyPermission(permission.getName(), "read")) && this.implies(new PropertyPermission(permission.getName(), "write"));
    }

    private void writeObject(ObjectOutputStream objectOutputStream) throws IOException {
        ObjectOutputStream.PutField putField = objectOutputStream.putFields();
        putField.put("permissions", this.permissions);
        putField.put("all_allowed", false);
        objectOutputStream.writeFields();
    }

    private void readObject(ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        ObjectInputStream.GetField getField = objectInputStream.readFields();
        this.permissions = (Hashtable)getField.get("permissions", null);
    }
}

