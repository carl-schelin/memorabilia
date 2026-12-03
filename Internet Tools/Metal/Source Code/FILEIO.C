/* []---------------------------------------------------------------------[] */
/* |               Fileio.c: Load and allocation routines.                 | */
/* |                                                                       | */
/* |              The Fileio.c source code and concepts are                | */
/* |      Copyright (C) 1992 by Carl Schelin, All Rights Reserved          | */
/* |                                                                       | */
/* []---------------------------------------------------------------------[] */

#define __FILEIO__

#include <io.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <TcxlDef.H>
#include <TcxlWin.H>
#include "Main.H"

VOID GetGroupInfo(ChrT SubType);
VOID ProcessArticle(NOARG);
IntT AllocBlock(LngT FileSize);
VOID ClearBlock(IntT Block2Clr);

/* -------------------------------------------------------------------- *\
   Function:     IntT LoadOldNewsRC(NOARG);

   Prototype in: Main.H

   Description:  Loads the master block of data and assigns the pointers to 
                 various positions within the block.  Stores information about 
                 each groups last read message and highest message as of the 
                 last time it was saved. Subscribed/Unsubscribed information 
                 is stored in a :/! format where : stands for Subscribed.

   Arguments:    None

   Returns:      TRUE if the block of data was loaded correctly, FALSE 
                 otherwise.

   Pseudocode:   make sure path is valid, create directory otherwise
                 if can't open the file
                   print error
                   allocate largest block
                   return
                 get newsrc filesize
                 if unable to allocate
                   close open file
                   return
                 initialize variables
                 load file
                 close file
                 return

\* -------------------------------------------------------------------- */

