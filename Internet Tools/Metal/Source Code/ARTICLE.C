/* []---------------------------------------------------------------------[] */
/* |        Article.c: Main module and primary access to articles.         | */
/* |                                                                       | */
/* |               The Main.c source code and concepts are                 | */
/* |      Copyright (C) 1995 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __ARTICLE__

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

/* see if article requested is in memory, if so, access it */
/* if it isn't in memory, see if it is on disk, if so, get it */
/* if non of the above, and connected, get it from the nntp site */

VOID GetArticles(NOARG)
{
    IntT k;
    IntT Article = ONNNTP;  /* Initialize Article to On NNTP Server */
    IntT Access;

    CmdMode = MOD_ARTICLES;
    sprintf(Message, "Searching for Article %s...", CurArt);
    PrtStatus(Message);

    /* First: Check to see if the article is already in memory. */
    /* otherwise look at the disk for its availability */

    if (strcmp(CurArt, MemArt) == 0) 
        Article = INMEMORY;
    else {
        sprintf(BuildLine, "%s.%s", Root, CurGroup);
        CheckPath(BuildLine, CurArt);
        Access = access(BuildLine, 0);
        if (Access == 0)
            Article = ONFILE;
    }

    /* If it's not on the disk and it's not in memory, get it from the server */

    if (Article == ONNNTP && Connected) 
        Article = RequestArticles();

    /* If it's on disk, retrieve it into memory */

    if (Article == ONFILE || ArtState == AR_ROT13) {
        sprintf(Message, "Retrieving Article %s from disk...", CurArt);
        PrtStatus(Message);
        if (MemMBlk(MOD_ARTICLES) != NULL) {
            if (MemABlk(MOD_ARTICLES) != NULL) {
                free(MemABlk(MOD_ARTICLES));
                MemALen(MOD_ARTICLES) = 0;
            }
            free(MemMBlk(MOD_ARTICLES));
            MemMLen(MOD_ARTICLES) = 0;
        }
        if (ReadArticle(CurArt) == TRUE)
           Article = INMEMORY;
    }

    /* Now that it's in memory and ready to read, open the window */

    if (Article == INMEMORY) {
        ArtState = AR_NONE;                 /* article activity = none */
        ModSubs = TRUE;                     /* information is updated */

        UpdateOldList(UL_TEST, CurArt);

        /* save the last article read for proper placement of the cursor */

        if (atol(CurArt) > GrpLst(GrpIdx(MemICur(MOD_GROUPS))))
            GrpLst(GrpIdx(MemICur(MOD_GROUPS))) = atol(CurArt);

        /* make backup of the article number for memory checking */

        strcpy(MemArt, CurArt);

        /* display article statistics; number, lines and bytes */

        sprintf(Message, "Article %s: %d lines, %lu bytes", CurArt, 
          MemItms(MOD_ARTICLES), (LngT)MemMLen(MOD_ARTICLES) + (LngT)MemALen(MOD_ARTICLES));
        PrtStatus(Message);

        /* Open the back window for display, the open the front window */

        HlpSet(HLP_ABROWSE);
        KeySelection(SEL_ARTICLES);
        SelArticles = Wopen(1, 0, VidDep - 2, VidWid - 1, BOX_SPA, 
          ColText(COL_ARTICLE), ColText(COL_ARTICLE));
        k = SelStr(1, 0, VidDep - 2, -1, BOX_SPA, ColText(COL_ARTICLE), 
          ColText(COL_ARTICLE), ColMBar(COL_ARTICLE), ArticleLine, 
          MemICur(MOD_ARTICLES), NULL);
        KeySelection(KIL_ARTICLES);

        /* clean up the article window */

        Wactiv(SelArticles);
        Wclose();

        /* is the "Kill the Article" flag on? if so, kill the article */

        if ((ArtState == AR_NONE || ArtState == AR_NEXT || ArtState == AR_BACK) && KillArticle == TRUE) {
            sprintf(Message, "Deleting %s...", CurArt);
            PrtStatus(Message);
            sprintf(Message, "%s.%s", Root, CurGroup);
            if (VerifyPath() == FALSE) 
                strcpy(BuildLine, CurArt);
            else
                sprintf(BuildLine, "%s\\%s", Message, CurArt);
            if (unlink(BuildLine) != 0) {
                sprintf(Message, " Error: %s - %s", BuildLine, errno == 5 ? "r/o file" : errno == 2 ? "not found" : "unknown");
                MessageWindow(Message, HLP_NODEL);
            }
        }
    }
    else {
        sprintf(Message, " Unable to retrieve article %s", CurArt);
        MessageWindow(Message, HLP_NOTFOUND);
    }
}

IntT RequestArticles(NOARG)
{
    ArtState = SB_NONE;
    sprintf(Message, "Requesting Article %s...", CurArt);
    PrtStatus(Message);
    ComState = ST_ARTICLE_RESP;
    sprintf(Message, "ARTICLE %s", CurArt);
    PutComLine(Message);
    if (ProcessWait() == TRUE)
        return ONFILE;       /* now get it from disk */
    return UNKERROR;
}

