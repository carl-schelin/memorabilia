#define __UTILITY__

#include <dos.h>
#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <TcxlCod.H>
#include <TcxlEnt.H>
#include <TcxlHlp.H>
#include <TcxlInp.H>
#include <TcxlSel.H>
#include <TcxlStr.H>
#include <TcxlWin.H>
#include "Main.H"

/* -------------------------------------------------------------------- *\
   Function:     KeyT MessageWindow(ChrP MsgText, IntT Help);

   Prototype in: Main.H

   Description:  

   Arguments:    MsgText  -  Message to be displayed
                 Help     -  Error code

   Returns:      The key pressed.

   Pseudocode:   

\* -------------------------------------------------------------------- */

KeyT MessageWindow(ChrP MsgText, IntT Help)
{
    KeyT EscPressed = Key_Esc;
    WndT MsgWind;

    HlpWind(VidDep / 2 + 4, VidWid / 2 - 30, VidDep / 2 + 9, VidWid / 2 + 30, BOX_SPA|BOX_EXP);
    if (LogErrors == TRUE)
        fprintf(ErrorLog, "%s Error %d:%s\n", SysTime(0), Help, MsgText);
    if ((IntT)strlen(MsgText) > VidWid - 5)  /* in case it's wider than the screen */
        MsgText[VidWid-5] = '\0';
    HlpAdd(Help);
    MsgWind = WpopUp(CNT_CNT, 1, 1, 3, strlen(MsgText) + 3, 1, ColText(COL_ENTRY), ColText(COL_ENTRY));
    if (TcxlErr != W_ALLOCERR) {
        Wtitle("[F1=Help]", TTL_LFT, ColText(COL_ENTRY));
        FixShadow();
        Wputs(MsgText);
        EscPressed = KeyTime(27);
        Wactiv(MsgWind);
        Wclose();
    }
    HlpPop();
    HlpWind(VidDep / 2 - 10, VidWid / 2 - 30, VidDep / 2 + 10, VidWid / 2 + 30, BOX_SPA);
    return EscPressed;
}

/* -------------------------------------------------------------------- *\
   Function:     VOID CTYP FixShadow(NOARG);

   Prototype in: Main.H

   Description:  Adds the shadow to a requested window. It's used in this 
                 fashion because some of the other functions require a no 
                 argument function which this is.

   Arguments:    None.

   Returns:      None.

   Pseudocode:   add a shadow to the active window.

\* -------------------------------------------------------------------- */

VOID CTYP FixShadow(NOARG) 
{
    Wshadow(ColHLit(COL_DESKTOP));
}

/* -------------------------------------------------------------------- *\
   Function:     VOID CTYP DisplayTime(NOARG);

   Prototype in: Main.H

   Description:  This is the keyboard idle function. It puts the current time 
                 in the time window whenever the idle function is called. It 
                 also decrements the keydown variable for the search routine.
                 I tried to add a line number function by using the idle 
                 function but it made the display unreasonably jerky. This is 
                 probably as large as it can get.

   Arguments:    None.

   Returns:      None.

   Pseudocode:   get the current active window handle
                 make the time window active
                 display the time
                 if the queue is not zero
                   decrement by one
                   move the cursor down one
                 take the saved handle and make it active

\* -------------------------------------------------------------------- */

VOID CTYP DisplayTime(NOARG)
{
    WndT Active;

    Active = Whandle();
    Wactiv(TimeBar);
    Wprts(0, 1, ColText(COL_TIME), SysTime(1));
    Wactiv(Active);
}

/* -------------------------------------------------------------------- *\
   Function:     VOID CloseWind(WndT CloseWho);

   Prototype in: Main.H

   Description:  Makes the requested window active and then closes it. Use 
                 this to close a window rather than just Wclose()ing it since 
                 you never know what window you are on due to the idle 
                 function and you don't want to close the wrong one.

   Arguments:    CloseWho  -  The window to make active.

   Returns:      None.

   Pseudocode:   use the window handle and make it active
                 close the current active window

\* -------------------------------------------------------------------- */

