// 
// Decompiled by Procyon v0.6.0
// 

package java.text;

import java.util.Enumeration;
import java.util.Stack;
import java.util.Hashtable;
import java.util.Vector;
import com.ibm.oti.util.Msg;
import java.security.PrivilegedAction;
import java.security.AccessController;
import com.ibm.oti.util.PriviAction;

class RuleBasedBreakIterator extends BreakIterator
{
    protected static final byte IGNORE = -1;
    private static final short START_STATE = 1;
    private static final short STOP_STATE = 0;
    private String description;
    private CompactByteArray charCategoryTable;
    private short[] stateTable;
    private short[] backwardsStateTable;
    private boolean[] endStates;
    private boolean[] lookaheadStates;
    private int numCategories;
    private CharacterIterator text;
    private static final String newLine;
    
    static {
        newLine = (String)AccessController.doPrivileged(new PriviAction("line.separator"));
    }
    
    public RuleBasedBreakIterator(final String description) {
        this.charCategoryTable = null;
        this.stateTable = null;
        this.backwardsStateTable = null;
        this.endStates = null;
        this.lookaheadStates = null;
        this.text = null;
        this.description = description;
        this.makeBuilder().buildBreakIterator();
    }
    
    protected Builder makeBuilder() {
        return new Builder();
    }
    
    public Object clone() {
        final RuleBasedBreakIterator ruleBasedBreakIterator = (RuleBasedBreakIterator)super.clone();
        if (this.text != null) {
            ruleBasedBreakIterator.text = (CharacterIterator)this.text.clone();
        }
        return ruleBasedBreakIterator;
    }
    
    public boolean equals(final Object o) {
        try {
            final RuleBasedBreakIterator ruleBasedBreakIterator = (RuleBasedBreakIterator)o;
            if (!this.description.equals(ruleBasedBreakIterator.description)) {
                return false;
            }
            if (this.text == null) {
                return ruleBasedBreakIterator.text == null;
            }
            return this.text.equals(ruleBasedBreakIterator.text);
        }
        catch (final ClassCastException ex) {
            return false;
        }
    }
    
    public String toString() {
        return this.description;
    }
    
    public int hashCode() {
        return this.description.hashCode();
    }
    
    public int first() {
        final CharacterIterator text = this.getText();
        text.first();
        return text.getIndex();
    }
    
    public int last() {
        final CharacterIterator text;
        final CharacterIterator characterIterator = text = this.getText();
        text.setIndex(text.getEndIndex());
        return characterIterator.getIndex();
    }
    
    public int next(int i) {
        int n = this.current();
        while (i > 0) {
            n = this.handleNext();
            --i;
        }
        while (i < 0) {
            n = this.previous();
            ++i;
        }
        return n;
    }
    
    public int next() {
        return this.handleNext();
    }
    
    public int previous() {
        final CharacterIterator text = this.getText();
        if (this.current() == text.getBeginIndex()) {
            return -1;
        }
        final int current = this.current();
        text.previous();
        int n;
        int index;
        for (index = (n = this.handlePrevious()); n != -1 && n < current; n = this.handleNext()) {
            index = n;
        }
        text.setIndex(index);
        return index;
    }
    
    protected static final void checkOffset(final int n, final CharacterIterator characterIterator) {
        if (n < characterIterator.getBeginIndex() || n >= characterIterator.getEndIndex()) {
            throw new IllegalArgumentException(Msg.getString("K002e"));
        }
    }
    
    public int following(final int index) {
        final CharacterIterator text = this.getText();
        checkOffset(index, text);
        text.setIndex(index);
        if (index == text.getBeginIndex()) {
            return this.handleNext();
        }
        int n;
        for (n = this.handlePrevious(); n != -1 && n <= index; n = this.handleNext()) {}
        return n;
    }
    
    public int preceding(final int index) {
        final CharacterIterator text = this.getText();
        checkOffset(index, text);
        text.setIndex(index);
        return this.previous();
    }
    
    public boolean isBoundary(final int n) {
        final CharacterIterator text = this.getText();
        checkOffset(n, text);
        return n == text.getBeginIndex() || this.following(n - 1) == n;
    }
    
    public int current() {
        return this.getText().getIndex();
    }
    
    public CharacterIterator getText() {
        if (this.text == null) {
            this.text = new StringCharacterIterator("");
        }
        return this.text;
    }
    
    public void setText(final CharacterIterator text) {
        final int endIndex = text.getEndIndex();
        boolean b;
        try {
            text.setIndex(endIndex);
            b = (text.getIndex() == endIndex);
        }
        catch (final IllegalArgumentException ex) {
            b = false;
        }
        if (b) {
            this.text = text;
        }
        else {
            this.text = new SafeCharIterator(text);
        }
        this.text.first();
    }
    
    protected int handleNext() {
        final CharacterIterator text = this.getText();
        if (text.getIndex() == text.getEndIndex()) {
            return -1;
        }
        int index = text.getIndex() + 1;
        int n = 0;
        int lookupState;
        char c;
        int lookupCategory;
        for (lookupState = 1, c = text.current(); c != '\uffff' && lookupState != 0; c = text.next()) {
            lookupCategory = this.lookupCategory(c);
            if (lookupCategory != -1) {
                lookupState = this.lookupState(lookupState, lookupCategory);
            }
            if (this.lookaheadStates[lookupState]) {
                if (this.endStates[lookupState]) {
                    index = n;
                }
                else {
                    n = text.getIndex() + 1;
                }
            }
            else if (this.endStates[lookupState]) {
                index = text.getIndex() + 1;
            }
        }
        if (c == '\uffff' && n == text.getEndIndex()) {
            index = n;
        }
        text.setIndex(index);
        return index;
    }
    
