// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.ObjectInputStream;
import java.io.IOException;
import java.io.ObjectOutputStream;
import java.io.Serializable;

public class TreeMap extends AbstractMap implements SortedMap, Cloneable, Serializable
{
    private static final long serialVersionUID = 919286545866124006L;
    transient int size;
    transient Entry root;
    private Comparator comparator;
    transient int modCount;
    
    public TreeMap() {
        this.size = 0;
        this.modCount = 0;
    }
    
    public TreeMap(final Comparator comparator) {
        this.size = 0;
        this.modCount = 0;
        this.comparator = comparator;
    }
    
    public TreeMap(final Map map) {
        this();
        this.putAll(map);
    }
    
    public TreeMap(final SortedMap sortedMap) {
        this(sortedMap.comparator());
        final Iterator iterator = sortedMap.entrySet().iterator();
        if (iterator.hasNext()) {
            final Map.Entry entry = (Map.Entry)iterator.next();
            Entry entry2 = new Entry(entry.getKey(), entry.getValue());
            this.root = entry2;
            this.size = 1;
            while (iterator.hasNext()) {
                final Map.Entry entry3 = (Map.Entry)iterator.next();
                final Entry right = new Entry(entry3.getKey(), entry3.getValue());
                right.parent = entry2;
                entry2.right = right;
                ++this.size;
                this.balance(right);
                entry2 = right;
            }
        }
    }
    
    void balance(Entry entry) {
        entry.color = true;
        while (entry != this.root && entry.parent.color) {
            if (entry.parent == entry.parent.parent.left) {
                final Entry right = entry.parent.parent.right;
                if (right != null && right.color) {
                    entry.parent.color = false;
                    right.color = false;
                    entry.parent.parent.color = true;
                    entry = entry.parent.parent;
                }
                else {
                    if (entry == entry.parent.right) {
                        entry = entry.parent;
                        this.leftRotate(entry);
                    }
                    entry.parent.color = false;
                    entry.parent.parent.color = true;
                    this.rightRotate(entry.parent.parent);
                }
            }
            else {
                final Entry left = entry.parent.parent.left;
                if (left != null && left.color) {
                    entry.parent.color = false;
                    left.color = false;
                    entry.parent.parent.color = true;
                    entry = entry.parent.parent;
                }
                else {
                    if (entry == entry.parent.left) {
                        entry = entry.parent;
                        this.rightRotate(entry);
                    }
                    entry.parent.color = false;
                    entry.parent.parent.color = true;
                    this.leftRotate(entry.parent.parent);
                }
            }
        }
        this.root.color = false;
    }
    
    public void clear() {
        this.root = null;
        this.size = 0;
        ++this.modCount;
    }
    
    public Object clone() {
        try {
            final TreeMap treeMap = (TreeMap)super.clone();
            if (this.root != null) {
                treeMap.root = this.root.clone(null);
            }
            return treeMap;
        }
        catch (final CloneNotSupportedException ex) {
            return null;
        }
    }
    
    public Comparator comparator() {
        return this.comparator;
    }
    
    public boolean containsKey(final Object o) {
        return this.find(o) != null;
    }
    
    public boolean containsValue(final Object o) {
        return this.root != null && this.containsValue(this.root, o);
    }
    
    private boolean containsValue(final Entry entry, final Object o) {
        if (o == null) {
            if (entry.value != null) {
                return (entry.left != null && this.containsValue(entry.left, o)) || (entry.right != null && this.containsValue(entry.right, o));
            }
        }
        else if (!o.equals(entry.value)) {
            return (entry.left != null && this.containsValue(entry.left, o)) || (entry.right != null && this.containsValue(entry.right, o));
        }
        return true;
    }
    
