// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.io.Serializable;

public class HashMap extends AbstractMap implements Map, Cloneable, Serializable
{
    private static final long serialVersionUID = 362498820763181265L;
    transient int elementCount;
    transient Entry[] elementData;
    final float loadFactor;
    int threshold;
    transient int modCount;
    private static final int DEFAULT_SIZE = 11;
    
    Entry[] newElementArray(final int n) {
        return new Entry[n];
    }
    
    public HashMap() {
        this(11);
    }
    
    public HashMap(final int n) {
        this.modCount = 0;
        if (n >= 0) {
            this.elementCount = 0;
            this.elementData = this.newElementArray((n == 0) ? 1 : n);
            this.loadFactor = 0.75f;
            this.computeMaxSize();
            return;
        }
        throw new IllegalArgumentException();
    }
    
    public HashMap(final int n, final float loadFactor) {
        this.modCount = 0;
        if (n >= 0 && loadFactor > 0.0f) {
            this.elementCount = 0;
            this.elementData = this.newElementArray((n == 0) ? 1 : n);
            this.loadFactor = loadFactor;
            this.computeMaxSize();
            return;
        }
        throw new IllegalArgumentException();
    }
    
    public HashMap(final Map map) {
        this((map.size() < 6) ? 11 : (map.size() << 1));
        this.putAll(map);
    }
    
    public void clear() {
        if (this.elementCount > 0) {
            this.elementCount = 0;
            Arrays.fill(this.elementData, null);
            ++this.modCount;
        }
    }
    
    public Object clone() {
        try {
            final HashMap hashMap = (HashMap)super.clone();
            hashMap.elementData = this.newElementArray(this.elementData.length);
            for (int i = 0; i < this.elementData.length; ++i) {
                final Entry entry = this.elementData[i];
                if (entry != null) {
                    hashMap.elementData[i] = (Entry)entry.clone();
                }
            }
            return hashMap;
        }
        catch (final CloneNotSupportedException ex) {
            return null;
        }
    }
    
    private void computeMaxSize() {
        this.threshold = (int)(this.elementData.length * this.loadFactor);
    }
    
    public boolean containsKey(final Object o) {
        return this.getEntry(o) != null;
    }
    
    boolean keysEqual(final Object o, final Object o2) {
        return o.equals(o2);
    }
    