VOID CloseWind(WndT CloseWho)
{
    Wactiv(CloseWho);
    Wclose();
}

/* -------------------------------------------------------------------- *\
   Function:     VOID PrtStatusBar(IntT Character);

   Prototype in: Utility.c

   Description:  This is the function used to print the spin character to the 
                 screen.

   Arguments:    Character  -  The character to use for the spin character

   Returns:      None.

   Pseudocode:   get the handle of the current window
                 make the status line active
                 print the spin character
                 make the old window active

\* -------------------------------------------------------------------- */

VOID PrtStatusBar(IntT Character)
{
    WndT Active;

    Active = Whandle();
    Wactiv(StatusLine);
    Wprtc(0, (BytT)(VidWid - 24), ColHLit(COL_STATUS), (ChrT)Character);
    Wactiv(Active);
}

/* -------------------------------------------------------------------- *\
   Function:     VOID PrtStatus(ChrP StatusMsg);

   Prototype in: Main.H

   Description:  Prints a status message to the status bar. Saves the message 
                 to the error log.

   Arguments:    StatusMsg  -  The status message to be printed

   Returns:      None.

   Pseudocode:   save the message to file
                 if the message is too long
                   truncate it
                 build the width format statement
                 create the message to be printed
                 get the handle of the active window
                 make the status line active
                 print the message
                 make the old window active

\* -------------------------------------------------------------------- */

VOID PrtStatus(ChrP StatusMsg)
{
    ChrT MsgHold[MAXCOMMLINE];
    ChrT MsgBuild[MAXCOMMLINE];
    WndT Active;

    if (LogErrors == TRUE)
        fprintf(ErrorLog, "%s %s\n", SysTime(0), StatusMsg);
    if ((IntT)strlen(StatusMsg) > (VidWid - 25))
        StatusMsg[VidWid - 25] = '\0';
    sprintf(MsgBuild, "%%-%ds", VidWid - 25);
    sprintf(MsgHold, MsgBuild, StatusMsg);
    Active = Whandle();
    Wactiv(StatusLine);
    Wprts(0, 0, ColText(COL_STATUS), MsgHold);
    Wactiv(Active);
}

/* -------------------------------------------------------------------- *\
   Function:     VOID SpinProp(IntT PropFlag);

   Prototype in: Main.H

   Description:  Keeps track of the last character printed so that the spin 
                 follows a sequence (makes it look like a spinning propeller 
                 or blocks rather than a line or random garbage).

   Arguments:    PropFlag: BLOCKS - print the block characters
                           PROPS  - print the propeller characters

   Returns:      None.

   Pseudocode:   check the passed flag
                   if block mode
                     make the next character active
                   if prop mode
                     make the next character active
                 print the active character

\* -------------------------------------------------------------------- */

VOID SpinProp(IntT PropFlag)
{
LCL IntT Propeller = 32;

    switch (PropFlag) {
        case BLOCKS : if (Propeller == 0xDC) Propeller = 0x20;
                      if (Propeller == 0xDD) Propeller = 0xDC;
                      if (Propeller == 0xDF) Propeller = 0xDD;
                      if (Propeller == 0xDE) Propeller = 0xDF;
                      if (Propeller == 0x20) Propeller = 0xDE;
                      break;

        case PROPS  : if (Propeller == 0x5C) Propeller = 0x20;
                      if (Propeller == 0xB3) Propeller = 0x5C;
                      if (Propeller == 0x2F) Propeller = 0xB3;
                      if (Propeller == 0xC4) Propeller = 0x2F;
                      if (Propeller == 0x20) Propeller = 0xC4;
                      break;
    }
    PrtStatusBar(Propeller);
}

