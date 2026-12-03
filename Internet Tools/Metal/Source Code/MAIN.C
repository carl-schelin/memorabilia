/* []---------------------------------------------------------------------[] */
/* |         Main.c: Main module and primary access to articles.           | */
/* |                                                                       | */
/* |               The Main.c source code and concepts are                 | */
/* |      Copyright (C) 1992 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __MAIN__

#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <TcxlCod.H>
#include <TcxlHlp.H>
#include <TcxlInp.H>
#include <TcxlSel.H>
#include <TcxlWin.H>

#include "Main.H"

VOID ResolveCommandline(NOARG);
VOID InitDeskTop(NOARG);          /* create the desktop                      */
IntT GetSites(NOARG);             /* select the site to view                 */
VOID AttemptConnect(NOARG);       /* try to establish a session with server  */
VOID Disconnect(NOARG);           /* close connection and save updated files */
VOID CleanUp(NOARG);

IntT main(IntT argc, ChrP argv[])
{
    IntT j;

    printf(PROGNAME " - Copyright (C) 1992-1995 by Carl Schelin, All rights reserved.\n");
    if (argc > 1)
        for (j = 0; j < argc; j++) {
            if (stricmp(argv[j], "Macro") == 0)
                Macro = TRUE;
            if (stricmp(argv[j], "Debug") == 0)
                DebugStatus = TRUE;
            if (stricmp(argv[j], "Log") == 0) {
                LogErrors = TRUE;
                if ((ErrorLog = fopen("Metal.Log", "a")) == NULL)
                    LogErrors = FALSE;
            }
        }
    ResolveCommandline();
    TcxlMouOff();
    TcxlInit();
    InitDeskTop();
    while (Running) {
        if (GetSites() != ERR_ARG) {
            AttemptConnect();
            while (Reading)
                GetGroups();
            Disconnect();
        }
        else 
            Running = FALSE;
    }
    CleanUp();
    return EXIT_SUCCESS;
}

VOID ResolveCommandline(NOARG)
{
    if (LogErrors)
        fprintf(ErrorLog, "Session started: %s-%s\n", SysDate(5), SysTime(0));
    if (LoadConfig("Metal.Ini") == FALSE) {
        PrtStatus("Unable to load the config file...");
        KeyTime(27);
        printf("Unable to load the config file...");
        if (LogErrors == TRUE)
            fclose(ErrorLog);
        exit(1);
    }
    if (Macro == TRUE)
        if (LoadMacro("Metal.Mac") == FALSE) {
            PrtStatus("Unable to load the macro file...");
            KeyTime(27);
            if (LogErrors == TRUE)
                fclose(ErrorLog);
            exit(1);
        }
        else 
            PrtStatus("Macro file open, starting Macro mode...");
}

