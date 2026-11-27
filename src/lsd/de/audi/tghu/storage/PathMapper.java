/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.storage;

import java.util.ArrayList;
import java.util.List;
import java.util.StringTokenizer;

public class PathMapper {
    private static PathMapper instance = null;
    private PathNode superRoot;

    private PathMapper() {
        this.init();
    }

    public static synchronized PathMapper getInstance() {
        if (instance == null) {
            instance = new PathMapper();
        }
        return instance;
    }

    private void init() {
        this.superRoot = new PathNode("", 0);
        this.defineNameSpace("storage:", 1);
    }

    private PathNode lookup(String string) {
        return this.superRoot.resolve(string);
    }

    private PathNode lookup(int[] nArray) {
        return this.superRoot.resolve(nArray);
    }

    public int[] mapToInt(String string) {
        PathNode pathNode = this.lookup(string);
        return pathNode == null ? null : pathNode.getIntPath();
    }

    public String mapToString(int[] nArray) {
        PathNode pathNode = this.lookup(nArray);
        return pathNode == null ? null : pathNode.getStringPath();
    }

    public void defineNameSpace(String string, int n) {
        new PathNode(this.superRoot, string, n, false);
    }

    public void defineMapping(final String s, final String s2, final int n, final boolean b) {
        final PathNode resolve = this.superRoot.resolve(s);
        if (resolve != null) {
            new PathNode(resolve, s2, n, b);
        }
        else {
            throw new IllegalArgumentException("parentPath " + s + " undefined!");
        }
    }

    private static class PathNode {
        PathNode parent;
        String name;
        int id;
        boolean leaf;
        List children;

        PathNode(final PathNode parent, final String name, final int id, final boolean leaf) {
            this.parent = parent;
            this.name = name;
            this.id = id;
            this.leaf = leaf;
            this.children = (leaf ? null : new ArrayList());
            if (name == null) {
                throw new IllegalArgumentException("name must not be null!");
            }
            if (this.isLeaf()) {
                if (id < 0 || id > 65534) {
                    throw new IllegalArgumentException("id out of bounds!");
                }
            }
            else if (!this.isNameSpace() && (id < 0 || id > 254)) {
                throw new IllegalArgumentException("id out of bounds!");
            }
            if (!this.isRoot()) {
                if (parent.getChild(name) != null) {
                    throw new IllegalArgumentException("name is not unique!");
                }
                if (parent.getChild(id) != null) {
                    throw new IllegalArgumentException("id is not unique!");
                }
                parent.addChild(this);
            }
        }

        PathNode(String string, int n) {
            this(null, string, n, false);
        }

        final PathNode getParent() {
            return this.parent;
        }

        final String getName() {
            return this.name;
        }

        final int getId() {
            return this.id;
        }

        final boolean isRoot() {
            return this.getParent() == null;
        }

        final boolean isLeaf() {
            return this.leaf;
        }

        final boolean isNameSpace() {
            return !this.isRoot() && this.getParent().isRoot();
        }

        final int getDepth() {
            if (this.isRoot()) {
                return 0;
            }
            return this.getParent().getDepth() + 1;
        }

        final PathNode getChild(String string) {
            if (!this.isLeaf()) {
                for (int i = 0; i < this.children.size(); ++i) {
                    PathNode pathNode = (PathNode)this.children.get(i);
                    if (pathNode.getName().equals(string)) {
                        return pathNode;
                    }
                }
            }
            return null;
        }

        public String toString() {
            return this.getStringPath();
        }

        final PathNode getChild(int n) {
            if (!this.isLeaf()) {
                for (int i = 0; i < this.children.size(); ++i) {
                    PathNode pathNode = (PathNode)this.children.get(i);
                    if (pathNode.getId() == n) {
                        return pathNode;
                    }
                }
            }
            return null;
        }

        final void addChild(PathNode pathNode) {
            this.children.add(pathNode);
        }

        final PathNode resolve(int[] nArray, int n) {
            if (n == nArray.length) {
                return this;
            }
            PathNode pathNode = this.getChild(nArray[n]);
            return pathNode == null ? null : pathNode.resolve(nArray, n + 1);
        }

        final PathNode resolve(int[] nArray) {
            return this.resolve(nArray, 0);
        }

        final PathNode resolve(StringTokenizer stringTokenizer) {
            if (stringTokenizer.hasMoreTokens()) {
                String string = stringTokenizer.nextToken();
                if (string.length() == 0) {
                    return this.resolve(stringTokenizer);
                }
                PathNode pathNode = this.getChild(string);
                return pathNode == null ? null : pathNode.resolve(stringTokenizer);
            }
            return this;
        }

        final PathNode resolve(String string) {
            return this.resolve(new StringTokenizer(string, "/"));
        }

        final StringBuffer getStringPath(StringBuffer stringBuffer) {
            if (this.isRoot()) {
                stringBuffer.delete(0, stringBuffer.length());
            } else {
                this.parent.getStringPath(stringBuffer);
                stringBuffer.append(this.getName());
                if (!this.isLeaf()) {
                    stringBuffer.append("/");
                    if (this.isNameSpace()) {
                        stringBuffer.append("/");
                    }
                }
            }
            return stringBuffer;
        }

        final String getStringPath() {
            return this.getStringPath(new StringBuffer()).toString();
        }

        final int[] getIntPath(int[] nArray) {
            if (!this.isRoot()) {
                this.getParent().getIntPath(nArray);
                nArray[this.getDepth() - 1] = this.getId();
            }
            return nArray;
        }

        final int[] getIntPath() {
            return this.getIntPath(new int[this.getDepth()]);
        }
    }
}