    public Set entrySet() {
        return new AbstractSet() {
            public int size() {
                return TreeMap.this.size;
            }
            
            public void clear() {
                TreeMap.this.clear();
            }
            
            public boolean contains(final Object o) {
                if (o instanceof Map.Entry) {
                    final Map.Entry entry = (Map.Entry)o;
                    final Object value = TreeMap.this.get(entry.getKey());
                    final Object value2 = entry.getValue();
                    return (value == null) ? (value2 == null) : value.equals(value2);
                }
                return false;
            }
            
            public Iterator iterator() {
                return new TreeMapIterator(TreeMap.this, new MapEntry.Type() {
                    public Object get(final MapEntry mapEntry) {
                        return mapEntry;
                    }
                });
            }
        };
    }
    
    private Entry find(final Object o) {
        Comparable comparable = null;
        if (this.comparator == null) {
            comparable = (Comparable)o;
        }
        int n;
        for (Entry root = this.root; root != null; root = ((n < 0) ? root.left : root.right)) {
            n = ((comparable != null) ? comparable.compareTo(root.key) : this.comparator.compare(o, root.key));
            if (n == 0) {
                return root;
            }
        }
        return null;
    }
    
    Entry findAfter(final Object o) {
        Comparable comparable = null;
        if (this.comparator == null) {
            comparable = (Comparable)o;
        }
        Entry entry = this.root;
        Entry entry2 = null;
        while (entry != null) {
            final int n = (comparable != null) ? comparable.compareTo(entry.key) : this.comparator.compare(o, entry.key);
            if (n == 0) {
                return entry;
            }
            if (n < 0) {
                entry2 = entry;
                entry = entry.left;
            }
            else {
                entry = entry.right;
            }
        }
        return entry2;
    }
    
    Entry findBefore(final Object o) {
        Comparable comparable = null;
        if (this.comparator == null) {
            comparable = (Comparable)o;
        }
        Entry entry = this.root;
        Entry entry2 = null;
        while (entry != null) {
            if (((comparable != null) ? comparable.compareTo(entry.key) : this.comparator.compare(o, entry.key)) <= 0) {
                entry = entry.left;
            }
            else {
                entry2 = entry;
                entry = entry.right;
            }
        }
        return entry2;
    }
    
    public Object firstKey() {
        if (this.root != null) {
            return minimum(this.root).key;
        }
        throw new NoSuchElementException();
    }
    
    private void fixup(Entry entry) {
        while (entry != this.root && !entry.color) {
            if (entry == entry.parent.left) {
                Entry entry2 = entry.parent.right;
                if (entry2 == null) {
                    entry = entry.parent;
                }
                else {
                    if (entry2.color) {
                        entry2.color = false;
                        entry.parent.color = true;
                        this.leftRotate(entry.parent);
                        entry2 = entry.parent.right;
                        if (entry2 == null) {
                            entry = entry.parent;
                            continue;
                        }
                    }
                    if ((entry2.left == null || !entry2.left.color) && (entry2.right == null || !entry2.right.color)) {
                        entry2.color = true;
                        entry = entry.parent;
                    }
                    else {
                        if (entry2.right == null || !entry2.right.color) {
                            entry2.left.color = false;
                            entry2.color = true;
                            this.rightRotate(entry2);
                            entry2 = entry.parent.right;
                        }
                        entry2.color = entry.parent.color;
                        entry.parent.color = false;
                        entry2.right.color = false;
                        this.leftRotate(entry.parent);
                        entry = this.root;
                    }
                }
            }
            else {
                Entry entry3 = entry.parent.left;
                if (entry3 == null) {
                    entry = entry.parent;
                }
                else {
                    if (entry3.color) {
                        entry3.color = false;
                        entry.parent.color = true;
                        this.rightRotate(entry.parent);
                        entry3 = entry.parent.left;
                        if (entry3 == null) {
                            entry = entry.parent;
                            continue;
                        }
                    }
                    if ((entry3.left == null || !entry3.left.color) && (entry3.right == null || !entry3.right.color)) {
                        entry3.color = true;
                        entry = entry.parent;
                    }
                    else {
                        if (entry3.left == null || !entry3.left.color) {
                            entry3.right.color = false;
                            entry3.color = true;
                            this.leftRotate(entry3);
                            entry3 = entry.parent.left;
                        }
                        entry3.color = entry.parent.color;
                        entry.parent.color = false;
                        entry3.left.color = false;
                        this.rightRotate(entry.parent);
                        entry = this.root;
                    }
                }
            }
        }
        entry.color = false;
    }
    
