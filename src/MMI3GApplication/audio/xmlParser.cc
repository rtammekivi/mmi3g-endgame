/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 _ZN7XMLNodeC1EPNS_14XMLNodeDataTagEPcc=0x0907dec8 _ZN7XMLNodeC1ERKS_=0x0907d8b4 _ZN7XMLNodeD1Ev=0x0907e804 _ZN7XMLNodeC1Ev=0x0907d6c0 _ZN7XMLNodeaSERKS_=0x0907e7c8 _ZN7XMLNode12emptyXMLNodeE=0x09d7e3e8 _ZN7XMLNode13emptyXMLClearE=0x09a5ccf8 */
typedef char *XMLSTR;
typedef const char *XMLCSTR;
typedef struct XMLClear {
    XMLCSTR lpszValue;
    XMLCSTR lpszOpenTag;
    XMLCSTR lpszCloseTag;
} XMLClear;
typedef struct XMLAttribute {
    XMLCSTR lpszName;
    XMLCSTR lpszValue;
} XMLAttribute;
typedef enum XMLElementType { eNodeChild = 0, eNodeAttribute = 1, eNodeText = 2, eNodeClear = 3, eNodeNULL = 4 } XMLElementType;
typedef struct { XMLCSTR lpszOpen; int openTagLen; XMLCSTR lpszClose; } ALLXMLClearTag;
typedef enum XMLError
{
    eXMLErrorNone = 0,
    eXMLErrorMissingEndTag,
    eXMLErrorNoXMLTagFound,
    eXMLErrorEmpty,
    eXMLErrorMissingTagName,
    eXMLErrorMissingEndTagName,
    eXMLErrorUnmatchedEndTag,
    eXMLErrorUnmatchedEndClearTag,
    eXMLErrorUnexpectedToken,
    eXMLErrorNoElements,
    eXMLErrorFileNotFound,
    eXMLErrorFirstTagNotFound,
    eXMLErrorUnknownCharacterEntity,
    eXMLErrorCharConversionError,
    eXMLErrorCannotOpenWriteFile,
    eXMLErrorCannotWriteFile,

    eXMLErrorBase64DataSizeIsNotMultipleOf4,
    eXMLErrorBase64DecodeIllegalCharacter,
    eXMLErrorBase64DecodeTruncatedData,
    eXMLErrorBase64DecodeBufferTooSmall
} XMLError;
typedef struct XML {
    XMLCSTR lpXML;
    XMLCSTR lpszText;
    int nIndex, nIndexMissigEndTag;
    enum XMLError error;
    XMLCSTR lpEndTag;
    int cbEndTag;
    XMLCSTR lpNewElement;
    int cbNewElement;
    int nFirst;
} XML;

extern "C" {
int strcasecmp(const char *, const char *) __asm__("FUN_0804b21c");
char *strstr(const char *, const char *) __asm__("FUN_0804ae2c");
unsigned strlen(const char *) __asm__("FUN_0804cc08");
void free(void *) __asm__("FUN_0805e7a0");
void *memmove(void *, const void *, unsigned) __asm__("FUN_0804929c");
}
static inline int xstricmp(XMLCSTR c1, XMLCSTR c2) { return strcasecmp(c1, c2); }
static inline XMLSTR xstrstr(XMLCSTR c1, XMLCSTR c2) { return (XMLSTR)strstr(c1, c2); }
static inline int xstrlen(XMLCSTR c) { return (int)strlen(c); }
static inline void myFree(void *p) { if (p) free(p); }
#define MEMORYINCREASE 50
#define XML_isSPACECHAR(ch) (((ch == '\n') || (ch == ' ')) != 0 || (ch == '\t') || (ch == '\r'))

#define _X(c) c
typedef char XMLCHAR;

typedef struct { XMLCSTR s; int l; XMLCHAR c; } XMLCharacterEntity;
extern XMLCharacterEntity XMLEntities[] __asm__("d_09a5cd58");
extern "C" int strncasecmp(const char *, const char *, unsigned) __asm__("FUN_0804a25c");
extern "C" int strncmp(const char *, const char *, unsigned) __asm__("FUN_0804b0cc");
extern "C" void *malloc(unsigned) __asm__("FUN_0805e5e0");
extern "C" void *realloc(void *, unsigned) __asm__("FUN_0805e680");
static inline int xstrncmp(XMLCSTR c1, XMLCSTR c2, int l) { return strncmp(c1, c2, l); }
static inline int xstrnicmp(XMLCSTR c1, XMLCSTR c2, int l) { return strncasecmp(c1, c2, l); }
extern const unsigned char base64DecodeTable[] __asm__("s_0998e38c");
struct XMLParserBase64Tool {
    static unsigned char decode(XMLCSTR data, unsigned char *buf, int len, XMLError *xe) __asm__("FUN_0907f5ac");
};
void *myRealloc(void *p, int newsize, int memInc, int sizeofElem) __asm__("FUN_0907df3c");
XMLSTR stringDup(XMLCSTR lpszData, int cbData) __asm__("FUN_0907d8ec");
XMLSTR fromXMLString(XMLCSTR s, int lo, XML *pXML) __asm__("FUN_0907d948");
extern ALLXMLClearTag XMLClearTags[] __asm__("d_09a5cd10");
extern const char *XML_ByteTable __asm__("d_09a5cd08");
extern char dropWhiteSpace __asm__("d_09a5cd0c");
extern XMLCSTR docTypeEnd __asm__("d_09a5cda0");

