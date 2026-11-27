#include "gcf.h"

const char *gcfErrorText[] = {
    "GCF parser finished sucessfully",
    "One or more parameters to the parser function are invalid",
    "An internal parser error occurred",
    "GCF message is not complete or syntax error occurred",
    "GCF parser reached end of message without retrieving any data",
    "GCF parser could not allocate further memory - parser stopped",
    "GCF parser handle is invalid or doesn't exist ",
    "Call of ParseParameter without parsing of the GCF Header",
    NULL
};

static GCFFV *parseList(GCFMessage *msg);
static GCFTypeDef *parseTypeDef(GCFMessage *msg);

static int freeMsg(GCFMessage **msg)
{
    int ret = GCF_OK;

    if (msg == NULL) {
        ret = GCF_ERR_INTERNAL;
    } else if (*msg == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        internStarRec_PAL_free((*msg)->context);
        (*msg)->context = NULL;
        ret = GCFStruct_FreeGCFStruct(&(*msg)->gcf);
        if (ret == GCF_OK)
            *msg = NULL;
    }
    return ret;
}

static char *getString(GCFMessage *msg)
{
    char *str = NULL;
    char *dst;
    unsigned char *src;
    int len;
    int escape;
    char hex[3];
    unsigned int value;

    if (msg != NULL) {
        escape = 0;
        len = msg->context->lexer.tokenLength;
        src = msg->context->lexer.token;
        str = internStarRec_PAL_calloc(len + 1, 1);
        if (str == NULL) {
            if (msg->context->error == GCF_OK)
                msg->context->error = GCF_ERR_MEMORY;
        } else {
            dst = str;
            if (msg->context->lexer.type == GCF_TOKEN_STRING) {
            for (; len != 0; len--) {
                if (escape) {
                    escape = 0;
                    switch (*src) {
                    case '\'':
                        *dst = '\'';
                        break;
                    case 'a':
                        *dst = '\a';
                        break;
                    case 'b':
                        *dst = '\b';
                        break;
                    case 'f':
                        *dst = '\f';
                        break;
                    case 'n':
                        *dst = '\n';
                        break;
                    case 'r':
                        *dst = '\r';
                        break;
                    case 't':
                        *dst = '\t';
                        break;
                    case 'v':
                        *dst = '\v';
                        break;
                    case 'x':
                        value = '_';
                        src++;
                        StarRec_PAL_strncpy(hex, (char *)src, 2);
                        src++;
                        hex[2] = '\0';
                        StarRec_PAL_sscanf(hex, "%x", &value);
                        *dst = value;
                        len -= 2;
                        break;
                    default:
                        *dst = *src;
                    }
                    dst++;
                } else if (*src == '\\') {
                    escape = 1;
                } else {
                    *dst = *src;
                    dst++;
                }
                src++;
            }
            } else {
                StarRec_PAL_strncpy(str, (char *)src, len);
            }
        }
    }
    return str;
}

static int getValue(GCFMessage *msg, GCFValue *value)
{
    int type = GCF_NONE;
    unsigned int token;

    if (msg != NULL) {
        if (value != NULL) {
            token = GCFLexer_NextToken(&msg->context->lexer);
            if (token <= GCF_TOKEN_OK) {
                switch (token) {
                case GCF_TOKEN_IDENTIFIER:
                    type = GCF_IDENTIFIER;
                    value->text = getString(msg);
                    break;
                case GCF_TOKEN_STRING:
                    type = GCF_STRING;
                    value->text = getString(msg);
                    break;
                case GCF_TOKEN_HASH:
                    type = GCF_HASHINT;
                    if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_NUMBER)
                        msg->context->error = GCF_ERR_SYNTAX;
                    value->number = msg->context->lexer.number;
                    break;
                case GCF_TOKEN_NUMBER:
                    type = GCF_INT;
                    value->number = msg->context->lexer.number;
                    break;
                case GCF_TOKEN_LBRACE:
                    type = GCF_LIST;
                    if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK)
                        msg->context->error = GCF_ERR_INTERNAL;
                    else
                        value->list = parseList(msg);
                    break;
                default:
                    msg->context->error = GCF_ERR_SYNTAX;
                }
            }
        }
    }
    return type;
}

