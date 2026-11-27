// 
// Decompiled by Procyon v0.6.0
// 

package java.util.jar;

import java.util.Collection;
import java.util.Set;
import java.util.HashMap;
import java.util.Map;

public class Attributes implements Cloneable, Map
{
    protected Map map;
    
    public Attributes() {
        this.map = new HashMap();
    }
    
    public Attributes(final Attributes attributes) {
        this.map = (Map)((HashMap)attributes.map).clone();
    }
    
    public Attributes(final int n) {
        this.map = new HashMap(n);
    }
    
    public void clear() {
        this.map.clear();
    }
    
    public boolean containsKey(final Object o) {
        return this.map.containsKey(o);
    }
    
    public boolean containsValue(final Object o) {
        return this.map.containsValue(o);
    }
    
    public Set entrySet() {
        return this.map.entrySet();
    }
    
    public Object get(final Object o) {
        return this.map.get(o);
    }
    
    public boolean isEmpty() {
        return this.map.isEmpty();
    }
    
    public Set keySet() {
        return this.map.keySet();
    }
    
    public Object put(final Object o, final Object o2) {
        return this.map.put(o, o2);
    }
    
    public void putAll(final Map map) {
        this.map.putAll(map);
    }
    
    public Object remove(final Object o) {
        return this.map.remove(o);
    }
    
    public int size() {
        return this.map.size();
    }
    
    public Collection values() {
        return this.map.values();
    }
    
    public Object clone() {
        Attributes attributes;
        try {
            attributes = (Attributes)super.clone();
        }
        catch (final CloneNotSupportedException ex) {
            return null;
        }
        attributes.map = (Map)((HashMap)this.map).clone();
        return attributes;
    }
    
    public int hashCode() {
        return this.map.hashCode();
    }
    
    public boolean equals(final Object o) {
        return this == o || (o instanceof Attributes && this.map.equals(((Attributes)o).map));
    }
    
    public String getValue(final Name name) {
        return (String)this.map.get(name);
    }
    
    public String getValue(final String s) {
        return (String)this.map.get(new Name(s));
    }
    
    public String putValue(final String s, final String s2) {
        return (String)this.map.put(new Name(s), s2);
    }
    
    public static class Name
    {
        private String name;
        private int hashCode;
        public static final Name CLASS_PATH;
        public static final Name MANIFEST_VERSION;
        public static final Name MAIN_CLASS;
        public static final Name SIGNATURE_VERSION;
        public static final Name CONTENT_TYPE;
        public static final Name SEALED;
        public static final Name IMPLEMENTATION_TITLE;
        public static final Name IMPLEMENTATION_VERSION;
        public static final Name IMPLEMENTATION_VENDOR;
        public static final Name SPECIFICATION_TITLE;
        public static final Name SPECIFICATION_VERSION;
        public static final Name SPECIFICATION_VENDOR;
        public static final Name EXTENSION_LIST;
        public static final Name EXTENSION_NAME;
        public static final Name EXTENSION_INSTALLATION;
        public static final Name IMPLEMENTATION_VENDOR_ID;
        public static final Name IMPLEMENTATION_URL;
        
        static {
            CLASS_PATH = new Name("Class-Path", false);
            MANIFEST_VERSION = new Name("Manifest-Version", false);
            MAIN_CLASS = new Name("Main-Class", false);
            SIGNATURE_VERSION = new Name("Signature-Version", false);
            CONTENT_TYPE = new Name("Content-Type", false);
            SEALED = new Name("Sealed", false);
            IMPLEMENTATION_TITLE = new Name("Implementation-Title", false);
            IMPLEMENTATION_VERSION = new Name("Implementation-Version", false);
            IMPLEMENTATION_VENDOR = new Name("Implementation-Vendor", false);
            SPECIFICATION_TITLE = new Name("Specification-Title", false);
            SPECIFICATION_VERSION = new Name("Specification-Version", false);
            SPECIFICATION_VENDOR = new Name("Specification-Vendor", false);
            EXTENSION_LIST = new Name("Extension-List", false);
            EXTENSION_NAME = new Name("Extension-Name", false);
            EXTENSION_INSTALLATION = new Name("Extension-Installation", false);
            IMPLEMENTATION_VENDOR_ID = new Name("Implementation-Vendor-Id", false);
            IMPLEMENTATION_URL = new Name("Implementation-URL", false);
        }
        
        public Name(final String name) {
            int length = name.length();
            if (length == 0) {
                throw new IllegalArgumentException();
            }
            while (--length >= 0) {
                final char char1 = name.charAt(length);
                if ((char1 < 'a' || char1 > 'z') && (char1 < 'A' || char1 > 'Z') && char1 != '_' && char1 != '-' && (char1 < '0' || char1 > '9')) {
                    throw new IllegalArgumentException(name);
                }
            }
            this.name = name;
        }
        
        Name(final String name, final boolean b) {
            this.name = name;
        }
        
        public String toString() {
            return this.name;
        }
        
        public boolean equals(final Object o) {
            return o != null && (o.getClass() == this.getClass() && this.name.equalsIgnoreCase(((Name)o).name));
        }
        
        public int hashCode() {
            if (this.hashCode == 0) {
                this.hashCode = this.name.toLowerCase().hashCode();
            }
            return this.hashCode;
        }
    }
}