typedef enum XMLTokenTypeTag
{
    eTokenText = 0,
    eTokenQuotedText,
    eTokenTagStart,
    eTokenTagEnd,
    eTokenCloseTag,
    eTokenEquals,
    eTokenDeclaration,
    eTokenShortHandClose,
    eTokenClear,
    eTokenError
} XMLTokenType;
typedef struct
{
    ALLXMLClearTag *pClr;
    XMLCSTR     pStr;
} NextToken;
typedef enum Attrib
{
    eAttribName = 0,
    eAttribEquals,
    eAttribValue
} Attrib;
typedef enum Status
{
    eInsideTag = 0,
    eOutsideTag
} Status;
typedef struct XMLResults {
    enum XMLError error;
    int nLine, nColumn;
} XMLResults;
class XMLNode {
public:
    typedef struct XMLNodeDataTag {
        XMLCSTR lpszName;
        int nChild, nText, nClear, nAttribute;
        char isDeclaration;
        struct XMLNodeDataTag *pParent;
        XMLNode *pChild;
        XMLCSTR *pText;
        XMLClear *pClear;
        XMLAttribute *pAttribute;
        int *pOrder;
        int ref_count;
    } XMLNodeData;
    XMLNodeData *d;

    XMLNode(struct XMLNodeDataTag *pParent, XMLSTR lpszName, char isDeclaration);
    XMLNode();
    XMLNode(const XMLNode &A);
    char isEmpty() const __asm__("FUN_0907e554");
    int nChildNode() const __asm__("FUN_0907e568");
    int nElement() const __asm__("FUN_0907e580");
    XMLCSTR getName() const __asm__("FUN_0907e5a4");
    ~XMLNode();
    XMLNode &operator=(const XMLNode &A);

    static XMLNode emptyXMLNode;
    static XMLClear emptyXMLClear;

    XMLNode getChildNode(XMLCSTR name, int *i) const __asm__("FUN_0907f344");
    XMLNode getChildNode(int i = 0) const __asm__("FUN_0907e81c");
    char isDeclaration() const __asm__("FUN_0907d8d0");
    static XMLNode parseString(XMLCSTR lpXMLString, XMLCSTR tag = 0, XMLResults *pResults = 0) __asm__("FUN_0907ee54");
    static XMLNode parseFile(XMLCSTR filename, XMLCSTR tag = 0, XMLResults *pResults = 0) __asm__("FUN_0907f0cc");
    char parseClearTag(void *px, void *pa) __asm__("FUN_0907e32c");
    char maybeAddTxT(void *pa, XMLCSTR tokenPStr) __asm__("FUN_0907e488");
    void *addToOrder(int memInc, int *_pos, int nc, void *p, int size, XMLElementType xtype) __asm__("FUN_0907e050");
    XMLNode addChild_priv(int, XMLSTR, char, int) __asm__("FUN_0907e864");
    XMLCSTR addText_priv(int, XMLSTR, int) __asm__("FUN_0907e220");
    XMLClear *addClear_priv(int, XMLSTR, XMLCSTR, XMLCSTR, int) __asm__("FUN_0907e290");
    static int removeOrderElement(XMLNodeData *d, XMLElementType t, int index) __asm__("FUN_0907dfbc");
    static int detachFromParent(XMLNodeData *d) __asm__("FUN_0907e5bc");
    int ParseXMLElement(void *pXML) __asm__("FUN_0907e924");
    XMLAttribute *addAttribute_priv(int, XMLSTR, XMLSTR) __asm__("FUN_0907e1a0");
    static void exactMemory(XMLNodeData *d) __asm__("FUN_0907e410");
    void deleteNodeContent_priv(char, char) __asm__("FUN_0907e630");
};

XMLNode XMLNode::addChild_priv(int memoryIncrease, XMLSTR lpszName, char isDeclaration, int pos)
{
    if (!lpszName) return emptyXMLNode;
    d->pChild = (XMLNode *)addToOrder(memoryIncrease, &pos, d->nChild, d->pChild, sizeof(XMLNode), eNodeChild);
    d->pChild[pos].d = 0;
    d->pChild[pos] = XMLNode(d, lpszName, isDeclaration);
    d->nChild++;
    return d->pChild[pos];
}

