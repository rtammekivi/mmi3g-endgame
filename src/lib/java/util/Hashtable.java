// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.io.Serializable;

public class Hashtable extends Dictionary implements Map, Cloneable, Serializable
{
    private static final long serialVersionUID = 1421746759512286392L;
    transient int elementCount;
    transient Entry[] elementData;
    private float loadFactor;
    private int threshold;
    transient int firstSlot;
    transient int lastSlot;
    transient int modCount;
    private static final Enumeration emptyEnumerator;
    
    static {
        emptyEnumerator = new Hashtable(0).getEmptyEnumerator();
    }
    
    private static Entry newEntry(final Object o, final Object o2, final int n) {
        return new Entry(o, o2);
    }
    
    public Hashtable() {
        this(11);
    }
    
    public Hashtable(final int n) {
        this.firstSlot = 0;
        this.lastSlot = -1;
        this.modCount = 0;
        if (n >= 0) {
            this.elementCount = 0;
            this.elementData = new Entry[(n == 0) ? 1 : n];
            this.firstSlot = this.elementData.length;
            this.loadFactor = 0.75f;
            this.computeMaxSize();
            return;
        }
        throw new IllegalArgumentException();
    }
    
    public Hashtable(final int firstSlot, final float loadFactor) {
        this.firstSlot = 0;
        this.lastSlot = -1;
        this.modCount = 0;
        if (firstSlot >= 0 && loadFactor > 0.0f) {
            this.elementCount = 0;
            this.firstSlot = firstSlot;
            this.elementData = new Entry[(firstSlot == 0) ? 1 : firstSlot];
            this.loadFactor = loadFactor;
            this.computeMaxSize();
            return;
        }
        throw new IllegalArgumentException();
    }
    
    public Hashtable(final Map map) {
        this((map.size() < 6) ? 11 : (map.size() << 1));
        this.putAll(map);
    }
    
    private HashEnumerator getEmptyEnumerator() {
        return new HashEnumerator(false);
    }
    
    public synchronized void clear() {
        this.elementCount = 0;
        Arrays.fill(this.elementData, null);
        ++this.modCount;
    }
    
    public synchronized Object clone() {
        try {
            final Hashtable hashtable = (Hashtable)super.clone();
            hashtable.elementData = (Entry[])this.elementData.clone();
            int length = this.elementData.length;
            while (--length >= 0) {
                final Entry entry = this.elementData[length];
                if (entry != null) {
                    hashtable.elementData[length] = (Entry)entry.clone();
                }
            }
            return hashtable;
        }
        catch (final CloneNotSupportedException ex) {
            return null;
        }
    }
    
    private void computeMaxSize() {
        this.threshold = (int)(this.elementData.length * this.loadFactor);
    }
    
    public synchronized boolean contains(final Object o) {
        if (o != null) {
            int length = this.elementData.length;
            while (--length >= 0) {
                for (Entry next = this.elementData[length]; next != null; next = next.next) {
                    if (o.equals(next.value)) {
                        return true;
                    }
                }
            }
            return false;
        }
        throw new NullPointerException();
    }
    
    public synchronized boolean containsKey(final Object o) {
        return this.getEntry(o) != null;
    }
    
    public boolean containsValue(final Object o) {
        return this.contains(o);
    }
    
    public synchronized Enumeration elements() {
        if (this.elementCount == 0) {
            return Hashtable.emptyEnumerator;
        }
        return new HashEnumerator(false);
    }
    
    public Set entrySet() {
        return new Collections.SynchronizedSet(new AbstractSet() {
            public int size() {
                return Hashtable.this.elementCount;
            }
            
            public void clear() {
                Hashtable.this.clear();
            }
            
            public boolean remove(final Object o) {
                if (this.contains(o)) {
                    Hashtable.this.remove(((Map.Entry)o).getKey());
                    return true;
                }
                return false;
            }
            
            public boolean contains(final Object o) {
                return o instanceof Map.Entry && o.equals(Hashtable.this.getEntry(((Map.Entry)o).getKey()));
            }
            
            public Iterator iterator() {
                return new HashIterator(new MapEntry.Type() {
                    public Object get(final MapEntry mapEntry) {
                        return mapEntry;
                    }
                });
            }
        }, this);
    }
    