    protected int handlePrevious() {
        final CharacterIterator text = this.getText();
        int lookupBackwardState = 1;
        int lookupCategory = 0;
        int n = 0;
        char c;
        for (c = text.current(); c != '\uffff' && lookupBackwardState != 0; c = text.previous()) {
            n = lookupCategory;
            lookupCategory = this.lookupCategory(c);
            if (lookupCategory != -1) {
                lookupBackwardState = this.lookupBackwardState(lookupBackwardState, lookupCategory);
            }
        }
        if (c != '\uffff') {
            if (n != -1) {
                text.setIndex(text.getIndex() + 2);
            }
            else {
                text.next();
            }
        }
        return text.getIndex();
    }
    
    protected int lookupCategory(final char c) {
        return this.charCategoryTable.elementAt(c);
    }
    
    protected int lookupState(final int n, final int n2) {
        return this.stateTable[n * this.numCategories + n2];
    }
    
    protected int lookupBackwardState(final int n, final int n2) {
        return this.backwardsStateTable[n * this.numCategories + n2];
    }
    
    static /* synthetic */ void access$1(final RuleBasedBreakIterator ruleBasedBreakIterator, final CompactByteArray charCategoryTable) {
        ruleBasedBreakIterator.charCategoryTable = charCategoryTable;
    }
    
    static /* synthetic */ void access$3(final RuleBasedBreakIterator ruleBasedBreakIterator, final int numCategories) {
        ruleBasedBreakIterator.numCategories = numCategories;
    }
    
    static /* synthetic */ void access$5(final RuleBasedBreakIterator ruleBasedBreakIterator, final boolean[] endStates) {
        ruleBasedBreakIterator.endStates = endStates;
    }
    
    static /* synthetic */ void access$6(final RuleBasedBreakIterator ruleBasedBreakIterator, final boolean[] lookaheadStates) {
        ruleBasedBreakIterator.lookaheadStates = lookaheadStates;
    }
    
    static /* synthetic */ void access$7(final RuleBasedBreakIterator ruleBasedBreakIterator, final short[] stateTable) {
        ruleBasedBreakIterator.stateTable = stateTable;
    }
    
    static /* synthetic */ void access$11(final RuleBasedBreakIterator ruleBasedBreakIterator, final short[] backwardsStateTable) {
        ruleBasedBreakIterator.backwardsStateTable = backwardsStateTable;
    }
    
    class Builder
    {
        protected Vector categories;
        protected Hashtable expressions;
        protected CharSet ignoreChars;
        protected Vector tempStateTable;
        protected Vector decisionPointList;
        protected Stack decisionPointStack;
        protected Vector loopingStates;
        protected Vector statesToBackfill;
        protected Vector mergeList;
        protected boolean clearLoopingStates;
        protected static final int END_STATE_FLAG = 32768;
        protected static final int DONT_LOOP_FLAG = 16384;
        protected static final int LOOKAHEAD_STATE_FLAG = 8192;
        protected static final int ALL_FLAGS = 57344;
        
        public Builder() {
            this.categories = null;
            this.expressions = null;
            this.ignoreChars = null;
            this.tempStateTable = null;
            this.decisionPointList = null;
            this.decisionPointStack = null;
            this.loopingStates = null;
            this.statesToBackfill = null;
            this.mergeList = null;
            this.clearLoopingStates = false;
        }
        
        public void buildBreakIterator() {
            final Vector buildRuleList = this.buildRuleList(RuleBasedBreakIterator.this.description);
            this.buildCharCategories(buildRuleList);
            this.buildStateTable(buildRuleList);
            this.buildBackwardsStateTable(buildRuleList);
        }
        