    public Object get(final Object o) {
        final Entry find = this.find(o);
        if (find != null) {
            return find.value;
        }
        return null;
    }
    
    public SortedMap headMap(final Object o) {
        if (this.comparator == null) {
            ((Comparable)o).compareTo(o);
        }
        else {
            this.comparator.compare(o, o);
        }
        return new SubMap(this, o);
    }
    
    public Set keySet() {
        if (super.keySet == null) {
            super.keySet = new AbstractSet() {
                public boolean contains(final Object o) {
                    return TreeMap.this.containsKey(o);
                }
                
                public int size() {
                    return TreeMap.this.size;
                }
                
                public void clear() {
                    TreeMap.this.clear();
                }
                
                public Iterator iterator() {
                    return new TreeMapIterator(TreeMap.this, new MapEntry.Type() {
                        public Object get(final MapEntry mapEntry) {
                            return mapEntry.key;
                        }
                    });
                }
            };
        }
        return super.keySet;
    }
    
    public Object lastKey() {
        if (this.root != null) {
            return maximum(this.root).key;
        }
        throw new NoSuchElementException();
    }
    
    private void leftRotate(final Entry entry) {
        final Entry right = entry.right;
        entry.right = right.left;
        if (right.left != null) {
            right.left.parent = entry;
        }
        right.parent = entry.parent;
        if (entry.parent == null) {
            this.root = right;
        }
        else if (entry == entry.parent.left) {
            entry.parent.left = right;
        }
        else {
            entry.parent.right = right;
        }
        right.left = entry;
        entry.parent = right;
    }
    
    static Entry maximum(Entry right) {
        while (right.right != null) {
            right = right.right;
        }
        return right;
    }
    
    static Entry minimum(Entry left) {
        while (left.left != null) {
            left = left.left;
        }
        return left;
    }
    
    static Entry predecessor(Entry entry) {
        if (entry.left != null) {
            return maximum(entry.left);
        }
        Entry entry2;
        for (entry2 = entry.parent; entry2 != null && entry == entry2.left; entry = entry2, entry2 = entry2.parent) {}
        return entry2;
    }
    
    public Object put(final Object o, final Object value) {
        final Entry rbInsert = this.rbInsert(o);
        final Object value2 = rbInsert.value;
        rbInsert.value = value;
        return value2;
    }
    
    public void putAll(final Map map) {
        super.putAll(map);
    }
    
    void rbDelete(final Entry entry) {
        final Entry entry2 = (entry.left == null || entry.right == null) ? entry : successor(entry);
        final Entry right = (entry2.left != null) ? entry2.left : entry2.right;
        if (right != null) {
            right.parent = entry2.parent;
        }
        if (entry2.parent == null) {
            this.root = right;
        }
        else if (entry2 == entry2.parent.left) {
            entry2.parent.left = right;
        }
        else {
            entry2.parent.right = right;
        }
        ++this.modCount;
        if (entry2 != entry) {
            entry.key = entry2.key;
            entry.value = entry2.value;
        }
        if (!entry2.color && this.root != null) {
            if (right == null) {
                this.fixup(entry2.parent);
            }
            else {
                this.fixup(right);
            }
        }
        --this.size;
    }
    
