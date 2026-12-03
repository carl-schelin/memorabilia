#define __OPTIONS__

#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <string.h>
#include <TcxlCod.H>
#include <TcxlEnt.H>
#include <TcxlHlp.H>
#include <TcxlInp.H>
#include <TcxlMnu.H>
#include <TcxlPrn.H>
#include <TcxlSel.H>

#include "Main.H"
#include "..\back\swap.h"

VOID CTYP FilCmd(NOARG);
VOID CTYP CmdCmd(NOARG);
VOID CTYP SetCmd(NOARG);
VOID CTYP EdtCmd(NOARG);
VOID CTYP HlpCmd(NOARG);
VOID CTYP AddKill(NOARG);           /* add text to kill file               */
VOID UpdateKillfile(ChrP Global, ChrP Killed);
VOID CTYP Backup(NOARG);            
VOID CTYP FindText(NOARG);          /* find text in list                   */
VOID CTYP FindAgain(NOARG);         /* look again                          */
VOID CTYP Post(NOARG);              /* post a new article                  */
VOID CTYP Print(NOARG);             /* fastkey to print current article    */
VOID CTYP RegenSubjects(NOARG);     /* regenerate subject list             */
VOID CTYP ReleaseQueue(NOARG);      /* release print queue on a network    */
VOID CTYP Reply(NOARG);             /* reply to current article            */
VOID CTYP Rotate(NOARG);            /* rot-13 article                      */
VOID CTYP Save(NOARG);              /* save to path\article number         */
VOID CTYP SaveAs(NOARG);            /* save to an edited file              */
VOID CTYP SearchText(IntT StartPlace);  /*  search kernel                  */
VOID CTYP Subscribe(NOARG);         /* subscribe to group                  */
VOID CTYP Thread(NOARG);            /* get next article in thread          */
VOID CTYP ToggleKill(NOARG);        /* toggle whether articles are deleted */
VOID CTYP UnSubscribe(NOARG);       /* unsubscribe from group              */
VOID CTYP Back(NOARG);              /* go back one article                 */
VOID CTYP Next(NOARG);              /* go forward one article              */
VOID CTYP Shell(NOARG);             /* shell to dos                        */
VOID CTYP ShowGrpStat(NOARG);       /* quick window of stats               */
VOID CTYP ShowSubs(NOARG);          /* show all groups subscribed to       */
VOID CTYP ShowUnSubs(NOARG);        /* show all unsubscribed groups        */
VOID CTYP ShowNew(NOARG);           /* show all new groups                 */
VOID CTYP ShowDead(NOARG);          /* show all old groups                 */
VOID CTYP ShowAll(NOARG);           /* show all groups again               */
VOID CTYP EditSite(NOARG);
VOID CTYP ToggleDebug(NOARG);
VOID CTYP EditSysInfo(NOARG);
VOID CTYP EditUserInfo(NOARG);
VOID CTYP EditSigs(NOARG);
VOID CTYP EditConfig(NOARG);
VOID CTYP EditColors(NOARG);
VOID CTYP Index(NOARG);
VOID CTYP Disclaimer(NOARG);
VOID CTYP Catalog(NOARG);
VOID CTYP AboutMetal(NOARG);
IntT CTYP OptionsCheck(ChrP b);
VOID CTYP DoSortSubject(NOARG);