        private Vector buildRuleList(String s) {
            final Vector vector = new Vector();
            final Stack stack = new Stack();
            int i = 0;
            int n = 0;
            int n2 = 0;
            int charValue = 0;
            int n3 = 0;
            int n4 = 0;
            int n5 = 0;
            if (s.length() != 0 && s.charAt(s.length() - 1) != ';') {
                s = String.valueOf(s) + ";";
            }
            while (i < s.length()) {
                final char char1 = s.charAt(i);
                switch (char1) {
                    case 40:
                    case 60:
                    case 91:
                    case 123: {
                        if (charValue == 60) {
                            this.error(Msg.getString("K00b8"), i, s);
                        }
                        if (charValue == 91 && char1 != '[') {
                            this.error(Msg.getString("K00b9"), i, s);
                        }
                        if (char1 == '<' && (n3 != 0 || n4 != 0)) {
                            this.error(Msg.getString("K00ba"), i, s);
                        }
                        charValue = char1;
                        stack.push(new Character(char1));
                        if (char1 == '<') {
                            n5 = 1;
                            break;
                        }
                        break;
                    }
                    case 41:
                    case 62:
                    case 93:
                    case 125: {
                        char c = '\0';
                        switch (charValue) {
                            case 123: {
                                c = '}';
                                break;
                            }
                            case 91: {
                                c = ']';
                                break;
                            }
                            case 40: {
                                c = ')';
                                break;
                            }
                            case 60: {
                                c = '>';
                                break;
                            }
                        }
                        if (char1 != c) {
                            this.error(Msg.getString("K00bb"), i, s);
                        }
                        if (n2 == charValue) {
                            this.error(Msg.getString("K00bc"), i, s);
                        }
                        stack.pop();
                        if (!stack.empty()) {
                            charValue = ((Character)stack.peek()).charValue();
                            break;
                        }
                        charValue = 0;
                        break;
                    }
                    case 42: {
                        if ("=/{(|}*;\u0000".indexOf(n2) != -1) {
                            this.error(Msg.getString("K00bd"), i, s);
                            break;
                        }
                        break;
                    }
                    case 63: {
                        if (n2 != 42) {
                            this.error(Msg.getString("K00be"), i, s);
                            break;
                        }
                        break;
                    }
                    case 61: {
                        if (n3 != 0 || n4 != 0) {
                            this.error(Msg.getString("K00bf"), i, s);
                        }
                        n3 = 1;
                        break;
                    }
                    case 47: {
                        if (n3 != 0 || n4 != 0) {
                            this.error(Msg.getString("K00bf"), i, s);
                        }
                        if (n5 != 0) {
                            this.error(Msg.getString("K00ba"), i, s);
                        }
                        n4 = 1;
                        break;
                    }
                    case 33: {
                        if (n2 != 59 && n2 != 0) {
                            this.error(Msg.getString("K00c0"), i, s);
                            break;
                        }
                        break;
                    }
                    case 92: {
                        ++i;
                        break;
                    }
                    case 46: {
                        break;
                    }
                    case 45:
                    case 58:
                    case 94: {
                        if (charValue != 91 && charValue != 60) {
                            this.error(Msg.getString("K00c1"), i, s);
                            break;
                        }
                        break;
                    }
                    case 59: {
                        if (n2 == 59 || n2 == 0) {
                            this.error(Msg.getString("K00c2"), i, s);
                        }
                        if (!stack.empty()) {
                            this.error(Msg.getString("K00bb"), i, s);
                        }
                        if (stack.empty()) {
                            if (n3 != 0) {
                                s = this.processSubstitution(s.substring(n, i), s, i + 1);
                            }
                            else {
                                if (n5 != 0) {
                                    this.error(Msg.getString("K00ba"), i, s);
                                }
                                vector.addElement(s.substring(n, i));
                            }
                            n = i + 1;
                            n5 = 0;
                            final int n6 = 0;
                            n4 = 0;
                            n3 = n6;
                            break;
                        }
                        break;
                    }
                    case 124: {
                        if (n2 == 124) {
                            this.error(Msg.getString("K00c4"), i, s);
                        }
                        if (stack.empty() || charValue != 40) {
                            this.error(Msg.getString("K00c5"), i, s);
                            break;
                        }
                        break;
                    }
                    default: {
                        if (char1 >= ' ' && char1 < '\u007f' && !Character.isLetter(char1) && !Character.isDigit(char1)) {
                            this.error(Msg.getString("K00c1"), i, s);
                            break;
                        }
                        break;
                    }
                }
                n2 = char1;
                ++i;
            }
            if (vector.size() == 0) {
                this.error(Msg.getString("K00c6"), i, s);
            }
            return vector;
        }
        
        protected String processSubstitution(final String s, final String s2, final int n) {
            final int index = s.indexOf(61);
            final String substring = s.substring(0, index);
            final String substring2 = s.substring(index + 1);
            this.handleSpecialSubstitution(substring, substring2, n, s2);
            if (substring2.length() == 0) {
                this.error(Msg.getString("K00c7"), n, s2);
            }
            if (substring.length() == 0) {
                this.error(Msg.getString("K00c8"), n, s2);
            }
            if (substring.length() == 2 && substring.charAt(0) != '\\') {
                this.error(Msg.getString("K00c9"), n, s2);
            }
            if (substring.length() >= 3 && substring.charAt(0) != '<' && substring.charAt(index - 1) != '>') {
                this.error(Msg.getString("K00c9"), n, s2);
            }
            if ((substring2.charAt(0) != '[' || substring2.charAt(substring2.length() - 1) != ']') && (substring2.charAt(0) != '(' || substring2.charAt(substring2.length() - 1) != ')')) {
                this.error(Msg.getString("K00ca"), n, s2);
            }
            final StringBuffer sb = new StringBuffer();
            sb.append(s2.substring(0, n));
            int n2 = n;
            for (int i = s2.indexOf(substring, n); i != -1; i = s2.indexOf(substring, n2)) {
                sb.append(s2.substring(n2, i));
                sb.append(substring2);
                n2 = i + substring.length();
            }
            sb.append(s2.substring(n2));
            return sb.toString();
        }
        
        protected void handleSpecialSubstitution(final String s, final String s2, final int n, final String s3) {
            if (s.equals("<ignore>")) {
                if (s2.charAt(0) == '(') {
                    this.error(Msg.getString("K00cb"), n, s3);
                }
                this.ignoreChars = CharSet.parseString(s2);
            }
        }
        