/* -------------------------------------------------------------------- *\
   Function:     VOID CheckPath(ChrP BasePath, ChrP Filename);

   Prototype in: Main.H

   Description:  Takes the passed variables, converts the basepath to a valid 
                 path format and then verifies it. If it isn't valid only the 
                 filename is used, otherwise the full path is built to be used 
                 by the calling routine.

   Arguments:    BasePath  -  The path to convert and verify
                 Filename  -  The filename to add to the path when done

   Returns:      None.

   Pseudocode:   copy the path to message
                 if the path can't be found
                   if the path can't be created
                     build filename
                   else
                     build path+filename
                 else
                   build path+filename

\* -------------------------------------------------------------------- */

VOID CheckPath(ChrP BasePath, ChrP Filename)
{
    strcpy(Message, BasePath);
    if (VerifyPath() == FALSE)                      /* if path doesn't exist */
        if (CreatePath() == FALSE)         /* path too long? can't create it */
            strcpy(BuildLine, Filename);
        else
            sprintf(BuildLine, "%s\\%s", Message, Filename);
    else
        sprintf(BuildLine, "%s\\%s", Message, Filename);
}

/* -------------------------------------------------------------------- *\
   Function:     IntT VerifyPath(NOARG);

   Prototype in: Main.h

   Description:  

   Arguments:    None.

   Returns:      TRUE if the path already exists
                 FALSE if it must be created

   Pseudocode:   

\* -------------------------------------------------------------------- */

IntT VerifyPath(NOARG)
{
    IntT j, k, LenMsg, Access;

    LenMsg = strlen(Message);
    for (j = 0; j < LenMsg; j++) {
        if (Message[j] == '.')            /* convert dots to '\' */
            Message[j] = '\\';
        if (Message[j] == '\\')         /* if \\ is in path, shorted by one */
            if (Message[j-1] == '\\') {
                for (k = j; k < LenMsg; k++)
                    Message[k] = Message[k+1];
                LenMsg--;
            }
        if (Message[j] == '+')         /* bypass groups like comp.lang.c++ */
            Message[j] = 'a';          /* now it's comp\lang\caa */
    }
    Access = access(Message, 0);   /* does the path/file exist? */
    if (Access == -1) {
        return FALSE;   /* call create path with it's checking */
    }
    return TRUE;       /* don't call create path routine */
}

/* -------------------------------------------------------------------- *\
   Function:     IntT LoadOldNewsRC(NOARG);

   Prototype in: Main.H

   Description:  

   Arguments:    None

   Returns:      

   Pseudocode:   

\* -------------------------------------------------------------------- */

IntT CreatePath(NOARG)
{
    /* breakdown message from .'s to /'s and then create the directories
       for each path if they don't exist. return false if it couldn't create
       a directory otherwise return true. get the strlen initially, then
       replace each . with a null, check to see if the dir exists, if it 
       doesn't, create it. if it still doesn't exist, return false, 
       otherwise continue with the path check. if it all ends up alright
       at the end, return true */
    IntT j, Access, LenMsg, Start = 0;

    LenMsg = strlen(Message);
    if (Message[1] == ':')       /* in case the path includes the drive */
        Start = 3;
    if (Message[0] == '\\')      /* in case it's located in the root */
        Start = 1;
    for (j = Start; j <= LenMsg; j++) {
        if (Message[j] == '\\')
            Message[j] = '\0';
        if (Message[j] == '\0') {
            Access = access(Message, 0);
            if (Access == -1) {
                mkdir(Message);
                Access = access(Message, 0);
                if (Access == -1) {
                    return FALSE;
                }
            }
            if (j != LenMsg)
                Message[j] = '\\';
        }
    }
    return TRUE;
}

/* -------------------------------------------------------------------- *\
   Function:     ChrT Rotated(ChrT Character);

   Prototype in: Main.H

   Description:  Convert a character to it's rotated counterpart. This is the 
                 standard method used by the Internet Newsgroups to encode an 
                 obscene message.

   Arguments:    Character  -  The character to be modified.

   Returns:      Character is returned after is has been modified.

   Pseudocode:   if the character falls into the first range
                   add the first number
                 else
                   if the character falls into the second range
                     subtract the second number
                 return the modified character

\* -------------------------------------------------------------------- */