static GCFFV *parseFV(GCFMessage *msg)
{
    GCFFV *fv = NULL;
    GCFValue first;
    int type;
    unsigned int token;

    first.text = NULL;
    if (msg != NULL) {
        fv = internStarRec_PAL_calloc(1, sizeof(GCFFV));
        if (fv == NULL) {
            msg->context->error = GCF_ERR_MEMORY;
        } else {
            type = getValue(msg, &first);
            if (msg->context->error == GCF_OK) {
                if (type != GCF_IDENTIFIER) {
                    if (msg->context->depth == 0) {
                        msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        fv->value = first;
                        fv->valueType = type;
                    }
                } else {
                    token = GCFLexer_NextToken(&msg->context->lexer);
                    if (token > GCF_TOKEN_OK) {
                        msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        switch (token) {
                        case GCF_TOKEN_EQUALS:
                            fv->name = first.text;
                            fv->valueType = getValue(msg, &fv->value);
                            break;
                        case GCF_TOKEN_LPAREN:
                            fv->name = first.text;
                            fv->attribType = getValue(msg, &fv->attrib);
                            if (msg->context->error == GCF_OK) {
                                if (GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_RPAREN
                                    && GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_EQUALS)
                                    fv->valueType = getValue(msg, &fv->value);
                                else
                                    msg->context->error = GCF_ERR_SYNTAX;
                            }
                            break;
                        case GCF_TOKEN_COLON:
                            if (msg->context->depth == 0) {
                                msg->context->error = GCF_ERR_SYNTAX;
                            } else {
                                fv->name = first.text;
                                fv->typeDef = parseTypeDef(msg);
                                if (msg->context->error == GCF_OK) {
                                    token = GCFLexer_NextToken(&msg->context->lexer);
                                    if (token > GCF_TOKEN_OK) {
                                        msg->context->error = GCF_ERR_SYNTAX;
                                    } else if (token == GCF_TOKEN_EQUALS) {
                                        fv->valueType = getValue(msg, &fv->value);
                                        if (msg->context->error == GCF_OK && fv->typeDef != NULL
                                            && fv->typeDef->type != fv->valueType
                                            && (fv->typeDef->type != GCF_SEQUENCE || fv->valueType != GCF_LIST))
                                            msg->context->error = GCF_ERR_SYNTAX;
                                    } else if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK) {
                                        msg->context->error = GCF_ERR_INTERNAL;
                                    }
                                }
                            }
                            break;
                        default:
                            if (msg->context->depth == 0) {
                                msg->context->error = GCF_ERR_SYNTAX;
                            } else {
                                fv->valueType = GCF_IDENTIFIER;
                                fv->value = first;
                                if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK)
                                    msg->context->error = GCF_ERR_INTERNAL;
                            }
                        }
                    }
                }
            }
            if (msg->context->error != GCF_OK) {
                if (fv->name != first.text) {
                    switch (type) {
                    case GCF_NONE:
                        type = GCF_NONE;
                        break;
                    case GCF_IDENTIFIER:
                    case GCF_STRING:
                        if (first.text != NULL) {
                            internStarRec_PAL_free(first.text);
                            first.text = NULL;
                        }
                        break;
                    case GCF_LIST:
                    case GCF_SEQUENCE:
                        if (first.list != NULL)
                            GCFStruct_FreeFV(first.list);
                        break;
                    }
                }
                if (fv != NULL && GCFStruct_FreeFV(fv) == GCF_OK)
                    fv = NULL;
            }
        }
    }
    return fv;
}