XMLClear *XMLNode::addClear_priv(int memoryIncrease, XMLSTR lpszValue, XMLCSTR lpszOpen, XMLCSTR lpszClose, int pos)
{
    if (!lpszValue) return &emptyXMLClear;
    if (!d) { myFree(lpszValue); return &emptyXMLClear; }
    d->pClear = (XMLClear *)addToOrder(memoryIncrease, &pos, d->nClear, d->pClear, sizeof(XMLClear), eNodeClear);
    XMLClear *pNewClear = d->pClear + pos;
    pNewClear->lpszValue = lpszValue;
    if (!lpszOpen) lpszOpen = XMLClearTags->lpszOpen;
    if (!lpszClose) lpszClose = XMLClearTags->lpszClose;
    pNewClear->lpszOpenTag = lpszOpen;
    pNewClear->lpszCloseTag = lpszClose;
    d->nClear++;
    return pNewClear;
}

char XMLNode::parseClearTag(void *px, void *_pClear)
{
    XML *pXML = (XML *)px;
    ALLXMLClearTag pClear = *((ALLXMLClearTag *)_pClear);
    int cbTemp = 0;
    XMLCSTR lpszTemp = 0;
    XMLCSTR lpXML = &pXML->lpXML[pXML->nIndex];

    if (pClear.lpszOpen == XMLClearTags[1].lpszOpen) {
        XMLCSTR pCh = lpXML;
        while (*pCh) {
            if (*pCh == '<') { pClear.lpszClose = docTypeEnd; lpszTemp = xstrstr(lpXML, docTypeEnd); break; }
            else if (*pCh == '>') { lpszTemp = pCh; break; }
            pCh += XML_ByteTable[(unsigned char)(*pCh)];
        }
    } else lpszTemp = xstrstr(lpXML, pClear.lpszClose);

    if (lpszTemp) {
        cbTemp = (int)(lpszTemp - lpXML);
        pXML->nIndex += cbTemp + (int)xstrlen(pClear.lpszClose);
        addClear_priv(MEMORYINCREASE, stringDup(lpXML, cbTemp), pClear.lpszOpen, pClear.lpszClose, -1);
        return 0;
    }
    pXML->error = eXMLErrorUnmatchedEndClearTag;
    return 1;
}

char XMLNode::maybeAddTxT(void *pa, XMLCSTR tokenPStr)
{
    XML *pXML = (XML *)pa;
    XMLCSTR lpszText = pXML->lpszText;
    if (!lpszText) return 0;
    if (dropWhiteSpace) while (XML_isSPACECHAR(*lpszText) && (lpszText != tokenPStr)) lpszText++;
    int cbText = (int)(tokenPStr - lpszText);
    if (!cbText) { pXML->lpszText = 0; return 0; }
    if (dropWhiteSpace) { cbText--; while ((cbText) && XML_isSPACECHAR(lpszText[cbText])) cbText--; cbText++; }
    if (!cbText) { pXML->lpszText = 0; return 0; }
    XMLSTR lpt = fromXMLString(lpszText, cbText, pXML);
    if (!lpt) return 1;
    addText_priv(MEMORYINCREASE, lpt, -1);
    pXML->lpszText = 0;
    return 0;
}

int XMLNode::detachFromParent(XMLNodeData *d)
{
    XMLNode *pa = d->pParent->pChild;
    int i = 0;
    while (((void *)(pa[i].d)) != ((void *)d)) i++;
    d->pParent->nChild--;
    if (d->pParent->nChild) memmove(pa + i, pa + i + 1, (d->pParent->nChild - i) * sizeof(XMLNode));
    else { free(pa); d->pParent->pChild = 0; }
    return removeOrderElement(d->pParent, eNodeChild, i);
}

XMLNode XMLNode::getChildNode(XMLCSTR name, int *j) const
{
    if (!d) return emptyXMLNode;
    int i = 0, n = d->nChild;
    if (j) i = *j;
    XMLNode *pc = d->pChild + i;
    for (; i < n; i++) {
        if (xstricmp(pc->d->lpszName, name) == 0) {
            if (j) *j = i + 1;
            return *pc;
        }
        pc++;
    }
    return emptyXMLNode;
}