ChrT Rotated(ChrT Character)
{
    if ((Character > 64 && Character < 78) || (Character > 96 && Character < 109))
        Character += 13;
    else 
        if ((Character > 77 && Character < 91) || (Character > 108 && Character < 123))
            Character -= 13;
    return Character;
}

/* -------------------------------------------------------------------- *\
   Function:     VOID Refresh(NOARG);

   Prototype in: Main.H

   Description:  

   Arguments:    None

   Returns:      

   Pseudocode:   

\* -------------------------------------------------------------------- */

VOID Refresh(NOARG)
{
    Wactiv(MenuBar);
    WclrWin(ColText(COL_TIME));
    Wprtc(0, 1, ColHLit(COL_MENU), 'F');
    Wprts(0, 2, ColText(COL_MENU), "ile");
    Wprtc(0, 7, ColHLit(COL_MENU), 'C');
    Wprts(0, 8, ColText(COL_MENU), "ommands");
    Wprtc(0, 17, ColHLit(COL_MENU), 'S');
    Wprts(0, 18, ColText(COL_MENU), "ettings");
    Wprtc(0, 27, ColHLit(COL_MENU), 'E');
    Wprts(0, 28, ColText(COL_MENU), "dit Site");
    Wprts(0, (BytT)(VidWid - 19), ColText(COL_MENU), "F1=");
    Wprtc(0, (BytT)(VidWid - 16), ColHLit(COL_MENU), 'H');
    Wprts(0, (BytT)(VidWid - 15), ColText(COL_MENU), "elp");
    Wprtc(0, (BytT)(VidWid - 11), ColHLit(COL_MENU), '³');

    Wactiv(StatusLine);
    WclrWin(ColText(COL_STATUS));
    Wprtc(0, (BytT)(VidWid - 24), ColHLit(COL_STATUS), '³');
    Wprts(0, (BytT)(VidWid - 22), ColText(COL_STATUS), "Welcome to " PROGNAME);
}

/* -------------------------------------------------------------------- *\
   Function:     IntT LoadOldNewsRC(NOARG);

   Prototype in: Main.H

   Description:  

   Arguments:    None

   Returns:      

   Pseudocode:   

\* -------------------------------------------------------------------- */

IntT ProcessWait(NOARG)
{
    while (ComState != ST_NONE) {
        SpinProp(PROPS);
        DisplayTime();
        ProcessInput();
        if (kbhit()) {
            getch();
            if (MessageWindow(" Press <Esc> to cancel search", HLP_ABORT) == Key_Esc)
                return FALSE;
        }
    }
    PrtStatusBar('³');
    return TRUE;
}