static GCFFV *parseList(GCFMessage *msg)
{
    int close = GCF_TOKEN_IDENTIFIER;
    GCFFV *list = NULL;
    GCFFV **tail;
    GCFFV *fv;
    unsigned int token;

    if (msg != NULL) {
        token = GCFLexer_NextToken(&msg->context->lexer);
        if (token > GCF_TOKEN_OK || (token != GCF_TOKEN_LBRACE && token != GCF_TOKEN_LBRACKET)) {
            if (msg->context->error == GCF_OK)
                msg->context->error = GCF_ERR_SYNTAX;
        } else {
            switch (token) {
            case GCF_TOKEN_LBRACE:
                close = GCF_TOKEN_RBRACE;
                msg->context->depth++;
                break;
            case GCF_TOKEN_LBRACKET:
                close = GCF_TOKEN_RBRACKET;
                break;
            default:
                msg->context->error = GCF_ERR_SYNTAX;
            }
            if (msg->context->error == GCF_OK) {
                token = GCFLexer_NextToken(&msg->context->lexer);
                if (token > GCF_TOKEN_OK) {
                    if (msg->context->error == GCF_OK)
                        msg->context->error = GCF_ERR_SYNTAX;
                } else if (token != close) {
                    if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK) {
                        msg->context->error = GCF_ERR_INTERNAL;
                    } else {
                        tail = &list;
                        fv = parseFV(msg);
                        *tail = fv;
                        if (msg->context->error == GCF_OK) {
                            tail = &fv->next;
                            token = GCFLexer_NextToken(&msg->context->lexer);
                            while (token == GCF_TOKEN_COMMA) {
                                fv = parseFV(msg);
                                *tail = fv;
                                token = GCF_TOKEN_PARAM;
                                if (msg->context->error == GCF_OK) {
                                    tail = &fv->next;
                                    token = GCFLexer_NextToken(&msg->context->lexer);
                                }
                            }
                            if (token != close)
                                msg->context->error = GCF_ERR_SYNTAX;
                        }
                    }
                }
            }
        }
        if (close == GCF_TOKEN_RBRACE)
            msg->context->depth--;
    }
    return list;
}

static __inline void parseTypeName(GCFTypeDef *def, GCFMessage *msg)
{
    char *name;
    char *of;
    unsigned int token;

    token = GCFLexer_NextToken(&msg->context->lexer);
    if (token > GCF_TOKEN_OK) {
        msg->context->error = GCF_ERR_SYNTAX;
    } else {
        name = getString(msg);
        if (StarRec_PAL_strcmp(name, "INT") == 0) {
            def->type = GCF_INT;
        } else if (StarRec_PAL_strcmp(name, "STRING") == 0) {
            def->type = GCF_STRING;
        } else if (StarRec_PAL_strcmp(name, "IDENTIFIER") == 0) {
            def->type = GCF_IDENTIFIER;
        } else if (StarRec_PAL_strcmp(name, "SEQUENCE") == 0) {
            def->type = GCF_SEQUENCE;
        } else if (StarRec_PAL_strcmp(name, "LIST") == 0) {
            def->type = GCF_LIST;
            token = GCFLexer_NextToken(&msg->context->lexer);
            if (token > GCF_TOKEN_OK) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else {
                if (token == GCF_TOKEN_LPAREN) {
                    if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_NUMBER) {
                        msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        def->count = msg->context->lexer.number;
                        if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_RPAREN)
                            msg->context->error = GCF_ERR_SYNTAX;
                    }
                } else {
                    def->count = 1;
                    if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK)
                        msg->context->error = GCF_ERR_INTERNAL;
                }
                if (msg->context->error == GCF_OK) {
                    if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_IDENTIFIER) {
                        msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        of = getString(msg);
                        if (StarRec_PAL_strcmp(of, "OF") != 0)
                            msg->context->error = GCF_ERR_SYNTAX;
                        else
                            def->of = parseTypeDef(msg);
                        internStarRec_PAL_free(of);
                    }
                }
            }
        } else {
            msg->context->error = GCF_ERR_SYNTAX;
        }
        internStarRec_PAL_free(name);
    }
}