        protected void buildCharCategories(final Vector vector) {
            int n = 0;
            int i = 0;
            this.expressions = new Hashtable();
            while (i < vector.size()) {
                final String s = (String)vector.elementAt(i);
                for (int j = 0; j < s.length(); ++j) {
                    switch (s.charAt(j)) {
                        case '!':
                        case '(':
                        case ')':
                        case '*':
                        case '.':
                        case '/':
                        case ';':
                        case '?':
                        case '{':
                        case '|':
                        case '}': {
                            continue;
                        }
                        case '[': {
                            int n2 = j + 1;
                            ++n;
                            while (n2 < s.length() && n != 0) {
                                final char char1 = s.charAt(n2);
                                if (char1 == '[') {
                                    ++n;
                                }
                                else if (char1 == ']') {
                                    --n;
                                }
                                ++n2;
                            }
                            if (this.expressions.get(s.substring(j, n2)) == null) {
                                this.expressions.put(s.substring(j, n2), CharSet.parseString(s.substring(j, n2)));
                            }
                            j = n2 - 1;
                            continue;
                        }
                        case '\\': {
                            ++j;
                            s.charAt(j);
                            break;
                        }
                    }
                    this.expressions.put(s.substring(j, j + 1), CharSet.parseString(s.substring(j, j + 1)));
                }
                ++i;
            }
            CharSet.releaseExpressionCache();
            this.categories = new Vector();
            if (this.ignoreChars != null) {
                this.categories.addElement(this.ignoreChars);
            }
            else {
                this.categories.addElement(new CharSet());
            }
            this.ignoreChars = null;
            this.mungeExpressionList(this.expressions);
            final Enumeration elements = this.expressions.elements();
            while (elements.hasMoreElements()) {
                CharSet difference = (CharSet)elements.nextElement();
                for (int n3 = this.categories.size() - 1; !difference.empty() && n3 > 0; --n3) {
                    final CharSet set = (CharSet)this.categories.elementAt(n3);
                    if (!set.intersection(difference).empty()) {
                        final CharSet difference2 = set.difference(difference);
                        if (!difference2.empty()) {
                            this.categories.addElement(difference2);
                        }
                        final CharSet intersection = difference.intersection(set);
                        difference = difference.difference(set);
                        if (!intersection.equals(set)) {
                            this.categories.setElementAt(intersection, n3);
                        }
                    }
                }
                if (!difference.empty()) {
                    this.categories.addElement(difference);
                }
            }
            CharSet union = new CharSet();
            for (int k = 1; k < this.categories.size(); ++k) {
                union = union.union((CharSet)this.categories.elementAt(k));
            }
            this.categories.setElementAt(((CharSet)this.categories.elementAt(0)).difference(union), 0);
            final Enumeration keys = this.expressions.keys();
            while (keys.hasMoreElements()) {
                final String s2 = (String)keys.nextElement();
                final CharSet set2 = (CharSet)this.expressions.get(s2);
                final StringBuffer sb = new StringBuffer();
                for (int l = 0; l < this.categories.size(); ++l) {
                    final CharSet intersection2 = set2.intersection((CharSet)this.categories.elementAt(l));
                    if (!intersection2.empty()) {
                        sb.append((char)(256 + l));
                        if (intersection2.equals(set2)) {
                            break;
                        }
                    }
                }
                this.expressions.put(s2, sb.toString());
            }
            RuleBasedBreakIterator.access$1(RuleBasedBreakIterator.this, new CompactByteArray((byte)0));
            for (int n4 = 0; n4 < this.categories.size(); ++n4) {
                final CharSet.Enumeration chars = ((CharSet)this.categories.elementAt(n4)).getChars();
                while (chars.hasMoreElements()) {
                    final char[] array = (char[])chars.nextElement();
                    if (n4 != 0) {
                        RuleBasedBreakIterator.this.charCategoryTable.setElementAt(array[0], array[1], (byte)n4);
                    }
                    else {
                        RuleBasedBreakIterator.this.charCategoryTable.setElementAt(array[0], array[1], (byte)(-1));
                    }
                }
            }
            RuleBasedBreakIterator.this.charCategoryTable.compact();
            RuleBasedBreakIterator.access$3(RuleBasedBreakIterator.this, this.categories.size());
        }
        
        protected void mungeExpressionList(final Hashtable hashtable) {
        }
        
        private void buildStateTable(final Vector vector) {
            (this.tempStateTable = new Vector()).addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
            this.tempStateTable.addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
            for (int i = 0; i < vector.size(); ++i) {
                final String s = (String)vector.elementAt(i);
                if (s.charAt(0) != '!') {
                    this.parseRule(s, true);
                }
            }
            this.finishBuildingStateTable(true);
        }
        