    private Entry rbInsert(final Object o) {
        int n = 0;
        Comparable comparable = null;
        if (this.comparator == null) {
            comparable = (Comparable)o;
        }
        Entry parent = null;
        for (Entry root = this.root; root != null; root = ((n < 0) ? root.left : root.right)) {
            parent = root;
            n = ((comparable != null) ? comparable.compareTo(root.key) : this.comparator.compare(o, root.key));
            if (n == 0) {
                return root;
            }
        }
        ++this.size;
        ++this.modCount;
        final Entry right = new Entry(o);
        if (parent == null) {
            return this.root = right;
        }
        right.parent = parent;
        if (n < 0) {
            parent.left = right;
        }
        else {
            parent.right = right;
        }
        this.balance(right);
        return right;
    }
    
    public Object remove(final Object o) {
        final Entry find = this.find(o);
        if (find == null) {
            return null;
        }
        final Object value = find.value;
        this.rbDelete(find);
        return value;
    }
    
    private void rightRotate(final Entry entry) {
        final Entry left = entry.left;
        entry.left = left.right;
        if (left.right != null) {
            left.right.parent = entry;
        }
        left.parent = entry.parent;
        if (entry.parent == null) {
            this.root = left;
        }
        else if (entry == entry.parent.right) {
            entry.parent.right = left;
        }
        else {
            entry.parent.left = left;
        }
        left.right = entry;
        entry.parent = left;
    }
    
    public int size() {
        return this.size;
    }
    
    public SortedMap subMap(final Object o, final Object o2) {
        if (this.comparator == null) {
            if (((Comparable)o).compareTo(o2) <= 0) {
                return new SubMap(o, this, o2);
            }
        }
        else if (this.comparator.compare(o, o2) <= 0) {
            return new SubMap(o, this, o2);
        }
        throw new IllegalArgumentException();
    }
    
    static Entry successor(Entry entry) {
        if (entry.right != null) {
            return minimum(entry.right);
        }
        Entry entry2;
        for (entry2 = entry.parent; entry2 != null && entry == entry2.right; entry = entry2, entry2 = entry2.parent) {}
        return entry2;
    }
    
    public SortedMap tailMap(final Object o) {
        if (this.comparator == null) {
            ((Comparable)o).compareTo(o);
        }
        else {
            this.comparator.compare(o, o);
        }
        return new SubMap(o, this);
    }
    
    public Collection values() {
        if (super.valuesCollection == null) {
            super.valuesCollection = new AbstractCollection() {
                public boolean contains(final Object o) {
                    return TreeMap.this.containsValue(o);
                }
                
                public int size() {
                    return TreeMap.this.size;
                }
                
                public void clear() {
                    TreeMap.this.clear();
                }
                
                public Iterator iterator() {
                    return new TreeMapIterator(TreeMap.this, new MapEntry.Type() {
                        public Object get(final MapEntry mapEntry) {
                            return mapEntry.value;
                        }
                    });
                }
            };
        }
        return super.valuesCollection;
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        objectOutputStream.writeInt(this.size);
        if (this.size > 0) {
            for (Entry entry = minimum(this.root); entry != null; entry = successor(entry)) {
                objectOutputStream.writeObject(entry.key);
                objectOutputStream.writeObject(entry.value);
            }
        }
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        objectInputStream.defaultReadObject();
        this.size = objectInputStream.readInt();
        Entry parent = null;
        int size = this.size;
        while (--size >= 0) {
            final Entry entry = new Entry(objectInputStream.readObject());
            entry.value = objectInputStream.readObject();
            if (parent == null) {
                this.root = entry;
            }
            else {
                entry.parent = parent;
                this.balance(parent.right = entry);
            }
            parent = entry;
        }
    }
    
    static class Entry extends MapEntry
    {
        Entry parent;
        Entry left;
        Entry right;
        boolean color;
        
        Entry(final Object o) {
            super(o);
        }
        
        Entry(final Object o, final Object o2) {
            super(o, o2);
        }
        