static GCFTypeDef *parseTypeDef(GCFMessage *msg)
{
    GCFTypeDef *def = NULL;
    unsigned int token;

    if (msg != NULL) {
        def = internStarRec_PAL_calloc(1, sizeof(GCFTypeDef));
        if (def == NULL) {
            msg->context->error = GCF_ERR_MEMORY;
        } else {
            token = GCFLexer_NextToken(&msg->context->lexer);
            if (token > GCF_TOKEN_OK) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else {
                switch (token) {
                case GCF_TOKEN_LBRACKET:
                    def->type = GCF_IDENTIFIER;
                    if (GCFLexer_PushBack(&msg->context->lexer) == GCF_TOKEN_OK)
                        def->sequence = parseList(msg);
                    else
                        msg->context->error = GCF_ERR_INTERNAL;
                    break;
                case GCF_TOKEN_LBRACE:
                    def->type = GCF_SEQUENCE;
                    if (GCFLexer_PushBack(&msg->context->lexer) == GCF_TOKEN_OK)
                        def->sequence = parseList(msg);
                    else
                        msg->context->error = GCF_ERR_INTERNAL;
                    break;
                case GCF_TOKEN_IDENTIFIER:
                    if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK)
                        msg->context->error = GCF_ERR_INTERNAL;
                    else
                        parseTypeName(def, msg);
                    break;
                default:
                    msg->context->error = GCF_ERR_SYNTAX;
                }
            }
        }
        if (msg->context->error != GCF_OK && GCFStruct_FreeTypeDefinition(def) == GCF_OK)
            def = NULL;
    }
    return def;
}

static GCFAddr *parseAddr(GCFMessage *msg)
{
    GCFAddr *addr = NULL;
    GCFAddr *last;
    unsigned int token;

    if (msg != NULL) {
        addr = internStarRec_PAL_calloc(1, sizeof(GCFAddr));
        if (addr == NULL) {
            msg->context->error = GCF_ERR_MEMORY;
        } else {
            addr->sub = NULL;
            last = addr;
            token = GCFLexer_NextToken(&msg->context->lexer);
            if (token != GCF_TOKEN_IDENTIFIER) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else {
                addr->name = getString(msg);
                if (msg->context->error == GCF_OK) {
                    token = GCFLexer_NextToken(&msg->context->lexer);
                    if (token > GCF_TOKEN_OK) {
                        msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        while (token == GCF_TOKEN_DOT) {
                            last->sub = internStarRec_PAL_calloc(1, sizeof(GCFAddr));
                            if (last == NULL) {
                                msg->context->error = GCF_ERR_MEMORY;
                            } else {
                                last = last->sub;
                                last->sub = NULL;
                                token = GCFLexer_NextToken(&msg->context->lexer);
                                if (token != GCF_TOKEN_IDENTIFIER) {
                                    msg->context->error = GCF_ERR_SYNTAX;
                                } else {
                                    last->name = getString(msg);
                                    if (msg->context->error == GCF_OK)
                                        token = GCFLexer_NextToken(&msg->context->lexer);
                                }
                            }
                        }
                        if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK)
                            msg->context->error = GCF_ERR_INTERNAL;
                    }
                }
            }
        }
        if (msg->context->error != GCF_OK && GCFStruct_FreeGCFAddr(addr) == GCF_OK)
            addr = NULL;
    }
    return addr;
}

int GCFParse_Init(GCFParser **parser)
{
    int ret = GCF_OK;

    if (parser == NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        *parser = internStarRec_PAL_calloc(1, sizeof(GCFParser));
        if (*parser == NULL) {
            ret = GCF_ERR_MEMORY;
        } else if (GCFList_Init(&(*parser)->list) != 0) {
            ret = GCF_ERR_INTERNAL;
        } else {
            (*parser)->magic = GCF_MAGIC_CREATED;
            if (StarRec_PAL_MutexInit(&(*parser)->mutex) != 0) {
                internStarRec_PAL_free(*parser);
                *parser = NULL;
                ret = GCF_ERR_MEMORY;
            }
        }
    }
    return ret;
}