XMLSTR fromXMLString(XMLCSTR s, int lo, XML *pXML)
{
    if (!s) return 0;

    int ll=0,j;
    XMLSTR d;
    XMLCSTR ss=s;
    XMLCharacterEntity *entity;
    while ((lo>0)&&(*s))
    {
        if (*s==_X('&'))
        {
            if ((lo>2)&&(s[1]==_X('#')))
            {
                s+=2; lo-=2;
                if (((*s==_X('X'))||(*s==_X('x'))) != 0) { s++; lo--; }
                while ((((*s)&&(*s!=_X(';'))) != 0)&&((lo--)>0)) s++;
                if (*s!=_X(';'))
                {
                    pXML->error=eXMLErrorUnknownCharacterEntity;
                    return 0;
                }
                s++; lo--;
            } else
            {
                entity=XMLEntities;
                do
                {
                    if ((lo>=entity->l)&&(xstrnicmp(s,entity->s,entity->l)==0)) { s+=entity->l; lo-=entity->l; break; }
                    entity++;
                } while(entity->s);
                if (!entity->s)
                {
                    pXML->error=eXMLErrorUnknownCharacterEntity;
                    return 0;
                }
            }
        } else
        {
            j=XML_ByteTable[(unsigned char)*s]; s+=j; lo-=j; ll+=j-1;
        }
        ll++;
    }

    d=(XMLSTR)malloc((ll+1)*sizeof(XMLCHAR));
    s=d;
    while (ll-->0)
    {
        if (*ss==_X('&'))
        {
            if (ss[1]==_X('#'))
            {
                ss+=2; j=0;
                if (((*ss==_X('X'))||(*ss==_X('x'))) != 0)
                {
                    ss++;
                    while (*ss!=_X(';'))
                    {
                        if ((*ss>=_X('0'))&&(*ss<=_X('9'))) j=(j<<4)+*ss-_X('0');
                        else if ((*ss>=_X('A'))&&(*ss<=_X('F'))) j=(j<<4)+*ss-_X('A')+10;
                        else if ((*ss>=_X('a'))&&(*ss<=_X('f'))) j=(j<<4)+*ss-_X('a')+10;
                        else { free((void*)s); pXML->error=eXMLErrorUnknownCharacterEntity;return 0;}
                        ss++;
                    }
                } else
                {
                    while (*ss!=_X(';'))
                    {
                        if ((*ss>=_X('0'))&&(*ss<=_X('9'))) j=(j*10)+*ss-_X('0');
                        else { free((void*)s); pXML->error=eXMLErrorUnknownCharacterEntity;return 0;}
                        ss++;
                    }
                }
                (*d++)=(XMLCHAR)j; ss++;
            } else
            {
                entity=XMLEntities;
                do
                {
                    if (xstrnicmp(ss,entity->s,entity->l)==0) { *(d++)=entity->c; ss+=entity->l; break; }
                    entity++;
                } while(entity->s);
            }
        } else
        {
            switch(XML_ByteTable[(unsigned char)*ss])
            {
            case 4: *(d++)=*(ss++); ll--;
            case 3: *(d++)=*(ss++); ll--;
            case 2: *(d++)=*(ss++); ll--;
            case 1: *(d++)=*(ss++);
            }
        }
    }
    *d=0;
    return (XMLSTR)s;
}

void XMLNode::deleteNodeContent_priv(char isInDestuctor, char force)
{
    if (!d) return;
    if (isInDestuctor) (d->ref_count)--;
    if (((d->ref_count==0)||force) != 0)
    {
        int i;
        if (d->pParent) detachFromParent(d);
        for(i=0; i<d->nChild; i++) { d->pChild[i].d->pParent=0; d->pChild[i].deleteNodeContent_priv(1,force); }
        myFree(d->pChild);
        for(i=0; i<d->nText; i++) free((void*)d->pText[i]);
        myFree(d->pText);
        for(i=0; i<d->nClear; i++) free((void*)d->pClear[i].lpszValue);
        myFree(d->pClear);
        for(i=0; i<d->nAttribute; i++)
        {
            free((void*)d->pAttribute[i].lpszName);
            if (d->pAttribute[i].lpszValue) free((void*)d->pAttribute[i].lpszValue);
        }
        myFree(d->pAttribute);
        myFree(d->pOrder);
        myFree((void*)d->lpszName);
        d->nChild=0;    d->nText=0;    d->nClear=0;    d->nAttribute=0;
        d->pChild=0; d->pText=0; d->pClear=0; d->pAttribute=0;
        d->pOrder=0; d->lpszName=0; d->pParent=0;
    }
    if (d->ref_count==0)
    {
        free(d);
        d=0;
    }
}

void *XMLNode::addToOrder(int memoryIncrease,int *_pos, int nc, void *p, int size, XMLElementType xtype)
{
    p=myRealloc(p,(nc+1),memoryIncrease,size);
    int n=d->nChild+d->nText+d->nClear;
    d->pOrder=(int*)myRealloc(d->pOrder,n+1,memoryIncrease*3,sizeof(int));
    int pos=*_pos,*o=d->pOrder;

    if (((pos<0)||(pos>=n)) != 0) { *_pos=nc; o[n]=(int)((nc<<2)+xtype); return p; }

    int i=pos;
    memmove(o+i+1, o+i, (n-i)*sizeof(int));

    while ((pos<n)&&((o[pos]&3)!=(int)xtype)) pos++;
    if (pos==n) { *_pos=nc; o[n]=(int)((nc<<2)+xtype); return p; }

    o[i]=o[pos];
    for (i=pos+1;i<=n;i++) if ((o[i]&3)==(int)xtype) o[i]+=4;

    *_pos=pos=o[pos]>>2;
    memmove(((char*)p)+(pos+1)*size,((char*)p)+pos*size,(nc-pos)*size);

    return p;
}