        private void parseRule(final String s, final boolean b) {
            int i = 0;
            final int n = 1;
            final int n2 = 1;
            int n3 = n;
            String string = "";
            this.decisionPointStack = new Stack();
            this.decisionPointList = new Vector();
            this.loopingStates = new Vector();
            this.statesToBackfill = new Vector();
            int n4 = 0;
            if (!b) {
                this.loopingStates.addElement(new Integer(1));
            }
            this.decisionPointList.addElement(new Integer(n2));
            int n5 = this.tempStateTable.size() - 1;
            while (i < s.length()) {
                final char char1 = s.charAt(i);
                this.clearLoopingStates = false;
                if (char1 == '[' || char1 == '\\' || Character.isLetter(char1) || Character.isDigit(char1) || char1 < ' ' || char1 == '.' || char1 >= '\u007f') {
                    if (char1 != '.') {
                        int n6 = i;
                        if (char1 == '\\') {
                            n6 = i + 2;
                            ++i;
                        }
                        else if (char1 == '[') {
                            int j = 1;
                            while (j > 0) {
                                ++n6;
                                final char char2 = s.charAt(n6);
                                if (char2 == '[') {
                                    ++j;
                                }
                                else if (char2 == ']') {
                                    --j;
                                }
                                else {
                                    if (char2 != '\\') {
                                        continue;
                                    }
                                    ++n6;
                                }
                            }
                            ++n6;
                        }
                        else {
                            n6 = i + 1;
                        }
                        string = (String)this.expressions.get(s.substring(i, n6));
                        i = n6 - 1;
                    }
                    else {
                        final short[] array = (short[])this.tempStateTable.elementAt(((Integer)this.decisionPointList.lastElement()).intValue());
                        if (i + 1 < s.length() && s.charAt(i + 1) == '*' && array[0] != 0) {
                            this.decisionPointList.addElement(new Integer(array[0]));
                            string = "";
                            ++i;
                        }
                        else {
                            final StringBuffer sb = new StringBuffer();
                            for (int k = 0; k < RuleBasedBreakIterator.this.numCategories; ++k) {
                                sb.append((char)(k + 256));
                            }
                            string = sb.toString();
                        }
                    }
                    if (string.length() != 0) {
                        if (i + 1 < s.length() && s.charAt(i + 1) == '*') {
                            this.decisionPointStack.push(this.decisionPointList.clone());
                        }
                        final int size = this.tempStateTable.size();
                        if (this.loopingStates.size() != 0) {
                            this.statesToBackfill.addElement(new Integer(size));
                        }
                        final short[] array2 = new short[RuleBasedBreakIterator.this.numCategories + 1];
                        if (n4 != 0) {
                            array2[RuleBasedBreakIterator.this.numCategories] = 16384;
                        }
                        this.tempStateTable.addElement(array2);
                        this.updateStateTable(this.decisionPointList, string, (short)size);
                        this.decisionPointList.removeAllElements();
                        n3 = n5;
                        do {
                            ++n5;
                            this.decisionPointList.addElement(new Integer(n5));
                        } while (n5 + 1 < this.tempStateTable.size());
                    }
                }
                else if (char1 == '{') {
                    this.decisionPointStack.push(this.decisionPointList.clone());
                }
                else if (char1 == '}' || char1 == '*') {
                    if (char1 == '*') {
                        for (int l = n3 + 1; l < this.tempStateTable.size(); ++l) {
                            final Vector vector = new Vector();
                            vector.addElement(new Integer(l));
                            this.updateStateTable(vector, string, (short)(n3 + 1));
                        }
                    }
                    final Vector decisionPointList = (Vector)this.decisionPointStack.pop();
                    for (int n7 = 0; n7 < this.decisionPointList.size(); ++n7) {
                        decisionPointList.addElement(this.decisionPointList.elementAt(n7));
                    }
                    this.decisionPointList = decisionPointList;
                }
                else if (char1 == '?') {
                    final Vector decisionPointList2 = this.decisionPointList;
                    this.setLoopingStates(decisionPointList2, decisionPointList2);
                }
                else if (char1 == '(') {
                    this.tempStateTable.addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
                    n3 = n5;
                    ++n5;
                    this.decisionPointList.insertElementAt(new Integer(n5), 0);
                    this.decisionPointStack.push(this.decisionPointList.clone());
                    this.decisionPointStack.push(new Vector());
                }
                else if (char1 == '|') {
                    final Vector vector2 = (Vector)this.decisionPointStack.pop();
                    final Vector vector3 = (Vector)this.decisionPointStack.peek();
                    this.decisionPointStack.push(vector2);
                    for (int n8 = 0; n8 < this.decisionPointList.size(); ++n8) {
                        vector2.addElement(this.decisionPointList.elementAt(n8));
                    }
                    this.decisionPointList = (Vector)vector3.clone();
                }
                else if (char1 == ')') {
                    final Vector decisionPointList3 = (Vector)this.decisionPointStack.pop();
                    for (int n9 = 0; n9 < this.decisionPointList.size(); ++n9) {
                        decisionPointList3.addElement(this.decisionPointList.elementAt(n9));
                    }
                    this.decisionPointList = decisionPointList3;
                    if (i + 1 >= s.length() || s.charAt(i + 1) != '*') {
                        this.decisionPointStack.pop();
                    }
                    else {
                        final Vector vector4 = (Vector)this.decisionPointList.clone();
                        final Vector decisionPointList4 = (Vector)this.decisionPointStack.pop();
                        final int intValue = ((Integer)decisionPointList4.firstElement()).intValue();
                        final short[] array3 = (short[])this.tempStateTable.elementAt(intValue);
                        for (int n10 = 0; n10 < this.decisionPointList.size(); ++n10) {
                            decisionPointList4.addElement(this.decisionPointList.elementAt(n10));
                        }
                        this.decisionPointList = decisionPointList4;
                        for (int n11 = 0; n11 < array3.length; ++n11) {
                            if (array3[n11] > intValue) {
                                this.updateStateTable(vector4, new Character((char)(n11 + 256)).toString(), array3[n11]);
                            }
                        }
                        n3 = n5;
                        n5 = this.tempStateTable.size() - 1;
                        ++i;
                    }
                }
                else if (char1 == '/') {
                    n4 = 1;
                    for (int n12 = 0; n12 < this.decisionPointList.size(); ++n12) {
                        final short[] array4 = (short[])this.tempStateTable.elementAt(((Integer)this.decisionPointList.elementAt(n12)).intValue());
                        final int access$4 = RuleBasedBreakIterator.this.numCategories;
                        array4[access$4] |= 0x2000;
                    }
                }
                if (this.clearLoopingStates) {
                    this.setLoopingStates(null, this.decisionPointList);
                }
                ++i;
            }
            this.setLoopingStates(null, this.decisionPointList);
            for (int n13 = 0; n13 < this.decisionPointList.size(); ++n13) {
                final short[] array6;
                final short[] array5 = array6 = (short[])this.tempStateTable.elementAt(((Integer)this.decisionPointList.elementAt(n13)).intValue());
                final int access$5 = RuleBasedBreakIterator.this.numCategories;
                array6[access$5] |= (short)32768;
                if (n4 != 0) {
                    final short[] array7 = array5;
                    final int access$6 = RuleBasedBreakIterator.this.numCategories;
                    array7[access$6] |= 0x2000;
                }
            }
        }
        