int GCFParse_DeInit(GCFParser **parser)
{
    int ret = GCF_OK;
    int more;
    GCFMessage *msg;

    if (parser == NULL || *parser == NULL || ((*parser)->magic & GCF_MAGIC_MASK) != GCF_MAGIC) {
        ret = GCF_ERR_HANDLE;
    } else {
        msg = NULL;
        if (StarRec_PAL_MutexWait((*parser)->mutex) != 0) {
            ret = GCF_ERR_INTERNAL;
        } else {
            more = GCFList_First((*parser)->list, (void **)&msg);
            while (more == 0 && ret == GCF_OK) {
                ret = freeMsg(&msg);
                if (ret != GCF_OK)
                    ret = GCF_ERR_INTERNAL;
                else
                    more = GCFList_Next((*parser)->list, (void **)&msg);
            }
            if (ret == GCF_OK) {
                if (GCFList_DeInit(&(*parser)->list) != 0) {
                    ret = GCF_ERR_INTERNAL;
                } else if (StarRec_PAL_MutexDeInit(&(*parser)->mutex) == 0) {
                    internStarRec_PAL_free(*parser);
                    *parser = NULL;
                }
            }
        }
    }
    return ret;
}

static __inline void parseCall(GCFMessage *msg)
{
    if (msg != NULL) {
        msg->gcf.dest = parseAddr(msg);
        if (msg->context->error == GCF_OK) {
            if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_COLON) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_NUMBER) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else {
                msg->gcf.id = msg->context->lexer.number;
                msg->gcf.src = parseAddr(msg);
            }
        }
    }
}

static __inline void parseResp(GCFMessage *msg)
{
    if (msg != NULL) {
        msg->gcf.src = parseAddr(msg);
        if (msg->context->error == GCF_OK && GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_COLON) {
            if (GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_NUMBER) {
                msg->gcf.id = msg->context->lexer.number;
                msg->gcf.dest = parseAddr(msg);
            } else {
                msg->context->error = GCF_ERR_SYNTAX;
            }
        }
    }
}

static __inline void parseAbrt(GCFMessage *msg)
{
    if (msg != NULL) {
        msg->gcf.dest = parseAddr(msg);
        if (msg->context->error == GCF_OK && GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_COLON) {
            if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_NUMBER) {
                msg->context->error = GCF_ERR_SYNTAX;
            } else {
                msg->gcf.id = msg->context->lexer.number;
                msg->gcf.src = parseAddr(msg);
            }
        }
    }
}

static __inline void parseEvnt(GCFMessage *msg)
{
    char *name;

    if (msg != NULL) {
        msg->gcf.src = parseAddr(msg);
        if (msg->context->error == GCF_OK
            && GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_IDENTIFIER) {
            name = getString(msg);
            if (msg->context->error == GCF_OK) {
                if (StarRec_PAL_strcmp(name, "NAME") != 0) {
                    internStarRec_PAL_free(name);
                    msg->context->error = GCF_ERR_SYNTAX;
                } else {
                    internStarRec_PAL_free(name);
                    if (GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_EQUALS
                        && GCFLexer_NextToken(&msg->context->lexer) == GCF_TOKEN_IDENTIFIER)
                        msg->gcf.name = getString(msg);
                }
            }
        }
    }
}