unsigned char XMLParserBase64Tool::decode(XMLCSTR data, unsigned char *buf, int len, XMLError *xe)
{
    if (xe) *xe=eXMLErrorNone;
    int i=0,p=0;
    unsigned char d,c;
    for(;;)
    {

#define BASE64DECODE_READ_NEXT_CHAR(c)                                           \
        do { c=base64DecodeTable[(unsigned char)data[i++]]; }while (c==97);   \
        if(c==98){ if(xe)*xe=eXMLErrorBase64DecodeIllegalCharacter; return 0; }

        BASE64DECODE_READ_NEXT_CHAR(c)
        if (c==99) { return 2; }
        if (c==96)
        {
            if (p==(int)len) return 2;
            if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;
            return 1;
        }

        BASE64DECODE_READ_NEXT_CHAR(d)
        if (((d==99)||(d==96)) != 0) { if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;  return 1; }
        if (p==(int)len) {      if (xe) *xe=eXMLErrorBase64DecodeBufferTooSmall; return 0; }
        buf[p++]=(unsigned char)((c<<2)|((d>>4)&0x3));

        BASE64DECODE_READ_NEXT_CHAR(c)
        if (c==99) { if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;  return 1; }
        if (p==(int)len)
        {
            if (c==96) return 2;
            if (xe) *xe=eXMLErrorBase64DecodeBufferTooSmall;
            return 0;
        }
        if (c==96) { if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;  return 1; }
        buf[p++]=(unsigned char)(((d<<4)&0xf0)|((c>>2)&0xf));

        BASE64DECODE_READ_NEXT_CHAR(d)
        if (d==99 ) { if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;  return 1; }
        if (p==(int)len)
        {
            if (d==96) return 2;
            if (xe) *xe=eXMLErrorBase64DecodeBufferTooSmall;
            return 0;
        }
        if (d==96) { if (xe) *xe=eXMLErrorBase64DecodeTruncatedData;  return 1; }
        buf[p++]=(unsigned char)(((c<<6)&0xc0)|d);
    }
}

extern "C" void __assert(const char *, const char *, unsigned, const char *) __asm__("FUN_0804cd20");
extern const char xmlParserFile[] __asm__("s_0998e26c");
extern const char assertLpXML[] __asm__("s_0998e2cc");
extern const char assertPXML[] __asm__("s_0998e2c4");
#define NULL 0
#define FALSE 0
#define TRUE 1
char myTagCompare(XMLCSTR cclose, XMLCSTR copen) __asm__("FUN_0907dbd0");
NextToken GetNextToken(XML *pXML, int *pcbToken, enum XMLTokenTypeTag *pType) __asm__("FUN_0907dc58");

