#define __PROCESS__

#include <ctype.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <TcxlHlp.H>
#include <TcxlInp.H>
#include <TcxlWin.H>

#include "Main.H"

VOID ProcessLines(NOARG);
IntT NextTab(IntT Column, IntT TabWidth);
IntT ProcessGroupLine(IntT GroupNumber);

#define SER_TRASHED         0
#define SER_SHUTDOWN        1
#define SER_INVALID         2
#define SER_BADRESP         3
#define SER_NOGROUP         4
#define SER_NOARTICLE       5
#define SER_NOARTNUM        6
#define SER_NOARTFND        7

ChrP ServerErrors[] = {
    " Command was trashed. Try again.",
    " Service Discontinued. Server Shutdown?", 
    " Newsgroup is now invalid.",
    " Invalid response from server",
    " Newsgroup not selected!",
    " No current article selected!",
    " No such article number.",
    " No such article found."
};
    

/*     CommLinePtr points to the beginning of the defined area of MAXCOMMLINE
    called CommLineStart. GetComLine() returns one character at a time. 
    CommLinePtr is incremented with each character GetComLine() returns. 
    Once the end of the line is reached (or the maximum width of the string)
    the line is processed and then when the child returns control, CommLinePtr
    is pointed back to the beginning by making it equal to CommLineStart.

    |T|h|i|s| |i|s| |a| |t|e|s|t| |m|e|s|s|a|g|e|.|/0| | | | | | | | | | | |
     ^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^C^Co^CommLinePtr
     ^ -------------------------- CommLineStart ------<MAXCOMMLINE>------- ^
     When done processing CommLinePtr, move it back to CommLineStart
*/

IntT ProcessInput(NOARG)
{
    IntT ch = -1;
    IntT j, k;

    while ((ch = GetComLine()) >= 0) {
        if (ch != '\r') {                      /*-[ignore carriage returns]-*/
            if (ch == '\n') {                  /*-[if eol, process data]----*/
                *(CommLinePtr) = (ChrT)'\0';   /*  make last char null      */
                ProcessLines();                /*  copy line to array       */
                CommLinePtr = CommLineStart;   /*  point back at beginning  */
            }
            else {
                /* convert tab characters to spaces */
                if (ch == '\t') {
                    j = NextTab(CommLinePtr - CommLineStart, 8);
                    for (k = 0; k < j; k++)
                        *(CommLinePtr++) = ' ';
                }
                else {
                    if (ch != CpmEof) { /* don't want any premature eof */
                        *(CommLinePtr++) = (ChrT)ch;
                    }
                }

                /* if we've reached MAXCOMMLINEs, lose the rest of the text */
                if (CommLinePtr == CommLineEnd)
                    CommLinePtr--;
            }
        }
    }
    return ch;
}

/* the first command of each group initializes and then the second processes
   input until a single . is reached.
   there are three steps once we recieve the correct response from the server:
   1 - Open the temporary file
   2 - Read each line from the Server and save it to the temp file until "."
   3 - Close the temporary file and process the saved data
*/