        private void updateStateTable(final Vector vector, final String s, final short n) {
            final short[] array = new short[RuleBasedBreakIterator.this.numCategories + 1];
            for (int i = 0; i < s.length(); ++i) {
                array[s.charAt(i) - '\u0100'] = n;
            }
            for (int j = 0; j < vector.size(); ++j) {
                this.mergeStates(((Integer)vector.elementAt(j)).intValue(), array, vector);
            }
        }
        
        private void mergeStates(final int n, final short[] array, final Vector vector) {
            final short[] array2 = (short[])this.tempStateTable.elementAt(n);
            final boolean contains = this.loopingStates.contains(new Integer(n));
            for (int i = 0; i < array2.length; ++i) {
                if (array2[i] != array[i]) {
                    if (contains && this.loopingStates.contains(new Integer(array2[i]))) {
                        if (array[i] != 0) {
                            if (array2[i] == 0) {
                                this.clearLoopingStates = true;
                            }
                            array2[i] = array[i];
                        }
                    }
                    else if (array2[i] == 0) {
                        array2[i] = array[i];
                    }
                    else if (i == RuleBasedBreakIterator.this.numCategories) {
                        array2[i] |= (short)(array[i] & 0xE000);
                    }
                    else if (array2[i] != 0 && array[i] != 0) {
                        final int searchMergeList = this.searchMergeList(array2[i], array[i]);
                        if (searchMergeList != 0) {
                            array2[i] = (short)searchMergeList;
                        }
                        else {
                            final short n2 = array2[i];
                            final short n3 = array[i];
                            final int size = this.tempStateTable.size();
                            if (this.mergeList == null) {
                                this.mergeList = new Vector();
                            }
                            this.mergeList.addElement(new int[] { n2, n3, size });
                            final short[] array3 = new short[RuleBasedBreakIterator.this.numCategories + 1];
                            System.arraycopy(this.tempStateTable.elementAt(n2), 0, array3, 0, RuleBasedBreakIterator.this.numCategories + 1);
                            this.tempStateTable.addElement(array3);
                            array2[i] = (short)size;
                            if ((this.decisionPointList.contains(new Integer(n2)) || this.decisionPointList.contains(new Integer(n3))) && !this.decisionPointList.contains(new Integer(size))) {
                                this.decisionPointList.addElement(new Integer(size));
                            }
                            if ((vector.contains(new Integer(n2)) || vector.contains(new Integer(n3))) && !vector.contains(new Integer(size))) {
                                this.decisionPointList.addElement(new Integer(size));
                            }
                            for (int j = 0; j < this.decisionPointStack.size(); ++j) {
                                final Vector vector2 = (Vector)this.decisionPointStack.elementAt(j);
                                if ((vector2.contains(new Integer(n2)) || vector2.contains(new Integer(n3))) && !vector2.contains(new Integer(size))) {
                                    vector2.addElement(new Integer(size));
                                }
                            }
                            this.mergeStates(size, (short[])this.tempStateTable.elementAt(array[i]), vector);
                        }
                    }
                }
            }
        }
        
        private int searchMergeList(final int n, final int n2) {
            if (this.mergeList == null) {
                return 0;
            }
            for (int i = 0; i < this.mergeList.size(); ++i) {
                final int[] array = (int[])this.mergeList.elementAt(i);
                if ((array[0] == n && array[1] == n2) || (array[0] == n2 && array[1] == n)) {
                    return array[2];
                }
                if (array[2] == n && (array[0] == n2 || array[1] == n2)) {
                    return array[2];
                }
                if (array[2] == n2 && (array[0] == n || array[1] == n)) {
                    return array[2];
                }
            }
            return 0;
        }
        
        private void setLoopingStates(final Vector vector, final Vector vector2) {
            if (!this.loopingStates.isEmpty()) {
                final int intValue = ((Integer)this.loopingStates.lastElement()).intValue();
                for (int i = 0; i < vector2.size(); ++i) {
                    this.eliminateBackfillStates(((Integer)vector2.elementAt(i)).intValue());
                }
                for (int j = 0; j < this.statesToBackfill.size(); ++j) {
                    final short[] array = (short[])this.tempStateTable.elementAt(((Integer)this.statesToBackfill.elementAt(j)).intValue());
                    array[RuleBasedBreakIterator.this.numCategories] = (short)((array[RuleBasedBreakIterator.this.numCategories] & 0xE000) | intValue);
                }
                this.statesToBackfill.removeAllElements();
                this.loopingStates.removeAllElements();
            }
            if (vector != null) {
                this.loopingStates = (Vector)vector.clone();
            }
        }
        
        private void eliminateBackfillStates(final int n) {
            if (this.statesToBackfill.contains(new Integer(n))) {
                this.statesToBackfill.removeElement(new Integer(n));
                final short[] array = (short[])this.tempStateTable.elementAt(n);
                for (int i = 0; i < RuleBasedBreakIterator.this.numCategories; ++i) {
                    if (array[i] != 0) {
                        this.eliminateBackfillStates(array[i]);
                    }
                }
            }
        }
        