        Entry clone(final Entry parent) {
            final Entry entry = (Entry)super.clone();
            entry.parent = parent;
            if (this.left != null) {
                entry.left = this.left.clone(entry);
            }
            if (this.right != null) {
                entry.right = this.right.clone(entry);
            }
            return entry;
        }
    }
    
    static final class SubMap extends AbstractMap implements SortedMap
    {
        private final TreeMap backingMap;
        private boolean hasStart;
        private boolean hasEnd;
        private Object startKey;
        private Object endKey;
        
        SubMap(final Object startKey, final TreeMap backingMap) {
            this.backingMap = backingMap;
            this.hasStart = true;
            this.startKey = startKey;
        }
        
        SubMap(final Object startKey, final TreeMap backingMap, final Object endKey) {
            this.backingMap = backingMap;
            final boolean b = true;
            this.hasEnd = b;
            this.hasStart = b;
            this.startKey = startKey;
            this.endKey = endKey;
        }
        
        SubMap(final TreeMap backingMap, final Object endKey) {
            this.backingMap = backingMap;
            this.hasEnd = true;
            this.endKey = endKey;
        }
        
        private void checkRange(final Object o) {
            if (this.backingMap.comparator() == null) {
                final Comparable comparable = (Comparable)o;
                if (this.hasStart && comparable.compareTo(this.startKey) < 0) {
                    throw new IllegalArgumentException();
                }
                if (this.hasEnd && comparable.compareTo(this.endKey) >= 0) {
                    throw new IllegalArgumentException();
                }
            }
            else {
                if (this.hasStart && this.backingMap.comparator().compare(o, this.startKey) < 0) {
                    throw new IllegalArgumentException();
                }
                if (this.hasEnd && this.backingMap.comparator().compare(o, this.endKey) >= 0) {
                    throw new IllegalArgumentException();
                }
            }
        }
        
        private boolean checkRange(final Object o, final boolean b, final boolean b2) {
            if (this.backingMap.comparator() == null) {
                final Comparable comparable = (Comparable)o;
                if (b && comparable.compareTo(this.startKey) < 0) {
                    return false;
                }
                if (b2 && comparable.compareTo(this.endKey) >= 0) {
                    return false;
                }
            }
            else {
                if (b && this.backingMap.comparator().compare(o, this.startKey) < 0) {
                    return false;
                }
                if (b2 && this.backingMap.comparator().compare(o, this.endKey) >= 0) {
                    return false;
                }
            }
            return true;
        }
        
        public Comparator comparator() {
            return this.backingMap.comparator();
        }
        
        public boolean containsKey(final Object o) {
            return this.checkRange(o, this.hasStart, this.hasEnd) && this.backingMap.containsKey(o);
        }
        
        public Set entrySet() {
            return new SubMapSet(this.hasStart, this.startKey, this.backingMap, this.hasEnd, this.endKey, new MapEntry.Type() {
                public Object get(final MapEntry mapEntry) {
                    return mapEntry;
                }
            }) {
                
                public boolean contains(final Object o) {
                    if (o instanceof Map.Entry) {
                        final Map.Entry entry = (Map.Entry)o;
                        final Object value = SubMap.this.get(entry.getKey());
                        final Object value2 = entry.getValue();
                        return (value == null) ? (value2 == null) : value.equals(value2);
                    }
                    return false;
                }
            };
        }
        
        public Object firstKey() {
            if (!this.hasStart) {
                return this.backingMap.firstKey();
            }
            final TreeMap.Entry after = this.backingMap.findAfter(this.startKey);
            if (after != null && this.checkRange(after.key, false, this.hasEnd)) {
                return after.key;
            }
            throw new NoSuchElementException();
        }
        
        public Object get(final Object o) {
            if (this.checkRange(o, this.hasStart, this.hasEnd)) {
                return this.backingMap.get(o);
            }
            return null;
        }
        
        public SortedMap headMap(final Object o) {
            this.checkRange(o);
            if (this.hasStart) {
                return new SubMap(this.startKey, this.backingMap, o);
            }
            return new SubMap(this.backingMap, o);
        }
        
