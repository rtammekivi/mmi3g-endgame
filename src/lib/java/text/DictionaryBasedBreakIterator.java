/*
 * Decompiled with CFR 0.152.
 */
package java.text;

import com.ibm.oti.util.Msg;
import java.io.IOException;
import java.io.InputStream;
import java.text.BreakDictionary;
import java.text.CharSet;
import java.text.CharacterIterator;
import java.text.RuleBasedBreakIterator;
import java.util.Hashtable;
import java.util.Stack;
import java.util.Vector;

class DictionaryBasedBreakIterator
extends RuleBasedBreakIterator {
    private BreakDictionary dictionary;
    private boolean[] categoryFlags;
    private int dictionaryCharCount;
    private int[] cachedBreakPositions;
    private int positionInCache;

    public DictionaryBasedBreakIterator(String string, InputStream inputStream) throws IOException {
        super((String)string);
        this.dictionary = new BreakDictionary((InputStream)inputStream);
    }

    protected RuleBasedBreakIterator.Builder makeBuilder() {
        return this.new Builder();
    }

    public void setText(CharacterIterator characterIterator) {
        super.setText((CharacterIterator)characterIterator);
        this.cachedBreakPositions = null;
        this.dictionaryCharCount = 0;
        this.positionInCache = 0;
    }

    public int first() {
        this.cachedBreakPositions = null;
        this.dictionaryCharCount = 0;
        this.positionInCache = 0;
        return super.first();
    }

    public int last() {
        this.cachedBreakPositions = null;
        this.dictionaryCharCount = 0;
        this.positionInCache = 0;
        return super.last();
    }

    public int previous() {
        CharacterIterator characterIterator = this.getText();
        if (this.cachedBreakPositions != null && this.positionInCache > 0) {
            --this.positionInCache;
            characterIterator.setIndex((int)this.cachedBreakPositions[this.positionInCache]);
            return this.cachedBreakPositions[this.positionInCache];
        }
        this.cachedBreakPositions = null;
        int n = super.previous();
        if (this.cachedBreakPositions != null) {
            this.positionInCache = this.cachedBreakPositions.length - 2;
        }
        return n;
    }

    public int preceding(int n) {
        CharacterIterator characterIterator = this.getText();
        RuleBasedBreakIterator.checkOffset((int)n, (CharacterIterator)characterIterator);
        if (this.cachedBreakPositions == null || n <= this.cachedBreakPositions[0] || n > this.cachedBreakPositions[this.cachedBreakPositions.length - 1]) {
            this.cachedBreakPositions = null;
            return super.preceding((int)n);
        }
        this.positionInCache = 0;
        while (this.positionInCache < this.cachedBreakPositions.length && n > this.cachedBreakPositions[this.positionInCache]) {
            ++this.positionInCache;
        }
        --this.positionInCache;
        characterIterator.setIndex((int)this.cachedBreakPositions[this.positionInCache]);
        return characterIterator.getIndex();
    }

    public int following(int n) {
        CharacterIterator characterIterator = this.getText();
        RuleBasedBreakIterator.checkOffset((int)n, (CharacterIterator)characterIterator);
        if (this.cachedBreakPositions == null || n < this.cachedBreakPositions[0] || n >= this.cachedBreakPositions[this.cachedBreakPositions.length - 1]) {
            this.cachedBreakPositions = null;
            return super.following((int)n);
        }
        this.positionInCache = 0;
        while (this.positionInCache < this.cachedBreakPositions.length && n >= this.cachedBreakPositions[this.positionInCache]) {
            ++this.positionInCache;
        }
        characterIterator.setIndex((int)this.cachedBreakPositions[this.positionInCache]);
        return characterIterator.getIndex();
    }

    protected int handleNext() {
        CharacterIterator characterIterator = this.getText();
        if (this.cachedBreakPositions == null || this.positionInCache == this.cachedBreakPositions.length - 1) {
            int n = characterIterator.getIndex();
            this.dictionaryCharCount = 0;
            int n2 = super.handleNext();
            if (this.dictionaryCharCount > 1 && n2 - n > 1) {
                this.divideUpDictionaryRange((int)n, (int)n2);
            } else {
                this.cachedBreakPositions = null;
                return n2;
            }
        }
        if (this.cachedBreakPositions != null) {
            ++this.positionInCache;
            characterIterator.setIndex((int)this.cachedBreakPositions[this.positionInCache]);
            return this.cachedBreakPositions[this.positionInCache];
        }
        return -9999;
    }

    protected int lookupCategory(char c) {
        int n = super.lookupCategory((char)c);
        if (n != -1 && this.categoryFlags[n]) {
            ++this.dictionaryCharCount;
        }
        return n;
    }

    private void divideUpDictionaryRange(int n, int n2) {
        CharacterIterator characterIterator = this.getText();
        characterIterator.setIndex((int)n);
        char c = characterIterator.current();
        int n3 = this.lookupCategory((char)c);
        while (n3 == -1 || !this.categoryFlags[n3]) {
            c = characterIterator.next();
            n3 = this.lookupCategory((char)c);
        }
        Stack stack = new Stack();
        Stack stack2 = new Stack();
        Vector vector = new Vector();
        int n4 = 0;
        int n5 = characterIterator.getIndex();
        Stack stack3 = null;
        c = characterIterator.current();
        while (true) {
            if (this.dictionary.at((int)n4, (int)0) == -1) {
                stack2.push((Object)new Integer((int)characterIterator.getIndex()));
            }
            if ((n4 = (int)this.dictionary.at((int)n4, (char)c)) == -1) {
                stack.push((Object)new Integer((int)characterIterator.getIndex()));
                break;
            }
            if (n4 == 0 || characterIterator.getIndex() >= n2) {
                if (characterIterator.getIndex() > n5) {
                    n5 = characterIterator.getIndex();
                    stack3 = (Stack)stack.clone();
                }
                while (!stack2.isEmpty() && vector.contains((Object)stack2.peek())) {
                    stack2.pop();
                }
                if (stack2.isEmpty()) {
                    if (stack3 != null) {
                        stack = stack3;
                        if (n5 >= n2) break;
                        characterIterator.setIndex((int)(n5 + 1));
                    } else {
                        if ((stack.size() == 0 || ((Integer)stack.peek()).intValue() != characterIterator.getIndex()) && characterIterator.getIndex() != n) {
                            stack.push((Object)new Integer((int)characterIterator.getIndex()));
                        }
                        characterIterator.next();
                        stack.push((Object)new Integer((int)characterIterator.getIndex()));
                    }
                } else {
                    Integer n6 = (Integer)stack2.pop();
                    Object object = null;
                    while (!stack.isEmpty() && n6.intValue() < ((Integer)stack.peek()).intValue()) {
                        object = stack.pop();
                        vector.addElement((Object)object);
                    }
                    stack.push((Object)n6);
                    characterIterator.setIndex((int)((Integer)stack.peek()).intValue());
                }
                c = characterIterator.current();
                if (characterIterator.getIndex() < n2) continue;
                break;
            }
            c = characterIterator.next();
        }
        if (!stack.isEmpty()) {
            stack.pop();
        }
        stack.push((Object)new Integer((int)n2));
        this.cachedBreakPositions = new int[stack.size() + 1];
        this.cachedBreakPositions[0] = n;
        int n7 = 0;
        while (n7 < stack.size()) {
            this.cachedBreakPositions[n7 + 1] = ((Integer)stack.elementAt((int)n7)).intValue();
            ++n7;
        }
        this.positionInCache = 0;
    }

    class Builder
    extends RuleBasedBreakIterator.Builder {
        public Builder() {
        }

        private CharSet dictionaryChars = new CharSet();
        private String dictionaryExpression = "";

        protected void handleSpecialSubstitution(String string, String string2, int n, String string3) {
            super.handleSpecialSubstitution((String)string, (String)string2, (int)n, (String)string3);
            if (string.equals((Object)"<dictionary>")) {
                if (string2.charAt((int)0) == '(') {
                    this.error((String)Msg.getString((String)"K00c3"), (int)n, (String)string3);
                }
                this.dictionaryExpression = string2;
                this.dictionaryChars = CharSet.parseString((String)string2);
            }
        }

        protected void buildCharCategories(Vector vector) {
            super.buildCharCategories((Vector)vector);
            ((DictionaryBasedBreakIterator)DictionaryBasedBreakIterator.this).categoryFlags = (boolean[])new boolean[this.categories.size()];
            int n = 0;
            while (n < this.categories.size()) {
                CharSet charSet = (CharSet)this.categories.elementAt((int)n);
                if (!charSet.intersection((CharSet)this.dictionaryChars).empty()) {
                    ((DictionaryBasedBreakIterator)DictionaryBasedBreakIterator.this).categoryFlags[n] = true;
                }
                ++n;
            }
        }

        protected void mungeExpressionList(Hashtable hashtable) {
            hashtable.put((Object)this.dictionaryExpression, (Object)this.dictionaryChars);
        }
    }
}