VOID ProcessLines(NOARG)
{
    IntT ReturnCode;              /* break return line for error number */
    ChrT GroupReturned[50];       /* groupname */
LCL LngT EstimatedNumber;         /* HOW MANY? */
LCL LngT CurrentArtNum;
    FlgT Used = FALSE;
    IntT j;
LCL IntT StaticGroup = 0;
    ChrT temp[15];

    if (DebugStatus) {
        Wactiv(DebugWnd);
        Wputs(CommLineStart);
        Wputs("\n");
    }

    switch (ComState) {
        case ST_NONE      : 
            break;

        case ST_ESTABLISH_COMM :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            EstimatedNumber = 0;
            switch(ReturnCode) {
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_RDYPOST :
                    Posting = ALLOWED;
                    ComState = ST_READ_ANNOUNCE;
                    break;
                case NNTP_RDYNOPST :
                    Posting = DENIED;
                    ComState = ST_READ_ANNOUNCE;
                    break;
                case NNTP_DENIED :
                    MessageWindow(CommLineStart + 3, HLP_ERRCONNECT);
                    Posting = GOODBYE;
                    ComState = ST_NONE;
                    break;
                default :
                    for (j = 0; j < (IntT)strlen(CommLineStart); j++) {
                        if (strncmp(CommLineStart + j, "200", 3) == 0) {
                            Posting = ALLOWED;
                            ComState = ST_READ_ANNOUNCE;
                            break;
                        }
                        if (strncmp(CommLineStart + j, "201", 3) == 0) {
                            Posting = DENIED;
                            ComState = ST_READ_ANNOUNCE;
                            break;
                        }
                    }
                    CommLineStart[j - 1] = '\0';
                    sprintf(Message, " ERROR: %s", CommLineStart);
                    MessageWindow(Message, HLP_ERRCONNECT);
                    break;
            }
            PutComLine("Metal v3.0 by Carl Schelin"); /* this should generate an error */
            break;

        case ST_READ_ANNOUNCE :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_UNKNOWN : /* all done with announcement */
                    if (EstimatedNumber > 0) {
                        Wputs("Press any key to continue...");
                        KeyWait();
                    }
                    ComState = ST_NONE;
                    break;
                default :
                    EstimatedNumber++;
                    Wputs(CommLineStart);
                    Wputs("\n");
                    break;
            }
            break;

        case ST_LIST_RESP : /* determine if correct and then open files */
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX    :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_LIST      :  /*  215 list of newsgroups follows  */
                    SelGroups = Wopen(3, 20, VidDep - 4, VidWid - 20, BOX_SPA, ColText(COL_GROUP), ColText(COL_GROUP));
                    FixShadow();
                    ComState = ST_LIST_GROUPLINE;
                    PrtStatus("Processing Group List...");
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        /* when done, close and process files, otherwise alloc space */
        case ST_LIST_GROUPLINE :
            /* if '.' and not the end of a long line */
            if (strcmp(CommLineStart, ENDXFER) == 0) {
                ComState = ST_NONE;                        /* return to idle */
                Wactiv(SelGroups);
                Wclose();                             /* close output window */
                ModSubs = TRUE;                             /* have new info */
            }
            else {
                sscanf(CommLineStart, "%s %ld %ld %c", 
                  Message,
                  &LastArticle,
                  &FirstArticle,
                  &GroupType
                );
                Used = FALSE;
                if (ProcessGroupLine(StaticGroup) == FALSE) {
                    for (j = 0; j < MemItms(MOD_NEWSRC); j++) {
                        if (ProcessGroupLine(j) == TRUE) {
                            Used = TRUE;
                            StaticGroup = j + 1;
                            break;
                        }
                    }
                    if (Used == FALSE) {
                        sprintf(BuildLine, "%s! %ld %ld %c", Message, 
                          LastArticle, FirstArticle, GroupType);
                        AllocAmount = MAXMEMSIZE;
                        BuildGroup(NEW_GROUP);
                        DeadOff(MemItms(MOD_NEWSRC) - 1);
                        NumNew++;
                    }
                }
                Wputs(CommLineStart);
                Wputc('\n');
            }
            break;

        /* what if I saved a screen of each subject and as the user reached the
           end of the screen, it loaded up the next screen of data. */
        case ST_GROUP_RESP :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_GROUPSELD :  /*  211 n f l s group selected  */
                    sscanf(CommLineStart, "%d %ld %ld %ld %s", 
                      &ReturnCode,      /* should be 211 if correct          */
                      &EstimatedNumber, /* estimated number of articles here */
                      &FirstArticle,    /* first article in group            */
                      &LastArticle,     /* last article number in group      */
                      GroupReturned     /* name of the group                 */
                    );
                    ComState = ST_XHDR_RESP;
                    PrtStatus("Processing Subject List...");
                    /* being informed that the number of subjects is not */
                    /* accurate causes me to request all to 999999. I am */
                    /* curious as to when rec.humor wraps will it go to  */
                    /* 10000 or to 00001?                                */
                    sprintf(Message, "XHDR Subject %ld-%ld", FirstArticle, LastArticle);
                    PutComLine(Message);
                    break;
                case NNTP_GNOGROUP  :  /*  411 no such news group  */
                    MessageWindow(ServerErrors[SER_INVALID], HLP_BADGROUP);
                    ComState = ST_NONE;
                    ErrState = NNTP_GNOGROUP;
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        case ST_XHDR_RESP : 
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_HEADONLY :
                    ComState = ST_XHDR_SUBJ;
                    MemItms(MOD_SUBJECTS) = 0;

                    sprintf(BuildLine, "%s.%s", Root, CurGroup);
                    sprintf(temp, "%s.Kil", Newsrc);
                    CheckPath(BuildLine, temp);
                    KillSubjectLine(KF_OPEN, BuildLine);

                    sprintf(BuildLine, "%s.%s", Root, CurGroup);
                    sprintf(temp, "%s.Lst", Newsrc);
                    CheckPath(BuildLine, temp);

                    DisplayProgress(1, FirstArticle, LastArticle);
                    if ((SubjectList = fopen(BuildLine, "w")) == NULL) {
                        MessageWindow(" Unable to create Subjects temporary file.", HLP_BADPATH);
                        ComState = ST_NONE;
                        ErrState = ER_CANT;
                    }
                    break;
                default :
                    sprintf(Message, " Unknown: %02x:%s", CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        case ST_XHDR_SUBJ :
            /* first get the current article number. if it's not */
            /* the last article in the list then the . end was   */
            /* premature, keep going                             */
            if (strcmp(CommLineStart, ENDXFER) != 0)
                sscanf(CommLineStart, "%ld", &CurrentArtNum);
            if (strcmp(CommLineStart, ENDXFER) == 0) {/* && CurrentArtNum >= LastArticle) {*/
                ComState = ST_NONE;
                fclose(SubjectList);
                sprintf(Message, "Retrieved %u messages, %ld new.", 
                  MemItms(MOD_SUBJECTS), 
                  (LngT)(GrpNow(GrpIdx(MemItms(MOD_NEWSRC))) - GrpLst(GrpIdx(MemItms(MOD_NEWSRC)))));
                DisplayProgress(3, 0L, 0L);  /* close progress window */
            }
            else {
                sprintf(Message, "Retrieving Subject #%d of %ld", 
                  (MemItms(MOD_SUBJECTS)++), EstimatedNumber);
                PrtStatus(Message);
                if (!KillSubjectLine(KF_TESTLOCAL, CommLineStart)) { /* || 
                  !KillSubjectLine(KF_TESTGLOBAL, CommLineStart)) {*/
                    sscanf(CommLineStart, "%ld", &CurrentArtNum);
                    DisplayProgress(2, CurrentArtNum, 0L);
                    sscanf(CommLineStart, "%s", temp);
                    fprintf(SubjectList, "%s   %s\n", temp, CommLineStart + strlen(temp) + 1);
                }
            }
            break;

        case ST_XHDR_DONE :
            ComState = ST_NONE;
            KillSubjectLine(KF_CLOSE, "");
            break;

        case ST_ARTICLE_RESP : 
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_HEADBODY : 
                    ComState = ST_REC_ARTICLE;
                    MemItms(MOD_ARTICLES) = 0;
                    sprintf(BuildLine, "%s.%s", Root, CurGroup);
                    CheckPath(BuildLine, CurArt);
                    if ((ArticleList = fopen(BuildLine, "w")) == NULL) {
                        MessageWindow(" Unable to create Articles temporary file.", HLP_BADPATH);
                        ComState = ST_NONE;
                        ErrState = ER_CANT;
                    }
                    break;
                case NNTP_HEADONLY :
                case NNTP_BODYONLY :
                case NNTP_REQUEST  :
                    MessageWindow(ServerErrors[SER_BADRESP], HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_ANOGROUP :
                    MessageWindow(ServerErrors[SER_NOGROUP], HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_NOARTICLE :
                    MessageWindow(ServerErrors[SER_NOARTICLE], HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_NOARTNUM :
                    MessageWindow(ServerErrors[SER_NOARTNUM], HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_ARTNFOUND :
                    MessageWindow(ServerErrors[SER_NOARTFND], HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        case ST_REC_ARTICLE :
            if (strcmp(CommLineStart, ENDXFER) == 0) { 
                ComState = ST_NONE;
                fclose(ArticleList);
                ArtState = AR_NONE;
            }
            else {
                MemItms(MOD_ARTICLES)++;
                fputs(CommLineStart, ArticleList);
                fputc('\n', ArticleList);
            }
            break;

        case ST_POST_WAIT_PERMISSION :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_RDYTOSEND :
                    ComState = ST_NONE;
                    PrtStatus("We have Permission, opening Temporary file...");
                    sprintf(Message, "%s", TempDir);
                    CheckPath(TempDir, CurArt);
                    if ((ArticleList = fopen(BuildLine, "r")) == NULL) {
                        sprintf(Message, " The article you wish to post is unavailable. [%s]", BuildLine);
                        MessageWindow(Message, HLP_BADPATH);
                        ComState = ST_NONE;
                        ErrState = ER_CANT;
                    }
                    break;
                case NNTP_NOPOSTING :
                    MessageWindow(" I don't know how you got this far, but NO POSTING!", HLP_WOW);
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        case ST_POST_WAIT_END :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            ComState = ST_NONE;
            ErrState = ER_CANT;
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_ARTPOSTD :
                    MessageWindow(" Article Posted Successfully!", HLP_POSTED);
                    break;
                case NNTP_POSTFAIL :
                    MessageWindow(" Posting Unsuccessful.", HLP_NOTPOSTED);
                    MessageWindow(CommLineStart, HLP_NOTPOSTED);
                    sprintf(Message, " ErrorMsg: %s", CommLineStart);
                    MessageWindow(Message, HLP_DEBUG);
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
            break;

        case ST_QUIT_RESP :
            ReturnCode = NOERROR;
            sscanf(CommLineStart, "%d", &ReturnCode);
            switch (ReturnCode) {
                case NNTP_NOSERVICE :  /*  400 service discontinued  */
                    MessageWindow(ServerErrors[SER_SHUTDOWN], HLP_GOODBYE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
                case NNTP_SYNTAX :
                    MessageWindow(ServerErrors[SER_TRASHED], HLP_TRASHED);
                    ComState = ST_NONE;
                    break;
                case NNTP_GOODBYE :
                    if (strlen(CommLineStart) > 3)
                        MessageWindow(CommLineStart + 3, HLP_SOLONG);
                    ComState = ST_NONE;
                    ArtState = AR_NONE;
                    break;
                default :
                    sprintf(Message, " Unknown: %d %02x:%s", ReturnCode, CommLineStart[0], CommLineStart);
                    MessageWindow(Message, HLP_UNKCODE);
                    ComState = ST_NONE;
                    ErrState = ER_CANT;
                    break;
            }
        default :
            sprintf(Message, " Unknown ComState Code: %d", ComState);
            MessageWindow(Message, HLP_UNKCODE);
            ComState = ST_NONE;
            ErrState = ER_CANT;
            break;
    }
}

IntT NextTab(IntT Column, IntT TabWidth)
{
    return (TabWidth - (Column - ((Column / TabWidth) * TabWidth)));
}

/* GrpNam() now contains in the first two characters the x- characters */
/* need to check the message against the len of the name -2 */
/* comp the message agains the name + 2 */

IntT ProcessGroupLine(IntT GroupNumber)
{
    if (strlen(Message) == strlen(GrpNam(GroupNumber)) - 2 )
        if (strcmp(Message, GrpNam(GroupNumber) + 2) == 0) {
            GrpNam(GroupNumber)[0] = ' ';             /* initialize to space */
            if (GrpNow(GroupNumber) > FirstArticle) {
                NumUnread += (LngT)(LastArticle - FirstArticle);
                GrpNam(GroupNumber)[0] = 'u';          /* if no new articles */
            }
            if (LastArticle > GrpNow(GroupNumber)) {
                NumMsgs += (LngT)(LastArticle - GrpNow(GroupNumber));
                GrpNam(GroupNumber)[0] = 'n';             /* if new articles */
            }

            if (FirstArticle > GrpLst(GroupNumber)) 
                GrpLst(GroupNumber) = FirstArticle;  /* if last read too old */
            GrpNow(GroupNumber) = LastArticle;           /* expand the scope */

            PostOn(GroupNumber);
            if (GroupType != 'y')
                PostOff(GroupNumber);
            if (GroupType == 'm')
                ModOn(GroupNumber);
            DeadOff(GroupNumber);
            if (GrpNam(GroupNumber)[0] != ' ')
                NumActive++;                /* add one to active group list */
            return TRUE;
        }
    return FALSE;
}