VOID CTYP MenuSystem(IntT MenuSelect)
{
    IntT k;

    KbndIdle(NULL);
    UsingMenu = TRUE;
    switch(CmdMode) {                   /* turn off hot key access */
        case MOD_SITES : 
            KeySelection(KIL_SITES);
            break;
        case MOD_GROUPS :
            KeySelection(KIL_GROUPS);
            break;
        case MOD_SUBJECTS :
            KeySelection(KIL_SUBJECTS);
            break;
        case MOD_ARTICLES :
            KeySelection(KIL_ARTICLES);
            break;
    }
    MnuDef(0, 0, 0, VidWid - 12, BOX_SPA, ColText(COL_MENU), ColText(COL_MENU), NULL, 5);
        MnuItm(0,  0, " File ",      'F', 1, ITM_PUL, NULL, 0, HLP_FILE);
        switch (CmdMode) {
            case MOD_ARTICLES :
                MnuDef(1, 0, 5, 10, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 5);
                    MnuItm(0, 1, "Save     ", 'S', 1, ITM_NOR, Save,   0, HLP_SAVE);
                    MnuItm(1, 1, "Save as S", 'a', 2, ITM_NOR, SaveAs, 0, HLP_SAVEAS);
                    MnuItm(2, 1, "Print   P", 'P', 3, ITM_NOR, Print,  0, HLP_PRINT);
                    MnuItm(3, 1, "Shell    ", 'h', 4, ITM_NOR, Shell,  0, HLP_SHELL);
                    MnuItm(4, 1, "Exit     ", 'x', 5, ITM_NOR, Backup, 0, HLP_EXIT);
                break;
            default :
                MnuDef(1, 0, 3, 10, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 3);
                    MnuItm(0, 1, "Print   P", 'P', 1, ITM_NOR, Print,  0, HLP_PRINT);
                    MnuItm(1, 1, "Shell    ", 'h', 2, ITM_NOR, Shell,  0, HLP_SHELL);
                    MnuItm(2, 1, "Exit     ", 'x', 3, ITM_NOR, Backup, 0, HLP_EXIT);
                break;
        }
        MnuEnd(1, MNU_OMN, 9, 0, ColText(COL_POPUP), ColHLit(COL_POPUP), ColText(COL_POPUP), ColMBar(COL_POPUP));
        k = MnuGet();
        MnuItm(0,  6, " Commands ",  'C', 2, ITM_PUL, NULL, 0, HLP_COMMANDS);
        switch (CmdMode) {
            case MOD_SITES : 
                MnuDef(1, 6, 3, 25, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 3);
                    MnuItm(0, 1, "Kill              ", 'K', 1, ITM_NOR, AddKill,   0, HLP_KILL);
                    MnuItm(1, 1, "Find              ", 'F', 2, ITM_NOR, FindText,  0, HLP_FIND);
                    MnuItm(2, 1, "Find Again        ", 'A', 3, ITM_NOR, FindAgain, 0, HLP_AGAIN);
                break;
            case MOD_GROUPS : 
                MnuDef(1, 6, 8, 25, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 8);
                    MnuItm(0, 1, "Kill              ", 'K', 1, ITM_NOR, AddKill,       0, HLP_KILL);
                    MnuItm(1, 1, "Find        Alt+F1", 'F', 2, ITM_NOR, FindText,      0, HLP_FIND);
                    MnuItm(2, 1, "Find Again Ctrl+F1", 'A', 3, ITM_NOR, FindAgain,     0, HLP_AGAIN);
                    MnuItm(3, 1, "Subscribe       F3", 'S', 4, ITM_NOR, Subscribe,     0, HLP_SUBSCRIBE);
                    MnuItm(4, 1, "Unsubscribe     F4", 'U', 5, ITM_NOR, UnSubscribe,   0, HLP_UNSUBSCRIBE);
                    MnuItm(5, 1, "Gather All        ", 'G', 6, ITM_NOR, CapAll,        0, HLP_GETALL);
                    MnuItm(6, 1, "Gather New        ", 'N', 7, ITM_NOR, CapNew,        0, HLP_GETNEW);
                    MnuItm(7, 1, "Regenerate        ", 'R', 8, ITM_NOR, RegenSubjects, 0, HLP_REGENERATE);
                break;
            case MOD_SUBJECTS : 
                MnuDef(1, 6, 6, 25, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 6);
                    MnuItm(0, 1, "Kill              ", 'K', 1, ITM_NOR, AddKill,       0, HLP_KILL);
                    MnuItm(1, 1, "Find        Alt+F1", 'F', 2, ITM_NOR, FindText,      0, HLP_FIND);
                    MnuItm(2, 1, "Find Again Ctrl+F1", 'A', 3, ITM_NOR, FindAgain,     0, HLP_AGAIN);
                    MnuItm(3, 1, "Gather All        ", 'G', 4, ITM_NOR, CapAll,        0, HLP_GETALL);
                    MnuItm(4, 1, "Gather New        ", 'N', 5, ITM_NOR, CapNew,        0, HLP_GETNEW);
                    MnuItm(5, 1, "Post              ", 'P', 6, ITM_NOR, Post,          0, HLP_POST);
                break;
            case MOD_ARTICLES : 
                MnuDef(1, 6, 8, 21, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 8);
                    MnuItm(0, 1, "Kill         K", 'K', 1, ITM_NOR, AddKill,   0, HLP_KILL);
                    MnuItm(1, 1, "Find         F", 'F', 2, ITM_NOR, FindText,  0, HLP_FIND);
                    MnuItm(2, 1, "Find Again   A", 'A', 3, ITM_NOR, FindAgain, 0, HLP_AGAIN);
                    MnuItm(3, 1, "Rot-13   Alt+R", '3', 4, ITM_NOR, Rotate,    0, HLP_ROT13);
                    MnuItm(4, 1, "Next         N", 'N', 5, ITM_NOR, Next,      0, HLP_NEXT);
                    MnuItm(5, 1, "Back         B", 'B', 6, ITM_NOR, Back,      0, HLP_BACK);
                    MnuItm(6, 1, "Reply        R", 'R', 7, ITM_NOR, Reply,     0, HLP_REPLY);
                    MnuItm(7, 1, "Thread       T", 'T', 8, ITM_NOR, Thread,    0, HLP_THREAD);
                break;
        }
        MnuEnd(1, MNU_OMN, 18, 0, ColText(COL_POPUP), ColHLit(COL_POPUP), ColText(COL_POPUP), ColMBar(COL_POPUP));
        k = MnuGet();
        MnuItm(0, 16, " Settings ",  'S', 3, ITM_PUL, NULL, 0, HLP_SETTINGS);
        MnuDef(1, 16, 5, 28, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 5);
            MnuItm(0, 1, "System Info", 'S', 1, ITM_NOR, EditSysInfo,  0, HLP_SYSINFO);
            MnuItm(1, 1, "User Info  ", 'U', 2, ITM_NOR, EditUserInfo, 0, HLP_USERINFO);
            MnuItm(2, 1, "Signatures ", 'i', 3, ITM_NOR, EditSigs,     0, HLP_SIGS);
            MnuItm(3, 1, "Config     ", 'C', 4, ITM_NOR, EditConfig,   0, HLP_CONFIG);
            MnuItm(4, 1, "Colors     ", 'l', 5, ITM_NOR, EditColors,   0, HLP_COLORS);
        MnuEnd(1, MNU_OMN, 11, 0, ColText(COL_POPUP), ColHLit(COL_POPUP), ColText(COL_POPUP), ColMBar(COL_POPUP));
        k = MnuGet();
        MnuItm(0, 26, " Edit Site ", 'E', 4, ITM_PUL, NULL, 0, HLP_EDIT);
        MnuDef(1, 26, NumSites + 1, 27 + SiteLen, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, NumSites + 1);
            MnuItm(0, 1, "New Site", 'N', 1, ITM_NOR, EditSite, 0, HLP_NEWSITE);
            for (k = 0; k < NumSites; k++) 
                MnuItm((BytT)(k + 1), 1, Sites[k], Sites[k][0], k + 2, ITM_NOR, EditSite, 0, HLP_OLDSITE);
        MnuEnd(1, MNU_OMN, (BytT)(SiteLen > 8 ? SiteLen : 8), 0, ColText(COL_POPUP), ColHLit(COL_POPUP), ColText(COL_POPUP), ColMBar(COL_POPUP));
        k = MnuGet();
        MnuItm(0, (BytT)(VidWid - 20), " F1=Help ",  'H', 5, ITM_PUL, NULL, 0, HLP_HELP);
        MnuDef(1, VidWid - 20, 4, VidWid - 8, BOX_SPA, ColText(COL_POPUP), ColText(COL_POPUP), FixShadow, 4);
            MnuItm(0, 1, "Index      ", 'I', 1, ITM_NOR, Index,      0, HLP_INDEX);
            MnuItm(1, 1, "Disclaimer ", 'D', 2, ITM_NOR, Disclaimer, 0, HLP_WARNING);
            MnuItm(2, 1, "Catalog    ", 'C', 3, ITM_NOR, Catalog,    0, HLP_CATALOG);
            MnuItm(3, 1, "About Metal", 'A', 4, ITM_NOR, AboutMetal, 0, HLP_ABOUT);
        MnuEnd(1, MNU_OMN, 11, 0, ColText(COL_POPUP), ColHLit(COL_POPUP), ColText(COL_POPUP), ColMBar(COL_POPUP));
        k = MnuGet();
    MnuEnd(MenuSelect, MNU_HOR, 0, 0, ColText(COL_MENU), ColHLit(COL_MENU), ColText(COL_MENU), ColMBar(COL_MENU));
    k = MnuGet();
    switch(CmdMode) {                   /* turn hot key access back on */
        case MOD_SITES : 
            KeySelection(SEL_SITES);
            break;
        case MOD_GROUPS :
            KeySelection(SEL_GROUPS);
            break;
        case MOD_SUBJECTS :
            KeySelection(SEL_SUBJECTS);
            break;
        case MOD_ARTICLES :
            KeySelection(SEL_ARTICLES);
            break;
    }
    UsingMenu = FALSE;
    KbndIdle(DisplayTime);
}