        public boolean isEmpty() {
            if (this.hasStart) {
                final TreeMap.Entry after = this.backingMap.findAfter(this.startKey);
                return after == null || !this.checkRange(after.key, false, this.hasEnd);
            }
            return this.backingMap.findBefore(this.endKey) == null;
        }
        
        public Set keySet() {
            if (super.keySet == null) {
                super.keySet = new SubMapSet(this.hasStart, this.startKey, this.backingMap, this.hasEnd, this.endKey, new MapEntry.Type() {
                    public Object get(final MapEntry mapEntry) {
                        return mapEntry.key;
                    }
                }) {
                    
                    public boolean contains(final Object o) {
                        return SubMap.this.containsKey(o);
                    }
                };
            }
            return super.keySet;
        }
        
        public Object lastKey() {
            if (!this.hasEnd) {
                return this.backingMap.lastKey();
            }
            final TreeMap.Entry before = this.backingMap.findBefore(this.endKey);
            if (before != null && this.checkRange(before.key, this.hasStart, false)) {
                return before.key;
            }
            throw new NoSuchElementException();
        }
        
        public Object put(final Object o, final Object o2) {
            if (this.checkRange(o, this.hasStart, this.hasEnd)) {
                return this.backingMap.put(o, o2);
            }
            throw new IllegalArgumentException();
        }
        
        public Object remove(final Object o) {
            if (this.checkRange(o, this.hasStart, this.hasEnd)) {
                return this.backingMap.remove(o);
            }
            return null;
        }
        
        public SortedMap subMap(final Object o, final Object o2) {
            this.checkRange(o);
            this.checkRange(o2);
            final Comparator comparator = this.backingMap.comparator();
            if (comparator == null) {
                if (((Comparable)o).compareTo(o2) <= 0) {
                    return new SubMap(o, this.backingMap, o2);
                }
            }
            else if (comparator.compare(o, o2) <= 0) {
                return new SubMap(o, this.backingMap, o2);
            }
            throw new IllegalArgumentException();
        }
        
        public SortedMap tailMap(final Object o) {
            this.checkRange(o);
            if (this.hasEnd) {
                return new SubMap(o, this.backingMap, this.endKey);
            }
            return new SubMap(o, this.backingMap);
        }
        
        public Collection values() {
            return new SubMapSet(this.hasStart, this.startKey, this.backingMap, this.hasEnd, this.endKey, new MapEntry.Type() {
                public Object get(final MapEntry mapEntry) {
                    return mapEntry.value;
                }
            });
        }
        
        static class SubMapSet extends AbstractSet implements Set
        {
            final TreeMap backingMap;
            boolean hasStart;
            boolean hasEnd;
            Object startKey;
            Object endKey;
            final MapEntry.Type type;
            
            SubMapSet(final TreeMap backingMap, final MapEntry.Type type) {
                this.backingMap = backingMap;
                this.type = type;
            }
            
            SubMapSet(final boolean hasStart, final Object startKey, final TreeMap treeMap, final boolean hasEnd, final Object endKey, final MapEntry.Type type) {
                this(treeMap, type);
                this.hasStart = hasStart;
                this.startKey = startKey;
                this.hasEnd = hasEnd;
                this.endKey = endKey;
            }
            
            void checkRange(final Object o) {
                if (this.backingMap.comparator() == null) {
                    final Comparable comparable = (Comparable)o;
                    if (this.hasStart && comparable.compareTo(this.startKey) < 0) {
                        throw new IllegalArgumentException();
                    }
                    if (this.hasEnd && comparable.compareTo(this.endKey) >= 0) {
                        throw new IllegalArgumentException();
                    }
                }
                else {
                    if (this.hasStart && this.backingMap.comparator().compare(o, this.startKey) < 0) {
                        throw new IllegalArgumentException();
                    }
                    if (this.hasEnd && this.backingMap.comparator().compare(o, this.endKey) >= 0) {
                        throw new IllegalArgumentException();
                    }
                }
            }
            