    public synchronized boolean equals(final Object o) {
        if (this == o) {
            return true;
        }
        if (!(o instanceof Map)) {
            return false;
        }
        final Map map = (Map)o;
        if (this.size() != map.size()) {
            return false;
        }
        final Set entrySet = map.entrySet();
        final Iterator iterator = this.entrySet().iterator();
        while (iterator.hasNext()) {
            if (!entrySet.contains(iterator.next())) {
                return false;
            }
        }
        return true;
    }
    
    public synchronized Object get(final Object o) {
        final int hashCode = o.hashCode();
        for (Entry next = this.elementData[(hashCode & Integer.MAX_VALUE) % this.elementData.length]; next != null; next = next.next) {
            if (next.equalsKey(o, hashCode)) {
                return next.value;
            }
        }
        return null;
    }
    
    Entry getEntry(final Object o) {
        final int hashCode = o.hashCode();
        for (Entry next = this.elementData[(hashCode & Integer.MAX_VALUE) % this.elementData.length]; next != null; next = next.next) {
            if (next.equalsKey(o, hashCode)) {
                return next;
            }
        }
        return null;
    }
    
   	public synchronized int hashCode() {
   		int result = 0;
   		Iterator it = entrySet().iterator();
   		while (it.hasNext()) {
   			Map.Entry entry = (Map.Entry) it.next();
   			Object key = entry.getKey();
   			Object value = entry.getValue();
   			int hash = (key != this ? key.hashCode() : 0)
   					^ (value != this ? (value != null ? value.hashCode() : 0)
   							: 0);
   			result += hash;
   		}
   		return result;
   	}
    
    public synchronized boolean isEmpty() {
        return this.elementCount == 0;
    }
    
    public synchronized Enumeration keys() {
        if (this.elementCount == 0) {
            return Hashtable.emptyEnumerator;
        }
        return new HashEnumerator(true);
    }
    
    public Set keySet() {
        return new Collections.SynchronizedSet(new AbstractSet() {
            public boolean contains(final Object o) {
                return Hashtable.this.containsKey(o);
            }
            
            public int size() {
                return Hashtable.this.elementCount;
            }
            
            public void clear() {
                Hashtable.this.clear();
            }
            
            public boolean remove(final Object o) {
                if (Hashtable.this.containsKey(o)) {
                    Hashtable.this.remove(o);
                    return true;
                }
                return false;
            }
            
            public Iterator iterator() {
                return new HashIterator(new MapEntry.Type() {
                    public Object get(final MapEntry mapEntry) {
                        return mapEntry.key;
                    }
                });
            }
        }, this);
    }
    
    public synchronized Object put(final Object o, final Object value) {
        if (o == null || value == null) {
            throw new NullPointerException();
        }
        final int hashCode = o.hashCode();
        int n = (hashCode & Integer.MAX_VALUE) % this.elementData.length;
        Entry next;
        for (next = this.elementData[n]; next != null && !next.equalsKey(o, hashCode); next = next.next) {}
        if (next == null) {
            ++this.modCount;
            if (++this.elementCount > this.threshold) {
                this.rehash();
                n = (hashCode & Integer.MAX_VALUE) % this.elementData.length;
            }
            if (n < this.firstSlot) {
                this.firstSlot = n;
            }
            if (n > this.lastSlot) {
                this.lastSlot = n;
            }
            final Entry entry = newEntry(o, value, hashCode);
            entry.next = this.elementData[n];
            this.elementData[n] = entry;
            return null;
        }
        final Object value2 = next.value;
        next.value = value;
        return value2;
    }
    