VOID KeySelection(IntT Option)
{
    switch (Option) {
        case SEL_SITES :
            KbndSet(Key_A_F, FilCmd,      0);
            KbndSet(Key_A_C, CmdCmd,      0);
            KbndSet(Key_A_S, SetCmd,      0);
            KbndSet(Key_A_E, EdtCmd,      0);
            KbndSet(Key_A_H, HlpCmd,      0);
            KbndSet(Key_C_D, ToggleDebug, 0);
            break;
        case KIL_SITES :
            KbndClr(Key_A_F);
            KbndClr(Key_A_C);
            KbndClr(Key_A_S);
            KbndClr(Key_A_E);
            KbndClr(Key_A_H);
            KbndClr(Key_C_D);
            break;
        case SEL_GROUPS :
            SearchType = SEARCH_GROUP;
            KbndSet(Key_A_F,   FilCmd,      0);
            KbndSet(Key_A_C,   CmdCmd,      0);
            KbndSet(Key_A_S,   SetCmd,      0);
            KbndSet(Key_A_E,   EdtCmd,      0);
            KbndSet(Key_A_H,   HlpCmd,      0);
            KbndSet(Key_A_F1,  FindText,    0);
            KbndSet(Key_C_F1,  FindAgain,   0);
            KbndSet(Key_F3,    Subscribe,   0);
            KbndSet(Key_F4,    UnSubscribe, 0);
            KbndSet(Key_A_T,   ToggleKill,  0);  /* Del Articles     */
            KbndSet(Key_P,     Print,       0);
            KbndSet(Key_S_P,   Print,       0);
            KbndSet(Key_S_Sls, ShowGrpStat, 0);
            KbndSet(Key_S,     ShowSubs,    0);
            KbndSet(Key_S_S,   ShowSubs,    0);
            KbndSet(Key_U,     ShowUnSubs,  0);
            KbndSet(Key_S_U,   ShowUnSubs,  0);
            KbndSet(Key_A,     ShowAll,     0);
            KbndSet(Key_S_A,   ShowAll,     0);
            KbndSet(Key_N,     ShowNew,     0);
            KbndSet(Key_S_N,   ShowNew,     0);
            KbndSet(Key_D,     ShowDead,    0);
            KbndSet(Key_S_D,   ShowDead,    0);
            KbndSet(Key_C_D,   ToggleDebug, 0);
            break;
        case KIL_GROUPS : /* clear group keystrokes */
            KbndClr(Key_A_F  );
            KbndClr(Key_A_C  );
            KbndClr(Key_A_S  );
            KbndClr(Key_A_E  );
            KbndClr(Key_A_H  );
            KbndClr(Key_A_F1 );
            KbndClr(Key_C_F1 );
            KbndClr(Key_F3   );
            KbndClr(Key_F4   );
            KbndClr(Key_A_T  );
            KbndClr(Key_P    );
            KbndClr(Key_S_P  );
            KbndClr(Key_S_Sls);
            KbndClr(Key_S    );
            KbndClr(Key_S_S  );
            KbndClr(Key_U    );
            KbndClr(Key_S_U  );
            KbndClr(Key_A    );
            KbndClr(Key_S_A  );
            KbndClr(Key_N    );
            KbndClr(Key_S_N  );
            KbndClr(Key_D    );
            KbndClr(Key_S_D  );
            KbndClr(Key_C_D);
            break;
        case SEL_SUBJECTS :
            SearchType = SEARCH_SUBJECT;
            KbndSet(Key_A_F,  FilCmd,      0);
            KbndSet(Key_A_C,  CmdCmd,      0);
            KbndSet(Key_A_S,  SetCmd,      0);
            KbndSet(Key_A_E,  EdtCmd,      0);
            KbndSet(Key_A_H,  HlpCmd,      0);
            KbndSet(Key_A_F1, FindText,    0);
            KbndSet(Key_C_F1, FindAgain,   0);
            KbndSet(Key_P,    Print,       0);
            KbndSet(Key_S_P,  Print,       0);
            KbndSet(Key_C_D,  ToggleDebug, 0);
            KbndSet(Key_S,    DoSortSubject, 0);
            KbndSet(Key_S_S,  DoSortSubject, 0);
            break;
        case KIL_SUBJECTS :
            KbndClr(Key_A_F );
            KbndClr(Key_A_C );
            KbndClr(Key_A_S );
            KbndClr(Key_A_E );
            KbndClr(Key_A_H );
            KbndClr(Key_A_F1);
            KbndClr(Key_C_F1);
            KbndClr(Key_P   );
            KbndClr(Key_S_P );
            KbndClr(Key_C_D );
            KbndClr(Key_S   );
            KbndClr(Key_S_S );
            break;
        case SEL_ARTICLES :
            KbndSet(Key_A_F, FilCmd,    0);   /* standard options */
            KbndSet(Key_A_C, CmdCmd,    0);
            KbndSet(Key_A_S, SetCmd,    0);
            KbndSet(Key_A_E, EdtCmd,    0);
            KbndSet(Key_A_H, HlpCmd,    0);
            KbndSet(Key_K,   AddKill,   0);  /* shortcut keys */
            KbndSet(Key_S_K, AddKill,   0);
            KbndSet(Key_F,   FindText,  0);
            KbndSet(Key_S_F, FindText,  0);
            KbndSet(Key_A,   FindAgain, 0);
            KbndSet(Key_S_A, FindAgain, 0);
            KbndSet(Key_A_R, Rotate,    0);
            KbndSet(Key_N,   Next,      0);
            KbndSet(Key_S_N, Next,      0);
            KbndSet(Key_B,   Back,      0);
            KbndSet(Key_S_B, Back,      0);
            KbndSet(Key_P,   Print,     0);
            KbndSet(Key_S_P, Print,     0);
            KbndSet(Key_R,   Reply,     0);
            KbndSet(Key_S_R, Reply,     0);
            KbndSet(Key_S,   SaveAs,    0);
            KbndSet(Key_S_S, SaveAs,    0);
            KbndSet(Key_T,   Thread,    0);
            KbndSet(Key_S_T, Thread,    0);
            KbndSet(Key_C_D, ToggleDebug, 0);
            break;
        case KIL_ARTICLES :
            KbndClr(Key_A_F);
            KbndClr(Key_A_C);
            KbndClr(Key_A_S);
            KbndClr(Key_A_E);
            KbndClr(Key_A_H);
            KbndClr(Key_K  );
            KbndClr(Key_S_K);
            KbndClr(Key_F  );
            KbndClr(Key_S_F);
            KbndClr(Key_A  );
            KbndClr(Key_S_A);
            KbndClr(Key_A_R);
            KbndClr(Key_N  );
            KbndClr(Key_S_N);
            KbndClr(Key_B  );
            KbndClr(Key_S_B);
            KbndClr(Key_R  );
            KbndClr(Key_S_R);
            KbndClr(Key_S  );
            KbndClr(Key_S_S);
            KbndClr(Key_T  );
            KbndClr(Key_S_T);
            KbndClr(Key_P  );
            KbndClr(Key_S_P);
            KbndClr(Key_C_D);
            break;
    }
}

