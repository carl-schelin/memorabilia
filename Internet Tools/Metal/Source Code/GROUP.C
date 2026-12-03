/* []---------------------------------------------------------------------[] */
/* |        Group.c: Main module and primary access to articles.           | */
/* |                                                                       | */
/* |               The Main.c source code and concepts are                 | */
/* |      Copyright (C) 1992 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __GROUP__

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

/*  check to see if menu list exists on disk, if not, */

VOID GetGroups(NOARG)
{
    IntT j, k;
    WndT GroupWind;
    IntT NumFiles;

    /* if you have connected with the NNTP server, read in the new list of
       groups.  Otherwise, bypass this function and go directly to the 
       already saved menus */

    CmdMode = MOD_GROUPS;
    if (Connected && HaveGroups == FALSE) {
        NumUnread = 0L;        /* clear out already set unread articles */
        NumActive = 0;         /* clear list of groups with mail */
        RequestGroups();
        for (j = 0; j < MemItms(MOD_NEWSRC); j++)
            if (GrpDead(j)) NumDeceased++;
    }
    /* create pre-sort file; sort; kill temp file */
    if (MemItms(MOD_GROUPS) <= 0) {
        FormatGroup();
        if (SortMenus == TRUE) {
            NumFiles = SplitGroup();
            SortGroup(NumFiles);
            BuildSortedGroupList(NumFiles);
            BuildNewGroup(NumFiles);
        }
    }
    PrtStatus("Getting Group Menu...");
    /* read in the existing menus and display them */
    if (ReadGroupMenu() == TRUE) {
        KeySelection(SEL_GROUPS);
        HlpSet(HLP_GBROWSE);
        if (ViewStats && Macro == FALSE) {
            ViewStats = FALSE;
            GroupWind = WpopUp(CNT_CNT, 0, 0, 3, 52, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
                FixShadow();
                Wprts(0, 1, ColText(COL_ENTRY), Sites[WhichSite]);
                sprintf(Message, "Active Groups:   %4d    New Messages: %12ld", NumActive, NumMsgs);
                Wprts(1, 1, ColText(COL_ENTRY), Message);
                sprintf(Message, "New Groups:      %4d    Unread Msgs: %12ld", NumNew, NumUnread);
                Wprts(2, 1, ColText(COL_ENTRY), Message);
                sprintf(Message, "Deceased Groups: %4d    Press any key...", NumDeceased);
                Wprts(3, 1, ColText(COL_ENTRY), Message);
                KeyWait();
            Wactiv(GroupWind);
            Wclose();
        }
        sprintf(Message, "Browsing %d groups...", MemItms(MOD_NEWSRC));
        PrtStatus(Message);
        GroupWind = Wopen(3, ((VidWid - GroupLen) / 2) - 1, (VidDep - 4), 
          ((VidWid - GroupLen) / 2) + GroupLen, BOX_SPA, ColText(COL_GROUP), 
          ColText(COL_GROUP));
        FixShadow();
        do { /* at least one iteration each time */
            LoopGroup = FALSE; /* set to exit loop */
            k = SelStr(3, (VidWid - GroupLen) / 2, (VidDep - 4), -1, BOX_SPA, 
              ColText(COL_GROUP), ColText(COL_GROUP), ColMBar(COL_GROUP), 
              MenuName, MemICur(MOD_GROUPS) + 1, NULL);
        } while (LoopGroup); /* if find/find again active, loop again */
        KeySelection(KIL_GROUPS);
        Wactiv(GroupWind);
        Wclose();
        if (k == ERR_ARG) {
            Reading = FALSE;
            HaveGroups = FALSE;
        }
        else {
            HaveGroups = TRUE;
            MemICur(MOD_GROUPS) = k;
            strcpy(CurGroup, MenuName[MemICur(MOD_GROUPS)] + 2);
            if (Macro == TRUE) {
                if (Root[0] == '\0')
                    strcpy(Message, CurGroup);
                else
                    sprintf(Message, "%s.%s", Root, CurGroup);
                if (Message[strlen(Message) - 1] == '.') /* if it ends with a period */
                    Message[strlen(Message) - 1] = '\0'; /* remove it for a valid path */
                if (CreatePath() == FALSE)
                    MessageWindow(" Can't create path", HLP_BADPATH);
            }
            GetSubjects();
            while (SubState != SB_NONE)
                GetSubjects();
        }
    }
    else
        Reading = FALSE;
}

VOID RequestGroups(NOARG)
{
    /* go into loop waiting for input from the nntp server */
    PutComLine("LIST");
    PrtStatus("Processing Group List...");
    ComState = ST_LIST_RESP;
    ProcessWait();
    if (ErrState == ER_CANT) {
        Connected = FALSE;
    }
}