VOID InitDeskTop(NOARG)
{
    ChrP Data;

    VcurHid(0);
    ColText(COL_DESKTOP) = WHITE|_BLUE;
    ColHLit(COL_DESKTOP) = DGREY|_BLACK;
    ColText(COL_STATUS) = BLACK|_LGREY;
    ColHLit(COL_STATUS) = RED|_LGREY;
    ColText(COL_TIME) = BLACK|_LGREY;
    ColText(COL_SITE) = WHITE|_BLUE;
    ColMBar(COL_SITE) = BLACK|_LGREY;
    ColText(COL_GROUP) = WHITE|_BLUE;
    ColMBar(COL_GROUP) = BLACK|_LGREY;
    ColText(COL_SUBJECT) = WHITE|_MAGENTA;
    ColMBar(COL_SUBJECT) = RED|_LGREY;
    ColText(COL_ARTICLE) = LCYAN|_BLACK;
    ColMBar(COL_ARTICLE) = BLUE|_LGREY;
    ColText(COL_HELP) = WHITE|_RED;
    ColMBar(COL_HELP) = BLUE|_LGREY;
    ColHLit(COL_HELP) = WHITE|_GREEN;
    ColText(COL_MENU) = BLACK|_LGREY;
    ColMBar(COL_MENU) = WHITE|_BLUE;
    ColHLit(COL_MENU) = RED|_LGREY;
    ColText(COL_POPUP) = WHITE|_GREEN;
    ColMBar(COL_POPUP) = BLUE|_LGREY;
    ColHLit(COL_POPUP) = LMAGENTA|_GREEN;
    ColText(COL_ENTRY) = WHITE|_BLUE;
    ColMBar(COL_ENTRY) = BLUE|_LGREY;
    DTChar = 0xB0;

    if ((Data = GetConfig("[config]", "desktop")) != NULL)
        ColText(COL_DESKTOP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "shadow")) != NULL)
        ColHLit(COL_DESKTOP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "status")) != NULL)
        ColText(COL_STATUS) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "spin")) != NULL)
        ColHLit(COL_STATUS) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "time")) != NULL)
        ColText(COL_TIME) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "site")) != NULL)
        ColText(COL_SITE) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "sitebar")) != NULL)
        ColMBar(COL_SITE) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "group")) != NULL)
        ColText(COL_GROUP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "groupbar")) != NULL)
        ColMBar(COL_GROUP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "subject")) != NULL)
        ColText(COL_SUBJECT) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "subjectbar")) != NULL)
        ColMBar(COL_SUBJECT) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "article")) != NULL)
        ColText(COL_ARTICLE) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "articlebar")) != NULL)
        ColMBar(COL_ARTICLE) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "help")) != NULL)
        ColText(COL_HELP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "helpbar")) != NULL)
        ColMBar(COL_HELP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "helpxref")) != NULL)
        ColHLit(COL_HELP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "menu")) != NULL)
        ColText(COL_MENU) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "menubar")) != NULL)
        ColMBar(COL_MENU) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "menuxref")) != NULL)
        ColHLit(COL_MENU) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "popup")) != NULL)
        ColText(COL_POPUP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "popbar")) != NULL)
        ColMBar(COL_POPUP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "popxref")) != NULL)
        ColHLit(COL_POPUP) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "entry")) != NULL)
        ColText(COL_ENTRY) = (AtrT)atoi(Data);
    if ((Data = GetConfig("[config]", "entryfield")) != NULL)
        ColMBar(COL_ENTRY) = (AtrT)atoi(Data);

    if (GetConfig("[config]", "delete") != NULL)
        KillArticle = FALSE;
    if ((Data = GetConfig("[config]", "timezone")) != NULL)
        tzname[0] = Data;
    if ((Data = GetConfig("[config]", "dtchar")) != NULL)
        DTChar = (ChrT)atoi(Data);

    MenuBar = Wopen(0, 0, 0, VidWid - 11, BOX_SPA, ColText(COL_MENU), ColText(COL_MENU));
    TimeBar = Wopen(0, VidWid - 10, 0, VidWid - 1, BOX_SPA, ColText(COL_TIME), ColText(COL_TIME));
    WsetFil(DTChar);
    DeskTop = Wopen(1, 0, VidDep - 2, VidWid - 1, BOX_SPA, ColText(COL_DESKTOP), ColText(COL_DESKTOP));
    WsetFil(0x20);
    StatusLine = Wopen(VidDep - 1, 0, VidDep - 1, VidWid - 1, BOX_SPA, ColText(COL_STATUS), ColText(COL_STATUS));
    if (DebugStatus)
        DebugWnd = Wopen(1, 0, VidDep - 2, VidWid - 1, BOX_SPA, WHITE|_BLACK, WHITE|_BLACK);
    Refresh();
    KbndIdle(DisplayTime);
    HlpDef("Metal.Hlp", Key_F1, ColText(COL_HELP), ColText(COL_HELP), 
      ColText(COL_HELP), ColHLit(COL_HELP), ColMBar(COL_HELP), BOX_SPA, 
      FixShadow);
    HlpWind(VidDep / 2 - 10, VidWid / 2 - 30, VidDep / 2 + 10, VidWid / 2 + 30, BOX_SPA);
    if (GetConfig("[config]", "warning") == NULL && Macro == FALSE) {
        HlpSet(HLP_WARNING);
        HlpGet();
        HlpSet(HLP_DISCLAIMER);
        HlpGet();
    }
    HlpSet(HLP_MAIN);
}

VOID CleanUp(NOARG)
{
    KbndClr(Key_A_F);
    ClearConfig();
    Wactiv(StatusLine);
    Wclose();
    Wactiv(DeskTop);
    Wclose();
    Wactiv(TimeBar);
    Wclose();
    Wactiv(MenuBar);
    Wclose();
    if (DebugStatus) {
        Wactiv(DebugWnd);
        Wclose();
    }
    VcurHid(0);
    if (LogErrors == TRUE) {
        fprintf(ErrorLog, "Session ended: %s-%s\n\n", SysDate(5), SysTime(0));
        fclose(ErrorLog);
    }
}