    public synchronized void putAll(final Map map) {
        final Iterator iterator = map.entrySet().iterator();
        while (iterator.hasNext()) {
            final Map.Entry entry = (Map.Entry)iterator.next();
            this.put(entry.getKey(), entry.getValue());
        }
    }
    
    protected void rehash() {
        int n = (this.elementData.length << 1) + 1;
        if (n == 0) {
            n = 1;
        }
        int firstSlot = n;
        int lastSlot = -1;
        final Entry[] elementData = new Entry[n];
        int n2 = this.lastSlot + 1;
        while (--n2 >= this.firstSlot) {
            Entry next;
            for (Entry entry = this.elementData[n2]; entry != null; entry = next) {
                final int n3 = (entry.getKeyHash() & Integer.MAX_VALUE) % n;
                if (n3 < firstSlot) {
                    firstSlot = n3;
                }
                if (n3 > lastSlot) {
                    lastSlot = n3;
                }
                next = entry.next;
                entry.next = elementData[n3];
                elementData[n3] = entry;
            }
        }
        this.firstSlot = firstSlot;
        this.lastSlot = lastSlot;
        this.elementData = elementData;
        this.computeMaxSize();
    }
    
    public synchronized Object remove(final Object o) {
        final int hashCode = o.hashCode();
        final int n = (hashCode & Integer.MAX_VALUE) % this.elementData.length;
        Entry entry = null;
        Entry next;
        for (next = this.elementData[n]; next != null && !next.equalsKey(o, hashCode); next = next.next) {
            entry = next;
        }
        if (next != null) {
            ++this.modCount;
            if (entry == null) {
                this.elementData[n] = next.next;
            }
            else {
                entry.next = next.next;
            }
            --this.elementCount;
            final Object value = next.value;
            next.value = null;
            return value;
        }
        return null;
    }
    
    public synchronized int size() {
        return this.elementCount;
    }
    
    public synchronized String toString() {
        if (this.isEmpty()) {
            return "{}";
        }
        final StringBuffer sb = new StringBuffer(this.size() * 28);
        sb.append('{');
        for (int i = this.lastSlot; i >= this.firstSlot; --i) {
            for (Entry next = this.elementData[i]; next != null; next = next.next) {
                if (next.key != this) {
                    sb.append(next.key);
                }
                else {
                    sb.append("(this Map)");
                }
                sb.append('=');
                if (next.value != this) {
                    sb.append(next.value);
                }
                else {
                    sb.append("(this Map)");
                }
                sb.append(", ");
            }
        }
        if (this.elementCount > 0) {
            sb.setLength(sb.length() - 2);
        }
        sb.append('}');
        return sb.toString();
    }
    
    public Collection values() {
        return new Collections.SynchronizedCollection(new AbstractCollection() {
            public boolean contains(final Object o) {
                return Hashtable.this.contains(o);
            }
            
            public int size() {
                return Hashtable.this.elementCount;
            }
            
            public void clear() {
                Hashtable.this.clear();
            }
            
            public Iterator iterator() {
                return new HashIterator(new MapEntry.Type() {
                    public Object get(final MapEntry mapEntry) {
                        return mapEntry.value;
                    }
                });
            }
        }, this);
    }
    