IntT LoadOldNewsRC(NOARG)
{
    struct stat FileStat;

    CheckPath(Root, Newsrc);
    if ((NewsRC = fopen(BuildLine, "r")) == NULL) {
        sprintf(ErrMsg, " Error: Can't find %s!", BuildLine);
        MessageWindow(ErrMsg, HLP_BADPATH);
        if (AllocBlock(MAXMEMSIZE) == FALSE)
            MessageWindow(" Unable to allocate enough memory for the group list", HLP_CFGMEM);
        return FALSE;
    }
    fstat(fileno(NewsRC), &FileStat);
    if (AllocBlock(FileStat.st_size + (MAXGROUPS * 2)) == FALSE) {
        fclose(NewsRC);
        return FALSE;
    }

    MemItms(MOD_NEWSRC) = 0;
    GroupLen = 0;
    NumMsgs = 0L;
    NumUnread = 0L;
    PrtStatus("Loading Master NewsRC file...");
    while (fgets(BuildLine, MAXCOMMLINE, NewsRC) != NULL) {
        BuildLine[strlen(BuildLine) - 1] = '\0';
        BuildGroup(OLD_GROUP);
    }
    fclose(NewsRC);
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     VOID BuildGroup(IntT GroupStatus);

   Prototype in: Main.H

   Description:  Breaks up the group string into it's four components; group 
                 name, lowest article, highest article and the group type. 
                 Default flags are initialized for posting status, 
                 subscriptions and activity. If the defaults are wrong, they 
                 are modified. Article and newness of group are then 
                 determined.  Finally the groupnames are stored in the big 
                 block in the sky.

   Arguments:    GroupStatus  -  OLD_GROUP - Processing from file
                                 NEW_GROUP - Processing from NNTP server

   Returns:      None.

   Pseudocode:   break down group string
                 return if group name is wider than the screen
                 intialize necessary flags
                 if not too many groups yet
                   if fits in the first block
                     determine # messages and note
                     determine status and note
                     copy group name into block
                     upgrade information
                   else
                     if overflow is in place
                       if fits in second block
                         determine # messages and note
                         determine status and note
                         copy group name into block
                         upgrade information
                   if this group name is longer than the longest
                     make this one the longest

\* -------------------------------------------------------------------- */

VOID BuildGroup(IntT GroupStatus)
{
    ChrT Temp = ' ';
    LngT HoldCurrent = 0;

    if (GroupStatus == OLD_GROUP)
        HoldCurrent = GrpNow(MemItms(MOD_NEWSRC));
    sscanf(BuildLine, "%s %ld %ld %c",
      Message,
      &GrpNow(MemItms(MOD_NEWSRC)),
      &GrpLst(MemItms(MOD_NEWSRC)),
      &GroupType
    );
    if (GrpNow(MemItms(MOD_NEWSRC)) != GrpLst(MemItms(MOD_NEWSRC)))
        NumActive++;
    if (GroupStatus == NEW_GROUP) {
        HoldCurrent = GrpNow(MemItms(MOD_NEWSRC));
        NumMsgs += (LngT)(GrpNow(MemItms(MOD_NEWSRC)) - GrpLst(MemItms(MOD_NEWSRC)));
    }
    else {
        NumUnread += (LngT)(GrpNow(MemItms(MOD_NEWSRC)) - GrpLst(MemItms(MOD_NEWSRC)));
    }
    if ((IntT)strlen(Message) > VidWid)
        return;

    GrpFlg(MemItms(MOD_NEWSRC)) = '\0';         /* initialize the flag field */
    SubOn(MemItms(MOD_NEWSRC));                     /* default to Subscribed */
    DeadOn(MemItms(MOD_NEWSRC));                      /* default to inactive */
    PostOn(MemItms(MOD_NEWSRC));                      /* default to postable */
    if (GroupType != 'y')                   /* is group other than postable? */
        PostOff(MemItms(MOD_NEWSRC));                         /* make it 'n' */
    if (GroupType == 'm')                           /* unless it's moderated */
        ModOn(MemItms(MOD_NEWSRC));                      /* then make it 'm' */
    if (Message[strlen(Message) - 1] == '!')                /* unsubscribed? */
        SubOff(MemItms(MOD_NEWSRC));                           /* make it so */
    Message[strlen(Message) - 1] = '\0';                        /* clear :/! */

    if (MAXGROUPS > MemItms(MOD_NEWSRC)) {         /* exceed the max groups? */
        if ((MemMLen(MOD_NEWSRC) + strlen(Message)) < AllocAmount) {
            if (GrpNow(MemItms(MOD_NEWSRC)) > GrpLst(MemItms(MOD_NEWSRC)))
                if (GroupStatus == OLD_GROUP)
                    Temp = 'u';
                else
                    Temp = 'n';
            MemMBlk(MOD_NEWSRC)[MemMLen(MOD_NEWSRC)] = Temp;
            Temp = ' ';
            if (GroupStatus == NEW_GROUP) 
                Temp = '-';
            MemMBlk(MOD_NEWSRC)[MemMLen(MOD_NEWSRC) + 1] = Temp;
            strcpy(MemMBlk(MOD_NEWSRC) + MemMLen(MOD_NEWSRC) + 2, Message);
            GrpNam(MemItms(MOD_NEWSRC)) = MemMBlk(MOD_NEWSRC) + MemMLen(MOD_NEWSRC);
            MemMLen(MOD_NEWSRC) += strlen(GrpNam(MemItms(MOD_NEWSRC))) + 1;
        }
        else {
            if (Overflow == TRUE)
                if ((MemALen(MOD_NEWSRC) + strlen(Message)) < AllocOverflow) {
                    if (GrpNow(MemItms(MOD_NEWSRC)) > GrpLst(MemItms(MOD_NEWSRC)))
                        if (GroupStatus == OLD_GROUP)
                            Temp = 'u';
                        else
                            Temp = 'n';
                    MemABlk(MOD_NEWSRC)[MemALen(MOD_NEWSRC)] = Temp;
                    Temp = ' ';
                    if (GroupStatus == NEW_GROUP) 
                        Temp = '-';
                    MemABlk(MOD_NEWSRC)[MemALen(MOD_NEWSRC) + 1] = Temp;
                    strcpy(MemABlk(MOD_NEWSRC) + MemALen(MOD_NEWSRC) + 2, Message);
                    GrpNam(MemItms(MOD_NEWSRC)) = MemABlk(MOD_NEWSRC) + MemALen(MOD_NEWSRC);
                    MemALen(MOD_NEWSRC) += strlen(GrpNam(MemItms(MOD_NEWSRC))) + 1;
                }
        }
        if ((IntT)strlen(GrpNam(MemItms(MOD_NEWSRC))) > GroupLen)
            GroupLen = strlen(GrpNam(MemItms(MOD_NEWSRC)));
        MemItms(MOD_NEWSRC)++;
    }
}

/* -------------------------------------------------------------------- *\
   Function:     VOID SaveNewsRC(NOARG);

   Prototype in: Main.H

   Description:  Save the updated NewsRC file making a backup first.

   Arguments:    None.

   Returns:      None.

   Pseudocode:   create the necessary path variables
                 if the file can't be opened
                   print error message
                   return
                 loop through the list of groups
                   if the group is not dead
                     build the group string
                     save the string to file
                 delete the old newsrc.bak if it exists
                 rename the current newsrc to newsrc.bak
                 rename the new newsrc.$$$ to newsrc

\* -------------------------------------------------------------------- */

VOID SaveNewsRC(NOARG)
{
    IntT j;
    ChrT OldPath[80];
    ChrT NewPath[80];

    PrtStatus("Saving any changed information...");
    CheckPath(Root, Newsrc);
    sprintf(OldPath, "%s.$$$", BuildLine);
    sprintf(NewPath, "%s.Bak", BuildLine);
    if ((NewsRC = fopen(OldPath, "w")) == NULL) {
        MessageWindow(" Unable to save master file", HLP_BADPATH);
        return;
    }
    for (j = 0; j < MemItms(MOD_NEWSRC); j++) {
        if (!GrpDead(j)) {
            sprintf(Message, "%s%c %ld %ld %c", GrpNam(j) + 2, 
              GrpSubd(j) ? ':' : '!', GrpNow(j), GrpLst(j),
              GrpPost(j) ? 'y' : GrpModr(j) ? 'm' : 'n'
            );
            fputs(Message, NewsRC);
            fputs("\n", NewsRC);
        }
    }
    fclose(NewsRC);
    j = access(NewPath, 0);
    if (j == 0)
        unlink(NewPath);                 /* delete newsrc.bak if exists */
    OldPath[strlen(OldPath) - 4] = '\0';
    rename(OldPath, NewPath);            /* ren newsrc newsrc.bak */
    OldPath[strlen(OldPath)] = '.';
    NewPath[strlen(NewPath) - 4] = '\0';
    rename(OldPath, NewPath);            /* ren newsrc.$$$ newsrc */
}

/* -------------------------------------------------------------------- *\
   Function:     IntT ReadGroupMenu(NOARG);

   Prototype in: Main.H

   Description:  Loads the sorted Group.Mnu file by Subscribed groups first, 
                 then the Unsubscribed groups. Turn the inactive flag off as 
                 well.

   Arguments:    None.

   Returns:      TRUE if menus were read in, otherwise FALSE

   Pseudocode:   if there are already menus loaded
                   return
                 if the file can't be opened
                   print error
                   return
                 initialize variables
                 while the end hasn't been reached
                   break up the scanned in string
                   if it's a subscribed group
                     add it to the list
                     store the index number
                 go back to the beginning of the file
                 while the end hasn't been reached
                   break up the scanned in string
                   if it's an unsubscribed group
                     add it to the list
                     store the index number
                 end the array
                 close the file

\* -------------------------------------------------------------------- */

IntT ReadGroupMenu(NOARG)
{
    if (MemItms(MOD_GROUPS) > 0) 
        return TRUE;
    CheckPath(TempDir, "Group.Mnu");
    if ((GroupMenu = fopen(BuildLine, "r")) == NULL) {
        MessageWindow(" Error: Can't find Group.Mnu!", HLP_BADPATH);
        return FALSE;
    }
    /*  we read the subscribed list to make it at the beginning of the
     *  users list of groups. Then we reposition at the beginning of 
     *  the file and read in the rest. 
     */
    MemItms(MOD_GROUPS) = 0;
    if (ViewSubs)
        GetGroupInfo(':');
    rewind(GroupMenu);   /*  return to beginning of file and start over  */
    if (ViewUnSubs)
        GetGroupInfo('!');
    MenuName[MemItms(MOD_GROUPS)] = '\0'; /* end with null to satisfy SelStr */
    fclose(GroupMenu);
    CheckPath(TempDir, "Group.Mnu");
    unlink(BuildLine);
    return TRUE;
}

VOID GetGroupInfo(ChrT SubType)
{
    IntT j = 0;

    sprintf(Message, "Getting %subscribed Groups...", SubType == ':' ? "S" : "Uns");
    PrtStatus(Message);
    while (fgets(Message, MAXCOMMLINE, GroupMenu) != NULL) {
        sscanf(Message, "%s %d", BuildLine, &j);
        if (BuildLine[strlen(BuildLine) - 1] == SubType) {
            GrpIdx(MemItms(MOD_GROUPS)) = j;
            MenuName[MemItms(MOD_GROUPS)++] = GrpNam(j);
            if (Connected == FALSE)    /* if we are not active         */
                DeadOff(j);            /* set flag to off to not clear */
        }
    }
}

/* -------------------------------------------------------------------- *\
   Function:     IntT ReadSubjectMenu(ChrP filename);

   Prototype in: Main.H

   Description:  

   Arguments:    filename  -  The name of the subject filename to load.

   Returns:      TRUE if a subject list was loaded sucessfully.
                 FALSE if there is a file or memory error.

   Pseudocode:   open the file
                   return if error
                 get the filesize
                 allocate the memory needed
                   return if error
                 initialize the variables
                 if it fits in the first block
                   if it's the last one read last time
                     move the current item pointer here
                   put the subject into memory
                 else
                   if overflow mode
                     if it fits into the overflow block
                       if it's the last one read last time
                         move the current item pointer here
                       put the subject into this block
                 close the array
                 close the file

\* -------------------------------------------------------------------- */

IntT ReadSubjectMenu(ChrP filename)
{
    struct stat FileStat;
    LngT LastRead;

    sprintf(BuildLine, "%s.%s", Root, CurGroup);
    CheckPath(BuildLine, filename);
    if ((SubjectList = fopen(BuildLine, "r")) == NULL) {
        if (Connected) {
            sprintf(Message, " Unable to open %s", BuildLine);
            MessageWindow(Message, HLP_BADPATH);
        }
        else {
            sprintf(Message, " No messages waiting in %s", BuildLine);
            MessageWindow(Message, HLP_BADPATH);
        }
        return FALSE;
    }
    fstat(fileno(SubjectList), &FileStat);
    if (AllocBlock(FileStat.st_size) == FALSE) {
        fclose(SubjectList);
        return FALSE;
    }
    MemItms(MOD_SUBJECTS) = 0;
    MemICur(MOD_SUBJECTS) = -1;
    PrtStatus("Getting Subject List...");
    while (fgets(Message, MAXCOMMLINE, SubjectList) != NULL) {
        Message[strlen(Message) - 1] = '\0';
        if ((IntT)strlen(Message) > VidWid)
            Message[VidWid] = '\0';
        if (MAXGROUPS > MemItms(MOD_SUBJECTS)) 
            if ((MemMLen(MOD_SUBJECTS) + strlen(Message)) < AllocAmount) {
                /* don't want to make it 0 if it's a new group, it'll jump */
                /* the second item on the list, keep it to -1 if it's the */
                /* first item */
                if (MemICur(MOD_SUBJECTS) == -1 && MemItms(MOD_SUBJECTS) > 0) {
                    sscanf(Message, "%ld", &LastRead);
                    if (LastRead == GrpLst(GrpIdx(MemICur(MOD_GROUPS))))
                        MemICur(MOD_SUBJECTS) = MemItms(MOD_SUBJECTS);
                }
                strcpy(MemMBlk(MOD_SUBJECTS) + MemMLen(MOD_SUBJECTS), Message);
                SubjectName[MemItms(MOD_SUBJECTS)] = MemMBlk(MOD_SUBJECTS) + MemMLen(MOD_SUBJECTS);
                MemMLen(MOD_SUBJECTS) += strlen(SubjectName[MemItms(MOD_SUBJECTS)++]) + 1;
            }
            else
                if (Overflow == TRUE)
                    if ((MemALen(MOD_SUBJECTS) + strlen(Message)) < AllocOverflow) {
                        /* don't want to make it 0 if it's a new group, it'll jump */
                        /* the second item on the list, keep it to -1 if it's the */
                        /* first item */
                        if (MemICur(MOD_SUBJECTS) == -1 && MemItms(MOD_SUBJECTS) > 0) {
                            sscanf(Message, "%ld", &LastRead);
                            if (LastRead == GrpLst(GrpIdx(MemICur(MOD_GROUPS))))
                                MemICur(MOD_SUBJECTS) = MemItms(MOD_SUBJECTS);
                        }
                        strcpy(MemABlk(MOD_SUBJECTS) + MemALen(MOD_SUBJECTS), Message);
                        SubjectName[MemItms(MOD_SUBJECTS)] = MemABlk(MOD_SUBJECTS) + MemALen(MOD_SUBJECTS);
                        MemALen(MOD_SUBJECTS) += strlen(SubjectName[MemItms(MOD_SUBJECTS)++]) + 1;
                    }
    }
    SubjectName[MemItms(MOD_SUBJECTS)] = '\0';   /* end with null for SelStr */
    fclose(SubjectList);
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     IntT ReadArticle(ChrP filename);

   Prototype in: Main.H

   Description:  Loads a specified article into memory. Loops through each 
                 character of the article and breaks when it exceeds the width 
                 of the screen. This allows the support of 132 column mode.

   Arguments:    filename  -  The name of the article to load.

   Returns:      TRUE if the article was loaded sucessfully
                 FALSE if there was a memory or file error

   Pseudocode:   build the article path
                 if the file can't be opened,
                   return an error
                 if can't allocate memory
                   return error
                 initialize the variables
                 loop through the file, one character at a time
                   if an end of line '\n' is reached
                     process the line
                   else
                     if it exceeds the screen width
                       process the line
                     else
                       add it to the existing line
                   if the line exceeds the maximum line width
                     truncate until '\n' is reached
                 close the array
                 close the file

\* -------------------------------------------------------------------- */

IntT ReadArticle(ChrP filename)
{
    struct stat FileStat;            /* size is long */
    IntT ch, j;

    sprintf(BuildLine, "%s.%s", Root, CurGroup);
    CheckPath(BuildLine, filename);
    if ((ArticleList = fopen(BuildLine, "r")) == NULL) {
        if (Connected) {
            sprintf(Message, " Unable to open %s", BuildLine);
            MessageWindow(Message, HLP_BADPATH);
        }
        else {
            sprintf(Message, " Unable to read %s from disk", BuildLine);
            MessageWindow(Message, HLP_BADPATH);
        }
        return FALSE;
    }
    fstat(fileno(ArticleList), &FileStat);
    if (AllocBlock(FileStat.st_size) == FALSE) {
        fclose(ArticleList);
        return FALSE;
    }

    MemItms(MOD_ARTICLES) = 0;
    MemICur(MOD_ARTICLES) = 0;
    ArtMemFull = TRUE;                      /* all the article loaded flag */
    SiteLen = 0;
    CommLinePtr = CommLineStart;
    while ((ch = fgetc(ArticleList)) >= 0) {  /* make sure no end of file (-1) */
        if (ch == '\n') {
            *CommLinePtr = '\0';
            ProcessArticle();
            CommLinePtr = CommLineStart;
        }
        else {
            if ((CommLinePtr - CommLineStart) > (VidWid - 1)) {
                *CommLinePtr = '\0';
                ProcessArticle();
                CommLinePtr = CommLineStart;
            }
            if (ch == 0x0C)   /* ^L usually is for spoilers, add x lines */
                for (j = 0; j < VidDep - 2; j++) {
                    *CommLinePtr = '\0';
                    ProcessArticle();
                    CommLinePtr = CommLineStart;
                }
            else
                *(CommLinePtr++) = (ChrT)ch;
            if (CommLinePtr == CommLineEnd)
                CommLinePtr--;
        }
    }
    ArticleLine[MemItms(MOD_ARTICLES)] = '\0'; /* end with null for SelStr  */
    fclose(ArticleList);
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     VOID ProcessArticle(NOARG);

   Prototype in: Fileio.c

   Description:  Process each line of the incoming article. If the article has 
                 been requested to be un"Rot-13"'d, convert any non-header 
                 text back to it's original form. The start line for reading 
                 is the first line past the first blank line of an article.

   Arguments:    None.

   Returns:      None.

   Pseudocode:   if this is the first blank line
                   set the current line here
                 if in rot-13 mode
                   convert all text to normal
                 if there are enough pointers left
                   if it fits in the first block
                     put it in the first block
                   else
                     if overflow mode
                       if it fits in the second block
                         put it in the second block
                       else
                         flag article as not loaded
                     else
                       flag article as not loaded

\* -------------------------------------------------------------------- */

VOID ProcessArticle(NOARG)
{
    IntT j;

    if (MemICur(MOD_ARTICLES) == 0 && strlen(CommLineStart) == 0)
        MemICur(MOD_ARTICLES) = MemItms(MOD_ARTICLES) + 1; /* first + blank */
    if (ArtState == AR_ROT13 && MemICur(MOD_ARTICLES) > 0) /* only body */
        for (j = 0; j < (IntT)strlen(CommLineStart); j++)
            CommLineStart[j] = Rotated(CommLineStart[j]);                /* rot-13 text */
    if (MAXGROUPS > MemItms(MOD_ARTICLES)) {
        if ((MemMLen(MOD_ARTICLES) + strlen(CommLineStart)) < AllocAmount) {
            strcpy(MemMBlk(MOD_ARTICLES) + MemMLen(MOD_ARTICLES), CommLineStart);
            ArticleLine[MemItms(MOD_ARTICLES)] = MemMBlk(MOD_ARTICLES) + MemMLen(MOD_ARTICLES);
            MemMLen(MOD_ARTICLES) += strlen(ArticleLine[MemItms(MOD_ARTICLES)++]) + 1;
        }
        else {
           if (Overflow == TRUE)
                if ((MemALen(MOD_ARTICLES) + strlen(CommLineStart)) < AllocOverflow) {
                    strcpy(MemABlk(MOD_ARTICLES) + MemALen(MOD_ARTICLES), CommLineStart);
                    ArticleLine[MemItms(MOD_ARTICLES)] = MemABlk(MOD_ARTICLES) + MemALen(MOD_ARTICLES);
                    MemALen(MOD_ARTICLES) += strlen(ArticleLine[MemItms(MOD_ARTICLES)++]) + 1;
                }
                else 
                    ArtMemFull = FALSE;
            else 
                ArtMemFull = FALSE;
        }
        if (SiteLen < strlen(ArticleLine[MemItms(MOD_ARTICLES)-1]))
            SiteLen = strlen(ArticleLine[MemItms(MOD_ARTICLES)-1]);
    }
}

/* -------------------------------------------------------------------- *\
   Function:     IntT LoadMacro(ChrP MacroFile);

   Prototype in: Main.H

   Description:  Load the macro file into memory and prepare for macro 
                 execution.

   Arguments:    MacroFile  -  The name of the file where the macro 
                 information is stored
 
   Returns:      TRUE if the array is loaded sucessfully
                 FALSE if there is a file or memory error

   Pseudocode:   if the macro file can't be opened
                   return error
                 if can't allocate the memory
                   return error
                 initialize the variables
                 loop through the file reading each command
                   if the command isn't blank or a comment
                     assign each command to a pointer
                 close the file

\* -------------------------------------------------------------------- */

IntT LoadMacro(ChrP MacroFile)
{
    struct stat FileStat;            /* size is long */

    if ((MacroList = fopen(MacroFile, "r")) == NULL) {
        sprintf(Message, " Error opening %s.", MacroFile);
        MessageWindow(Message, HLP_CFGBAD);
        return FALSE;
    }
    fstat(fileno(MacroList), &FileStat);
    MacroBlock = (ChrP)malloc((LenT)FileStat.st_size);
    if (MacroBlock == NULL) {
        sprintf(Message, " Unable to allocate memory to load %s", MacroFile);
        MessageWindow(Message, HLP_CFGMEM);
        fclose(MacroList);
        return FALSE;
    }
    MacroLen = 0;
    CurrentMacro = 0;
    NumMCommands = 0;
    while (fgets(Message, MAXCOMMLINE, MacroList) != NULL) {
        if (Message[0] != '\n' && Message[0] != ';') {  /* ignore blank line and comment */
            Message[strlen(Message) - 1] = '\0';
            strcpy(MacroBlock + MacroLen, Message);
            MacroArray[CurrentMacro] = MacroBlock + MacroLen;
            MacroLen += strlen(MacroArray[NumMCommands++]) + 1;
        }
    }
    fclose(MacroList);
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     IntT AllocBlock(LngT FileSize);

   Prototype in: Fileio.c

   Description:  Takes the passed filesize, determines each of the memory 
                 blocks and allocates the necessary space. After clearing all 
                 other blocks that are in use, reduces by 1024 until a block 
                 can be found that fits. If the block is reduced to 512 bytes, 
                 it passes back FALSE no matter what.

   Arguments:    FileSize  -  Size of block(s) to be allocated.

   Returns:      TRUE if the block(s) were created, otherwise FALSE.

   Pseudocode:   if the filesize is 0
                   return
                 if larger than the max size
                   invoke the overflow area
                 try to allocate the main block
                 if overflow
                   try to allocate the aux block
                 assign complete blocks to actual pointers
                 if any errors
                    return FALSE
                 return TRUE

\* -------------------------------------------------------------------- */

IntT AllocBlock(LngT FileSize)
{
    WrdT j;

    /* if the file is 0 bytes in size */
    AllocAmount = 0;
    AllocOverflow = 0;
    MemMLen(CmdMode) = 0;
    MemALen(CmdMode) = 0;
    if (FileSize == 0)
        return FALSE;
    /* if it's too big, create the second block */
    if (FileSize > MAXMEMSIZE) {  /* needs 23 bytes for overhead */
        AllocAmount = MAXMEMSIZE;
        AllocOverflow = (LenT)(FileSize - (LngT)AllocAmount);
        Overflow = TRUE;
        if (((LngT)AllocAmount + (LngT)AllocOverflow) != FileSize)
            MessageWindow(" Error: File exceeds maximum size allowable", HLP_CFGMEM);
    }
    else {
        AllocAmount = (LenT)FileSize;
        if (CmdMode == MOD_NEWSRC)    /* make it max size for additional */
            AllocAmount = MAXMEMSIZE;
            if (Overflow == TRUE)
                AllocOverflow = MAXMEMSIZE;
    }
    MemMBlk(CmdMode) = (ChrP)malloc(AllocAmount);
    if (MemMBlk(CmdMode) == NULL) {      /* start with groups and work down */
        ClearBlock(MOD_NEWSRC);
        MemMBlk(CmdMode) = (ChrP)malloc(AllocAmount);
        if (MemMBlk(CmdMode) == NULL) {
            ClearBlock(MOD_SUBJECTS);
            MemMBlk(CmdMode) = (ChrP)malloc(AllocAmount);
            if (MemMBlk(CmdMode) == NULL) {
                ClearBlock(MOD_ARTICLES);
                MemMBlk(CmdMode) = (ChrP)malloc(AllocAmount);
                if (MemMBlk(CmdMode) == NULL) {
                    for (j = AllocAmount; j > 1024; j-=1024) {
                        MemMBlk(CmdMode) = (ChrP)malloc(j);
                        if (MemMBlk(CmdMode) != NULL) {
                            AllocAmount = j;
                            sprintf(Message, " Only %u bytes loaded", j);
                            MessageWindow(Message, HLP_CFGMEM);
                            break;
                        }
                    }
                }
            }
        }
    }
    if (Overflow == TRUE && AllocAmount == MAXMEMSIZE) {
        MemABlk(CmdMode) = (ChrP)malloc(AllocOverflow);
        if (MemABlk(CmdMode) == NULL) {      /* start with groups and work down */
            ClearBlock(MOD_NEWSRC);
            MemABlk(CmdMode) = (ChrP)malloc(AllocAmount);
            if (MemABlk(CmdMode) == NULL) {
                ClearBlock(MOD_SUBJECTS);
                MemABlk(CmdMode) = (ChrP)malloc(AllocAmount);
                if (MemABlk(CmdMode) == NULL) {
                    ClearBlock(MOD_ARTICLES);
                    MemABlk(CmdMode) = (ChrP)malloc(AllocAmount);
                    if (MemABlk(CmdMode) == NULL) {
                        for (j = AllocAmount; j > 1024; j-=1024) {
                            MemABlk(CmdMode) = (ChrP)malloc(j);
                            if (MemABlk(CmdMode) != NULL) {
                                AllocOverflow = j;
                                sprintf(Message, " Only %u bytes loaded", j);
                                MessageWindow(Message, HLP_CFGMEM);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (Overflow == TRUE)
        if (MemABlk(CmdMode) == NULL)
            Overflow = FALSE;
    if (MemMBlk(CmdMode) == NULL)
        return FALSE;
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     VOID ClearBlock(IntT Block2Clr);

   Prototype in: Fileio.c

   Description:  Clears both the main block of memory and the overflow if it's 
                 in use.  Since the memory is cleared before this point, the 
                 clear routine is bypassed if we are trying the clear the 
                 current memory blocks. This prevents the clearing of the main 
                 block if we are trying to allocate the overflow block.

   Arguments:    Block2Clr  -  Blocks of memory to clear.

   Returns:      None.

   Pseudocode:   if not in current mode
                   if requested block is used
                     if clearing the newsrc block
                       save newsrc first
                     if overflow is used
                       clear overflow
                     clear reqblock

\* -------------------------------------------------------------------- */

VOID ClearBlock(IntT Block2Clr)
{
    if (Block2Clr != CmdMode) {
        if (MemMBlk(Block2Clr) != NULL) {                /* is it allocated? */
            if (Block2Clr == MOD_NEWSRC && ModSubs == TRUE) {/* save changed */
                SaveNewsRC();
                MemItms(MOD_GROUPS) = 0;
                HaveGroups = FALSE;
            }
            if (MemABlk(Block2Clr) != NULL) {         /* clear overflow area */
                free(MemABlk(Block2Clr));
                MemALen(Block2Clr) = 0;
            }
            free(MemMBlk(Block2Clr));
            MemMLen(Block2Clr) = 0;
            MemItms(Block2Clr) = 0;
            MemICur(Block2Clr) = 0;
        }
    }
}