/*  read in SITES number of sites from Metal.Ini.  */
IntT GetSites(NOARG)
{                        
    ChrP Data;
    IntT j;
    WndT SiteWin;

    strcpy(MemArt, "Dummy");
    strcpy(MemGroup, "Dummy");
    CmdMode = MOD_SITES;
    PrtStatus("Gathering Site information...");
    Wactiv(DeskTop);
    NumSites = 0;
    SiteLen = 0;
    for (j = 0; j < SITES; j++) {
        Sites[j] = '\0';
        sprintf(Message, "Site%02d", j);
        Data = GetConfig("[sitelabels]", Message);
        if (Data != NULL) {
            Sites[NumSites++] = Data;
            if (strlen(Sites[NumSites-1]) > SiteLen) 
                SiteLen = strlen(Sites[NumSites-1]);
        }
    }
    /* if in macro mode, check macro against available sites */
    /* if not in macro mode, if only 1 site, don't select    */
    /* otherwise, allow selection of sites to connect to     */
    if (Macro == TRUE) {
        for (j = 0; j < NumSites; j++)
            if (stricmp(Sites[j], MacroArray[CurrentMacro]) == 0)
                WhichSite = j;
    }
    else {
        if (NumSites > 0) {
            KeySelection(SEL_SITES);
            HlpSet(HLP_SITES);
            SiteWin = WpopUp(CNT_CNT, 0, 0, 3, 37, BOX_SPA, ColText(COL_SITE), ColText(COL_SITE));
            FixShadow();
            Wprts(1, 1, ColText(COL_SITE), "Select a News Site to read news from");
            j = SelTxt(2, (BytT)(19 - SiteLen / 2), ColMBar(COL_SITE), Sites, 0);
            if (j != ERR_ARG)
                WhichSite = j;
            Wactiv(SiteWin);
            Wclose();
            KeySelection(KIL_SITES);
        }
        else
            j = 0;
    }
    Reading = TRUE;
    return j;
}

