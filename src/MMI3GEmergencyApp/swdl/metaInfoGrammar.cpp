#include <alloca.h>
#include <string.h>

#include "swdl/metaInfoScanner.hpp"

#define YYSTYPE CSwdlString
#define YYFINAL 15
#define YYFLAG 32768
#define YYNTBASE 9
#define YYLAST 10
#define YYINITDEPTH 200
#define YYMAXDEPTH 10000
#define YYTERROR 1
#define YYEMPTY -2
#define YYEOF 0
#define YYACCEPT return 0
#define YYABORT return 1
#define YYTRANSLATE(x) (static_cast<unsigned>(x) <= 263 ? yytranslate[x] : 15)

static char const yytranslate[] = {
    0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 3, 4, 5, 6, 7, 8
};
static short const yyr1[] = { 0, 9, 9, 10, 11, 12, 12, 13, 14, 14 };
static short const yyr2[] = { 0, 1, 2, 2, 1, 1, 2, 3, 1, 1 };
static short const yydefact[] = { 0, 4, 0, 1, 0, 2, 0, 3, 5, 0, 6, 8, 9, 7, 0, 0 };
static short const yydefgoto[] = { 2, 3, 4, 7, 8, 13 };
static short const yypact[] = { -4, -32768, 0, -32768, 1, -32768, -1, 1, -32768, -3, -32768, -32768, -32768, -32768,
    6, -32768 };
static short const yypgoto[] = { -32768, 7, -32768, -32768, 3, -32768 };
static short const yytable[] = { 14, 11, 12, 1, 6, 9, 15, 1, 0, 5, 10 };
static short const yycheck[] = { 0, 4, 5, 7, 3, 6, 0, 7, -1, 2, 7 };

Int32 parseMetaInfo(CASWDLMetaInfoParser* pParser)
{
    int yystate;
    int yyn;
    short* yyssp;
    YYSTYPE* yyvsp;
    int yyerrstatus;
    int yychar1 = 0;
    short yyssa[YYINITDEPTH];
    YYSTYPE yyvsa[YYINITDEPTH];
    short* yyss = yyssa;
    YYSTYPE* yyvs = yyvsa;
    int yystacksize = YYINITDEPTH;
    int yychar;
    YYSTYPE yylval;
    int yynerrs;
    YYSTYPE yyval;
    int yylen;

    yylval = "";
    yyval = "";
    yystate = 0;
    yyerrstatus = 0;
    yychar = YYEMPTY;
    yyssp = yyss - 1;
    yyvsp = yyvs - 1;
    for (int i = 0; i < 1; ++i)
    {
    }
    yyssp++;
    yyvsp++;
    *yyssp = yystate;
    goto yysetstate;

yynewstate:
    *++yyssp = yystate;

yysetstate:
    if (yyssp >= yyss + yystacksize - 1)
    {
        YYSTYPE* yyvs1 = yyvs;
        short* yyss1 = yyss;
        int size = yyssp - yyss + 1;
        if (yystacksize >= YYMAXDEPTH)
        {
            metaInfoError("parser stack overflow");
            return 2;
        }
        yystacksize *= 2;
        if (yystacksize > YYMAXDEPTH)
        {
            yystacksize = YYMAXDEPTH;
        }
        yyss = static_cast<short*>(alloca(yystacksize * sizeof(*yyssp)));
        memcpy(yyss, yyss1, size * static_cast<unsigned int>(sizeof(*yyssp)));
        yyvs = static_cast<YYSTYPE*>(alloca(yystacksize * sizeof(*yyvsp)));
        memcpy(yyvs, yyvs1, size * static_cast<unsigned int>(sizeof(*yyvsp)));
        yyssp = yyss + size - 1;
        yyvsp = yyvs + size - 1;
        if (yyssp >= yyss + yystacksize - 1)
        {
            YYABORT;
        }
    }

    yyn = yypact[yystate];
    if (yyn == YYFLAG)
    {
        goto yydefault;
    }
    if (yychar == YYEMPTY)
    {
        yychar = scanMetaInfo(&yylval, pParser);
    }
    if (yychar <= 0)
    {
        yychar1 = 0;
        yychar = YYEOF;
    }
    else
    {
        yychar1 = YYTRANSLATE(yychar);
    }
    yyn += yychar1;
    if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != yychar1)
    {
        goto yydefault;
    }
    yyn = yytable[yyn];
    if (yyn < 0)
    {
        if (yyn == YYFLAG)
        {
            goto yyerrlab;
        }
        yyn = -yyn;
        goto yyreduce;
    }
    else if (yyn == 0)
    {
        goto yyerrlab;
    }
    if (yyn == YYFINAL)
    {
        YYACCEPT;
    }
    if (yychar != YYEOF)
    {
        yychar = YYEMPTY;
    }
    *++yyvsp = yylval;
    if (yyerrstatus)
    {
        yyerrstatus--;
    }
    yystate = yyn;
    goto yynewstate;

yydefault:
    yyn = yydefact[yystate];
    if (yyn == 0)
    {
        goto yyerrlab;
    }

yyreduce:
    yylen = yyr2[yyn];
    if (yylen > 0)
    {
        yyval = yyvsp[1 - yylen];
    }
    switch (yyn)
    {
    case 4:
        addMetaInfoSection(pParser, yyvsp[0].getBuffer());
        break;
    case 7:
        addMetaInfoLine(pParser, yyvsp[-2].getBuffer(), yyvsp[0].getBuffer());
        break;
    }
    yyvsp -= yylen;
    yyssp -= yylen;
    *++yyvsp = yyval;
    yyn = yyr1[yyn];
    yystate = yypgoto[yyn - YYNTBASE] + *yyssp;
    if (yystate >= 0 && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    {
        yystate = yytable[yystate];
    }
    else
    {
        yystate = yydefgoto[yyn - YYNTBASE];
    }
    goto yynewstate;

yyerrlab:
    if (!yyerrstatus)
    {
        ++yynerrs;
        metaInfoError("parse error");
    }
    if (yyerrstatus == 3)
    {
        if (yychar == YYEOF)
        {
            YYABORT;
        }
        yychar = YYEMPTY;
    }
    yyerrstatus = 3;
    goto yyerrhandle;

yyerrpop:
    if (yyssp == yyss)
    {
        YYABORT;
    }
    yyvsp--;
    yystate = *--yyssp;

yyerrhandle:
    yyn = yypact[yystate];
    if (yyn == YYFLAG)
    {
        goto yyerrpop;
    }
    yyn += YYTERROR;
    if (yyn < 0 || yyn > YYLAST || yycheck[yyn] != YYTERROR)
    {
        goto yyerrpop;
    }
    yyn = yytable[yyn];
    if (yyn < 0)
    {
        if (yyn == YYFLAG)
        {
            goto yyerrpop;
        }
        yyn = -yyn;
        goto yyreduce;
    }
    else if (yyn == 0)
    {
        goto yyerrpop;
    }
    if (yyn == YYFINAL)
    {
        YYACCEPT;
    }
    *++yyvsp = yylval;
    yystate = yyn;
    goto yynewstate;
}