static __inline void parseCtrl(GCFMessage *msg)
{
    char *name;
    unsigned int token;

    if (msg != NULL) {
        if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_IDENTIFIER) {
            msg->context->error = GCF_ERR_SYNTAX;
        } else {
            name = getString(msg);
            if (msg->context->error == GCF_OK) {
                if (StarRec_PAL_strcmp(name, "REGS") == 0)
                    msg->gcf.ctrl = 1;
                else if (StarRec_PAL_strcmp(name, "URGS") == 0)
                    msg->gcf.ctrl = 2;
                else if (StarRec_PAL_strcmp(name, "REGC") == 0)
                    msg->gcf.ctrl = 3;
                else if (StarRec_PAL_strcmp(name, "URGC") == 0)
                    msg->gcf.ctrl = 4;
                else if (StarRec_PAL_strcmp(name, "REGA") == 0)
                    msg->gcf.ctrl = 5;
                else if (StarRec_PAL_strcmp(name, "URGA") == 0)
                    msg->gcf.ctrl = 6;
                else if (StarRec_PAL_strcmp(name, "REGF") == 0)
                    msg->gcf.ctrl = 7;
                else if (StarRec_PAL_strcmp(name, "CNFG") == 0)
                    msg->gcf.ctrl = 8;
                else if (StarRec_PAL_strcmp(name, "SAVE") == 0)
                    msg->gcf.ctrl = 9;
                else if (StarRec_PAL_strcmp(name, "SHUT") == 0)
                    msg->gcf.ctrl = 10;
                else if (StarRec_PAL_strcmp(name, "STRT") == 0)
                    msg->gcf.ctrl = 11;
                else if (StarRec_PAL_strcmp(name, "RSET") == 0)
                    msg->gcf.ctrl = 12;
                else if (StarRec_PAL_strcmp(name, "RACK") == 0)
                    msg->gcf.ctrl = 13;
                else if (StarRec_PAL_strcmp(name, "SETC") == 0)
                    msg->gcf.ctrl = 14;
                else if (StarRec_PAL_strcmp(name, "ERRO") == 0)
                    msg->gcf.ctrl = 15;
                else if (StarRec_PAL_strcmp(name, "INFO") == 0)
                    msg->gcf.ctrl = 16;
                else
                    msg->context->error = GCF_ERR_SYNTAX;
                internStarRec_PAL_free(name);
                token = GCFLexer_NextToken(&msg->context->lexer);
                if (token > GCF_TOKEN_OK)
                    msg->context->error = GCF_ERR_SYNTAX;
                switch (token) {
                case GCF_TOKEN_STAR:
                    msg->gcf.name = internStarRec_PAL_calloc(2, 1);
                    if (msg->gcf.name == NULL)
                        msg->context->error = GCF_ERR_MEMORY;
                    else
                        StarRec_PAL_strncpy(msg->gcf.name, "*", 2);
                    break;
                case GCF_TOKEN_IDENTIFIER:
                    msg->gcf.name = getString(msg);
                    break;
                default:
                    msg->context->error = GCF_ERR_SYNTAX;
                }
            }
        }
    }
}

static __inline int newMsg(GCFMessage **msg)
{
    int ret = GCF_OK;

    *msg = internStarRec_PAL_calloc(1, sizeof(GCFMessage));
    if (*msg == NULL) {
        ret = GCF_ERR_MEMORY;
    } else {
        (*msg)->context = internStarRec_PAL_calloc(1, sizeof(GCFContext));
        if ((*msg)->context == NULL) {
            internStarRec_PAL_free(*msg);
            ret = GCF_ERR_MEMORY;
        } else {
            (*msg)->gcf.name = NULL;
            *(void **)&(*msg)->context->error = NULL;
            (*msg)->gcf.type = 0;
            (*msg)->gcf.ctrl = 0;
            (*msg)->gcf.id = 0;
            (*msg)->gcf.dest = NULL;
            (*msg)->gcf.src = NULL;
            (*msg)->gcf.params = NULL;
            (*msg)->magic = GCF_MAGIC_CREATED;
        }
    }
    return ret;
}