VOID CTYP FilCmd(NOARG)
{
    MenuSystem(1);
}

VOID CTYP CmdCmd(NOARG)
{
    MenuSystem(2);
}

VOID CTYP SetCmd(NOARG)
{
    MenuSystem(3);
}

VOID CTYP EdtCmd(NOARG)
{
    MenuSystem(4);
}

VOID CTYP HlpCmd(NOARG)
{
    MenuSystem(5);
}

VOID CTYP AddKill(NOARG)
{
    ChrT Filter[68];
    ChrT Global[2] = { "N" };
    ChrT KilledText[256];
    WndT KillWnd;
    IntT j;

    for (j = 0; j < (IntT)strlen(SelPtr); j++)
        if (SelPtr[j] == ' ' || SelPtr[j] == 0xFB)
            break;

    strcpy(KilledText, SelPtr + j + 1);

    for (j = 0; j < 67; j++)
        Filter[j] = '*';
    if (VidWid <= 80) {
        Filter[VidWid - 24] = '\0';
        if ((IntT)strlen(KilledText) > VidWid - 24)
            KilledText[VidWid - 24] = '\0';
    }
    else  {
        Filter[j] = '\0';
        if (strlen(KilledText) > 66)
            KilledText[65] = '\0';
    }
    KillWnd = WpopUp(CNT_HOR, 6, 0, 9, VidWid <= 80 ? 71 : 82, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
        FixShadow();
        Wprts(1, 1, ColText(COL_ENTRY), "Global Killfile? ");
        Wprts(2, 1, ColText(COL_ENTRY), "Killed text: ");
        EntDef(ColText(COL_ENTRY), ColMBar(COL_ENTRY), 2);
            EntFld(1, 18, Global,     "Y",     FLD_TRM, 1, FLD_CHG, NULL, HLP_CMD_KILL_GLOBAL);
            EntFld(2, 14, KilledText, Filter,  FLD_TRM, 2, FLD_CHG, NULL, HLP_CMD_KILL_TEXT);
        j = EntGet(2);
        if (j != W_ESCPRESS)
            UpdateKillfile(Global, KilledText);
    Wactiv(KillWnd);
    Wclose();
}

VOID UpdateKillfile(ChrP Global, ChrP Killed)
{
    FILE *ioOutput;
    ChrT temp[COMBUFSIZE];

    if (stricmp(Global, "N") == 0)
        sprintf(BuildLine, "%s.%s", Root, CurGroup);
    else
        sprintf(BuildLine, "%s", Root);
    PrtStatus(BuildLine);
    sprintf(temp, "%s.Kil", Newsrc);
    PrtStatus(temp);
    CheckPath(BuildLine, temp);
    PrtStatus(BuildLine);
    if ((ioOutput = fopen(BuildLine, "a+")) != NULL) {
        fprintf(ioOutput, "%s\n", Killed);
        fclose(ioOutput);
    }
}

VOID CTYP Back(NOARG)
{
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
    KquePut(Key_Ent);        /* 'Enter' to leave article         */
    ArtState = AR_BACK;      /* Set flag to get one article back */
}

VOID CTYP Backup(NOARG)
{
    KquePut(Key_Esc);
    KquePut(Key_Esc);
    KquePut(Key_Esc);
}

VOID CTYP CapAll(NOARG)
{
    IntT j;
    LngT Hold;
    ChrT temp[15];

    if (Connected) {
        if (CmdMode == MOD_GROUPS) {
            CmdMode = MOD_SUBJECTS;
            strcpy(CurGroup, MenuName[SelNdx] + 2);
            RequestSubjects();
            sprintf(temp, "%s.Lst", Newsrc);
            ReadSubjectMenu(temp);
            CmdMode = MOD_GROUPS;
        }
        if (MemMBlk(MOD_SUBJECTS) != NULL) {
            DisplayProgress(1, FirstArticle, LastArticle);
            for (j = 0; j < MemItms(MOD_SUBJECTS); j++) {
                sscanf(SubjectName[j], "%s", CurArt);       /* get current article as a string */
                sscanf(SubjectName[j], "%ld", &Hold);       /* then get it for the check array */
                if (RequestArticles() == UNKERROR)
                    break;
                DisplayProgress(2, Hold, 0L);
            }
            PrtStatus("All articles retrieved and stored...");
            DisplayProgress(3, 0L, 0L);
        }
        else 
            MessageWindow(" Subject list not loaded.", HLP_DEBUG);
    }
    else
        MessageWindow(" Unable to process command while off-line.", HLP_DEBUG);
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
}

VOID CTYP CapNew(NOARG)
{
    IntT j;
    LngT Hold;
    ChrT temp[15];

    if (Connected) {
        if (CmdMode == MOD_GROUPS) {
            CmdMode = MOD_SUBJECTS;
            strcpy(CurGroup, MenuName[SelNdx] + 2);
            RequestSubjects();
            sprintf(temp, "%s.Lst", Newsrc);
            ReadSubjectMenu(temp);
            CmdMode = MOD_GROUPS;
        }
        if (MemMBlk(MOD_SUBJECTS) != NULL) {
            DisplayProgress(1, FirstArticle, LastArticle);
            for (j = 0; j < MemItms(MOD_SUBJECTS); j++) {
                sscanf(SubjectName[j], "%s", CurArt);
                sscanf(SubjectName[j], "%ld", &Hold);
                if (Hold >= GrpLst(GrpIdx(SelNdx)))
                    if (RequestArticles() == UNKERROR)
                        break;
                DisplayProgress(2, Hold, 0L);
            }
            PrtStatus("All articles retrieved and stored...");
            DisplayProgress(3, 0L, 0L);
        }
        else 
            MessageWindow(" Subject list not loaded.", HLP_DEBUG);
    }
    else
        MessageWindow(" Unable to process command while off-line.", HLP_DEBUG);
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
}

VOID CTYP FindText(NOARG)
{
    ChrT Filter[81];
    ChrT HoldSearch[81];
    IntT j;
    WndT SearchWnd;

    if (UsingMenu == FALSE) {
        KbndIdle(NULL);
        switch(CmdMode) {                   /* turn off hot key access */
            case MOD_GROUPS :
                KeySelection(KIL_GROUPS);
                break;
            case MOD_SUBJECTS :
                KeySelection(KIL_SUBJECTS);
                break;
        }
    }
    for (j = 0; j < 80; j++)
        Filter[j] = '*';
    if (VidWid <= 80)
        Filter[VidWid - 10] = '\0';
    else 
        Filter[j] = '\0';
    strcpy(HoldSearch, SearchStr);
    SearchWnd = WpopUp(CNT_HOR, 6, 0, 9, VidWid <= 80 ? 71 : 82, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
        FixShadow();
        Wprts(1, 1, ColText(COL_ENTRY), "For what art thou seeking?");
        EntDef(ColText(COL_ENTRY), ColMBar(COL_ENTRY), 1);
            EntFld(2, 1, HoldSearch, Filter, FLD_TRM, 1, FLD_CHG, NULL, 0);
        j = EntGet(1);
    Wactiv(SearchWnd);
    Wclose();
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
    else {
        KbndIdle(DisplayTime);
        switch(CmdMode) {                   /* turn hot key access back on */
            case MOD_GROUPS :
                KeySelection(SEL_GROUPS);
                break;
            case MOD_SUBJECTS :
                KeySelection(SEL_SUBJECTS);
                break;
        }
    }
    if (j != ERR_ARG) {
        strcpy(SearchStr, HoldSearch);
        if (strlen(SearchStr) > 0)
            SearchText(0);
    }
}

VOID CTYP FindAgain(NOARG)
{
    if (strlen(SearchStr) == 0)
        FindText();
    else {
        SearchText(SelNdx);
        if (UsingMenu) {
            KquePut(Key_Esc);
            KquePut(Key_Esc);
        }
    }
}

VOID CTYP Next(NOARG)
{
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
    KquePut(Key_Ent);        /* 'Enter' to leave article         */
    ArtState = AR_NEXT;      /* Set flag to get the next article */
}

/* eventually want to add a choice of print ports, for now, use lpt1: */
VOID CTYP Print(NOARG)
{
    IntT j;

    switch (CmdMode) {
        case MOD_GROUPS : 
            PrtStatus("Printing Group List to PRN:...");
            lprints("-*-*-*-*-*[ Subscribed Groups ]*-*-*-*-*-\n");
            for (j = 0; j < MemItms(MOD_GROUPS); j++)
                if (GrpSubd(GrpIdx(j))) {
                    SpinProp(PROPS);
                    DisplayTime();
                    lprints(GrpNam(j) + 2);
                    lprints("\n");
                }
            lprints("\n-*-*-*-*-*[ Unsubscribed Groups ]*-*-*-*-*-\n");
            for (j = 0; j < MemItms(MOD_GROUPS); j++)
                if (!GrpSubd(GrpIdx(j))) {
                    SpinProp(PROPS);
                    DisplayTime();
                    lprints(GrpNam(j) + 2);
                    lprints("\n");
                }
            PrtStatus("Group List printed...");
            break;
        case MOD_SUBJECTS :
            PrtStatus("Printing Subject List to PRN:...");
            lprints("-*-*-*-*-*[ Subject List ]*-*-*-*-*-\n");
            for (j = 0; j < MemItms(MOD_SUBJECTS); j++) {
                SpinProp(PROPS);
                DisplayTime();
                lprints(SubjectName[j]);
                lprints("\n");
            }
            PrtStatus("Subject List printed...");
            break; 
        case MOD_ARTICLES :
            PrtStatus("Printing current article to PRN:...");
            for (j = 0; j < MemItms(MOD_ARTICLES); j++) {
                SpinProp(PROPS);
                DisplayTime();
                lprints(ArticleLine[j]);
                lprints("\n");
            }
            PrtStatus("Article printed (well, go get it!)...");
            break;
    }
    PrtStatusBar('Г');
    ReleaseQueue();
}

VOID CTYP Post(NOARG)
{
    KquePut(Key_Esc);        /* leave this menu and post a message */
    KquePut(Key_Esc);
    KquePut(Key_Esc);
    SubState = SB_POST;
}

VOID CTYP RegenSubjects(NOARG)
{
    SubState = SB_REGEN;
    KquePut(Key_Esc);
    KquePut(Key_Esc);
    KquePut(Key_Esc);
}

VOID CTYP ReleaseQueue(NOARG)
{
    union REGS inregs, outregs;

    inregs.x.ax = 0x5D09;
    int86(0x21, &inregs, &outregs);
}

VOID CTYP Reply(NOARG)
{
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
    PostArticle(PST_REPLY);
}

VOID CTYP Rotate(NOARG)
{
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
    KquePut(Key_Ent);        /* 'Enter' to leave article */
    KquePut(Key_Up);         /* move up one to reread same article */
    KquePut(Key_Ent);        /* 'Enter' to read article */
    ArtState = AR_ROT13;     /* set mode to rot-13 to convert article */
}

VOID CTYP Save(NOARG)
{
    IntT j;

    CheckPath(Download, CurArt);
    if ((ArticleList = fopen(BuildLine, "a")) == NULL) {
        sprintf(Message, " Unable to access %s!", BuildLine);
        MessageWindow(Message, HLP_SAVACCESS);
        ComState = ST_NONE;
    }
    else {
        sprintf(Message, "Saving Message %s...", CurArt);
        PrtStatus(Message);
        for (j = 0; j < MemItms(MOD_ARTICLES); j++) {
            fputs(ArticleLine[j], ArticleList);
            fputc('\n', ArticleList);
        }
        fclose(ArticleList);
        sprintf(Message, "Message %s saved as %s...", CurArt, BuildLine);
        PrtStatus(Message);
    }
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
}

VOID CTYP SaveAs(NOARG)
{
    ChrT SaveFile[81];
    ChrT Filter[81];
    IntT CantSave = FALSE;
    IntT j;
    WndT SaveWnd;

    for (j = 0; j < 80; j++)
        Filter[j] = 'F';
    if (VidWid <= 80)
        Filter[VidWid - 10] = '\0';
    else 
        Filter[j] = '\0';

    CheckPath(Download, CurArt);
    strcpy(SaveFile, BuildLine);
    KbndIdle(NULL);
    KeySelection(KIL_ARTICLES);
    SaveWnd = WpopUp(CNT_HOR, 6, 0, 9, VidWid <= 80 ? 73 : 84, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
        FixShadow();
        Wprts(1, 1, ColText(COL_ENTRY), "Enter the path and filename to save this article as:");
        EntDef(ColText(COL_ENTRY), ColMBar(COL_ENTRY), 1);
            EntFld(2, 1, SaveFile, Filter, FLD_UPR|FLD_TRM, 1, FLD_CHG, NULL, 0);
        j = EntGet(1);
        if (j == ERR_ARG && TcxlErr == W_ESCPRESS) {
            MessageWindow(" Save Article: Abort!", HLP_SAVABORT);
            CantSave = TRUE;
        }
    Wactiv(SaveWnd);
    Wclose();
    KbndIdle(DisplayTime);
    KeySelection(SEL_ARTICLES);
    if (CantSave == FALSE) {
        if ((ArticleList = fopen(SaveFile, "a")) == NULL) {
            sprintf(Message, " Unable to access %s!", SaveFile);
            MessageWindow(Message, HLP_SAVACCESS);
            ComState = ST_NONE;
        }
        else {
            sprintf(Message, "Saving Message %s...", CurArt);
            PrtStatus(Message);
            for (j = 0; j < MemItms(MOD_ARTICLES); j++) {
                fputs(ArticleLine[j], ArticleList);
                fputc('\n', ArticleList);
            }
            fclose(ArticleList);
            sprintf(Message, "Message %s saved as %s...", CurArt, SaveFile);
            PrtStatus(Message);
        }
    }
    if (UsingMenu) {
        KquePut(Key_Esc);
        KquePut(Key_Esc);
    }
}

VOID CTYP SearchText(IntT StartPlace)
{
    IntT QueueWait = 0;

    sprintf(Message, "Searching for %s...", SearchStr);
    PrtStatus(Message);
    Message[0] = '\0';
    switch (SearchType) {
        case SEARCH_GROUP :
            QueueWait = StartPlace + 1;
            while (MenuName[QueueWait] != NULL)
                if (strstr(MenuName[QueueWait++], SearchStr) != NULL) {
                    strcpy(Message, MenuName[QueueWait - 1]);
                    MemICur(MOD_GROUPS) = QueueWait - 2;
                    LoopGroup = TRUE;
                    KquePut(Key_Esc);
                    break;
                }
            break;

        case SEARCH_SUBJECT : 
            QueueWait = StartPlace + 1;
            while (SubjectName[QueueWait] != NULL)
                if (strstr(SubjectName[QueueWait++], SearchStr) != NULL) {
                    strcpy(Message, SubjectName[QueueWait - 1]);
                    MemICur(MOD_SUBJECTS) = QueueWait - 2;
                    LoopSubject = TRUE;
                    KquePut(Key_Esc);
                    break;
                }
            break;
    }
    if (strstr(Message, SearchStr) != NULL) {
        sprintf(BuildLine, "Search string found! [%s]", Message);
        PrtStatus(BuildLine);
    }
    else
        PrtStatus("Unable to find string");
}

VOID CTYP Shell(NOARG)
{
    IntT SwapErr;
    ChrT ExecErr;
    VcelP TempWin;
    ChrP CommandShell;

    TempWin = Wsave(0, 0, VidDep - 1, VidWid - 1);
    sprintf(Message, "%s\\Metal.Swp", TempDir);
    VcurHid(1);
    CommandShell = getenv("COMSPEC");
    PrtStatus(CommandShell);
    SwapErr = swap(CommandShell, "/c Command", &ExecErr, Message);
    if (SwapErr != SWAP_OK) {
        sprintf(Message, "%s /c Command", CommandShell);
        if (system(Message) == -1)
            MessageWindow(" Unable to load the Command Processor!", HLP_COMMAND);
    }
    VcurHid(0);
    Wrestore(TempWin);
}

VOID CTYP ShowAll(NOARG)
{
}

VOID CTYP ShowDead(NOARG)
{
}

VOID CTYP ShowGrpStat(NOARG)
{
    WndT StatWnd;

    KbndIdle(NULL);
    KeySelection(KIL_GROUPS);
    StatWnd = WpopUp(CNT_HOR, 6, 0, 9, VidWid <= 80 ? 73 : 84, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
        FixShadow();
        sprintf(Message, "You are %ssubscribed to %s.", GrpSubd(GrpIdx(SelNdx)) ? "" : "not ", GrpNam(GrpIdx(SelNdx)));
        Wprts(1, 1, ColText(COL_ENTRY), Message);
        sprintf(Message, "%ld was the last message read.", GrpLst(GrpIdx(SelNdx)));
        Wprts(2, 1, ColText(COL_ENTRY), Message);
        sprintf(Message, "This group is %spostable%s.", 
            GrpPost(GrpIdx(SelNdx)) ? "" : "not ",
            GrpModr(GrpIdx(SelNdx)) ? " and moderated" : "");
        Wprts(3, 1, ColText(COL_ENTRY), Message);
    KeyTime(27);
    Wactiv(StatWnd);
    Wclose();
    KbndIdle(DisplayTime);
    KeySelection(SEL_GROUPS);
}

VOID CTYP ShowNew(NOARG)
{
}

VOID CTYP ShowSubs(NOARG)
{
}

VOID CTYP ShowUnSubs(NOARG)
{
}

VOID CTYP Subscribe(NOARG)
{
    if (!GrpSubd(GrpIdx(SelNdx))) {
        SubOn(GrpIdx(SelNdx));
        ModSubs = TRUE;
        sprintf(Message, " Subscribed to: %s", GrpNam(GrpIdx(SelNdx)) + 2);
        MessageWindow(Message, HLP_GRPSUB);
    }
}

VOID CTYP Thread(NOARG)
{
    MessageWindow(" This thread has unraveled.", HLP_DEBUG);
}

VOID CTYP ToggleDebug(NOARG)
{
    if (DebugStatus == TRUE) {
        Wactiv(DebugWnd);
        Wclose();
    }
    DebugStatus = !DebugStatus;
    if (DebugStatus == TRUE)
        DebugWnd = Wopen(1, 0, VidDep - 2, VidWid - 1, BOX_SPA, WHITE|_BLACK, WHITE|_BLACK);
}

VOID CTYP ToggleKill(NOARG)
{
    KquePut(Key_Esc);
    KquePut(Key_Esc);
    if (KillArticle == FALSE) {
        MessageWindow(" Articles will now be KILLED!", HLP_ARTKILL);
        KillArticle = TRUE;
    }
    else {
        MessageWindow(" Articles will now be SAVED!", HLP_ARTSAVE);
        KillArticle = FALSE;
    }
}

VOID CTYP UnSubscribe(NOARG)
{
    
    if (GrpSubd(GrpIdx(SelNdx))) {
        SubOff(GrpIdx(SelNdx));
        ModSubs = TRUE;
        sprintf(Message, " Unsubscribed from: %s", GrpNam(GrpIdx(SelNdx)) + 2);
        MessageWindow(Message, HLP_GRPUNSUB);
    }
}

VOID CTYP EditSite(NOARG)
{
    WndT SiteEdit;

    SiteEdit = WpopUp(CNT_CNT, 0, 0, 7, 58, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0, 1, ColText(COL_ENTRY), "Site Name: ллллллллллллллллллллллллллллллллллллллллллллл");
    Wprts(1, 1, ColText(COL_ENTRY), "Host IP Address: ллллллллллллллл             Socket: 119");
    Wprts(2, 1, ColText(COL_ENTRY), "Killfile Name: лллллллллллл           AutoList Groups: л");
    Wprts(3, 1, ColText(COL_ENTRY), "Master Newsgroup Filename: лллллллллллл                 ");
    Wprts(4, 1, ColText(COL_ENTRY), "Site Base Directory: ллллллллллллллллллллллллллллллллллл");
    Wprts(5, 1, ColText(COL_ENTRY), "Temporary Directory: ллллллллллллллллллллллллллллллллллл");
    Wprts(6, 1, ColText(COL_ENTRY), "Save File Directory: ллллллллллллллллллллллллллллллллллл");
    Wprts(7, 1, ColText(COL_ENTRY), "AutoRead: лллллллллллллллллллллллллллллллллллллллллллллл");
    KeyWait();
    Wactiv(SiteEdit);
    Wclose();
}

VOID CTYP EditSysInfo(NOARG)
{
    WndT SysEdit;

    SysEdit = WpopUp(CNT_CNT, 0, 0, 2, 47, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0, 1, ColText(COL_ENTRY), "IP Address: ллллллллллллллл                   ");
    Wprts(1, 1, ColText(COL_ENTRY), "Prefered Editor: ллллллллллллллллллллллллллллл");
    Wprts(2, 1, ColText(COL_ENTRY), "Reply Marker: лллллллллл                      ");
    KeyWait();
    Wactiv(SysEdit);
    Wclose();
}

VOID CTYP EditUserInfo(NOARG)
{
    WndT UserEdit;

    UserEdit = WpopUp(CNT_CNT, 0, 0, 3, 62, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0, 1, ColText(COL_ENTRY), "Username: ллллллллллллллллллллллллллллллллллллллллллллллллллл");
    Wprts(1, 1, ColText(COL_ENTRY), "Full Name: лллллллллллллллллллллллллллллллллллллллллллллллллл");
    Wprts(2, 1, ColText(COL_ENTRY), "E-Mail Gateway: ллллллллллллллллллллллллллллллллллллллллллллл");
    Wprts(3, 1, ColText(COL_ENTRY), "Organization: ллллллллллллллллллллллллллллллллллллллллллллллл");
    KeyWait();
    Wactiv(UserEdit);
    Wclose();
}

VOID CTYP EditSigs(NOARG)
{
    WndT SigEdit;

    SigEdit = WpopUp(CNT_CNT, 0, 0, 3, 55, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0, 1, ColText(COL_ENTRY), "Signature Path: лллллллллллллллллллллллллллллллллллллл");
    Wprts(1, 1, ColText(COL_ENTRY), "Group Name: лллллллллллллллллллллллллллллллллллллллллл");
    Wprts(2, 1, ColText(COL_ENTRY), "Associated Signature Filename: лллллллллллл           ");
    Wprts(3, 1, ColText(COL_ENTRY), "Default Signature Filename: лллллллллллл              ");
    KeyWait();
    Wactiv(SigEdit);
    Wclose();
}

VOID CTYP EditConfig(NOARG)
{
    WndT ConfigEdit;
    ChrT warn[1], sort[1], kill[1], desk[1];

    ConfigEdit = WpopUp(CNT_CNT, 0, 0, 3, 21, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0, 1, ColText(COL_ENTRY), "[ ] Warning   ьььььь");
    Wprts(1, 1, ColText(COL_ENTRY), "[ ] Sort      ьььььь");
    Wprts(2, 1, ColText(COL_ENTRY), "[ ] Delete    ьььььь");
    Wprts(3, 1, ColText(COL_ENTRY), "Desktop Character: ь");
    EntDef(ColText(COL_ENTRY), ColMBar(COL_ENTRY), 7);
    EntFld(0,  1, warn, "'['< >']'", FLD_NUL, 1, FLD_CHG, OptionsCheck, 0);
    EntFld(1,  1, sort, "'['< >']'", FLD_NUL, 2, FLD_CHG, OptionsCheck, 0);
    EntFld(2,  1, kill, "'['< >']'", FLD_NUL, 3, FLD_CHG, OptionsCheck, 0);
    EntFld(3, 20, desk, "?",         FLD_NUL, 4, FLD_CHG, NULL, 0);
    EntGet(1);
    KeyWait();
    Wactiv(ConfigEdit);
    Wclose();
}

IntT CTYP OptionsCheck(ChrP b)
{
    b[0] = ' ';
    switch (EctlTag) {
        case 1 : 
            HaveGroups = !HaveGroups;
            if (!HaveGroups) b[0] = 'ћ';
            break;
        case 2 : 
            SortMenus = !SortMenus;
            if (SortMenus) b[0] = 'ћ';
            break;
        case 3 : 
            KillArticle = !KillArticle;
            if (KillArticle) b[0] = 'ћ';
            break;
        case 4 : 
            ViewSubs = !ViewSubs;
            if (ViewSubs) b[0] = 'ћ';
            break;
    }
    return (0);
}

VOID CTYP EditColors(NOARG)
{
    /* color bar across bottom and right side */
    /* window examples on left side */
    /* what can be changed right of windows and left of colors */
    /* tab to move between */
/*
     File  Commands                    Desktop            ллл
           Kill                        Status Bar         ллл
           Find                        Spin Char          ллл
                  Group   Highlight    Time               ллл
                  Subject Highlight    Site Window        ллл
                  Article Highlight    Site Bar           ллл
                  Help    Highlight    Group Window       ллл
                                       Group Bar          ллл
                                       Subject Window     ллл
                                       Subject Bar        ллл
                                       Article Window     ллл
                                       Article Bar        ллл
                                       Help Window        ллл
                                       Help Bar           ллл
                                       Help Highlight     ллл
             лллллллллллллллллллллллллллллллллллллллллллллллл

*/
}

VOID CTYP Index(NOARG)
{
    HlpAdd(HLP_INDEX);
    HlpGet();
    HlpPop();
}

VOID CTYP Disclaimer(NOARG)
{
    HlpAdd(HLP_WARNING);
    HlpGet();
    HlpPop();
}

VOID CTYP Catalog(NOARG)
{
    HlpAdd(HLP_CATALOG);
    HlpGet();
    HlpPop();
}

VOID CTYP AboutMetal(NOARG)
{
    HlpAdd(HLP_ABOUT);
    HlpGet();
    HlpPop();
}

VOID CTYP DoSortSubject(NOARG)
{
    IntT Subject = ONNNTP;
    IntT NumFiles = 0;
    ChrT temp[15];

    FormatSubject();
    NumFiles = SplitSubject();
    SortSubject(NumFiles);
    BuildSortedList(NumFiles);
    BuildSubject(NumFiles);
    if (MemMBlk(MOD_SUBJECTS) != NULL) {
        if (MemABlk(MOD_SUBJECTS) != NULL) {
            free(MemABlk(MOD_SUBJECTS));
            MemALen(MOD_SUBJECTS) = 0;
        }
        free(MemMBlk(MOD_SUBJECTS));
        MemMLen(MOD_SUBJECTS) = 0;
    }
    sprintf(temp, "%s.Lst", Newsrc);
    if (ReadSubjectMenu(temp) == TRUE)
        Subject = INMEMORY;
    LoopSubject = TRUE;
    MemICur(MOD_SUBJECTS) = -1;
    KquePut(Key_Esc);
}

