#define __POST__

#include <dos.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <TcxlCod.H>
#include <TcxlInp.H>
#include <TcxlSel.H>
#include <TcxlWin.H>
#include "main.h"
#include "..\back\swap.h"

#define DEFAULTLEN 160

IntT OpenArticleForPosting(IntT PostType);

IntT CreateHeader(FILE *SaveName, IntT PostType);
VOID GetFromLine(NOARG);
VOID GetSubjectLine(IntT PostType, IntT Start);
VOID GetNewsgroups(IntT PostType, IntT Start);
VOID GetMessageID(NOARG);
VOID GetMsgDate(NOARG);
IntT GetReferences(IntT PostType, IntT Start);
IntT GetOrganization(NOARG);
VOID GetFromRef(IntT Start);
VOID GetSigFile(NOARG);

ChrT PathLine[DEFAULTLEN];
ChrT FromLine[DEFAULTLEN];
ChrT GroupLine[MAXCOMMLINE];
ChrT SubjectLine[DEFAULTLEN];
ChrT MessageID[DEFAULTLEN];
ChrT DateLine[DEFAULTLEN];
ChrT ReferenceLine[MAXCOMMLINE];
ChrT OrgLine[DEFAULTLEN];
ChrT FromRef[DEFAULTLEN];
ChrT MsgRef[DEFAULTLEN];