    public boolean containsValue(final Object o) {
        if (o != null) {
            int length = this.elementData.length;
            while (--length >= 0) {
                for (Entry next = this.elementData[length]; next != null; next = next.next) {
                    if (o.equals(next.value)) {
                        return true;
                    }
                }
            }
        }
        else {
            int length2 = this.elementData.length;
            while (--length2 >= 0) {
                for (Entry next2 = this.elementData[length2]; next2 != null; next2 = next2.next) {
                    if (next2.value == null) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    
    public Set entrySet() {
        return new HashMapEntrySet(this);
    }
    
    public Object get(final Object o) {
        final Entry entry = this.getEntry(o);
        if (entry != null) {
            return entry.value;
        }
        return null;
    }
    
    Entry getEntry(final Object o) {
        return this.findEntry(o, this.getModuloHash(o));
    }
    
    int getModuloHash(final Object o) {
        if (o == null) {
            return 0;
        }
        return (o.hashCode() & Integer.MAX_VALUE) % this.elementData.length;
    }
    
    Entry findEntry(final Object o, final int n) {
        Entry entry = this.elementData[n];
        if (o != null) {
            while (entry != null) {
                if (this.keysEqual(o, entry.key)) {
                    break;
                }
                entry = entry.next;
            }
        }
        else {
            while (entry != null && entry.key != null) {
                entry = entry.next;
            }
        }
        return entry;
    }
    
    public boolean isEmpty() {
        return this.elementCount == 0;
    }
    
    public Set keySet() {
        if (super.keySet == null) {
            super.keySet = new AbstractSet() {
                public boolean contains(final Object o) {
                    return HashMap.this.containsKey(o);
                }
                
                public int size() {
                    return HashMap.this.size();
                }
                
                public void clear() {
                    HashMap.this.clear();
                }
                
                public boolean remove(final Object o) {
                    if (HashMap.this.containsKey(o)) {
                        HashMap.this.remove(o);
                        return true;
                    }
                    return false;
                }
                
                public Iterator iterator() {
                    return new HashMapIterator(new MapEntry.Type() {
                        public Object get(final MapEntry mapEntry) {
                            return mapEntry.key;
                        }
                    }, HashMap.this);
                }
            };
        }
        return super.keySet;
    }
    
    public Object put(final Object o, final Object value) {
        int moduloHash = this.getModuloHash(o);
        Entry entry = this.findEntry(o, moduloHash);
        if (entry == null) {
            ++this.modCount;
            if (++this.elementCount > this.threshold) {
                this.rehash();
                moduloHash = ((o == null) ? 0 : ((o.hashCode() & Integer.MAX_VALUE) % this.elementData.length));
            }
            entry = this.createEntry(o, moduloHash, null);
        }
        final Object value2 = entry.value;
        entry.value = value;
        return value2;
    }
    
    Entry createEntry(final Object o, final int n, final Object o2) {
        final Entry entry = new Entry(o, o2);
        entry.next = this.elementData[n];
        return this.elementData[n] = entry;
    }
    
    public void putAll(final Map map) {
        super.putAll(map);
    }
    
    void rehash() {
        int n = this.elementData.length << 1;
        if (n == 0) {
            n = 1;
        }
        final Entry[] elementArray = this.newElementArray(n);
        for (int i = 0; i < this.elementData.length; ++i) {
            Entry next;
            for (Entry entry = this.elementData[i]; entry != null; entry = next) {
                final Object key = entry.key;
                final int n2 = (key == null) ? 0 : ((key.hashCode() & Integer.MAX_VALUE) % n);
                next = entry.next;
                entry.next = elementArray[n2];
                elementArray[n2] = entry;
            }
        }
        this.elementData = elementArray;
        this.computeMaxSize();
    }
    
    public Object remove(final Object o) {
        final Entry removeEntry = this.removeEntry(o);
        if (removeEntry != null) {
            return removeEntry.value;
        }
        return null;
    }
    
    Entry removeEntry(final Object o) {
        int n = 0;
        Entry entry = null;
        Entry entry2;
        if (o != null) {
            n = (o.hashCode() & Integer.MAX_VALUE) % this.elementData.length;
            for (entry2 = this.elementData[n]; entry2 != null; entry2 = entry2.next) {
                if (this.keysEqual(o, entry2.key)) {
                    break;
                }
                entry = entry2;
            }
        }
        else {
            for (entry2 = this.elementData[0]; entry2 != null && entry2.key != null; entry2 = entry2.next) {
                entry = entry2;
            }
        }
        if (entry2 == null) {
            return null;
        }
        if (entry == null) {
            this.elementData[n] = entry2.next;
        }
        else {
            entry.next = entry2.next;
        }
        ++this.modCount;
        --this.elementCount;
        return entry2;
    }
    
    public int size() {
        return this.elementCount;
    }
    
    public Collection values() {
        if (super.valuesCollection == null) {
            super.valuesCollection = new AbstractCollection() {
                public boolean contains(final Object o) {
                    return HashMap.this.containsValue(o);
                }
                
                public int size() {
                    return HashMap.this.size();
                }
                
                public void clear() {
                    HashMap.this.clear();
                }
                
                public Iterator iterator() {
                    return new HashMapIterator(new MapEntry.Type() {
                        public Object get(final MapEntry mapEntry) {
                            return mapEntry.value;
                        }
                    }, HashMap.this);
                }
            };
        }
        return super.valuesCollection;
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        objectOutputStream.writeInt(this.elementData.length);
        objectOutputStream.writeInt(this.elementCount);
        final Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            final Entry entry = (Entry)iterator.next();
            objectOutputStream.writeObject(entry.key);
            objectOutputStream.writeObject(entry.value);
            final Entry next = entry.next;
        }
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        final int int1 = objectInputStream.readInt();
        this.elementData = new Entry[int1];
        this.elementCount = objectInputStream.readInt();
        int elementCount = this.elementCount;
        while (--elementCount >= 0) {
            final Object object = objectInputStream.readObject();
            this.createEntry(object, (object.hashCode() & Integer.MAX_VALUE) % int1, objectInputStream.readObject());
        }
    }
    
    static class Entry extends MapEntry
    {
        Entry next;
        
        Entry(final Object o, final Object o2) {
            super(o, o2);
        }
        
        public Object clone() {
            final Entry entry = (Entry)super.clone();
            if (this.next != null) {
                entry.next = (Entry)this.next.clone();
            }
            return entry;
        }
        
        public String toString() {
            return super.key + "=" + super.value;
        }
    }
    
    static class HashMapEntrySet extends AbstractSet
    {
        private final HashMap associatedMap;
        
        public HashMapEntrySet(final HashMap associatedMap) {
            this.associatedMap = associatedMap;
        }
        
        HashMap hashMap() {
            return this.associatedMap;
        }
        
        public int size() {
            return this.associatedMap.elementCount;
        }
        
        public void clear() {
            this.associatedMap.clear();
        }
        
        public boolean remove(final Object o) {
            if (this.contains(o)) {
                this.associatedMap.remove(((Map.Entry)o).getKey());
                return true;
            }
            return false;
        }
        
        public boolean contains(final Object o) {
            return o instanceof Map.Entry && o.equals(this.associatedMap.getEntry(((Map.Entry)o).getKey()));
        }
        
        public Iterator iterator() {
            return new HashMapIterator(new MapEntry.Type() {
                public Object get(final MapEntry mapEntry) {
                    return mapEntry;
                }
            }, this.associatedMap);
        }
    }
    
    static class HashMapIterator implements Iterator
    {
        private int position;
        int expectedModCount;
        final MapEntry.Type type;
        boolean canRemove;
        Entry entry;
        Entry lastEntry;
        final HashMap associatedMap;
        
        HashMapIterator(final MapEntry.Type type, final HashMap associatedMap) {
            this.position = 0;
            this.canRemove = false;
            this.associatedMap = associatedMap;
            this.type = type;
            this.expectedModCount = associatedMap.modCount;
        }
        
        public boolean hasNext() {
            if (this.entry != null) {
                return true;
            }
            while (this.position < this.associatedMap.elementData.length) {
                if (this.associatedMap.elementData[this.position] != null) {
                    return true;
                }
                ++this.position;
            }
            return false;
        }
        
        void checkConcurrentMod() throws ConcurrentModificationException {
            if (this.expectedModCount != this.associatedMap.modCount) {
                throw new ConcurrentModificationException();
            }
        }
        
        public Object next() {
            this.checkConcurrentMod();
            if (!this.hasNext()) {
                throw new NoSuchElementException();
            }
            Entry entry;
            if (this.entry == null) {
                final Entry lastEntry = this.associatedMap.elementData[this.position++];
                this.lastEntry = lastEntry;
                entry = lastEntry;
                this.entry = this.lastEntry.next;
            }
            else {
                if (this.lastEntry.next != this.entry) {
                    this.lastEntry = this.lastEntry.next;
                }
                entry = this.entry;
                this.entry = this.entry.next;
            }
            this.canRemove = true;
            return this.type.get(entry);
        }
        
        public void remove() {
            this.checkConcurrentMod();
            if (!this.canRemove) {
                throw new IllegalStateException();
            }
            this.canRemove = false;
            final HashMap associatedMap = this.associatedMap;
            ++associatedMap.modCount;
            if (this.lastEntry.next == this.entry) {
                Entry[] elementData;
                int position;
                do {
                    elementData = this.associatedMap.elementData;
                    position = this.position - 1;
                    this.position = position;
                } while (elementData[position] == null);
                this.associatedMap.elementData[this.position] = this.associatedMap.elementData[this.position].next;
                this.entry = null;
            }
            else {
                this.lastEntry.next = this.entry;
            }
            final HashMap associatedMap2 = this.associatedMap;
            --associatedMap2.elementCount;
            ++this.expectedModCount;
        }
    }
}