    private synchronized void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        objectOutputStream.writeInt(this.elementData.length);
        objectOutputStream.writeInt(this.elementCount);
        int length = this.elementData.length;
        while (--length >= 0) {
            for (Entry next = this.elementData[length]; next != null; next = next.next) {
                objectOutputStream.writeObject(next.key);
                objectOutputStream.writeObject(next.value);
            }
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
            final int hashCode = object.hashCode();
            final int n = (hashCode & Integer.MAX_VALUE) % int1;
            if (n < this.firstSlot) {
                this.firstSlot = n;
            }
            if (n > this.lastSlot) {
                this.lastSlot = n;
            }
            final Entry entry = newEntry(object, objectInputStream.readObject(), hashCode);
            entry.next = this.elementData[n];
            this.elementData[n] = entry;
        }
    }
    
    private static class Entry extends MapEntry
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
        
        public Object setValue(final Object value) {
            if (value == null) {
                throw new NullPointerException();
            }
            final Object value2 = super.value;
            super.value = value;
            return value2;
        }
        
        public int getKeyHash() {
            return super.key.hashCode();
        }
        
        public boolean equalsKey(final Object o, final int n) {
            return super.key.equals(o);
        }
        
        public String toString() {
            return super.key + "=" + super.value;
        }
    }
    
    private final class HashIterator implements Iterator
    {
        private int position;
        private int expectedModCount;
        private MapEntry.Type type;
        private Entry lastEntry;
        private int lastPosition;
        private boolean canRemove;
        
        HashIterator(final MapEntry.Type type) {
            this.canRemove = false;
            this.type = type;
            this.position = Hashtable.this.lastSlot;
            this.expectedModCount = Hashtable.this.modCount;
        }
        
        public boolean hasNext() {
            if (this.lastEntry != null && this.lastEntry.next != null) {
                return true;
            }
            while (this.position >= Hashtable.this.firstSlot) {
                if (Hashtable.this.elementData[this.position] != null) {
                    return true;
                }
                --this.position;
            }
            return false;
        }
        
        public Object next() {
            if (this.expectedModCount != Hashtable.this.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.lastEntry != null) {
                this.lastEntry = this.lastEntry.next;
            }
            if (this.lastEntry == null) {
                while (this.position >= Hashtable.this.firstSlot && (this.lastEntry = Hashtable.this.elementData[this.position]) == null) {
                    --this.position;
                }
                if (this.lastEntry != null) {
                    this.lastPosition = this.position;
                    --this.position;
                }
            }
            if (this.lastEntry != null) {
                this.canRemove = true;
                return this.type.get(this.lastEntry);
            }
            throw new NoSuchElementException();
        }
        
        public void remove() {
            if (this.expectedModCount == Hashtable.this.modCount) {
                if (this.canRemove) {
                    this.canRemove = false;
                    synchronized (Hashtable.this) {
                        boolean b = false;
                        Entry next = Hashtable.this.elementData[this.lastPosition];
                        if (next == this.lastEntry) {
                            Hashtable.this.elementData[this.lastPosition] = next.next;
                            b = true;
                        }
                        else {
                            while (next != null && next.next != this.lastEntry) {
                                next = next.next;
                            }
                            if (next != null) {
                                next = this.lastEntry.next;
                                b = true;
                            }
                        }
                        if (b) {
                            final Hashtable this$0 = Hashtable.this;
                            ++this$0.modCount;
                            final Hashtable this$2 = Hashtable.this;
                            --this$2.elementCount;
                            ++this.expectedModCount;
                            return;
                        }
                    }
                    throw new ConcurrentModificationException();
                }
                throw new IllegalStateException();
            }
            throw new ConcurrentModificationException();
        }
    }
    
    private final class HashEnumerator implements Enumeration
    {
        boolean key;
        int start;
        Entry entry;
        
        HashEnumerator(final boolean key) {
            this.key = key;
            this.start = Hashtable.this.lastSlot + 1;
        }
        
        public boolean hasMoreElements() {
            if (this.entry != null) {
                return true;
            }
            while (--this.start >= Hashtable.this.firstSlot) {
                if (Hashtable.this.elementData[this.start] != null) {
                    this.entry = Hashtable.this.elementData[this.start];
                    return true;
                }
            }
            return false;
        }
        
        public Object nextElement() {
            if (this.hasMoreElements()) {
                final Object o = this.key ? this.entry.key : this.entry.value;
                this.entry = this.entry.next;
                return o;
            }
            throw new NoSuchElementException();
        }
    }
}