IntT PostArticle(IntT PostType)
{
    WndT Response;
    IntT j, Post;

    Post = TRUE;
    if (LogErrors)
        fprintf(ErrorLog, "%s: %d\n", GrpNam(GrpIdx(MemICur(MOD_GROUPS))), GrpIdx(MemICur(MOD_GROUPS)));
    if (Posting == DENIED) {
        Post = FALSE;
        if (MessageWindow(" The service you are accessing will not allow posting.", HLP_DENIED) == Key_A_Equ) {
            MessageWindow(" You are going to post anyway? Good Luck.", HLP_BYPASS);
            Post = TRUE;
        }
    }
    if (GrpModr(GrpIdx(MemICur(MOD_GROUPS)))) {
        if (LogErrors)
            fprintf(ErrorLog, "%s: %d\n", GrpNam(GrpIdx(MemICur(MOD_GROUPS))), GrpIdx(MemICur(MOD_GROUPS)));
        Post = FALSE;
        if (MessageWindow(" This is a moderated NewsGroup, please follow procedures to post.", HLP_MODERATED) == Key_A_Equ) {
            MessageWindow(" Even if the server allows this one, you will probably be flamed!", HLP_BYPASS);
            Post = TRUE;
        }
    }
    else {
        if (!GrpPost(GrpIdx(MemICur(MOD_GROUPS)))) {
            if (LogErrors)
                fprintf(ErrorLog, "%s: %d\n", GrpNam(GrpIdx(MemICur(MOD_GROUPS))), GrpIdx(MemICur(MOD_GROUPS)));
            Post = FALSE;
            if (MessageWindow(" Posting not allowed to this group.", HLP_NOPOSTING) == Key_A_Equ) {
                MessageWindow(" The server probably won't allow it, but good luck.", HLP_BYPASS);
                Post = TRUE;
            }
        }
    }
    if (Post == TRUE) {
        Post = FALSE;
        PrtStatus("Generating temporary message file...");
        if (OpenArticleForPosting(PostType) == TRUE) {
            Response = WpopUp(CNT_CNT, 0, 0, 3, 44, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
                FixShadow();
                KbndIdle(NULL);
                Wprts(0, 15, ColText(COL_ENTRY), "Posting Dialog");
                Wprts(1,  1, ColText(COL_ENTRY), "[ ] Use standard (Rot-13) encryption to post");
                Wprts(2,  1, ColText(COL_ENTRY), "[ ] Use modified (Rot-xx) encryption to post");
                Wprts(3,  1, ColText(COL_ENTRY), "Post the Article? ");
                j = SelTxt(3, 19, ColMBar(COL_ENTRY), YesNo, 0);
                Post = FALSE;
                if (j == 0)
                    Post = TRUE;
                KbndIdle(DisplayTime);
            Wactiv(Response);
            Wclose();
            if (Post == TRUE) {
                PrtStatus("Waiting for permission to post...");
                if (Connected) {
                    PutComLine("POST");
                    ComState = ST_POST_WAIT_PERMISSION;
                    ProcessWait();
                    PrtStatus("Transmitting Article to server...");
                    while (fgets(Message, MAXCOMMLINE, ArticleList) != NULL) {
                        Message[strlen(Message) - 1] = '\0';
                        if (Message[0] == '.')  /* RFC850 states no single dots */
                            sprintf(BuildLine, ".%s", Message); /* add one */
                        else 
                            strcpy(BuildLine, Message); /* otherwise, post as is */
                        PutComLine(BuildLine);
                    }
                    fclose(ArticleList);
                    PutComLine(ENDXFER);
                    ComState = ST_POST_WAIT_END;
                    PrtStatus("Article Transmitted, waiting for Posting Status...");
                    ProcessWait();
                }
                PrtStatus("Posting Complete...");
            }
        }
    }
    return 0;
}

/*
 * To open article, get the following information
 *    tempdir <from config>
 *    editor <from config>
 *    random filename <from tmpname function>
 * Verify editor is in path
 * 
 */

IntT OpenArticleForPosting(IntT PostType)
{
    VcelP TempWin;
    FILE *input;
    FILE *output;
    ChrP Editor;
    ChrP ReplyMarker;
    ChrP FollowUp;
    ChrP StdReply = ">";
    ChrP CommandShell;
    ChrT TDEdit[6];
    ChrT TempPath[127];
    IntT SwapErr;
    ChrT ExecErr;
    IntT Start;
    IntT j;

    if (_osmajor > 4)
        strcpy(TDEdit, "Edit");
    else                
        strcpy(TDEdit, "Edlin");

    Editor = GetConfig("[systeminfo]", "editor");
    if (Editor == NULL)
        Editor = TDEdit;

    sprintf(TempPath, "%s\\%s", TempDir, CurArt);

    FollowUp = GetConfig("[userinfo]", "followup");
    ReplyMarker = GetConfig("[systeminfo]", "replymarker");
    if (ReplyMarker == NULL)
        ReplyMarker = StdReply;

    if ((output = fopen(TempPath, "w")) != NULL) {
        Start = CreateHeader(output, PostType);
        if (PostType == PST_REPLY) {
            fprintf(output, "In article %s, %s writes:\n", MsgRef, FromRef);
            if (ArtMemFull == TRUE) {  /* if full article in memory */
                for (j = Start; j < MemItms(MOD_ARTICLES); j++) {
                    fprintf(output, "%s%s\n", ReplyMarker, ArticleLine[j]);
                }
            }
            else {
                sprintf(Message, "%s.%s", Root, CurGroup);
                if (CreatePath() == TRUE)
                    sprintf(BuildLine, "%s\\%s", Message, CurArt);
                else
                    strcpy(BuildLine, CurArt);
                if ((input = fopen(BuildLine, "w")) != NULL) {
                    while(fgets(Message, MAXCOMMLINE, input) != NULL) {
                        fprintf(output, "%s%s", ReplyMarker, Message);
                    }
                    fclose(input);
                }
            }
        }
        GetSigFile();
        if ((input = fopen(BuildLine, "r")) != NULL) {
            while (fgets(Message, MAXCOMMLINE, input) != NULL)
                fputs(Message, output);
            fclose(input);
        }
        fclose(output);
        TempWin = Wsave(0, 0, VidDep - 1, VidWid - 1);
        sprintf(BuildLine, "/c %s %s", Editor, TempPath);
        sprintf(Message, "%s\\Metal.Swp", TempDir);
        CommandShell = getenv("COMSPEC");
        SwapErr = swap(CommandShell, BuildLine, &ExecErr, Message);
        if (SwapErr != SWAP_OK) {
            sprintf(BuildLine, "%s %s", CommandShell, BuildLine);
            if (system(BuildLine) == -1) {
                MessageWindow(" Unable to load the Command Processor!", HLP_COMMAND);
                Wrestore(TempWin);
                return FALSE;
            }
        }
        Wrestore(TempWin);
    }
    else {
        sprintf(Message, " Hey! Couldn't open %s!", Message);
        MessageWindow(Message, HLP_BADPATH);
        return FALSE;
    }
    return TRUE;
}

IntT CreateHeader(FILE *SaveName, IntT PostType)
{
    IntT j, Start;

    for (j = 0; j < MemItms(MOD_ARTICLES); j++)
        if (strlen(ArticleLine[j]) == 0) {
            Start = j;
            break;
        }
    GetFromRef(Start);
    GetFromLine();
    fputs(PathLine, SaveName);
    fputs(FromLine, SaveName);
    GetNewsgroups(PostType, Start);
    fputs(GroupLine, SaveName);
    GetSubjectLine(PostType, Start);
    fputs(SubjectLine, SaveName);
    GetMessageID();
    fputs(MessageID, SaveName);
    GetMsgDate();
    fputs(DateLine, SaveName);
    if (GetReferences(PostType, Start) == TRUE)
        fputs(ReferenceLine, SaveName);
    if (GetOrganization() == TRUE)
        fputs(OrgLine, SaveName);
    fputs("\n", SaveName);    /* single line between header and message body */

    return Start;
}

VOID GetFromLine(NOARG)
{
    ChrP FullName;
    ChrP UserName;
    ChrP MailServer;

    FullName = GetConfig("[userinfo]", "fullname");
    UserName = GetConfig("[userinfo]", "username");
    MailServer = GetConfig("[userinfo]", "mailserver");
    sprintf(PathLine, "Path: %s\n", UserName);
    sprintf(FromLine, "From: %s@%s (%s)\n", 
      UserName == NULL ? "<Unknown>" : UserName,
      MailServer == NULL ? "<Unknown>" : MailServer, 
      FullName == NULL ? "<Unknown>" : FullName);
}

VOID GetNewsgroups(IntT PostType, IntT Start)
{
    IntT j, k, l;

    if (PostType == PST_REPLY) {
        for (j = 0; j < Start; j++) {
            if (strnicmp(ArticleLine[j], "Newsgroups:", 11) == 0) {
                strcpy(GroupLine, ArticleLine[j]);
                for (k = 1; k < Start; k++) {
                    for (l = 0; l < (IntT)strlen(ArticleLine[j + k]); l++)
                        if (ArticleLine[j + k][l] == ':')
                            break;
                    if (l == (IntT)strlen(ArticleLine[j + k]))
                        strcat(GroupLine, ArticleLine[j + k]);
                    else
                        break;
                }
            }
        }
        strcat(GroupLine, "\n");
    }
    else
        sprintf(GroupLine, "Newsgroups: %s\n", CurGroup);
}

VOID GetSubjectLine(IntT PostType, IntT Start)
{
    IntT j;

    if (PostType == PST_REPLY) {
        for (j = 0; j < Start; j++) {
            /* if it already contains the RE:, just copy it */
            if (strnicmp(ArticleLine[j], "Subject:", 8) == 0)
                if (strnicmp(ArticleLine[j], "Subject: Re:", 12) == 0) {
                    strcpy(SubjectLine, ArticleLine[j]);
                }
                else {
                    sprintf(SubjectLine, "Subject: Re: %s", ArticleLine[j] + 9);
                }
        }
        strcat(SubjectLine, "\n");
    }
    else {
        strcpy(SubjectLine, "Subject: <Forgot It>\n");
    }
}

VOID GetMessageID(NOARG)
{
    ChrP UserName;
    ChrP ServerName;

    UserName = GetConfig("[userinfo]", "username");
    if ((ServerName = GetConfig("[userinfo]", "servername")) != NULL)
        sprintf(MessageID, "Message-ID: <%s.%ld@%s>\n", UserName, 
          time((time_t *)NULL), ServerName);
}

VOID GetMsgDate(NOARG)
{
    struct tm *timeptr;
    time_t curtime;
    ChrP DayOfWeek[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", 
        "Thursday", "Friday", "Saturday"};
    ChrP MonthOfYear[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", 
        "Aug", "Sep", "Oct", "Nov", "Dec"};

    curtime = time((time_t *)NULL);
    timeptr = gmtime(&curtime);
    sprintf(DateLine, "Date: %s, %02d %s %02d %02d:%02d:%02d %s\n", 
      DayOfWeek[timeptr->tm_wday], timeptr->tm_mday, MonthOfYear[timeptr->tm_mon],
      timeptr->tm_year, timeptr->tm_hour, timeptr->tm_min, timeptr->tm_sec, 
      tzname[0]);
}

IntT GetReferences(IntT PostType, IntT Start)
{
    IntT j, k, l;

    if (PostType == PST_REPLY) {
        sprintf(ReferenceLine, "References: %s ", MsgRef);
        for (j = 0; j < Start; j++) {
            if (strnicmp(ArticleLine[j], "References:", 11) == 0) {
                strcat(ReferenceLine, ArticleLine[j] + 12);
                for (k = 1; k < Start; k++) {
                    for (l = 0; l < (IntT)strlen(ArticleLine[j + k]); l++)
                        if (ArticleLine[j + k][l] == ':')
                            break;
                    if (l == (IntT)strlen(ArticleLine[j + k]))
                        strcat(ReferenceLine, ArticleLine[j + k]);
                    else
                        break;
                }
            }
        }
        strcat(ReferenceLine, "\n");
        return TRUE;
    }
    return FALSE;
}

IntT GetOrganization(NOARG)
{
    ChrP Organization;

    if ((Organization = GetConfig("[userinfo]", "organization")) == NULL)
        return FALSE;
    else
        sprintf(OrgLine, "Organization: %s\n", Organization);
    return TRUE;
}

VOID GetFromRef(IntT Start)
{
    IntT j;

    for (j = 0; j < Start; j++) {
        if (strnicmp(ArticleLine[j], "From:", 5) == 0)
            strcpy(FromRef, ArticleLine[j] + 6);
        if (strnicmp(ArticleLine[j], "Message-ID:", 11) == 0)
            strcpy(MsgRef, ArticleLine[j] + 12);
    }
}

VOID GetSigFile(NOARG)
{
    ChrP RetName;
    ChrP RetPath;
    ChrP RetGroup;
    IntT NumSigs = 0;
    struct find_t find;

    if ((RetName = GetConfig("[signature]", "sigfile")) != NULL) {
        if (stricmp(RetName, "random") == 0) {
            _dos_findfirst("*.sig", _A_NORMAL, &find);
            while (! _dos_findnext(&find))    /* find out how many */
                NumSigs++; 
            
            _dos_findfirst("*.sig", _A_NORMAL, &find);
            while (_dos_findnext(&find) && (NumSigs--))
                ;
            RetName = find.name;
        }
        if ((RetGroup = GetConfig("[signature]", CurGroup)) != NULL)
            RetName = RetGroup;  /* point to specific group sig instead */
        if ((RetPath = GetConfig("[signature]", "sigpath")) != NULL) {
            strcpy(Message, RetPath);
            if (CreatePath() == TRUE)
                sprintf(BuildLine, "%s\\%s", Message, RetName);
            else
                strcpy(BuildLine, RetName);
        }
        else
            strcpy(BuildLine, RetName);
    }
}