VOID AttemptConnect(NOARG)
{
    ChrP Data;
    IntT Socket;
    ChrT HostIP[17];
    IntT WaitConnect = 0;

    sprintf(Message, "Attempting to connect to %s...", Sites[WhichSite]);
    PrtStatus(Message);
    /*  get NNTP address and socket to attach to  */
    Connected = FALSE;
    sprintf(Header, "[%s]", Sites[WhichSite]);
    if ((Data = GetConfig(Header, "root")) == NULL)
        Root[0] = '\0';
    else 
        strcpy(Root, Data);
    if ((Data = GetConfig(Header, "download")) == NULL)
        Download[0] = '\0';
    else 
        strcpy(Download, Data);
    if ((Data = GetConfig(Header, "killfile")) == NULL)
        strcpy(Killfile, "Killfile");
    else 
        strcpy(Killfile, Data);
    if ((Data = GetConfig(Header, "newsrc")) == NULL)
        strcpy(Newsrc, "Newsrc");
    else 
        strcpy(Newsrc, Data);
    if ((Data = GetConfig(Header, "tempdir")) == NULL)
        strcpy(TempDir, ".\\");
    else 
        strcpy(TempDir, Data);
    if (GetConfig(Header, "nolistgroups") != NULL)
        HaveGroups = TRUE;           /* if .ini file says don't list, bypass */
    if (GetConfig(Header, "menusort") == NULL)
        SortMenus = TRUE;
    else
        SortMenus = FALSE;
    if ((Data = GetConfig(Header, "hostip")) == NULL)
        MessageWindow(" Invalid HOSTIP reference", HLP_BADIP);
    else
        strcpy(HostIP, Data);
    if ((Data = GetConfig(Header, "socket")) == NULL)
        MessageWindow(" Invalid SOCKET reference", HLP_BADSOCK);
    else
        Socket = atoi(Data);
    ShowSettings();
    if (Data != NULL) {
        PrtStatus("Cleanup in progress...");
        ViewStats = TRUE;
        SearchStr[0] = '\0';
        NumNew = 0;                           /* Total New Groups           */
        NumDeceased = 0;                      /* Total Dead Groups          */
        NumActive = 0;                        /* Total Groups with Messages */
        NumMsgs = 0L;                         /* Total New Messages         */
        NumUnread = 0L;                       /* Total Unread Messages      */
        MemICur(MOD_NEWSRC) = -1;                /* initialize all counters */
        MemICur(MOD_GROUPS) = -1;
        MemItms(MOD_NEWSRC) = -1;
        MemICur(MOD_SUBJECTS) = -1;
        MemItms(MOD_SUBJECTS) = -1;
        MemICur(MOD_ARTICLES) = -1;
        MemItms(MOD_ARTICLES) = -1;
        ComState = ST_NONE;   /* reset all state flags */
        SubState = SB_NONE;
        ArtState = AR_NONE;
        ErrState = ER_NONE;
        if (MemMBlk(MOD_NEWSRC) != NULL) {      /* initialize all memory */
            free(MemMBlk(MOD_NEWSRC));
            MemMLen(MOD_NEWSRC) = 0;
        }
        if (MemABlk(MOD_NEWSRC) != NULL) {
            free(MemABlk(MOD_NEWSRC));
            MemALen(MOD_NEWSRC) = 0;
        }
        CmdMode = MOD_NEWSRC;
        LoadOldNewsRC();
        if (MemMBlk(MOD_SUBJECTS) != NULL) {
            free(MemMBlk(MOD_SUBJECTS));
            MemMLen(MOD_SUBJECTS) = 0;
        }
        if (MemABlk(MOD_SUBJECTS) != NULL) {
            free(MemABlk(MOD_SUBJECTS));
            MemALen(MOD_SUBJECTS) = 0;
        }
        if (MemMBlk(MOD_ARTICLES) != NULL) {
            free(MemMBlk(MOD_ARTICLES));
            MemMLen(MOD_ARTICLES) = 0;
        }
        if (MemABlk(MOD_ARTICLES) != NULL) {
            free(MemABlk(MOD_ARTICLES));
            MemALen(MOD_ARTICLES) = 0;
        }
        CommLinePtr = CommLineStart; /* start of holding area */
        CommLineEnd = CommLineStart + MAXCOMMLINE; /* end of area */
        Wactiv(DeskTop);

        if (Active) {
            if (InitCom()) {                  /* try to talk to the nntp server */
                PrtStatus("Setting up Socket...");
                if (!SetupSockets(HostIP, Socket)) {
                    MessageWindow(" Can't set up socket. Initialization error", HLP_INITERR);
                    Macro = FALSE; /* Turn off Macro if not connected */
                }
                else {
                    Connected = TRUE;
                    PrtStatus("Waiting for permission...");
                    ComState = ST_ESTABLISH_COMM;
                    ProcessWait();
                    if (Posting == GOODBYE) {
                        PrtStatus("Closing Connection...");
                        Disconnect();
                        Connected = FALSE;
                    }
                }
            }
        }
    }
}

VOID Disconnect(NOARG)
{
    IntT j;
    WndT Response;

    sprintf(Message, "Disconnecting from %s...", Sites[WhichSite]);
    PrtStatus(Message);
    if (Connected) {
        PutComLine("QUIT");
        ComState = ST_QUIT_RESP;
        ProcessWait();
        CloseCom();
        Connected = FALSE;
    }
    /* open as path\newsrc.$$$, save new information, close file */
    /* ren old newsrc file to newsrc.bak */
    /* ren new newsrc.$$$ file to newsrc */
    if (ModSubs == TRUE)
        if (Macro == TRUE) {
            if (stricmp("QUIT", MacroArray[CurrentMacro]) == 0) {
                SaveNewsRC();
            }
        }
        else {
            Response = WpopUp(CNT_CNT, 0, 0, 2, 26, BOX_SPA, ColText(COL_HELP), 
              ColText(COL_HELP));
            FixShadow();
            KbndIdle(NULL);
            Wprts(1, 1, ColText(COL_HELP), "Save the Master File? ");
            j = SelTxt(1, 23, ColMBar(COL_HELP), YesNo, 0);
            if (j == 0)
                SaveNewsRC();
            KbndIdle(DisplayTime);
            Wactiv(Response);
            Wclose();
        }
    PrtStatus("Disconnection Complete...");
}