VOID CTYP ShowSettings(NOARG)
{
    WndT GroupWind;
    ChrP update = " ", sort = " ", sorts = " ", views = " ", viewu = " ";
    ChrP viewa = " ", active = " ", enter = "[   Ok   ]";

    KbndIdle(NULL);
    if (!HaveGroups)  update[0] = 'û';
    if (SortMenus)    sort[0]   = 'û';
    if (SortSubjects) sorts[0]  = 'û';
    if (ViewSubs)     views[0]  = 'û';
    if (ViewUnSubs)   viewu[0]  = 'û';
    if (ViewActive)   viewa[0]  = 'û';
    if (Active)       active[0] = 'û';
    GroupWind = WpopUp(CNT_CNT, 0, 0, 8, 31, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
    FixShadow();
    Wprts(0,  5, ColText(COL_ENTRY), "Update Master News Listing");
    Wprts(1,  5, ColText(COL_ENTRY), "Sort Master News Listing");
    Wprts(2,  5, ColText(COL_ENTRY), "Sort Subject Listing");
    Wprts(3,  5, ColText(COL_ENTRY), "View Subscribed Groups");
    Wprts(4,  5, ColText(COL_ENTRY), "View Unsubscribed Groups");
    Wprts(5,  5, ColText(COL_ENTRY), "View Active Groups Only");
    Wprts(6,  5, ColText(COL_ENTRY), "Activate NNTP Access");
    EntDef(ColText(COL_ENTRY), ColMBar(COL_ENTRY), 8);
    EntFld(0,  1, update, "'['< >']'",  FLD_NUL, 1, FLD_CHG, ToggleCheck, 0);
    EntFld(1,  1, sort,   "'['< >']'",  FLD_NUL, 2, FLD_CHG, ToggleCheck, 0);
    EntFld(2,  1, sorts,  "'['< >']'",  FLD_DIS, 3, FLD_CHG, ToggleCheck, 0);
    EntFld(3,  1, views,  "'['< >']'",  FLD_NUL, 4, FLD_CHG, ToggleCheck, 0);
    EntFld(4,  1, viewu,  "'['< >']'",  FLD_NUL, 5, FLD_CHG, ToggleCheck, 0);
    EntFld(5,  1, viewa,  "'['< >']'",  FLD_DIS, 6, FLD_CHG, ToggleCheck, 0);
    EntFld(6,  1, active, "'['< >']'",  FLD_NUL, 7, FLD_CHG, ToggleCheck, 0);
    EntFld(8, 10, enter,  "??????????", FLD_NUL, 8, FLD_CHG, NULL, 0);
    EntGet(1);
    Wactiv(GroupWind);
    Wclose();
    KbndIdle(DisplayTime);
}

IntT CTYP ToggleCheck(ChrP b)
{
    b[0] = ' ';
    switch (EctlTag) {
        case 1 : 
            HaveGroups = !HaveGroups;
            if (!HaveGroups) b[0] = 'û';
            break;
        case 2 : 
            SortMenus = !SortMenus;
            if (SortMenus) b[0] = 'û';
            break;
        case 3 : 
            SortSubjects = !SortSubjects;
            if (SortSubjects) b[0] = 'û';
            break;
        case 4 : 
            ViewSubs = !ViewSubs;
            if (ViewSubs) b[0] = 'û';
            break;
        case 5 : 
            ViewUnSubs = !ViewUnSubs;
            if (ViewUnSubs) b[0] = 'û';
            break;
        case 6 : 
            ViewActive = !ViewActive;
            if (ViewActive) b[0] = 'û';
            break;
        case 7 : 
            Active = !Active;
            if (Active) b[0] = 'û';
            break;
    }
    return (0);
}

VOID CTYP DisplayProgress(IntT status, LngT start, LngT end)
{
LCL WndT Progress;
LCL IntT Remainder;
LCL IntT Count;
LCL FltT Increment;
LCL ChrP BarProgress = "²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²²";

/* print from 33 - int current on the block */

    switch (status) {
        case 1 :   /* open status window */
            Progress = WpopUp(CNT_CNT, 0, 0, 6, 36, BOX_SPA, ColText(COL_ENTRY), ColText(COL_ENTRY));
            FixShadow();
            Wprts(1, 11, ColText(COL_ENTRY), "Progress Report");
            sprintf(Message, "%lu", start);
            Wprts(2, 16, ColText(COL_ENTRY), Message);
            Wprts(4, 2, ColText(COL_ENTRY), "±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±±");
            sprintf(Message, "%ld", start);
            Wprts(5, 2, ColText(COL_ENTRY), Message);
            sprintf(Message, "%ld", end);
            Wprts(5, (BytT)(35 - strlen(Message)), ColText(COL_ENTRY), Message);
            Count = 0;
            Remainder = 0;

            /* setup done, calculate the breakpoints */
            Increment = (FltT)end - (FltT)start / 33.0;
            if (Increment < 1.0F)
                Increment = 1.0F;

            break;
        case 2 :   /* draw progress of download */
            Wactiv(Progress); /* don't assume that you have the active window */
            sprintf(Message, "%ld ", start);
            Wprts(2, 16, ColText(COL_ENTRY), Message);
            Count++;

            Remainder = Count / (IntT)Increment;
            Wprts(4, 2, ColHLit(COL_ENTRY), BarProgress + (33 - Remainder));

            break;
        case 3 :   /* close progress window */
            Wactiv(Progress);
            Wclose();
            break;
    }
}