            boolean checkRange(final Object o, final boolean b, final boolean b2) {
                if (this.backingMap.comparator() == null) {
                    final Comparable comparable = (Comparable)o;
                    if (b && comparable.compareTo(this.startKey) < 0) {
                        return false;
                    }
                    if (b2 && comparable.compareTo(this.endKey) >= 0) {
                        return false;
                    }
                }
                else {
                    if (b && this.backingMap.comparator().compare(o, this.startKey) < 0) {
                        return false;
                    }
                    if (b2 && this.backingMap.comparator().compare(o, this.endKey) >= 0) {
                        return false;
                    }
                }
                return true;
            }
            
            public boolean isEmpty() {
                if (this.hasStart) {
                    final TreeMap.Entry after = this.backingMap.findAfter(this.startKey);
                    return after == null || !this.checkRange(after.key, false, this.hasEnd);
                }
                return this.backingMap.findBefore(this.endKey) == null;
            }
            
            public Iterator iterator() {
                TreeMap.Entry entry;
                if (this.hasStart) {
                    entry = this.backingMap.findAfter(this.startKey);
                    if (entry != null && !this.checkRange(entry.key, false, this.hasEnd)) {
                        entry = null;
                    }
                }
                else {
                    entry = this.backingMap.findBefore(this.endKey);
                    if (entry != null) {
                        entry = TreeMap.minimum(this.backingMap.root);
                    }
                }
                return new TreeMapIterator(this.backingMap, this.type, entry, this.hasEnd, this.endKey);
            }
            
            public int size() {
                int n = 0;
                final Iterator iterator = this.iterator();
                while (iterator.hasNext()) {
                    ++n;
                    iterator.next();
                }
                return n;
            }
        }
    }
    
    private static final class TreeMapIterator implements Iterator
    {
        private final TreeMap backingMap;
        private int expectedModCount;
        private final MapEntry.Type type;
        private boolean hasEnd;
        private Entry node;
        private Entry lastNode;
        private Object endKey;
        
        TreeMapIterator(final TreeMap backingMap, final MapEntry.Type type) {
            this.hasEnd = false;
            this.backingMap = backingMap;
            this.type = type;
            this.expectedModCount = backingMap.modCount;
            if (backingMap.root != null) {
                this.node = TreeMap.minimum(backingMap.root);
            }
        }
        
        TreeMapIterator(final TreeMap backingMap, final MapEntry.Type type, final Entry node, final boolean hasEnd, final Object endKey) {
            this.hasEnd = false;
            this.backingMap = backingMap;
            this.type = type;
            this.expectedModCount = backingMap.modCount;
            this.node = node;
            this.hasEnd = hasEnd;
            this.endKey = endKey;
        }
        
        public boolean hasNext() {
            return this.node != null;
        }
        
        public Object next() {
            if (this.expectedModCount != this.backingMap.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.node != null) {
                this.lastNode = this.node;
                this.node = TreeMap.successor(this.node);
                if (this.hasEnd && this.node != null) {
                    final Comparator comparator = this.backingMap.comparator();
                    if (comparator == null) {
                        if (((Comparable)this.endKey).compareTo(this.node.key) <= 0) {
                            this.node = null;
                        }
                    }
                    else if (comparator.compare(this.endKey, this.node.key) <= 0) {
                        this.node = null;
                    }
                }
                return this.type.get(this.lastNode);
            }
            throw new NoSuchElementException();
        }
        
        public void remove() {
            if (this.expectedModCount != this.backingMap.modCount) {
                throw new ConcurrentModificationException();
            }
            if (this.lastNode != null) {
                this.backingMap.rbDelete(this.lastNode);
                this.lastNode = null;
                ++this.expectedModCount;
                return;
            }
            throw new IllegalStateException();
        }
    }
}
