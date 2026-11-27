/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import com.ibm.oti.util.BinarySearch;
import java.io.Serializable;

public final class Character
implements Serializable,
Comparable {
    private static final long serialVersionUID = 3786198910865385080L;
    final char value;
    public static final char MIN_VALUE = '\u0000';
    public static final char MAX_VALUE = '\uffff';
    public static final int MIN_RADIX = 2;
    public static final int MAX_RADIX = 36;
    public static final Class TYPE = new char[0].getClass().getComponentType();
    public static final byte UNASSIGNED = 0;
    public static final byte UPPERCASE_LETTER = 1;
    public static final byte LOWERCASE_LETTER = 2;
    public static final byte TITLECASE_LETTER = 3;
    public static final byte MODIFIER_LETTER = 4;
    public static final byte OTHER_LETTER = 5;
    public static final byte NON_SPACING_MARK = 6;
    public static final byte ENCLOSING_MARK = 7;
    public static final byte COMBINING_SPACING_MARK = 8;
    public static final byte DECIMAL_DIGIT_NUMBER = 9;
    public static final byte LETTER_NUMBER = 10;
    public static final byte OTHER_NUMBER = 11;
    public static final byte SPACE_SEPARATOR = 12;
    public static final byte LINE_SEPARATOR = 13;
    public static final byte PARAGRAPH_SEPARATOR = 14;
    public static final byte CONTROL = 15;
    public static final byte FORMAT = 16;
    public static final byte PRIVATE_USE = 18;
    public static final byte SURROGATE = 19;
    public static final byte DASH_PUNCTUATION = 20;
    public static final byte START_PUNCTUATION = 21;
    public static final byte END_PUNCTUATION = 22;
    public static final byte CONNECTOR_PUNCTUATION = 23;
    public static final byte OTHER_PUNCTUATION = 24;
    public static final byte MATH_SYMBOL = 25;
    public static final byte CURRENCY_SYMBOL = 26;
    public static final byte MODIFIER_SYMBOL = 27;
    public static final byte OTHER_SYMBOL = 28;
    private static final String typeKeys = "\u0000 \"$&(*-/1:<?A[]_a{}\u007f\u00a0\u00a2\u00a6\u00a8\u00aa\u00ac\u00ae\u00b1\u00b3\u00b5\u00b7\u00b9\u00bb\u00bd\u00bf\u00c1\u00d7\u00d9\u00df\u00f7\u00f9\u0100\u0138\u0149\u0179\u017f\u0181\u0183\u0187\u018a\u018c\u018e\u0192\u0194\u0197\u0199\u019c\u019e\u01a0\u01a7\u01aa\u01ac\u01af\u01b2\u01b4\u01b8\u01ba\u01bc\u01be\u01c4\u01c6\u01c8\u01ca\u01cc\u01dd\u01f0\u01f2\u01f4\u01fa\u0250\u02b0\u02b9\u02bb\u02c2\u02d0\u02d2\u02e0\u02e5\u0300\u0360\u0374\u037a\u037e\u0384\u0386\u0389\u038c\u038e\u0390\u0392\u03a3\u03ac\u03d0\u03d2\u03d5\u03da\u03dc\u03de\u03e0\u03e2\u03f0\u03f3\u0401\u040e\u0430\u0451\u045e\u0460\u0482\u0484\u0490\u04c0\u04c2\u04c7\u04cb\u04d0\u04ee\u04f8\u0531\u0559\u055b\u0561\u0589\u0591\u05a3\u05bb\u05be\u05c2\u05d0\u05f0\u05f3\u060c\u061b\u061f\u0621\u0640\u0642\u064b\u0660\u066a\u0670\u0672\u06ba\u06c0\u06d0\u06d4\u06d6\u06dd\u06df\u06e5\u06e7\u06e9\u06eb\u06f0\u0901\u0903\u0905\u093c\u093e\u0941\u0949\u094d\u0950\u0952\u0958\u0962\u0964\u0966\u0970\u0981\u0983\u0985\u098f\u0993\u09aa\u09b2\u09b6\u09bc\u09be\u09c1\u09c7\u09cb\u09cd\u09d7\u09dc\u09df\u09e2\u09e6\u09f0\u09f2\u09f4\u09fa\u0a02\u0a05\u0a0f\u0a13\u0a2a\u0a32\u0a35\u0a38\u0a3c\u0a3e\u0a41\u0a47\u0a4b\u0a59\u0a5e\u0a66\u0a70\u0a72\u0a81\u0a83\u0a85\u0a8d\u0a8f\u0a93\u0aaa\u0ab2\u0ab5\u0abc\u0abe\u0ac1\u0ac7\u0ac9\u0acb\u0acd\u0ad0\u0ae0\u0ae6\u0b01\u0b03\u0b05\u0b0f\u0b13\u0b2a\u0b32\u0b36\u0b3c\u0b3e\u0b42\u0b47\u0b4b\u0b4d\u0b56\u0b5c\u0b5f\u0b66\u0b70\u0b82\u0b85\u0b8e\u0b92\u0b99\u0b9c\u0b9e\u0ba3\u0ba8\u0bae\u0bb7\u0bbe\u0bc0\u0bc2\u0bc6\u0bca\u0bcd\u0bd7\u0be7\u0bf0\u0c01\u0c05\u0c0e\u0c12\u0c2a\u0c35\u0c3e\u0c41\u0c46\u0c4a\u0c55\u0c60\u0c66\u0c82\u0c85\u0c8e\u0c92\u0caa\u0cb5\u0cbe\u0cc1\u0cc6\u0cc8\u0cca\u0ccc\u0cd5\u0cde\u0ce0\u0ce6\u0d02\u0d05\u0d0e\u0d12\u0d2a\u0d3e\u0d41\u0d46\u0d4a\u0d4d\u0d57\u0d60\u0d66\u0e01\u0e2f\u0e31\u0e33\u0e35\u0e3f\u0e41\u0e46\u0e48\u0e4f\u0e51\u0e5a\u0e81\u0e84\u0e87\u0e8a\u0e8d\u0e94\u0e99\u0ea1\u0ea5\u0ea7\u0eaa\u0ead\u0eaf\u0eb1\u0eb3\u0eb5\u0ebb\u0ebd\u0ec0\u0ec6\u0ec8\u0ed0\u0edc\u0f00\u0f04\u0f13\u0f18\u0f1a\u0f20\u0f2a\u0f34\u0f3a\u0f3e\u0f40\u0f49\u0f71\u0f7f\u0f81\u0f85\u0f87\u0f90\u0f97\u0f99\u0fb1\u0fb9\u10a0\u10d0\u10fb\u1100\u115f\u11a8\u1e00\u1e96\u1ea0\u1f00\u1f08\u1f10\u1f18\u1f20\u1f28\u1f30\u1f38\u1f40\u1f48\u1f50\u1f59\u1f5b\u1f5d\u1f5f\u1f61\u1f68\u1f70\u1f80\u1f88\u1f90\u1f98\u1fa0\u1fa8\u1fb0\u1fb6\u1fb8\u1fbd\u1fc0\u1fc2\u1fc6\u1fc8\u1fcd\u1fd0\u1fd6\u1fd8\u1fdd\u1fe0\u1fe8\u1fed\u1ff2\u1ff6\u1ff8\u1ffd\u2000\u200c\u2010\u2016\u2018\u201b\u201d\u201f\u2021\u2028\u202a\u2030\u2039\u203b\u203f\u2041\u2044\u2046\u206a\u2070\u2074\u207a\u207d\u207f\u2081\u208a\u208d\u20a0\u20d0\u20dd\u20e1\u2100\u2102\u2104\u2107\u2109\u210b\u210e\u2110\u2113\u2115\u2117\u2119\u211e\u2124\u212b\u212e\u2130\u2132\u2134\u2136\u2153\u2160\u2190\u2195\u21d2\u21d6\u2200\u2300\u2302\u2308\u230c\u2320\u2322\u2329\u232b\u2400\u2440\u2460\u249c\u24ea\u2500\u25a0\u2600\u261a\u2701\u2706\u270c\u2729\u274d\u274f\u2756\u2758\u2761\u2776\u2794\u2798\u27b1\u3000\u3002\u3004\u3006\u3008\u3012\u3014\u301c\u301e\u3020\u3022\u302a\u3030\u3032\u3036\u303f\u3041\u3099\u309b\u30a1\u30fb\u30fd\u3105\u3131\u3190\u3192\u3196\u3200\u3220\u322a\u3260\u327f\u3281\u328a\u32c0\u32d0\u3300\u337b\u33e0\u4e00\uac00\ud800\ue000\uf900\ufb00\ufb13\ufb1e\ufb20\ufb29\ufb2b\ufb38\ufb3e\ufb40\ufb43\ufb46\ufbd3\ufd3e\ufd50\ufd92\ufdf0\ufe20\ufe30\ufe32\ufe34\ufe36\ufe49\ufe4d\ufe50\ufe54\ufe58\ufe5a\ufe5f\ufe62\ufe65\ufe68\ufe6b\ufe70\ufe74\ufe76\ufeff\uff01\uff04\uff06\uff08\uff0a\uff0d\uff0f\uff11\uff1a\uff1c\uff1f\uff21\uff3b\uff3d\uff3f\uff41\uff5b\uff5d\uff61\uff63\uff65\uff67\uff70\uff72\uff9e\uffa0\uffc2\uffca\uffd2\uffda\uffe0\uffe2\uffe4\uffe6\uffe8\uffed\ufffc";
    private static final char[] typeValues = "\u001f\u000f!\u180c#\u0018%\u181a'\u0018)\u1615,\u1918.\u14180\u18099\t;\u0018>\u0019@\u0018Z\u0001\\\u1518^\u161b`\u171bz\u0002|\u1519~\u1619\u009f\u000f\u00a1\u180c\u00a5\u001a\u00a7\u001c\u00a9\u1c1b\u00ab\u1502\u00ad\u1419\u00b0\u1b1c\u00b2\u190b\u00b4\u0b1b\u00b6\u021c\u00b8\u181b\u00ba\u0b02\u00bc\u160b\u00be\u000b\u00c0\u1801\u00d6\u0001\u00d8\u1901\u00de\u0001\u00f6\u0002\u00f8\u1902\u00ff\u0002\u0137\u0201\u0148\u0102\u0178\u0201\u017e\u0102\u0180\u0002\u0182\u0001\u0186\u0201\u0189\u0102\u018b\u0001\u018d\u0002\u0191\u0001\u0193\u0102\u0196\u0201\u0198\u0001\u019b\u0002\u019d\u0001\u019f\u0102\u01a6\u0201\u01a9\u0102\u01ab\u0205\u01ae\u0201\u01b1\u0102\u01b3\u0001\u01b7\u0102\u01b9\u0201\u01bb\u0502\u01bd\u0201\u01c3\u0005\u01c5\u0301\u01c7\u0102\u01c9\u0203\u01cb\u0301\u01dc\u0102\u01ef\u0201\u01f1\u0102\u01f3\u0203\u01f5\u0201\u0217\u0201\u02a8\u0002\u02b8\u0004\u02ba\u001b\u02c1\u0004\u02cf\u001b\u02d1\u0004\u02de\u001b\u02e4\u0004\u02e9\u001b\u0345\u0006\u0361\u0006\u0375\u0018\u037a\u0004\u037e\u0018\u0385\u001b\u0388\u1801\u038a\u0001\u038c\u0001\u038f\u0001\u0391\u0102\u03a1\u0001\u03ab\u0001\u03ce\u0002\u03d1\u0002\u03d4\u0001\u03d6\u0002\u03da\u0001\u03dc\u0001\u03de\u0001\u03e0\u0001\u03ef\u0201\u03f2\u0002\u03f3\u0500\u040c\u0001\u042f\u0001\u044f\u0002\u045c\u0002\u045f\u0002\u0481\u0201\u0483\u061c\u0486\u0006\u04bf\u0201\u04c1\u0105\u04c4\u0102\u04c8\u0102\u04cc\u0102\u04eb\u0201\u04f5\u0201\u04f9\u0201\u0556\u0001\u055a\u0418\u055f\u0018\u0587\u0002\u0589\u1800\u05a1\u0006\u05b9\u0006\u05bd\u0006\u05c1\u0618\u05c4\u1806\u05ea\u0005\u05f2\u0005\u05f4\u0018\u060c\u0018\u061b\u1800\u061f\u1800\u063a\u0005\u0641\u0504\u064a\u0005\u0652\u0006\u0669\t\u066d\u0018\u0671\u0506\u06b7\u0005\u06be\u0005\u06ce\u0005\u06d3\u0005\u06d5\u0518\u06dc\u0006\u06de\u0007\u06e4\u0006\u06e6\u0004\u06e8\u0006\u06ea\u1c06\u06ed\u0006\u06f9\t\u0902\u0006\u0903\u0800\u0939\u0005\u093d\u0506\u0940\b\u0948\u0006\u094c\b\u094d\u0600\u0951\u061c\u0954\u0006\u0961\u0005\u0963\u0006\u0965\u0018\u096f\t\u0970\u0018\u0982\u0608\u0983\u0800\u098c\u0005\u0990\u0005\u09a8\u0005\u09b0\u0005\u09b2\u0005\u09b9\u0005\u09bc\u0006\u09c0\b\u09c4\u0006\u09c8\b\u09cc\b\u09cd\u0600\u09d7\u0800\u09dd\u0005\u09e1\u0005\u09e3\u0006\u09ef\t\u09f1\u0005\u09f3\u001a\u09f9\u000b\u09fa\u001c\u0a02\u0006\u0a0a\u0005\u0a10\u0005\u0a28\u0005\u0a30\u0005\u0a33\u0005\u0a36\u0005\u0a39\u0005\u0a3c\u0006\u0a40\b\u0a42\u0006\u0a48\u0006\u0a4d\u0006\u0a5c\u0005\u0a5e\u0005\u0a6f\t\u0a71\u0006\u0a74\u0005\u0a82\u0006\u0a83\u0800\u0a8b\u0005\u0a8d\u0500\u0a91\u0005\u0aa8\u0005\u0ab0\u0005\u0ab3\u0005\u0ab9\u0005\u0abd\u0506\u0ac0\b\u0ac5\u0006\u0ac8\u0006\u0ac9\u0800\u0acc\b\u0acd\u0600\u0ad0\u001c\u0ae0\u0005\u0aef\t\u0b02\u0608\u0b03\u0800\u0b0c\u0005\u0b10\u0005\u0b28\u0005\u0b30\u0005\u0b33\u0005\u0b39\u0005\u0b3d\u0506\u0b41\u0608\u0b43\u0006\u0b48\b\u0b4c\b\u0b4d\u0600\u0b57\u0806\u0b5d\u0005\u0b61\u0005\u0b6f\t\u0b70\u001c\u0b83\u0806\u0b8a\u0005\u0b90\u0005\u0b95\u0005\u0b9a\u0005\u0b9c\u0005\u0b9f\u0005\u0ba4\u0005\u0baa\u0005\u0bb5\u0005\u0bb9\u0005\u0bbf\b\u0bc1\u0806\u0bc2\b\u0bc8\b\u0bcc\b\u0bcd\u0600\u0bd7\u0800\u0bef\t\u0bf2\u000b\u0c03\b\u0c0c\u0005\u0c10\u0005\u0c28\u0005\u0c33\u0005\u0c39\u0005\u0c40\u0006\u0c44\b\u0c48\u0006\u0c4d\u0006\u0c56\u0006\u0c61\u0005\u0c6f\t\u0c83\b\u0c8c\u0005\u0c90\u0005\u0ca8\u0005\u0cb3\u0005\u0cb9\u0005\u0cc0\u0608\u0cc4\b\u0cc7\u0806\u0cc8\b\u0ccb\b\u0ccd\u0006\u0cd6\b\u0cde\u0005\u0ce1\u0005\u0cef\t\u0d03\b\u0d0c\u0005\u0d10\u0005\u0d28\u0005\u0d39\u0005\u0d40\b\u0d43\u0006\u0d48\b\u0d4c\b\u0d4d\u0600\u0d57\u0800\u0d61\u0005\u0d6f\t\u0e2e\u0005\u0e30\u1805\u0e32\u0605\u0e34\u0506\u0e3a\u0006\u0e40\u1a05\u0e45\u0005\u0e47\u0604\u0e4e\u0006\u0e50\u1c09\u0e59\t\u0e5b\u0018\u0e82\u0005\u0e84\u0005\u0e88\u0005\u0e8a\u0005\u0e8d\u0500\u0e97\u0005\u0e9f\u0005\u0ea3\u0005\u0ea5\u0500\u0ea7\u0500\u0eab\u0005\u0eae\u0005\u0eb0\u1805\u0eb2\u0605\u0eb4\u0506\u0eb9\u0006\u0ebc\u0006\u0ebd\u0500\u0ec4\u0005\u0ec6\u0004\u0ecd\u0006\u0ed9\t\u0edd\u0005\u0f03\u001c\u0f12\u0018\u0f17\u001c\u0f19\u0006\u0f1f\u001c\u0f29\t\u0f33\u000b\u0f39\u061c\u0f3d\u1615\u0f3f\b\u0f47\u0005\u0f69\u0005\u0f7e\u0006\u0f80\u0806\u0f84\u0006\u0f86\u1806\u0f8b\u0006\u0f95\u0006\u0f97\u0600\u0fad\u0006\u0fb7\u0006\u0fb9\u0600\u10c5\u0001\u10f6\u0002\u10fb\u1800\u1159\u0005\u11a2\u0005\u11f9\u0005\u1e95\u0201\u1e9b\u0002\u1ef9\u0201\u1f07\u0002\u1f0f\u0001\u1f15\u0002\u1f1d\u0001\u1f27\u0002\u1f2f\u0001\u1f37\u0002\u1f3f\u0001\u1f45\u0002\u1f4d\u0001\u1f57\u0002\u1f59\u0100\u1f5b\u0100\u1f5d\u0100\u1f60\u0102\u1f67\u0002\u1f6f\u0001\u1f7d\u0002\u1f87\u0002\u1f8f\u0001\u1f97\u0002\u1f9f\u0001\u1fa7\u0002\u1faf\u0001\u1fb4\u0002\u1fb7\u0002\u1fbc\u0001\u1fbf\u1b01\u1fc1\u001b\u1fc4\u0002\u1fc7\u0002\u1fcc\u0001\u1fcf\u001b\u1fd3\u0002\u1fd7\u0002\u1fdb\u0001\u1fdf\u001b\u1fe7\u0002\u1fec\u0001\u1fef\u001b\u1ff4\u0002\u1ff7\u0002\u1ffc\u0001\u1ffe\u001b\u200b\f\u200f\u0010\u2015\u0014\u2017\u0018\u201a\u1615\u201c\u0015\u201e\u1615\u2020\u1518\u2027\u0018\u2029\u0e0d\u202e\u0010\u2038\u0018\u203a\u1516\u203e\u0018\u2040\u0017\u2043\u0018\u2045\u1519\u2046\u0016\u206f\u0010\u2070\u000b\u2079\u000b\u207c\u0019\u207e\u1516\u2080\u020b\u2089\u000b\u208c\u0019\u208e\u1516\u20ac\u001a\u20dc\u0006\u20e0\u0007\u20e1\u0600\u2101\u001c\u2103\u1c01\u2106\u001c\u2108\u011c\u210a\u1c02\u210d\u0001\u210f\u0002\u2112\u0001\u2114\u021c\u2116\u011c\u2118\u1c01\u211d\u0001\u2123\u001c\u212a\u1c01\u212d\u0001\u212f\u0002\u2131\u0001\u2133\u011c\u2135\u0502\u2138\u0005\u215f\u000b\u2182\n\u2194\u0019\u21d1\u001c\u21d5\u1c19\u21ea\u001c\u22f1\u0019\u2300\u001c\u2307\u001c\u230b\u0019\u231f\u001c\u2321\u0019\u2328\u001c\u232a\u1516\u237a\u001c\u2424\u001c\u244a\u001c\u249b\u000b\u24e9\u001c\u24ea\u000b\u2595\u001c\u25ef\u001c\u2613\u001c\u266f\u001c\u2704\u001c\u2709\u001c\u2727\u001c\u274b\u001c\u274d\u1c00\u2752\u001c\u2756\u001c\u275e\u001c\u2767\u001c\u2793\u000b\u2794\u001c\u27af\u001c\u27be\u001c\u3001\u180c\u3003\u0018\u3005\u041c\u3007\u0a18\u3011\u1615\u3013\u001c\u301b\u1615\u301d\u1514\u301f\u0016\u3021\u0a1c\u3029\n\u302f\u0006\u3031\u0414\u3035\u0004\u3037\u001c\u303f\u1c00\u3094\u0005\u309a\u0006\u309e\u0004\u30fa\u0005\u30fc\u1804\u30fe\u0004\u312c\u0005\u318e\u0005\u3191\u001c\u3195\u000b\u319f\u001c\u321c\u001c\u3229\u000b\u3243\u001c\u327b\u001c\u3280\u1c0b\u3289\u000b\u32b0\u001c\u32cb\u001c\u32fe\u001c\u3376\u001c\u33dd\u001c\u33fe\u001c\u9fa5\u0005\ud7a3\u0005\udfff\u0013\uf8ff\u0012\ufa2d\u0005\ufb06\u0002\ufb17\u0002\ufb1f\u0506\ufb28\u0005\ufb2a\u1905\ufb36\u0005\ufb3c\u0005\ufb3e\u0005\ufb41\u0005\ufb44\u0005\ufbb1\u0005\ufd3d\u0005\ufd3f\u1615\ufd8f\u0005\ufdc7\u0005\ufdfb\u0005\ufe23\u0006\ufe31\u1418\ufe33\u1714\ufe35\u1517\ufe44\u1516\ufe4c\u0018\ufe4f\u0017\ufe52\u0018\ufe57\u0018\ufe59\u1514\ufe5e\u1516\ufe61\u0018\ufe64\u1419\ufe66\u0019\ufe6a\u1a18\ufe6b\u1800\ufe72\u0005\ufe74\u0005\ufefc\u0005\ufeff\u1000\uff03\u0018\uff05\u181a\uff07\u0018\uff09\u1615\uff0c\u1918\uff0e\u1418\uff10\u1809\uff19\t\uff1b\u0018\uff1e\u0019\uff20\u0018\uff3a\u0001\uff3c\u1518\uff3e\u161b\uff40\u171b\uff5a\u0002\uff5c\u1519\uff5e\u1619\uff62\u1815\uff64\u1618\uff66\u1805\uff6f\u0005\uff71\u0504\uff9d\u0005\uff9f\u0004\uffbe\u0005\uffc7\u0005\uffcf\u0005\uffd7\u0005\uffdc\u0005\uffe1\u001a\uffe3\u1b19\uffe5\u1a1c\uffe6\u001a\uffec\u0019\uffee\u001c\ufffd\u001c".getValue();
    private static final String uppercaseKeys = "a\u00e0\u00f8\u00ff\u0101\u0131\u0133\u013a\u014b\u017a\u017f\u0183\u0188\u018c\u0192\u0199\u01a1\u01a8\u01ad\u01b0\u01b4\u01b9\u01bd\u01c5\u01c6\u01c8\u01c9\u01cb\u01cc\u01ce\u01dd\u01df\u01f2\u01f3\u01f5\u01fb\u0253\u0254\u0256\u0259\u025b\u0260\u0263\u0268\u0269\u026f\u0272\u0283\u0288\u028a\u0292\u03ac\u03ad\u03b1\u03c2\u03c3\u03cc\u03cd\u03d0\u03d1\u03d5\u03d6\u03e3\u03f0\u03f1\u0430\u0451\u045e\u0461\u0491\u04c2\u04c8\u04cc\u04d1\u04ef\u04f9\u0561\u1e01\u1e9b\u1ea1\u1f00\u1f10\u1f20\u1f30\u1f40\u1f51\u1f60\u1f70\u1f72\u1f76\u1f78\u1f7a\u1f7c\u1f80\u1f90\u1fa0\u1fb0\u1fb3\u1fc3\u1fd0\u1fe0\u1fe5\u1ff3\u2170\u24d0\uff41";
    private static final char[] uppercaseValues = "z\uffe0\u00f6\uffe0\u00fe\uffe0\u00ffy\u812f\uffff\u0131\uff18\u8137\uffff\u8148\uffff\u8177\uffff\u817e\uffff\u017f\ufed4\u8185\uffff\u0188\uffff\u018c\uffff\u0192\uffff\u0199\uffff\u81a5\uffff\u01a8\uffff\u01ad\uffff\u01b0\uffff\u81b6\uffff\u01b9\uffff\u01bd\uffff\u01c5\uffff\u01c6\ufffe\u01c8\uffff\u01c9\ufffe\u01cb\uffff\u01cc\ufffe\u81dc\uffff\u01dd\uffb1\u81ef\uffff\u01f2\uffff\u01f3\ufffe\u01f5\uffff\u8217\uffff\u0253\uff2e\u0254\uff32\u0257\uff33\u0259\uff36\u025b\uff35\u0260\uff33\u0263\uff31\u0268\uff2f\u0269\uff2d\u026f\uff2d\u0272\uff2b\u0283\uff26\u0288\uff26\u028b\uff27\u0292\uff25\u03ac\uffda\u03af\uffdb\u03c1\uffe0\u03c2\uffe1\u03cb\uffe0\u03cc\uffc0\u03ce\uffc1\u03d0\uffc2\u03d1\uffc7\u03d5\uffd1\u03d6\uffca\u83ef\uffff\u03f0\uffaa\u03f1\uffb0\u044f\uffe0\u045c\uffb0\u045f\uffb0\u8481\uffff\u84bf\uffff\u84c4\uffff\u04c8\uffff\u04cc\uffff\u84eb\uffff\u84f5\uffff\u04f9\uffff\u0586\uffd0\u9e95\uffff\u1e9b\uffc5\u9ef9\uffff\u1f07\b\u1f15\b\u1f27\b\u1f37\b\u1f45\b\u9f57\b\u1f67\b\u1f71J\u1f75V\u1f77d\u1f79\u0080\u1f7bp\u1f7d~\u1f87\b\u1f97\b\u1fa7\b\u1fb1\b\u1fb3\t\u1fc3\t\u1fd1\b\u1fe1\b\u1fe5\u0007\u1ff3\t\u217f\ufff0\u24e9\uffe6\uff5a\uffe0".getValue();
    private static final String lowercaseKeys = "A\u00c0\u00d8\u0100\u0130\u0132\u0139\u014a\u0178\u0179\u0181\u0182\u0186\u0187\u0189\u018b\u018e\u018f\u0190\u0191\u0193\u0194\u0196\u0197\u0198\u019c\u019d\u019f\u01a0\u01a7\u01a9\u01ac\u01ae\u01af\u01b1\u01b3\u01b7\u01b8\u01bc\u01c4\u01c5\u01c7\u01c8\u01ca\u01cb\u01de\u01f1\u01f2\u01fa\u0275\u0386\u0388\u038c\u038e\u0391\u03a3\u03e2\u0401\u040e\u0410\u0460\u0490\u04c1\u04c7\u04cb\u04d0\u04ee\u04f8\u0531\u10a0\u1e00\u1ea0\u1f08\u1f18\u1f28\u1f38\u1f48\u1f59\u1f68\u1f88\u1f98\u1fa8\u1fb8\u1fba\u1fbc\u1fc8\u1fcc\u1fd8\u1fda\u1fe8\u1fea\u1fec\u1ff8\u1ffa\u1ffc\u2160\u24b6\uff21";
    private static final char[] lowercaseValues = "Z \u00d6 \u00de \u812e\u0001\u0130\uff39\u8136\u0001\u8147\u0001\u8176\u0001\u0178\uff87\u817d\u0001\u0181\u00d2\u8184\u0001\u0186\u00ce\u0187\u0001\u018a\u00cd\u018b\u0001\u018eO\u018f\u00ca\u0190\u00cb\u0191\u0001\u0193\u00cd\u0194\u00cf\u0196\u00d3\u0197\u00d1\u0198\u0001\u019c\u00d3\u019d\u00d5\u019f\u00d6\u81a4\u0001\u01a7\u0001\u01a9\u00da\u01ac\u0001\u01ae\u00da\u01af\u0001\u01b2\u00d9\u81b5\u0001\u01b7\u00db\u01b8\u0001\u01bc\u0001\u01c4\u0002\u01c5\u0001\u01c7\u0002\u01c8\u0001\u01ca\u0002\u81db\u0001\u81ee\u0001\u01f1\u0002\u81f4\u0001\u8216\u0001\u0275\uff2a\u0386&\u038a%\u038c@\u038f?\u03a1 \u03ab \u83ee\u0001\u040cP\u040fP\u042f \u8480\u0001\u84be\u0001\u84c3\u0001\u04c7\u0001\u04cb\u0001\u84ea\u0001\u84f4\u0001\u04f8\u0001\u05560\u10c50\u9e94\u0001\u9ef8\u0001\u1f0f\ufff8\u1f1d\ufff8\u1f2f\ufff8\u1f3f\ufff8\u1f4d\ufff8\u9f5f\ufff8\u1f6f\ufff8\u1f8f\ufff8\u1f9f\ufff8\u1faf\ufff8\u1fb9\ufff8\u1fbb\uffb6\u1fbc\ufff7\u1fcb\uffaa\u1fcc\ufff7\u1fd9\ufff8\u1fdb\uff9c\u1fe9\ufff8\u1feb\uff90\u1fec\ufff9\u1ff9\uff80\u1ffb\uff82\u1ffc\ufff7\u216f\u0010\u24cf\u001a\uff3a ".getValue();
    private static final String digitKeys = "0Aa\u0660\u06f0\u0966\u09e6\u0a66\u0ae6\u0b66\u0be7\u0c66\u0ce6\u0d66\u0e50\u0ed0\u0f20\uff10\uff21\uff41";
    private static final char[] digitValues = "90Z7zW\u0669\u0660\u06f9\u06f0\u096f\u0966\u09ef\u09e6\u0a6f\u0a66\u0aef\u0ae6\u0b6f\u0b66\u0bef\u0be6\u0c6f\u0c66\u0cef\u0ce6\u0d6f\u0d66\u0e59\u0e50\u0ed9\u0ed0\u0f29\u0f20\uff19\uff10\uff3a\uff17\uff5a\uff37".getValue();
    private static final char[] typeTags = "\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0000\u0000\u0000\u0000\u0000\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0003\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0002\u0000\u0000\u0000\u0000\u0000\u0000\u0000\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0000\u0000\u0000\u0000\u0003\u0000\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0003\u0000\u0000\u0000\u0000\u0002".getValue();
    private static final int ISJAVASTART = 1;
    private static final int ISJAVAPART = 2;
    private static final String titlecaseKeys = "\u01c4\u01c6\u01c7\u01c9\u01ca\u01cc\u01f1\u01f3";
    private static final char[] titlecaseValues = "\u01c5\u01c5\u01c8\u01c8\u01cb\u01cb\u01f2\u01f2".getValue();
    private static final String numericKeys = "0Aa\u00b2\u00b9\u00bc\u0660\u06f0\u0966\u09e6\u09f4\u09f8\u09f9\u0a66\u0ae6\u0b66\u0be7\u0bf1\u0bf2\u0c66\u0ce6\u0d66\u0e50\u0ed0\u0f20\u2070\u2074\u2080\u2153\u215f\u2160\u216c\u216d\u216e\u216f\u2170\u217c\u217d\u217e\u217f\u2180\u2181\u2182\u2460\u2474\u2488\u24ea\u2776\u2780\u278a\u3007\u3021\u3280\uff10\uff21\uff41";
    private static final char[] numericValues = "90Z7zW\u00b3\u00b0\u00b9\u00b8\u00be\u0000\u0669\u0660\u06f9\u06f0\u096f\u0966\u09ef\u09e6\u09f7\u09f3\u09f8\u0000\u09f9\u09e9\u0a6f\u0a66\u0aef\u0ae6\u0b6f\u0b66\u0bf0\u0be6\u0bf1\u0b8d\u0bf2\u080a\u0c6f\u0c66\u0cef\u0ce6\u0d6f\u0d66\u0e59\u0e50\u0ed9\u0ed0\u0f29\u0f20\u2070\u2070\u2079\u2070\u2089\u2080\u215e\u0000\u215f\u215e\u216b\u215f\u216c\u213a\u216d\u2109\u216e\u1f7a\u216f\u1d87\u217b\u216f\u217c\u214a\u217d\u2119\u217e\u1f8a\u217f\u1d97\u2180\u1d98\u2181\u0df9\u2182\ufa72\u2473\u245f\u2487\u2473\u249b\u2487\u24ea\u24ea\u277f\u2775\u2789\u277f\u2793\u2789\u3007\u3007\u3029\u3020\u3289\u327f\uff19\uff10\uff3a\uff17\uff5a\uff37".getValue();

    public Character(char c) {
        this.value = c;
    }

    public char charValue() {
        return this.value;
    }

    public int compareTo(Character c) {
        return this.value - c.value;
    }

    public int compareTo(Object object) {
        return this.value - ((Character)object).value;
    }

    public static int digit(char c, int n) {
        if (n >= 2 && n <= 36) {
            if (c < '\u0080') {
                int n2 = -1;
                if ('0' <= c && c <= '9') {
                    n2 = c - 48;
                } else if ('a' <= c && c <= 'z') {
                    n2 = c - 87;
                } else if ('A' <= c && c <= 'Z') {
                    n2 = c - 55;
                }
                return n2 < n ? n2 : -1;
            }
            int n3 = BinarySearch.binarySearchRange(digitKeys, c);
            if (n3 >= 0 && c <= digitValues[n3 << 1]) {
                char c2 = (char)(c - digitValues[(n3 << 1) + 1]);
                if (c2 >= n) {
                    return -1;
                }
                return c2;
            }
        }
        return -1;
    }

    public boolean equals(Object object) {
        return object == this || object instanceof Character && this.value == ((Character)object).value;
    }

    public static char forDigit(int n, int n2) {
        if (2 <= n2 && n2 <= 36 && n >= 0 && n < n2) {
            return (char)(n < 10 ? n + 48 : n + 97 - 10);
        }
        return '\u0000';
    }

    public static int getNumericValue(char c) {
        if (c < '\u0080') {
            if (c >= '0' && c <= '9') {
                return c - 48;
            }
            if (c >= 'a' && c <= 'z') {
                return c - 87;
            }
            if (c >= 'A' && c <= 'Z') {
                return c - 55;
            }
            return -1;
        }
        int n = BinarySearch.binarySearchRange(numericKeys, c);
        if (n >= 0 && c <= numericValues[n << 1]) {
            char c2 = numericValues[(n << 1) + 1];
            if (c2 == '\u0000') {
                return -2;
            }
            if (c2 > c) {
                return c - (short)c2;
            }
            return c - c2;
        }
        return -1;
    }

    public static int getType(char c) {
        int n = BinarySearch.binarySearchRange(typeKeys, c);
        char c2 = typeValues[n << 1];
        if (c <= c2) {
            char c3 = typeValues[(n << 1) + 1];
            if (c3 < '\u0100') {
                return c3;
            }
            return (c & '\u0001') == 1 ? c3 >> 8 : c3 & 0xFF;
        }
        return 0;
    }

    public int hashCode() {
        return this.value;
    }

    public static boolean isDefined(char c) {
        return Character.getType(c) != 0;
    }

    public static boolean isDigit(char c) {
        if ('0' <= c && c <= '9') {
            return true;
        }
        if (c < '\u0660') {
            return false;
        }
        return Character.getType(c) == 9;
    }

    public static boolean isIdentifierIgnorable(char c) {
        return c >= '\u0000' && c <= '\b' || c >= '\u000e' && c <= '\u001b' || c >= '\u007f' && c <= '\u009f' || Character.getType(c) == 16;
    }

    public static boolean isISOControl(char c) {
        return c >= '\u0000' && c <= '\u001f' || c >= '\u007f' && c <= '\u009f';
    }

    public static boolean isJavaIdentifierPart(char c) {
        if (c < '\u0080') {
            return (typeTags[c] & 2) != 0;
        }
        int n = Character.getType(c);
        return n >= 1 && n <= 5 || n == 26 || n == 23 || n >= 9 && n <= 10 || n == 6 || n == 8 || c >= '\u0080' && c <= '\u009f' || n == 16;
    }

    public static boolean isJavaIdentifierStart(char c) {
        if (c < '\u0080') {
            return (typeTags[c] & '\u0001') != 0;
        }
        int n = Character.getType(c);
        return n >= 1 && n <= 5 || n == 26 || n == 23 || n == 10;
    }

    public static boolean isLetter(char c) {
        if ('A' <= c && c <= 'Z' || 'a' <= c && c <= 'z') {
            return true;
        }
        if (c < '\u0080') {
            return false;
        }
        int n = Character.getType(c);
        return n >= 1 && n <= 5;
    }

    public static boolean isLetterOrDigit(char c) {
        int n = Character.getType(c);
        return n >= 1 && n <= 5 || n == 9;
    }

    public static boolean isLowerCase(char c) {
        if ('a' <= c && c <= 'z') {
            return true;
        }
        if (c < '\u0080') {
            return false;
        }
        return Character.getType(c) == 2;
    }

    public static boolean isSpaceChar(char c) {
        if (c == ' ' || c == '\u00a0') {
            return true;
        }
        if (c < '\u2000') {
            return false;
        }
        return c <= '\u200b' || c == '\u2028' || c == '\u2029' || c == '\u3000';
    }

    public static boolean isTitleCase(char c) {
        return c == '\u01c5' || c == '\u01c8' || c == '\u01cb' || c == '\u01f2';
    }

    public static boolean isUnicodeIdentifierPart(char c) {
        int n = Character.getType(c);
        return n >= 1 && n <= 5 || n == 23 || n >= 9 && n <= 10 || n == 6 || n == 8 || Character.isIdentifierIgnorable(c);
    }

    public static boolean isUnicodeIdentifierStart(char c) {
        int n = Character.getType(c);
        return n >= 1 && n <= 5 || n == 10;
    }

    public static boolean isUpperCase(char c) {
        if ('A' <= c && c <= 'Z') {
            return true;
        }
        if (c < '\u0080') {
            return false;
        }
        return Character.getType(c) == 1;
    }

    public static boolean isWhitespace(char c) {
        if (c >= '\u001c' && c <= ' ' || c >= '\t' && c <= '\r') {
            return true;
        }
        if (c < '\u2000') {
            return false;
        }
        return c <= '\u200b' || c == '\u2028' || c == '\u2029' || c == '\u3000';
    }

    public static char toLowerCase(char c) {
        if ('A' <= c && c <= 'Z') {
            return (char)(c + 32);
        }
        if (c < '\u0080') {
            return c;
        }
        int n = BinarySearch.binarySearchRange(lowercaseKeys, c);
        if (n >= 0) {
            char c2;
            boolean bl = false;
            char c3 = lowercaseKeys.charAt(n);
            if ((c3 & 0x8000) != ((c2 = lowercaseValues[n << 1]) & 0x8000)) {
                c2 = (char)(c2 ^ 0x8000);
                bl = true;
            }
            if (c <= c2) {
                if (bl && (c & '\u0001') != (c3 & '\u0001')) {
                    return c;
                }
                char c4 = lowercaseValues[(n << 1) + 1];
                return (char)(c + c4);
            }
        }
        return c;
    }

    public String toString() {
        return String.valueOf(this.value);
    }

    public static char toTitleCase(char c) {
        if (Character.isTitleCase(c)) {
            return c;
        }
        int n = BinarySearch.binarySearch(titlecaseKeys, c);
        if (n >= 0) {
            return titlecaseValues[n];
        }
        return Character.toUpperCase(c);
    }

    public static char toUpperCase(char c) {
        if ('a' <= c && c <= 'z') {
            return (char)(c - 32);
        }
        if (c < '\u0080') {
            return c;
        }
        int n = BinarySearch.binarySearchRange(uppercaseKeys, c);
        if (n >= 0) {
            char c2;
            boolean bl = false;
            char c3 = uppercaseKeys.charAt(n);
            if ((c3 & 0x8000) != ((c2 = uppercaseValues[n << 1]) & 0x8000)) {
                c2 = (char)(c2 ^ 0x8000);
                bl = true;
            }
            if (c <= c2) {
                if (bl && (c & '\u0001') != (c3 & '\u0001')) {
                    return c;
                }
                char c4 = uppercaseValues[(n << 1) + 1];
                return (char)(c + c4);
            }
        }
        return c;
    }

    public static class Subset {
        String name;

        protected Subset(String string) {
            this.name = string;
        }

        public final boolean equals(Object object) {
            return super.equals(object);
        }

        public final int hashCode() {
            return super.hashCode();
        }

        public final String toString() {
            return this.name;
        }
    }

    public static final class UnicodeBlock
    extends Subset {
        public static final UnicodeBlock ALPHABETIC_PRESENTATION_FORMS = new UnicodeBlock("ALPHABETIC_PRESENTATION_FORMS");
        public static final UnicodeBlock ARABIC = new UnicodeBlock("ARABIC");
        public static final UnicodeBlock ARABIC_PRESENTATION_FORMS_A = new UnicodeBlock("ARABIC_PRESENTATION_FORMS_A");
        public static final UnicodeBlock ARABIC_PRESENTATION_FORMS_B = new UnicodeBlock("ARABIC_PRESENTATION_FORMS_B");
        public static final UnicodeBlock ARMENIAN = new UnicodeBlock("ARMENIAN");
        public static final UnicodeBlock ARROWS = new UnicodeBlock("ARROWS");
        public static final UnicodeBlock BASIC_LATIN = new UnicodeBlock("BASIC_LATIN");
        public static final UnicodeBlock BENGALI = new UnicodeBlock("BENGALI");
        public static final UnicodeBlock BLOCK_ELEMENTS = new UnicodeBlock("BLOCK_ELEMENTS");
        public static final UnicodeBlock BOPOMOFO = new UnicodeBlock("BOPOMOFO");
        public static final UnicodeBlock BOX_DRAWING = new UnicodeBlock("BOX_DRAWING");
        public static final UnicodeBlock CJK_COMPATIBILITY = new UnicodeBlock("CJK_COMPATIBILITY");
        public static final UnicodeBlock CJK_COMPATIBILITY_FORMS = new UnicodeBlock("CJK_COMPATIBILITY_FORMS");
        public static final UnicodeBlock CJK_COMPATIBILITY_IDEOGRAPHS = new UnicodeBlock("CJK_COMPATIBILITY_IDEOGRAPHS");
        public static final UnicodeBlock CJK_SYMBOLS_AND_PUNCTUATION = new UnicodeBlock("CJK_SYMBOLS_AND_PUNCTUATION");
        public static final UnicodeBlock CJK_UNIFIED_IDEOGRAPHS = new UnicodeBlock("CJK_UNIFIED_IDEOGRAPHS");
        public static final UnicodeBlock COMBINING_DIACRITICAL_MARKS = new UnicodeBlock("COMBINING_DIACRITICAL_MARKS");
        public static final UnicodeBlock COMBINING_HALF_MARKS = new UnicodeBlock("COMBINING_HALF_MARKS");
        public static final UnicodeBlock COMBINING_MARKS_FOR_SYMBOLS = new UnicodeBlock("COMBINING_MARKS_FOR_SYMBOLS");
        public static final UnicodeBlock CONTROL_PICTURES = new UnicodeBlock("CONTROL_PICTURES");
        public static final UnicodeBlock CURRENCY_SYMBOLS = new UnicodeBlock("CURRENCY_SYMBOLS");
        public static final UnicodeBlock CYRILLIC = new UnicodeBlock("CYRILLIC");
        public static final UnicodeBlock DEVANAGARI = new UnicodeBlock("DEVANAGARI");
        public static final UnicodeBlock DINGBATS = new UnicodeBlock("DINGBATS");
        public static final UnicodeBlock ENCLOSED_ALPHANUMERICS = new UnicodeBlock("ENCLOSED_ALPHANUMERICS");
        public static final UnicodeBlock ENCLOSED_CJK_LETTERS_AND_MONTHS = new UnicodeBlock("ENCLOSED_CJK_LETTERS_AND_MONTHS");
        public static final UnicodeBlock GENERAL_PUNCTUATION = new UnicodeBlock("GENERAL_PUNCTUATION");
        public static final UnicodeBlock GEOMETRIC_SHAPES = new UnicodeBlock("GEOMETRIC_SHAPES");
        public static final UnicodeBlock GEORGIAN = new UnicodeBlock("GEORGIAN");
        public static final UnicodeBlock GREEK = new UnicodeBlock("GREEK");
        public static final UnicodeBlock GREEK_EXTENDED = new UnicodeBlock("GREEK_EXTENDED");
        public static final UnicodeBlock GUJARATI = new UnicodeBlock("GUJARATI");
        public static final UnicodeBlock GURMUKHI = new UnicodeBlock("GURMUKHI");
        public static final UnicodeBlock HALFWIDTH_AND_FULLWIDTH_FORMS = new UnicodeBlock("HALFWIDTH_AND_FULLWIDTH_FORMS");
        public static final UnicodeBlock HANGUL_COMPATIBILITY_JAMO = new UnicodeBlock("HANGUL_COMPATIBILITY_JAMO");
        public static final UnicodeBlock HANGUL_JAMO = new UnicodeBlock("HANGUL_JAMO");
        public static final UnicodeBlock HANGUL_SYLLABLES = new UnicodeBlock("HANGUL_SYLLABLES");
        public static final UnicodeBlock HEBREW = new UnicodeBlock("HEBREW");
        public static final UnicodeBlock HIRAGANA = new UnicodeBlock("HIRAGANA");
        public static final UnicodeBlock IPA_EXTENSIONS = new UnicodeBlock("IPA_EXTENSIONS");
        public static final UnicodeBlock KANBUN = new UnicodeBlock("KANBUN");
        public static final UnicodeBlock KANNADA = new UnicodeBlock("KANNADA");
        public static final UnicodeBlock KATAKANA = new UnicodeBlock("KATAKANA");
        public static final UnicodeBlock LAO = new UnicodeBlock("LAO");
        public static final UnicodeBlock LATIN_1_SUPPLEMENT = new UnicodeBlock("LATIN_1_SUPPLEMENT");
        public static final UnicodeBlock LATIN_EXTENDED_A = new UnicodeBlock("LATIN_EXTENDED_A");
        public static final UnicodeBlock LATIN_EXTENDED_ADDITIONAL = new UnicodeBlock("LATIN_EXTENDED_ADDITIONAL");
        public static final UnicodeBlock LATIN_EXTENDED_B = new UnicodeBlock("LATIN_EXTENDED_B");
        public static final UnicodeBlock LETTERLIKE_SYMBOLS = new UnicodeBlock("LETTERLIKE_SYMBOLS");
        public static final UnicodeBlock MALAYALAM = new UnicodeBlock("MALAYALAM");
        public static final UnicodeBlock MATHEMATICAL_OPERATORS = new UnicodeBlock("MATHEMATICAL_OPERATORS");
        public static final UnicodeBlock MISCELLANEOUS_SYMBOLS = new UnicodeBlock("MISCELLANEOUS_SYMBOLS");
        public static final UnicodeBlock MISCELLANEOUS_TECHNICAL = new UnicodeBlock("MISCELLANEOUS_TECHNICAL");
        public static final UnicodeBlock NUMBER_FORMS = new UnicodeBlock("NUMBER_FORMS");
        public static final UnicodeBlock OPTICAL_CHARACTER_RECOGNITION = new UnicodeBlock("OPTICAL_CHARACTER_RECOGNITION");
        public static final UnicodeBlock ORIYA = new UnicodeBlock("ORIYA");
        public static final UnicodeBlock PRIVATE_USE_AREA = new UnicodeBlock("PRIVATE_USE_AREA");
        public static final UnicodeBlock SMALL_FORM_VARIANTS = new UnicodeBlock("SMALL_FORM_VARIANTS");
        public static final UnicodeBlock SPACING_MODIFIER_LETTERS = new UnicodeBlock("SPACING_MODIFIER_LETTERS");
        public static final UnicodeBlock SPECIALS = new UnicodeBlock("SPECIALS");
        public static final UnicodeBlock SUPERSCRIPTS_AND_SUBSCRIPTS = new UnicodeBlock("SUPERSCRIPTS_AND_SUBSCRIPTS");
        public static final UnicodeBlock SURROGATES_AREA = new UnicodeBlock("SURROGATES_AREA");
        public static final UnicodeBlock TAMIL = new UnicodeBlock("TAMIL");
        public static final UnicodeBlock TELUGU = new UnicodeBlock("TELUGU");
        public static final UnicodeBlock THAI = new UnicodeBlock("THAI");
        public static final UnicodeBlock TIBETAN = new UnicodeBlock("TIBETAN");
        static final UnicodeBlock[] blocks;
        static final String starts = "\u0000\u0080\u0100\u0180\u0250\u02b0\u0300\u0370\u0400\u0500\u0530\u0590\u0600\u0700\u0900\u0980\u0a00\u0a80\u0b00\u0b80\u0c00\u0c80\u0d00\u0d80\u0e00\u0e80\u0f00\u0fc0\u10a0\u1100\u1200\u1e00\u1f00\u2000\u2070\u20a0\u20d0\u2100\u2150\u2190\u2200\u2300\u2400\u2440\u2460\u2500\u2580\u25a0\u2600\u2700\u27c0\u3000\u3040\u30a0\u3100\u3130\u3190\u31a0\u3200\u3300\u3400\u4e00\ua000\uac00\ud7a4\ud800\ue000\uf900\ufb00\ufb50\ufe00\ufe20\ufe30\ufe50\ufe70\ufeff\uff00\ufff0";

        static {
            UnicodeBlock[] unicodeBlockArray = new UnicodeBlock[78];
            unicodeBlockArray[0] = BASIC_LATIN;
            unicodeBlockArray[1] = LATIN_1_SUPPLEMENT;
            unicodeBlockArray[2] = LATIN_EXTENDED_A;
            unicodeBlockArray[3] = LATIN_EXTENDED_B;
            unicodeBlockArray[4] = IPA_EXTENSIONS;
            unicodeBlockArray[5] = SPACING_MODIFIER_LETTERS;
            unicodeBlockArray[6] = COMBINING_DIACRITICAL_MARKS;
            unicodeBlockArray[7] = GREEK;
            unicodeBlockArray[8] = CYRILLIC;
            unicodeBlockArray[10] = ARMENIAN;
            unicodeBlockArray[11] = HEBREW;
            unicodeBlockArray[12] = ARABIC;
            unicodeBlockArray[14] = DEVANAGARI;
            unicodeBlockArray[15] = BENGALI;
            unicodeBlockArray[16] = GURMUKHI;
            unicodeBlockArray[17] = GUJARATI;
            unicodeBlockArray[18] = ORIYA;
            unicodeBlockArray[19] = TAMIL;
            unicodeBlockArray[20] = TELUGU;
            unicodeBlockArray[21] = KANNADA;
            unicodeBlockArray[22] = MALAYALAM;
            unicodeBlockArray[24] = THAI;
            unicodeBlockArray[25] = LAO;
            unicodeBlockArray[26] = TIBETAN;
            unicodeBlockArray[28] = GEORGIAN;
            unicodeBlockArray[29] = HANGUL_JAMO;
            unicodeBlockArray[31] = LATIN_EXTENDED_ADDITIONAL;
            unicodeBlockArray[32] = GREEK_EXTENDED;
            unicodeBlockArray[33] = GENERAL_PUNCTUATION;
            unicodeBlockArray[34] = SUPERSCRIPTS_AND_SUBSCRIPTS;
            unicodeBlockArray[35] = CURRENCY_SYMBOLS;
            unicodeBlockArray[36] = COMBINING_MARKS_FOR_SYMBOLS;
            unicodeBlockArray[37] = LETTERLIKE_SYMBOLS;
            unicodeBlockArray[38] = NUMBER_FORMS;
            unicodeBlockArray[39] = ARROWS;
            unicodeBlockArray[40] = MATHEMATICAL_OPERATORS;
            unicodeBlockArray[41] = MISCELLANEOUS_TECHNICAL;
            unicodeBlockArray[42] = CONTROL_PICTURES;
            unicodeBlockArray[43] = OPTICAL_CHARACTER_RECOGNITION;
            unicodeBlockArray[44] = ENCLOSED_ALPHANUMERICS;
            unicodeBlockArray[45] = BOX_DRAWING;
            unicodeBlockArray[46] = BLOCK_ELEMENTS;
            unicodeBlockArray[47] = GEOMETRIC_SHAPES;
            unicodeBlockArray[48] = MISCELLANEOUS_SYMBOLS;
            unicodeBlockArray[49] = DINGBATS;
            unicodeBlockArray[51] = CJK_SYMBOLS_AND_PUNCTUATION;
            unicodeBlockArray[52] = HIRAGANA;
            unicodeBlockArray[53] = KATAKANA;
            unicodeBlockArray[54] = BOPOMOFO;
            unicodeBlockArray[55] = HANGUL_COMPATIBILITY_JAMO;
            unicodeBlockArray[56] = KANBUN;
            unicodeBlockArray[58] = ENCLOSED_CJK_LETTERS_AND_MONTHS;
            unicodeBlockArray[59] = CJK_COMPATIBILITY;
            unicodeBlockArray[61] = CJK_UNIFIED_IDEOGRAPHS;
            unicodeBlockArray[63] = HANGUL_SYLLABLES;
            unicodeBlockArray[65] = SURROGATES_AREA;
            unicodeBlockArray[66] = PRIVATE_USE_AREA;
            unicodeBlockArray[67] = CJK_COMPATIBILITY_IDEOGRAPHS;
            unicodeBlockArray[68] = ALPHABETIC_PRESENTATION_FORMS;
            unicodeBlockArray[69] = ARABIC_PRESENTATION_FORMS_A;
            unicodeBlockArray[71] = COMBINING_HALF_MARKS;
            unicodeBlockArray[72] = CJK_COMPATIBILITY_FORMS;
            unicodeBlockArray[73] = SMALL_FORM_VARIANTS;
            unicodeBlockArray[74] = ARABIC_PRESENTATION_FORMS_B;
            unicodeBlockArray[75] = SPECIALS;
            unicodeBlockArray[76] = HALFWIDTH_AND_FULLWIDTH_FORMS;
            unicodeBlockArray[77] = SPECIALS;
            blocks = unicodeBlockArray;
        }

        UnicodeBlock(String string) {
            super(string);
        }

        public static UnicodeBlock of(char c) {
            int n = BinarySearch.binarySearchRange(starts, c);
            return blocks[n];
        }
    }
}