int XMLNode::ParseXMLElement(void *pa)
{
    XML *pXML=(XML *)pa;
    int cbToken;
    enum XMLTokenTypeTag xtype;
    NextToken token;
    XMLCSTR lpszTemp=0;
    int cbTemp=0;
    char nDeclaration;
    XMLNode pNew;
    enum Status status;
    enum Attrib attrib = eAttribName;

    ((pXML) ? (void)0 : __assert(assertPXML, xmlParserFile, 1179, 0));
    if (pXML->nFirst)
    {
        pXML->nFirst = FALSE;
        status = eOutsideTag;
    } else
    {
        status = eInsideTag;
    }
    for(;;)
    {
        token = GetNextToken(pXML, &cbToken, &xtype);

        if (xtype != eTokenError)
        {
            switch(status)
            {
            case eOutsideTag:
                switch(xtype)
                {
                case eTokenText:
                case eTokenCloseTag:
                case eTokenShortHandClose:
                case eTokenQuotedText:
                case eTokenEquals:
                    break;
                case eTokenTagStart:
                case eTokenDeclaration:
                    nDeclaration = (xtype == eTokenDeclaration);
                    if (maybeAddTxT(pXML,token.pStr)) return FALSE;
                    token = GetNextToken(pXML, &cbToken, &xtype);
                    if (xtype != eTokenText)
                    {
                        pXML->error = eXMLErrorMissingTagName;
                        return FALSE;
                    }

#ifdef APPROXIMATE_PARSING
                    if (d->lpszName &&
                        myTagCompare(d->lpszName, token.pStr) == 0)
                    {
                        pXML->lpNewElement = token.pStr;
                        pXML->cbNewElement = cbToken;
                        return TRUE;
                    } else
#endif
                    {
                        pNew = addChild_priv(MEMORYINCREASE,stringDup(token.pStr,cbToken), nDeclaration,-1);

                        while (!pNew.isEmpty())
                        {

                            if (!pNew.ParseXMLElement(pXML)) return FALSE;
                            else
                            {
                                if (pXML->cbEndTag)
                                {
                                    if (!d->lpszName)
                                    {
                                        pXML->error=eXMLErrorUnmatchedEndTag;
                                        return FALSE;
                                    }

                                    if (myTagCompare(d->lpszName, pXML->lpEndTag)==0)
                                    {
                                        pXML->cbEndTag = 0;
                                    }

                                    return TRUE;
                                } else
                                    if (pXML->cbNewElement)
                                    {

                                        if (myTagCompare(d->lpszName, pXML->lpNewElement)==0)
                                        {
                                            return TRUE;
                                        }
                                        pNew = addChild_priv(MEMORYINCREASE,stringDup(pXML->lpNewElement,pXML->cbNewElement),0,-1);
                                        pXML->cbNewElement = 0;
                                    }
                                    else
                                    {
                                        pNew = emptyXMLNode;

                                    }
                            }
                        }
                    }
                    break;
                case eTokenTagEnd:
                    if (maybeAddTxT(pXML,token.pStr)) return FALSE;
                    token = GetNextToken(pXML, &cbTemp, &xtype);
                    if (xtype != eTokenText)
                    {
                        pXML->error = eXMLErrorMissingEndTagName;
                        return FALSE;
                    }
                    lpszTemp = token.pStr;
                    token = GetNextToken(pXML, &cbToken, &xtype);
                    if (xtype != eTokenCloseTag)
                    {
                        pXML->error = eXMLErrorMissingEndTagName;
                        return FALSE;
                    }
                    pXML->lpszText=pXML->lpXML+pXML->nIndex;
                    if (myTagCompare(d->lpszName, lpszTemp) != 0)
#ifdef STRICT_PARSING
                    {
                        pXML->error=eXMLErrorUnmatchedEndTag;
                        pXML->nIndexMissigEndTag=pXML->nIndex;
                        return FALSE;
                    }
#else
                    {
                        pXML->error=eXMLErrorMissingEndTag;
                        pXML->nIndexMissigEndTag=pXML->nIndex;
                        pXML->lpEndTag = lpszTemp;
                        pXML->cbEndTag = cbTemp;
                    }
#endif
                    exactMemory(d);
                    return TRUE;
                case eTokenClear:
                    if (maybeAddTxT(pXML,token.pStr)) return FALSE;
                    if (parseClearTag(pXML, token.pClr)) return FALSE;
                    pXML->lpszText=pXML->lpXML+pXML->nIndex;
                    break;

                default:
                    break;
                }
                break;
            case eInsideTag:
                switch(attrib)
                {
                case eAttribName:
                    switch(xtype)
                    {
                    case eTokenText:
                        lpszTemp = token.pStr;
                        cbTemp = cbToken;
                        attrib = eAttribEquals;
                        break;
                    case eTokenCloseTag:
                        status = eOutsideTag;
                        pXML->lpszText=pXML->lpXML+pXML->nIndex;
                        break;
                    case eTokenShortHandClose:
                        exactMemory(d);
                        pXML->lpszText=pXML->lpXML+pXML->nIndex;
                        return TRUE;
                    case eTokenQuotedText:
                    case eTokenTagStart:
                    case eTokenTagEnd:
                    case eTokenEquals:
                    case eTokenDeclaration:
                    case eTokenClear:
                        pXML->error = eXMLErrorUnexpectedToken;
                        return FALSE;
                    default: break;
                    }
                    break;
                case eAttribEquals:
                    switch(xtype)
                    {
                    case eTokenText:
                        addAttribute_priv(MEMORYINCREASE,stringDup(lpszTemp,cbTemp), 0);
                        lpszTemp = token.pStr;
                        cbTemp = cbToken;
                        break;
                    case eTokenShortHandClose:
                    case eTokenCloseTag:
                        pXML->lpszText=pXML->lpXML+pXML->nIndex;

                        if (d->isDeclaration &&
                            (lpszTemp[cbTemp-1]) == _X('?'))
                        {
                            cbTemp--;
                        }

                        if (cbTemp)
                        {
                            addAttribute_priv(MEMORYINCREASE,stringDup(lpszTemp,cbTemp), 0);
                        }
                        if (xtype == eTokenShortHandClose)
                        {
                            exactMemory(d);
                            return TRUE;
                        }
                        status = eOutsideTag;
                        break;
                    case eTokenEquals:
                        attrib = eAttribValue;
                        break;
                    case eTokenQuotedText:
                    case eTokenTagStart:
                    case eTokenTagEnd:
                    case eTokenDeclaration:
                    case eTokenClear:
                        pXML->error = eXMLErrorUnexpectedToken;
                        return FALSE;
                    default: break;
                    }
                    break;
                case eAttribValue:
                    switch(xtype)
                    {
                    case eTokenText:
                    case eTokenQuotedText:
                        if (d->isDeclaration &&
                            (token.pStr[cbToken-1]) == _X('?'))
                        {
                            cbToken--;
                        }

                        if (cbTemp)
                        {
                            if (xtype==eTokenQuotedText) { token.pStr++; cbToken-=2; }
                            XMLSTR attrVal=(XMLSTR)token.pStr;
                            if (attrVal)
                            {
                                attrVal=fromXMLString(attrVal,cbToken,pXML);
                                if (!attrVal) return FALSE;
                            }
                            addAttribute_priv(MEMORYINCREASE,stringDup(lpszTemp,cbTemp),attrVal);
                        }
                        attrib = eAttribName;
                        break;
                    case eTokenTagStart:
                    case eTokenTagEnd:
                    case eTokenCloseTag:
                    case eTokenShortHandClose:
                    case eTokenEquals:
                    case eTokenDeclaration:
                    case eTokenClear:
                        pXML->error = eXMLErrorUnexpectedToken;
                        return FALSE;
                        break;
                    default: break;
                    }
                }
            }
        }
        else
        {
            if ((!d->isDeclaration)&&(d->pParent))
            {
#ifdef STRICT_PARSING
                pXML->error=eXMLErrorUnmatchedEndTag;
#else
                pXML->error=eXMLErrorMissingEndTag;
#endif
                pXML->nIndexMissigEndTag=pXML->nIndex;
            }
            maybeAddTxT(pXML,pXML->lpXML+pXML->nIndex);
            return FALSE;
        }
    }
}