int GCFParse_ParseHeader(GCFParser *parser, unsigned char *text, GCFMessage **result)
{
    GCFMessage *msg;
    int ret = GCF_OK;
    char *name;

    if (parser == NULL) {
        ret = GCF_ERR_HANDLE;
    } else if (text == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (result == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((parser->magic & GCF_MAGIC_MASK) != GCF_MAGIC) {
        ret = GCF_ERR_HANDLE;
    } else {
        msg = NULL;
        ret = newMsg(&msg);
        if (ret == GCF_OK) {
            *result = msg;
            if (GCFLexer_Init(&msg->context->lexer) != GCF_TOKEN_OK
                || GCFLexer_SetText(&msg->context->lexer, text) != GCF_TOKEN_OK) {
                ret = GCF_ERR_INTERNAL;
            } else {
                msg->magic = GCF_MAGIC_HEADER;
                if (StarRec_PAL_MutexWait(parser->mutex) != 0) {
                    ret = GCF_ERR_INTERNAL;
                    freeMsg(&msg);
                } else {
                    if (GCFList_Prepend(parser->list, *result) != 0) {
                        ret = GCF_ERR_INTERNAL;
                        freeMsg(&msg);
                    } else if (GCFLexer_NextToken(&msg->context->lexer) != GCF_TOKEN_IDENTIFIER) {
                        if (msg->context->error == GCF_OK)
                            msg->context->error = GCF_ERR_SYNTAX;
                    } else {
                        name = getString(msg);
                        if (msg->context->error == GCF_OK) {
                            if (StarRec_PAL_strcmp(name, "CALL") == 0) {
                                msg->gcf.type = 1;
                                parseCall(msg);
                            } else if (StarRec_PAL_strcmp(name, "RESP") == 0) {
                                msg->gcf.type = 2;
                                parseResp(msg);
                            } else if (StarRec_PAL_strcmp(name, "ABRT") == 0) {
                                msg->gcf.type = 3;
                                parseAbrt(msg);
                            } else if (StarRec_PAL_strcmp(name, "EVNT") == 0) {
                                msg->gcf.type = 4;
                                parseEvnt(msg);
                            } else if (StarRec_PAL_strcmp(name, "CTRL") == 0) {
                                msg->gcf.type = 5;
                                parseCtrl(msg);
                            } else {
                                msg->context->error = GCF_ERR_SYNTAX;
                            }
                        }
                        internStarRec_PAL_free(name);
                    }
                    if (StarRec_PAL_MutexSignal(parser->mutex) != 0) {
                        ret = GCF_ERR_INTERNAL;
                        GCFList_Remove(parser->list, *result);
                        freeMsg(&msg);
                    }
                }
            }
        }
        if (msg->context->error != GCF_OK) {
            msg->gcf.type = 0;
            if (msg->context->lexer.type == GCF_TOKEN_EOF)
                msg->context->error = GCF_ERR_EOF;
            ret = msg->context->error;
        }
    }
    return ret;
}

static __inline GCFFV *parseParams(GCFMessage *msg)
{
    GCFFV *params = NULL;
    GCFFV **tail = &params;
    GCFFV *fv;
    unsigned int token;

    msg->context->depth = 0;
    token = GCFLexer_NextToken(&msg->context->lexer);
    if (token > GCF_TOKEN_OK) {
        msg->context->error = GCF_ERR_SYNTAX;
    } else {
        while (token != GCF_TOKEN_SEMICOLON && msg->context->error == GCF_OK) {
            if (GCFLexer_PushBack(&msg->context->lexer) != GCF_TOKEN_OK) {
                msg->context->error = GCF_ERR_INTERNAL;
            } else {
                fv = parseFV(msg);
                *tail = fv;
                if (msg->context->error == GCF_OK) {
                    tail = &fv->next;
                    token = GCFLexer_NextToken(&msg->context->lexer);
                    if (token > GCF_TOKEN_OK)
                        msg->context->error = GCF_ERR_SYNTAX;
                }
            }
        }
    }
    if (msg->context->error != GCF_OK && params != NULL && GCFStruct_FreeFV(params) == GCF_OK)
        params = NULL;
    return params;
}

int GCFParse_ParseParameter(GCFParser *parser, unsigned char *text, GCFMessage *msg)
{
    int ret;

    if (parser == NULL) {
        ret = GCF_ERR_HANDLE;
    } else if (text == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (msg == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((parser->magic & GCF_MAGIC_MASK) != GCF_MAGIC) {
        ret = GCF_ERR_HANDLE;
    } else if ((msg->magic & GCF_MAGIC_MASK) != (parser->magic & GCF_MAGIC_MASK)) {
        ret = GCF_ERR_PARAM;
    } else if ((msg->magic & 0x44) == 0) {
        msg->context->error = GCF_ERR_NOHEADER;
        ret = GCF_ERR_NOHEADER;
    } else {
        msg->magic = GCF_MAGIC_PARAMS;
        if (msg->gcf.type != 3 && msg->gcf.type != 0) {
            msg->gcf.params = parseParams(msg);
        }
        ret = msg->context->error;
    }
    return ret;
}

int GCFParse_Parse(GCFParser *parser, unsigned char *text, GCFMessage **result)
{
    int ret = GCF_ERR_HANDLE;

    if (parser != NULL) {
        ret = GCF_ERR_PARAM;
        if (text != NULL) {
            if (result != NULL) {
                ret = GCF_ERR_HANDLE;
                if ((parser->magic & GCF_MAGIC_MASK) == GCF_MAGIC) {
                    ret = GCFParse_ParseHeader(parser, text, result);
                    if (ret == GCF_OK)
                        ret = GCFParse_ParseParameter(parser, text, *result);
                }
            }
        }
    }
    return ret;
}

int GCFParse_FreeGCFStruct(GCFParser *parser, GCFMessage *msg)
{
    int ret;
    GCFMessage *m = msg;

    if (parser == NULL) {
        ret = GCF_ERR_HANDLE;
    } else if (msg == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((parser->magic & GCF_MAGIC_MASK) != GCF_MAGIC) {
        ret = GCF_ERR_HANDLE;
    } else if ((msg->magic & GCF_MAGIC_MASK) != (parser->magic & GCF_MAGIC_MASK)) {
        ret = GCF_ERR_PARAM;
    } else if (StarRec_PAL_MutexWait(parser->mutex) != 0) {
        m->context->error = GCF_ERR_INTERNAL;
        ret = GCF_ERR_INTERNAL;
    } else {
        if (GCFList_Remove(parser->list, msg) != 0) {
            m->context->error = GCF_ERR_PARAM;
            ret = GCF_ERR_PARAM;
        } else {
            ret = freeMsg(&m);
        }
        if (StarRec_PAL_MutexSignal(parser->mutex) != 0) {
            m->context->error = GCF_ERR_INTERNAL;
            ret = GCF_ERR_INTERNAL;
        }
    }
    return ret;
}

int GCFParse_GetErrorDetails(GCFParser *parser, GCFMessage *msg, int *line, int *column, const char **text)
{
    int ret = GCF_OK;
    GCFContext *context;
    unsigned int i;

    if (parser == NULL) {
        ret = GCF_ERR_HANDLE;
    } else if (msg == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (line == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (column == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (text == NULL) {
        ret = GCF_ERR_PARAM;
    } else if ((parser->magic & GCF_MAGIC_MASK) != GCF_MAGIC) {
        ret = GCF_ERR_HANDLE;
    } else if ((msg->magic & GCF_MAGIC_MASK) != (parser->magic & GCF_MAGIC_MASK)) {
        ret = GCF_ERR_PARAM;
    } else if ((context = msg->context) == NULL) {
        ret = GCF_ERR_PARAM;
    } else if (*text != NULL) {
        ret = GCF_ERR_PARAM;
    } else {
        *line = 1;
        *column = 0;
        if (context->error != GCF_OK) {
            for (i = 0; i < context->lexer.pos; i++) {
                if (context->lexer.text[i] == '\n') {
                    (*line)++;
                    *column = 0;
                } else {
                    (*column)++;
                }
            }
        }
        *text = gcfErrorText[msg->context->error];
    }
    return ret;
}