        private void backfillLoopingStates() {
            short[] array = null;
            int n = 0;
            for (int i = 0; i < this.tempStateTable.size(); ++i) {
                final short[] array2 = (short[])this.tempStateTable.elementAt(i);
                final int n2 = array2[RuleBasedBreakIterator.this.numCategories] & 0xFFFF1FFF;
                if (n2 > 0) {
                    if (n2 != n) {
                        n = n2;
                        array = (short[])this.tempStateTable.elementAt(n);
                    }
                    final short[] array3 = array2;
                    final int access$4 = RuleBasedBreakIterator.this.numCategories;
                    array3[access$4] &= (short)57344;
                    for (int j = 0; j < array2.length; ++j) {
                        if (array2[j] == 0) {
                            array2[j] = array[j];
                        }
                        else if (array2[j] == 16384) {
                            array2[j] = 0;
                        }
                    }
                }
            }
        }
        
        private void finishBuildingStateTable(final boolean b) {
            this.backfillLoopingStates();
            final int[] array = new int[this.tempStateTable.size()];
            final Stack stack = new Stack();
            stack.push(new Integer(1));
            array[1] = 1;
            while (stack.size() != 0) {
                final short[] array2 = (short[])this.tempStateTable.elementAt(((Integer)stack.pop()).intValue());
                for (int i = 0; i < RuleBasedBreakIterator.this.numCategories; ++i) {
                    if (array2[i] != 0 && array[array2[i]] == 0) {
                        array[array2[i]] = array2[i];
                        stack.push(new Integer(array2[i]));
                    }
                }
            }
            final int[] array3 = new int[this.tempStateTable.size()];
            int n = RuleBasedBreakIterator.this.numCategories + 1;
            for (int j = 1; j < array3.length; ++j) {
                if (array[j] != 0) {
                    final short[] array4 = (short[])this.tempStateTable.elementAt(j);
                    for (int k = 0; k < RuleBasedBreakIterator.this.numCategories; ++k) {
                        if (array4[k] != 0) {
                            final int[] array5 = array3;
                            final int n2 = j;
                            ++array5[n2];
                        }
                    }
                    if (array3[j] == 0) {
                        array3[j] = n;
                    }
                }
            }
            ++n;
            int l;
            do {
                int n3 = 1;
                l = n;
                while (n3 < n) {
                    boolean b2 = false;
                    short[] array6 = null;
                    for (int n4 = 0; n4 < array3.length; ++n4) {
                        if (array3[n4] == n3) {
                            if (array6 == null) {
                                array6 = (short[])this.tempStateTable.elementAt(n4);
                            }
                            else {
                                final short[] array7 = (short[])this.tempStateTable.elementAt(n4);
                                for (int n5 = 0; n5 < array7.length; ++n5) {
                                    if ((n5 == RuleBasedBreakIterator.this.numCategories && array6[n5] != array7[n5] && b) || (n5 != RuleBasedBreakIterator.this.numCategories && array3[array6[n5]] != array3[array7[n5]])) {
                                        array3[n4] = n;
                                        b2 = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (b2) {
                        ++n;
                    }
                    ++n3;
                }
            } while (l != n);
            final int[] array8 = new int[n];
            for (int n6 = 1; n6 < array3.length; ++n6) {
                if (array8[array3[n6]] == 0) {
                    array8[array3[n6]] = n6;
                }
                else {
                    array[n6] = array8[array3[n6]];
                }
            }
            for (int n7 = 1; n7 < array.length; ++n7) {
                if (array[n7] != n7) {
                    this.tempStateTable.setElementAt(null, n7);
                }
            }
            int n8 = 1;
            for (int n9 = 1; n9 < array.length; ++n9) {
                if (this.tempStateTable.elementAt(n9) != null) {
                    array[n9] = n8++;
                }
            }
            for (int n10 = 1; n10 < array.length; ++n10) {
                if (this.tempStateTable.elementAt(n10) == null) {
                    array[n10] = array[array[n10]];
                }
            }
            if (b) {
                RuleBasedBreakIterator.access$5(RuleBasedBreakIterator.this, new boolean[n8]);
                RuleBasedBreakIterator.access$6(RuleBasedBreakIterator.this, new boolean[n8]);
                RuleBasedBreakIterator.access$7(RuleBasedBreakIterator.this, new short[n8 * RuleBasedBreakIterator.this.numCategories]);
                int n11 = 0;
                int n12 = 0;
                for (int n13 = 0; n13 < this.tempStateTable.size(); ++n13) {
                    final short[] array9 = (short[])this.tempStateTable.elementAt(n13);
                    if (array9 != null) {
                        for (int n14 = 0; n14 < RuleBasedBreakIterator.this.numCategories; ++n14) {
                            RuleBasedBreakIterator.this.stateTable[n11] = (short)array[array9[n14]];
                            ++n11;
                        }
                        RuleBasedBreakIterator.this.endStates[n12] = ((array9[RuleBasedBreakIterator.this.numCategories] & 0x8000) != 0x0);
                        RuleBasedBreakIterator.this.lookaheadStates[n12] = ((array9[RuleBasedBreakIterator.this.numCategories] & 0x2000) != 0x0);
                        ++n12;
                    }
                }
            }
            else {
                RuleBasedBreakIterator.access$11(RuleBasedBreakIterator.this, new short[n8 * RuleBasedBreakIterator.this.numCategories]);
                int n15 = 0;
                for (int n16 = 0; n16 < this.tempStateTable.size(); ++n16) {
                    final short[] array10 = (short[])this.tempStateTable.elementAt(n16);
                    if (array10 != null) {
                        for (int n17 = 0; n17 < RuleBasedBreakIterator.this.numCategories; ++n17) {
                            RuleBasedBreakIterator.this.backwardsStateTable[n15] = (short)array[array10[n17]];
                            ++n15;
                        }
                    }
                }
            }
        }
        
        private void buildBackwardsStateTable(final Vector vector) {
            (this.tempStateTable = new Vector()).addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
            this.tempStateTable.addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
            for (int i = 0; i < vector.size(); ++i) {
                final String s = (String)vector.elementAt(i);
                if (s.charAt(0) == '!') {
                    this.parseRule(s.substring(1), false);
                }
            }
            this.backfillLoopingStates();
            int size = this.tempStateTable.size();
            if (size > 2) {
                ++size;
            }
            for (int j = 0; j < RuleBasedBreakIterator.this.numCategories + 1; ++j) {
                this.tempStateTable.addElement(new short[RuleBasedBreakIterator.this.numCategories + 1]);
            }
            final short[] array = (short[])this.tempStateTable.elementAt(size - 1);
            for (int k = 0; k < RuleBasedBreakIterator.this.numCategories; ++k) {
                array[k] = (short)(k + size);
            }
            final int n = RuleBasedBreakIterator.this.stateTable.length / RuleBasedBreakIterator.this.numCategories;
            for (int l = 0; l < RuleBasedBreakIterator.this.numCategories; ++l) {
                for (int n2 = 0; n2 < n; ++n2) {
                    final int lookupState = RuleBasedBreakIterator.this.lookupState(n2, l);
                    if (lookupState != 0) {
                        for (int n3 = 0; n3 < RuleBasedBreakIterator.this.numCategories; ++n3) {
                            if (RuleBasedBreakIterator.this.lookupState(lookupState, n3) != 0) {
                                ((short[])this.tempStateTable.elementAt(n3 + size))[l] = (short)(l + size);
                            }
                        }
                    }
                }
            }
            if (size > 1) {
                final short[] array2 = (short[])this.tempStateTable.elementAt(1);
                for (int n4 = size - 1; n4 < this.tempStateTable.size(); ++n4) {
                    final short[] array3 = (short[])this.tempStateTable.elementAt(n4);
                    for (int n5 = 0; n5 < RuleBasedBreakIterator.this.numCategories; ++n5) {
                        if (array2[n5] != 0 && array3[n5] != 0) {
                            array3[n5] = array2[n5];
                        }
                    }
                }
                final short[] array4 = (short[])this.tempStateTable.elementAt(size - 1);
                for (int n6 = 1; n6 < size - 1; ++n6) {
                    final short[] array5 = (short[])this.tempStateTable.elementAt(n6);
                    if ((array5[RuleBasedBreakIterator.this.numCategories] & 0x8000) == 0x0) {
                        for (int n7 = 0; n7 < RuleBasedBreakIterator.this.numCategories; ++n7) {
                            if (array5[n7] == 0) {
                                array5[n7] = array4[n7];
                            }
                        }
                    }
                }
            }
            this.finishBuildingStateTable(false);
        }
        
        protected void error(final String s, final int n, final String s2) {
            throw new IllegalArgumentException(Msg.getString("K00cc", new Object[] { s, RuleBasedBreakIterator.newLine, s2.substring(0, n), s2.substring(n) }));
        }
    }
    
    private static final class SafeCharIterator implements CharacterIterator, Cloneable
    {
        private CharacterIterator base;
        private int rangeStart;
        private int rangeLimit;
        private int currentIndex;
        
        SafeCharIterator(final CharacterIterator base) {
            this.base = base;
            this.rangeStart = base.getBeginIndex();
            this.rangeLimit = base.getEndIndex();
            this.currentIndex = base.getIndex();
        }
        
        public char first() {
            return this.setIndex(this.rangeStart);
        }
        
        public char last() {
            return this.setIndex(this.rangeLimit - 1);
        }
        
        public char current() {
            if (this.currentIndex < this.rangeStart || this.currentIndex >= this.rangeLimit) {
                return '\uffff';
            }
            return this.base.setIndex(this.currentIndex);
        }
        
        public char next() {
            ++this.currentIndex;
            if (this.currentIndex >= this.rangeLimit) {
                this.currentIndex = this.rangeLimit;
                return '\uffff';
            }
            return this.base.setIndex(this.currentIndex);
        }
        
        public char previous() {
            --this.currentIndex;
            if (this.currentIndex < this.rangeStart) {
                this.currentIndex = this.rangeStart;
                return '\uffff';
            }
            return this.base.setIndex(this.currentIndex);
        }
        
        public char setIndex(final int currentIndex) {
            if (currentIndex < this.rangeStart || currentIndex > this.rangeLimit) {
                throw new IllegalArgumentException(Msg.getString("K0022"));
            }
            this.currentIndex = currentIndex;
            return this.current();
        }
        
        public int getBeginIndex() {
            return this.rangeStart;
        }
        
        public int getEndIndex() {
            return this.rangeLimit;
        }
        
        public int getIndex() {
            return this.currentIndex;
        }
        
        public Object clone() {
            SafeCharIterator safeCharIterator;
            try {
                safeCharIterator = (SafeCharIterator)super.clone();
            }
            catch (final CloneNotSupportedException ex) {
                throw new Error(Msg.getString("K0023", ex));
            }
            safeCharIterator.base = (CharacterIterator)this.base.clone();
            return safeCharIterator;
        }
    }
}