typedef struct _FILE FILE;
extern "C" {
FILE *fopen(const char *, const char *) __asm__("FUN_0804b778");
int fseek(FILE *, long, int) __asm__("FUN_0804ab8c");
long ftell(FILE *) __asm__("FUN_0804b8ac");
unsigned fread(void *, unsigned, unsigned, FILE *) __asm__("FUN_0804b5d4");
int fclose(FILE *) __asm__("FUN_0804b98c");
}
#define SEEK_SET 0
#define SEEK_END 2
static inline FILE *xfopen(XMLCSTR filename, XMLCSTR mode) { return fopen(filename, mode); }
char myIsTextWideChar(const void *b, int len) __asm__("FUN_0907d7d0");
char *myWideCharToMultiByte(const wchar_t *s) __asm__("FUN_0907d858");
extern char guessWideCharChars __asm__("d_09a5cd04");
extern const char modeRb[] __asm__("s_0998e2d4");

XMLNode XMLNode::parseFile(XMLCSTR filename, XMLCSTR tag, XMLResults *pResults)
{
    if (pResults) { pResults->nLine=0; pResults->nColumn=0; }
    FILE *f=xfopen(filename,modeRb);
    if (f==NULL) { if (pResults) pResults->error=eXMLErrorFileNotFound; return emptyXMLNode; }
    fseek(f,0,SEEK_END);
    int l=ftell(f),headerSz=0;
    if (!l) { if (pResults) pResults->error=eXMLErrorEmpty; fclose(f); return emptyXMLNode; }
    fseek(f,0,SEEK_SET);
    unsigned char *buf=(unsigned char*)malloc(l+4);
    fread(buf,l,1,f);
    fclose(f);
    buf[l]=0;buf[l+1]=0;buf[l+2]=0;buf[l+3]=0;
    if (guessWideCharChars)
    {
        if (myIsTextWideChar(buf,l))
        {
            l/=sizeof(wchar_t);
            if ((buf[0]==0xef)&&(buf[1]==0xff)) headerSz=2;
            if ((buf[0]==0xff)&&(buf[1]==0xfe)) headerSz=2;
            char *b2=myWideCharToMultiByte((const wchar_t*)(buf+headerSz));
            free(buf); buf=(unsigned char*)b2; headerSz=0;
        } else
        {
            if ((buf[0]==0xef)&&(buf[1]==0xbb)&&(buf[2]==0xbf)) headerSz=3;
        }
    }

    if (!buf) { if (pResults) pResults->error=eXMLErrorCharConversionError; return emptyXMLNode; }
    XMLNode x=parseString((XMLSTR)(buf+headerSz),tag,pResults);
    free(buf);
    return x;
}

static inline int isSpaceChar(XMLCHAR ch) { return (ch == '\n') || (ch == ' ') || (ch == '\t') || (ch == '\r'); }
static inline int isTagChar(XMLCHAR ch) { return (ch == '<') || (ch == '>') || (ch == '='); }

static inline XMLCHAR getNextChar(XML *pXML)
{
    XMLCHAR ch = pXML->lpXML[pXML->nIndex];
    pXML->nIndex+=XML_ByteTable[(unsigned char)ch];
    return ch;
}

