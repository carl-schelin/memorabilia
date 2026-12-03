/* []---------------------------------------------------------------------[] */
/* |        Subject.c: Main module and primary access to articles.         | */
/* |                                                                       | */
/* |               The Main.c source code and concepts are                 | */
/* |      Copyright (C) 1995 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __SUBJECT__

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

/* see if subjects for current group is in memory */
/* if it isn't, see if it is on disk */
/* if it isn't on disk or in memory, request from nntp server (or error) */

VOID GetSubjects(NOARG)
{
    IntT k = 0;
    IntT Subject = ONNNTP;  /* Initialize Subject to On NNTP Server */
    IntT Access;
    ChrT temp[15];

    CmdMode = MOD_SUBJECTS;
    sprintf(Message, "Searching for %s subjects...", CurGroup);
    PrtStatus(Message);

    /* First: Check to see if the subject list is already in memory. */
    /* if we are not connected, look at the disk for its availability */

    if (strcmp(CurGroup, MemGroup) == 0) 
        Subject = INMEMORY;
    else {
        if (!Connected) { /* only if we're not connected do we get it from disk */
            sprintf(BuildLine, "%s.%s", Root, CurGroup);
            sprintf(temp, "%s.Lst", Newsrc);
            CheckPath(BuildLine, temp);
            PrtStatus(BuildLine);
            Access = access(BuildLine, 0);
            if (Access == 0)
                Subject = ONFILE;
        }
    }

    /* If it's not on the disk and it's not in memory, get it from the */
    /* server. Get it from the server if requested */

    if ((Subject == ONNNTP && Connected) || SubState == SB_REGEN) 
        Subject = RequestSubjects();

    /* If it's on disk, retrieve it into memory */

    if (Subject == ONFILE) {
        PrtStatus("If it's already in memory, clear it");
        if (MemMBlk(MOD_SUBJECTS) != NULL) {
            if (MemABlk(MOD_SUBJECTS) != NULL) {
                free(MemABlk(MOD_SUBJECTS));
                MemALen(MOD_SUBJECTS) = 0;
            }
            free(MemMBlk(MOD_SUBJECTS));
            MemMLen(MOD_SUBJECTS) = 0;
        }
        PrtStatus("Ok, load up the subject list");
        sprintf(temp, "%s.Lst", Newsrc);
        if (ReadSubjectMenu(temp) == TRUE)
            Subject = INMEMORY;
    }
    if (Subject == INMEMORY) {
        strcpy(MemGroup, CurGroup);

        UpdateOldList(UL_SORTLIST, "");
        UpdateOldList(UL_OPEN, "");

        while (k != -1) {
            PrtStatus("Ok, view the list of subjects");
            CmdMode = MOD_SUBJECTS;
            if (ArtState == AR_NEXT) {
                MemICur(MOD_SUBJECTS)++;
                if (MemICur(MOD_SUBJECTS) >= MemItms(MOD_SUBJECTS))
                    MemICur(MOD_SUBJECTS) = MemItms(MOD_SUBJECTS) - 1;
            }
            if (ArtState == AR_BACK) {
                MemICur(MOD_SUBJECTS)--;
                if (MemICur(MOD_SUBJECTS) <= -1)
                    MemICur(MOD_SUBJECTS) = -1;
            }
            if (ArtState == AR_NEXT || ArtState == AR_BACK) {
                sscanf(SubjectName[MemICur(MOD_SUBJECTS)], "%s", CurArt);
                ArtState = AR_NONE;
                GetArticles();
            }
            else {
                KeySelection(SEL_SUBJECTS);
                HlpSet(HLP_SBROWSE);
                PrtStatus("Browsing Subject List...");
                SelSubjects = Wopen(1, 0, VidDep - 2, VidWid - 1, BOX_SPA, 
                  ColText(COL_SUBJECT), ColText(COL_SUBJECT));
                /* while search is true */
                do {
                    LoopSubject = FALSE;
                    k = SelStr(1, 0, VidDep - 2, -1, BOX_SPA, 
                      ColText(COL_SUBJECT), ColText(COL_SUBJECT), 
                      ColMBar(COL_SUBJECT), SubjectName, 
                      MemICur(MOD_SUBJECTS) + 1, NULL);
                } while (LoopSubject);
                /* loop */
                Wactiv(SelSubjects);
                Wclose();
                KeySelection(KIL_SUBJECTS);
                if (k == ERR_ARG) {
                    if (SubState == SB_POST) {
                        PostArticle(PST_POST);
                        SubState = SB_NONE;
                        MemICur(MOD_SUBJECTS)--;
                        KquePut(Key_Ent);
                    }
                    else {
                        k = -1;
                    }
                }
                else {
                    MemICur(MOD_SUBJECTS) = k;
/*                    for (k = 0; k < (IntT)strlen(SubjectName[MemICur(MOD_SUBJECTS)]); k++) {
                        CurArt[k] = SubjectName[MemICur(MOD_SUBJECTS)][k];
                        if (CurArt[k] == ' ') {
                            CurArt[k] = '\0';
                            break;
                        }
                        if (CurArt[k] == 'û') {
                            CurArt[k] = '\0';
                            break;
                        }
                    }*/
                    sscanf(SubjectName[MemICur(MOD_SUBJECTS)], "%s", CurArt);
                    GetArticles();
                    /* clear unread/new flag if reading the last article */
                    if (GrpLst(GrpIdx(MemICur(MOD_GROUPS))) == GrpNow(GrpIdx(MemICur(MOD_GROUPS))))
                        GrpNam(GrpIdx(MemICur(MOD_GROUPS)))[0] = ' ';
                }
            }
        }
        UpdateOldList(UL_CLOSE, "");
    }
    else
        MessageWindow(" Unable to retrieve subject list", HLP_NOSUBJECT);
}

IntT RequestSubjects(NOARG)
{
    SubState = SB_NONE;
    
    PrtStatus("Requesting Subject List...");
    ComState = ST_GROUP_RESP;
    sprintf(Message, "GROUP %s", CurGroup);
    PutComLine(Message);
    if (ProcessWait() == TRUE)
        return ONFILE;
    return UNKERROR;
}