NextToken GetNextToken(XML *pXML, int *pcbToken, enum XMLTokenTypeTag *pType)
{
    NextToken result;
    XMLCHAR ch;
    XMLCHAR chTemp;
    int indexStart,nFoundMatch,nIsText=FALSE;
    result.pClr=NULL;

    do { indexStart=pXML->nIndex; ch=getNextChar(pXML); } while (isSpaceChar(ch));

    if (ch)
    {
        result.pStr = &pXML->lpXML[indexStart];

        ALLXMLClearTag *ctag=XMLClearTags;
        do
        {
            if (xstrncmp(ctag->lpszOpen, result.pStr, ctag->openTagLen)==0)
            {
                result.pClr=ctag;
                pXML->nIndex+=ctag->openTagLen-1;
                *pType=eTokenClear;
                return result;
            }
            ctag++;
        } while(ctag->lpszOpen);

        switch(ch)
        {
        case _X('\''):
        case _X('\"'):
            *pType = eTokenQuotedText;
            chTemp = ch;
            nFoundMatch = FALSE;
            while((ch = getNextChar(pXML)))
            {
                if (ch==chTemp) { nFoundMatch = TRUE; break; }
                if (ch==_X('<')) break;
            }
            if (nFoundMatch == FALSE)
            {
                pXML->nIndex=indexStart+1;
                nIsText=TRUE;
                break;
            }
            break;
        case _X('='):
            *pType = eTokenEquals;
            break;
        case _X('>'):
            *pType = eTokenCloseTag;
            break;
        case _X('<'):
            chTemp = pXML->lpXML[pXML->nIndex];
            if (chTemp == _X('/'))
            {
                getNextChar(pXML);
                *pType = eTokenTagEnd;
            }
            else if (chTemp == _X('?'))
            {
                getNextChar(pXML);
                *pType = eTokenDeclaration;
            }
            else { *pType = eTokenTagStart; }
            break;
        case _X('/'):
            chTemp = pXML->lpXML[pXML->nIndex];
            if (chTemp == _X('>'))
            {
                getNextChar(pXML);
                *pType = eTokenShortHandClose;
                break;
            }
        default:
            nIsText = TRUE;
        }

        if (nIsText)
        {
            *pType = eTokenText;
            while((ch = getNextChar(pXML)))
            {
                if (isSpaceChar(ch))
                {
                    indexStart++; break;
                } else if (ch==_X('/'))
                {
                    ch=pXML->lpXML[pXML->nIndex];
                    if (ch==_X('>')) { pXML->nIndex--; break; }
                } else if (isTagChar(ch))
                {
                    pXML->nIndex--; break;
                }
            }
        }
        *pcbToken=pXML->nIndex-indexStart;
    } else
    {
        *pcbToken=0;
        *pType=eTokenError;
        result.pStr=NULL;
    }
    return result;
}

int XMLNode::nChildNode() const { if (!d) return 0; return d->nChild; }
int XMLNode::nElement() const { if (!d) return 0; return d->nAttribute+d->nChild+d->nText+d->nClear; }
XMLCSTR XMLNode::getName() const { if (!d) return NULL; return d->lpszName; }
char XMLNode::isDeclaration() const { if (!d) return 0; return d->isDeclaration; }

static inline void CountLinesAndColumns(XMLCSTR lpXML, int nUpto, XMLResults *pResults)
{
    XMLCHAR ch;
    ((lpXML) ? (void)0 : __assert(assertLpXML, xmlParserFile, 1579, 0));

    struct XML xml={ lpXML,lpXML, 0, 0, eXMLErrorNone, NULL, 0, NULL, 0, TRUE };

    pResults->nLine = 1;
    pResults->nColumn = 1;
    while (xml.nIndex<nUpto)
    {
        ch = getNextChar(&xml);
        if (ch != _X('\n')) pResults->nColumn++;
        else
        {
            pResults->nLine++;
            pResults->nColumn=1;
        }
    }
}

XMLNode XMLNode::parseString(XMLCSTR lpszXML, XMLCSTR tag, XMLResults *pResults)
{
    if (!lpszXML)
    {
        if (pResults)
        {
            pResults->error=eXMLErrorNoElements;
            pResults->nLine=0;
            pResults->nColumn=0;
        }
        return emptyXMLNode;
    }

    XMLNode xnode(NULL,NULL,FALSE);
    struct XML xml={ lpszXML, lpszXML, 0, 0, eXMLErrorNone, NULL, 0, NULL, 0, TRUE };

    xnode.ParseXMLElement(&xml);
    enum XMLError error = xml.error;
    if (!xnode.nChildNode()) error=eXMLErrorNoXMLTagFound;
    if ((xnode.nChildNode()==1)&&(xnode.nElement()==1)) xnode=xnode.getChildNode();

    if ((error==eXMLErrorNone)||(error==eXMLErrorMissingEndTag)||(error==eXMLErrorNoXMLTagFound))
    {
        XMLCSTR name=xnode.getName();
        if (tag&&xstrlen(tag)&&((!name)||(xstricmp(xnode.getName(),tag))))
        {
            XMLNode nodeTmp;
            int i=0;
            while (i<xnode.nChildNode())
            {
                nodeTmp=xnode.getChildNode(i);
                if (xstricmp(nodeTmp.getName(),tag)==0) break;
                if (nodeTmp.isDeclaration()) { xnode=nodeTmp; i=0; } else i++;
            }
            if (i>=xnode.nChildNode())
            {
                if (pResults)
                {
                    pResults->error=eXMLErrorFirstTagNotFound;
                    pResults->nLine=0;
                    pResults->nColumn=0;
                }
                return emptyXMLNode;
            }
            xnode=nodeTmp;
        }
    } else
    {
        xnode=emptyXMLNode;
    }

    if (pResults)
    {
        pResults->error = error;
        if (error!=eXMLErrorNone)
        {
            if (error==eXMLErrorMissingEndTag) xml.nIndex=xml.nIndexMissigEndTag;
            CountLinesAndColumns(xml.lpXML, xml.nIndex, pResults);
        }
    }
    return xnode;
}
