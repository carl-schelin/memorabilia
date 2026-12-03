#include <TcxlDef.H>

#define SITES                   23   /*  maximum number of sites to be used */
#define MAXCOMMLINE            513   /*  maximum size of the input line     */
#define COMBUFSIZE            1600
#define WAITFORIT               -2
#define UNKERROR                -1
#define MAXGROUPS   (unsigned)3000   /*  this should be around 128k */
#define MAXMEMSIZE           65000   /*  needs 23 bytes for overhead - 512 */
#define BLOCKS                   0
#define PROPS                    1
#define ENDXFER                "."
#define SEARCH_GROUP             0
#define SEARCH_SUBJECT           1
#define PROGNAME      "Metal, Tin"
#define ALLOWED                  0      /* posting status:   can post */
#define DENIED                   1      /*                 can't post */
#define GOODBYE                  2      /* no access, permission denied */
#define INMEMORY                 0
#define ONFILE                   1
#define ONNNTP                   2
#define PST_REPLY                0
#define PST_POST                 1
#define NEW_GROUP                0
#define OLD_GROUP                1

#define KF_OPEN        1    /* open the killfile */
#define KF_TESTLOCAL   2    /* test the line against info in the killfile */
#define KF_TESTGLOBAL  3    /* close the killfile */
#define KF_CLOSE       4    /* close the killfile */

#define UL_SORTLIST    1    /* sort the Old list of articles and open */
#define UL_OPEN        2    /* open the Old list of articles and load */
#define UL_TEST        3    /* test the current article against the passed one */
#define UL_CLOSE       4    /* close the Old list of articles */

#if (TCXLVER == 0x0534)
/* some keycodes chip forgot */
#define Key_Min    0x0C2D        /*  '-' key  */
#define Key_Equ    0x0D3D        /*  '=' key  */
#define Key_Sls    0x352F        /*  '/' key  */

#define Key_S_Equ  0x0D2B        /*  '+' key  */
#define Key_S_Min  0x0C5F        /*  '_' key  */
#define Key_S_Sls  0x353F        /*  '?' key  */

#endif

/* What mode are we in? */
#define MOD_NEWSRC               0
#define MOD_GROUPS               1
#define MOD_SUBJECTS             2
#define MOD_ARTICLES             3
#define MOD_SITES                4

/* color defines for metal */
#define COL_DESKTOP   0
#define COL_STATUS    1
#define COL_TIME      2
#define COL_SITE      3
#define COL_GROUP     4
#define COL_SUBJECT   5
#define COL_ARTICLE   6
#define COL_HELP      7
#define COL_MENU      8
#define COL_POPUP     9
#define COL_ENTRY    10

#define FLG_SUBD  0x01     /* Subscribed group                 */
#define FLG_POST  0x02     /* posting allowed                  */
#define FLG_MODR  0x04     /* group moderated                  */
#define FLG_DEAD  0x08     /* dead group, don't save next time */

/* defines for what I'm doing with the NNTP server */
#define ST_NONE                    0
#define ST_ESTABLISH_COMM          1
#define ST_READ_ANNOUNCE           2
#define ST_GROUP_RESP              3
#define ST_XHDR_RESP               4
#define ST_XHDR_SUBJ               5
#define ST_IN_GROUP                6
#define ST_ARTICLE_RESP            7
#define ST_REC_ARTICLE             8
#define ST_POST_WAIT_PERMISSION    9
#define ST_POST_WAIT_END          10
#define ST_POST_STATUS            11
#define ST_GROUP_REJOIN           12
#define ST_LIST_RESP              13
#define ST_LIST_GROUPLINE         14
#define ST_XHDR_DONE              15
#define ST_SAVE_RESP              16
#define ST_SAVE_ARTICLE           17
#define ST_QUIT_RESP              18

#define AR_NONE                    0
#define AR_NEXT                    1
#define AR_BACK                    2
#define AR_ROT13                   3
#define AR_SAVE                    4
#define AR_REPLY                   5

#define ER_NONE                    0
#define ER_CANT                    1

#define SB_NONE                    0
#define SB_REGEN                   1
#define SB_POST                    2

#define SEL_SITES                  0
#define KIL_SITES                  1
#define SEL_GROUPS                 2
#define KIL_GROUPS                 3
#define SEL_SUBJECTS               4
#define KIL_SUBJECTS               5
#define SEL_ARTICLES               6
#define KIL_ARTICLES               7

/* Response codes */
#define NOERROR             0

/*  General responses  */
#define NNTP_RDYPOST      200         /*  General responses  */
#define NNTP_RDYNOPST     201         /*  General responses  */
#define NNTP_NOSERVICE    400         /*  General responses  */
#define NNTP_UNKNOWN      500         /*  General responses  */
#define NNTP_SYNTAX       501         /*  General responses  */
#define NNTP_DENIED       502         /*  General responses  */
#define NNTP_FAULT        503         /*  General responses  */

/* Article responses */
#define NNTP_HEADBODY     220         /*  Article responses  */
#define NNTP_HEADONLY     221         /*  Article responses  */
#define NNTP_BODYONLY     222         /*  Article responses  */
#define NNTP_REQUEST      223         /*  Article responses  */
#define NNTP_XOVER        224         /*  */
#define NNTP_ANOGROUP     412         /*  Article responses  */
#define NNTP_NOARTICLE    420         /*  Article responses  */
#define NNTP_NOARTNUM     423         /*  Article responses  */
#define NNTP_ARTNFOUND    430         /*  Article responses  */

/* Group responses */
#define NNTP_GROUPSELD    211         /*  Group responses  */
#define NNTP_GNOGROUP     411         /*  Group responses  */

/* Help responses */
#define NNTP_HELP         100         /*  Help responses  */

/* IHave responses */
#define NNTP_ARTXFERD     235         /*  IHave responses  */
#define NNTP_SENDART      335         /*  IHave responses  */
#define NNTP_NOTWANTD     435         /*  IHave responses  */
#define NNTP_FAILED       436         /*  IHave responses  */
#define NNTP_REJECTED     437         /*  IHave responses  */

/* Last responses */
#define NNTP_NOLAST       422         /*  Last responses  */

/* List responses */
#define NNTP_LIST         215         /*  List responses  */

/* NewGroups responses */
#define NNTP_LISTNEW      231         /*  NewGroups responses  */

/* NewNews responses */
#define NNTP_NEWNEWS      230         /*  NewNews responses  */

/* Next responses */
#define NNTP_NONEXT       421         /*  Next responses  */

/* Post responses */
#define NNTP_ARTPOSTD     240         /*  Post responses  */
#define NNTP_RDYTOSEND    340         /*  Post responses  */
#define NNTP_NOPOSTING    440         /*  Post responses  */
#define NNTP_POSTFAIL     441         /*  Post responses  */

/* Quit responses */
#define NNTP_GOODBYE      205         /*  Quit responses  */

/* Slave responses */
#define NNTP_SLAVE        202         /*  Slave responses  */


/* standard help system defines */
#define HLP_MAIN              1
#define HLP_WARNING           2
#define HLP_UPGRADE           4
#define HLP_CONNECT           5
#define HLP_GBROWSE           6
#define HLP_SBROWSE           7
#define HLP_ABROWSE           8
#define HLP_ROT13            20
#define HLP_FILE             21
#define HLP_COMMANDS         22
#define HLP_SUBSCRIBE        23
#define HLP_UNSUBSCRIBE      24
#define HLP_KILL             25
#define HLP_GETALL           26
#define HLP_GETNEW           27
#define HLP_FIND             28
#define HLP_AGAIN            29
#define HLP_REGENERATE       30
#define HLP_SETTINGS         31
#define HLP_SYSINFO          32
#define HLP_USERINFO         33
#define HLP_SIGS             34
#define HLP_CONFIG           35
#define HLP_COLORS           36
#define HLP_EDIT             37
#define HLP_NEWSITE          38
#define HLP_OLDSITE          39
#define HLP_HELP             40
#define HLP_NEW              41
#define HLP_SAVE             42
#define HLP_SAVEAS           43
#define HLP_EXIT             44
#define HLP_NEXT             45
#define HLP_BACK             46
#define HLP_REPLY            47
#define HLP_THREAD           48
#define HLP_POST             49
#define HLP_SITES            50
#define HLP_PRINT            51
#define HLP_SHELL            52
#define HLP_CMD_KILL_GLOBAL  53
#define HLP_CMD_KILL_TEXT    54

/* MessageWindow Help Screens */
#define HLP_CFGBAD           100
#define HLP_CFGLARGE         101
#define HLP_CFGMEM           102
#define HLP_SAVBAD           103
#define HLP_SAVABORT         104
#define HLP_SAVACCESS        105
#define HLP_GRPSUB           106
#define HLP_ARTKILL          107
#define HLP_ARTSAVE          108
#define HLP_GRPUNSUB         109
#define HLP_BADIP            110
#define HLP_BADSOCK          111
#define HLP_INITERR          112
#define HLP_BADPATH          113
#define HLP_NOSUBJECT        114
#define HLP_NODEL            115
#define HLP_NOTFOUND         116
#define HLP_NOCONNECT        117
#define HLP_REALERR          118
#define HLP_ERRCONNECT       119
#define HLP_GOODBYE          120
#define HLP_BADGROUP         121
#define HLP_UNKCODE          122
#define HLP_WOW              123
#define HLP_POSTED           124
#define HLP_NOTPOSTED        125
#define HLP_DEBUG            126
#define HLP_SOLONG           127
#define HLP_ABORT            128
#define HLP_TRASHED          129
#define HLP_DENIED           130
#define HLP_NOPOSTING        131
#define HLP_MODERATED        132
#define HLP_BYPASS           133
#define HLP_COMMAND          134
#define HLP_MAXOLDS          135

#define HLP_CATALOG          200
#define HLP_INDEX            220
#define HLP_ABOUT            221
#define HLP_DISCLAIMER       222


#ifdef __MAIN__
LenT AllocAmount;
LenT AllocOverflow;
IntT Overflow = FALSE;

WndT DeskTop;
WndT MenuBar;
WndT TimeBar;
WndT StatusLine;
WndT SelGroups;
WndT SelSubjects;
WndT SelArticles;
WndT DebugWnd;

ChrT SearchStr[81];
ChrT Message[MAXCOMMLINE];
ChrT BuildLine[MAXCOMMLINE];
ChrT ErrMsg[132];
ChrT CommBuff[COMBUFSIZE];

ChrT CommLineStart[MAXCOMMLINE];
ChrP CommLinePtr;
ChrP CommLineEnd;

ChrT Root[81];
ChrT Download[81];
ChrT TempDir[81];
ChrT Killfile[12];
ChrT Newsrc[12];
ChrP YesNo[] = {"Yes", "No", NULL};
IntT KillArticle = TRUE;
IntT Connected = FALSE;
IntT Running = TRUE;
IntT Reading = TRUE;
IntT HaveGroups = FALSE;
IntT LogErrors = FALSE;
IntT Macro = FALSE;
IntT ModSubs = FALSE;
IntT ArtMemFull = TRUE;
IntT Debug = FALSE;
IntT UsingMenu = FALSE;
IntT SortMenus = TRUE;
IntT SortSubjects = TRUE;
IntT LoopGroup = TRUE;
IntT LoopSubject = TRUE;
IntT ViewStats = TRUE;
IntT ViewSubs = TRUE;
IntT ViewUnSubs = TRUE;
IntT ViewActive = FALSE;
IntT Active = TRUE;
IntT DebugStatus = FALSE;

IntT ComState = ST_ESTABLISH_COMM;
IntT SubState = SB_NONE;
IntT ArtState = AR_NONE;
IntT ErrState = ER_NONE;
IntT Posting = DENIED;
IntT SearchType = SEARCH_GROUP;
IntT CmdMode = MOD_SITES;
ChrT DTChar = 0xB0;
LngT FirstArticle;
LngT LastArticle;
ChrT GroupType;
LngT ArticleOffset = 0L;

ChrT CurArt[12];
ChrT MemArt[12];
ChrT CurGroup[COMBUFSIZE];
ChrT MemGroup[COMBUFSIZE];

ChrP Sites[SITES];
WrdT SiteLen = 0;
IntT WhichSite = 0;
IntT NumSites = 0;
ChrT Header[25];

FILE *GroupList;
FILE *SubjectList;
FILE *ArticleList;
FILE *NewsRC;
FILE *GroupMenu;
FILE *MacroList;
FILE *ErrorLog;

IntT  GroupLen;                /* for window size                    */
IntT  NumNew;                  /* total new groups                   */
IntT  NumDeceased;             /* total deactivated groups           */
IntT  NumActive;               /* total groups with messages         */
LngT  NumMsgs;                 /* total available messages           */
LngT  NumUnread;               /* total unread messages              */
ChrP  MenuName[MAXGROUPS];     /* pointers to items                  */
ChrP  SubjectName[MAXGROUPS];  /* pointers to items in list          */
ChrP  ArticleLine[MAXGROUPS];  /* pointers to each line of article   */

ChrFP MacroBlock;
WrdT  MacroLen;
IntT  CurrentMacro;
IntT  NumMCommands;
ChrP  MacroArray[500];
#else
GBL LenT AllocAmount;
GBL LenT AllocOverflow;
GBL IntT Overflow;

GBL WndT DeskTop;
GBL WndT MenuBar;
GBL WndT TimeBar;
GBL WndT StatusLine;
GBL WndT SelGroups;
GBL WndT SelSubjects;
GBL WndT SelArticles;
GBL WndT DebugWnd;

GBL ChrT SearchStr[MAXCOMMLINE];
GBL ChrT Message[MAXCOMMLINE];
GBL ChrT BuildLine[MAXCOMMLINE];
GBL ChrT ErrMsg[132];
GBL ChrT CommBuff[COMBUFSIZE];

GBL ChrT CommLineStart[MAXCOMMLINE];
GBL ChrP CommLinePtr;
GBL ChrP CommLineEnd;

GBL ChrT Root[81];
GBL ChrT Download[81];
GBL ChrT TempDir[81];
GBL ChrT Killfile[12];
GBL ChrT Newsrc[12];
GBL ChrP YesNo[];
GBL IntT KillArticle;
GBL IntT ComState;
GBL IntT SubState;
GBL IntT ArtState;
GBL IntT ErrState;
GBL IntT LoopGroup;
GBL IntT LoopSubject;
GBL IntT ViewStats;
GBL IntT ViewSubs;
GBL IntT ViewUnSubs;
GBL IntT ViewActive;
GBL IntT Active;
GBL IntT DebugStatus;

GBL IntT Connected;
GBL IntT Running;
GBL IntT Reading;
GBL IntT HaveGroups;
GBL IntT LogErrors;
GBL IntT Macro;
GBL IntT ModSubs;
GBL IntT ArtMemFull;
GBL IntT Posting;
GBL IntT SearchType;
GBL IntT Debug;
GBL IntT CmdMode;
GBL IntT UsingMenu;
GBL IntT SortMenus;
GBL IntT SortSubjects;
GBL ChrT DTChar;
GBL LngT FirstArticle;
GBL LngT LastArticle;
GBL ChrT GroupType;
GBL LngT ArticleOffset;

GBL ChrT CurArt[12];
GBL ChrT MemArt[12];
GBL ChrT CurGroup[COMBUFSIZE];
GBL ChrT MemGroup[COMBUFSIZE];

GBL ChrP Sites[SITES];
GBL WrdT SiteLen;
GBL IntT WhichSite;
GBL IntT NumSites;
GBL ChrT Header[25];

GBL FILE *GroupList;
GBL FILE *SubjectList;
GBL FILE *ArticleList;
GBL FILE *NewsRC;
GBL FILE *GroupMenu;
GBL FILE *MacroList;
GBL FILE *ErrorLog;

GBL IntT  GroupLen;                /* for window size                    */
GBL IntT  NumNew;                  /* new groups                         */
GBL IntT  NumDeceased;             /* deactivated groups                 */
GBL IntT  NumActive;               /* total groups with messages         */
GBL LngT  NumMsgs;                 /* total available messages           */
GBL LngT  NumUnread;               /* total unread messages              */
GBL ChrP  MenuName[MAXGROUPS];     /* pointers to items                  */
GBL ChrP  SubjectName[MAXGROUPS];  /* pointers to items in list          */
GBL ChrP  ArticleLine[MAXGROUPS];  /* pointers to each line of article   */

GBL ChrFP MacroBlock;
GBL WrdT  MacroLen;
GBL IntT  CurrentMacro;
GBL IntT  NumMCommands;
GBL ChrP  MacroArray[500];
#endif

/* color structure */
struct ColCtl {
    AtrT Window;                                       /*  Window color      */
    AtrT Text;                                         /*  Text color        */
    AtrT Bar;                                          /*  Menubar color     */
    AtrT Highlight;                                    /*  Hightlight color  */
} ColorSetup[11];

#define ColWind(c)  (ColorSetup[(c)].Window)
#define ColText(c)  (ColorSetup[(c)].Text)
#define ColMBar(c)  (ColorSetup[(c)].Bar)
#define ColHLit(c)  (ColorSetup[(c)].Highlight)

/* Control Structure */
struct MemCtl {
    ChrFP MainBlock;                      /*  Far Pointer to 65000 bytes     */
    ChrFP AuxBlock;                       /*  Backup Pointer to 65000 bytes  */
    WrdT  MainLen;                        /*  Actual Length of first block   */
    WrdT  AuxLen;                         /*  Actual Length of second block  */
    IntT  NumItems;                       /*  How Many individual items      */
    IntT  CurrentItem;                    /*  What is the current item       */
} MemBlocks[4];

#define MemMBlk(m)  (MemBlocks[(m)].MainBlock)
#define MemABlk(m)  (MemBlocks[(m)].AuxBlock)
#define MemMLen(m)  (MemBlocks[(m)].MainLen)
#define MemALen(m)  (MemBlocks[(m)].AuxLen)
#define MemItms(m)  (MemBlocks[(m)].NumItems)
#define MemICur(m)  (MemBlocks[(m)].CurrentItem)

struct SubCtl {
    ChrP GroupName;               /* pointers to items           */
    LngT Current;                 /* highest message             */
    LngT LastSeen;                /* last message read           */
    IntT Index;                   /* where it's actually located */
    FlgT StatFlag;                /* flag to save space          */
} GroupSupport[MAXGROUPS];

#define GrpNam(x)  GroupSupport[(x)].GroupName   /* pointer to memory block */
#define GrpNow(x)  GroupSupport[(x)].Current     /* Oldest message          */
#define GrpLst(x)  GroupSupport[(x)].LastSeen    /* Last message seen       */
#define GrpIdx(x)  GroupSupport[(x)].Index       /* sorted pointer          */
#define GrpFlg(x)  GroupSupport[(x)].StatFlag    /* flag                    */
#define GrpSubd(x) (0 != (GrpFlg((x)) & FLG_SUBD)) /* if subscribed */
#define GrpPost(x) (0 != (GrpFlg((x)) & FLG_POST)) /* if postable group */
#define GrpModr(x) (0 != (GrpFlg((x)) & FLG_MODR)) /* if moderated group */
#define GrpDead(x) (0 != (GrpFlg((x)) & FLG_DEAD)) /* dead group? */

#define SubOn(x)   (GrpFlg((x)) |= FLG_SUBD)   /* group is subscribed        */
#define SubOff(x)  (GrpFlg((x)) &= ~FLG_SUBD)  /* group is not subscribed    */
#define DeadOn(x)  (GrpFlg((x)) |= FLG_DEAD)   /* group is deleted           */
#define DeadOff(x) (GrpFlg((x)) &= ~FLG_DEAD)  /* group is still available   */
#define PostOn(x)  (GrpFlg((x)) |= FLG_POST)   /* you can post to this group */
#define PostOff(x) (GrpFlg((x)) &= ~FLG_POST)  /* no posting allowed         */
#define ModOn(x)   (GrpFlg((x)) |= FLG_MODR)   /* moderated group, no post   */

/* functions */

#ifdef __CONFIG__
ChrP GetConfig(ChrP Header, ChrP Variable);
IntT LoadConfig(ChrP ConfigFile);
VOID ClearConfig(NOARG);
#else
GBL ChrP GetConfig(ChrP Header, ChrP Variable);
GBL IntT LoadConfig(ChrP ConfigFile);
GBL VOID ClearConfig(NOARG);
#endif

#ifdef __MACRO__
ChrP GetMacro(ChrP Header, ChrP Variable);
IntT LoadMacro(ChrP MacroFile);
VOID ClearMacro(NOARG);
#else
GBL ChrP GetMacro(ChrP Header, ChrP Variable);
GBL IntT LoadMacro(ChrP MacroFile);
GBL VOID ClearMacro(NOARG);
#endif

#ifdef __SUBJECT__
IntT RequestSubjects(NOARG);
VOID GetSubjects(NOARG);          /* process and view subjects               */
#else
GBL IntT RequestSubjects(NOARG);
GBL VOID GetSubjects(NOARG);      /* process and view subjects               */
#endif

#ifdef __ARTICLE__
IntT RequestArticles(NOARG);
VOID GetArticles(NOARG);          /* process and view article requested      */
#else
GBL IntT RequestArticles(NOARG);
GBL VOID GetArticles(NOARG);      /* process and view article requested      */
#endif

#ifdef __GROUP__
VOID RequestGroups(NOARG);
VOID GetGroups(NOARG);            /* process and view menus                  */
#else
GBL VOID RequestGroups(NOARG);
GBL VOID GetGroups(NOARG);        /* process and view menus                  */
#endif

#ifdef __SORTGROUP__
VOID FormatGroup(NOARG);
IntT KillGroupLine(IntT KillFlag, ChrP Data);
IntT SplitGroup(NOARG);
VOID SortGroup(IntT NumFiles);
VOID BuildSortedGroupList(IntT NumFiles);
VOID BuildNewGroup(IntT NumFiles);
#else
GBL VOID FormatGroup(NOARG);
GBL IntT KillGroupLine(IntT KillFlag, ChrP Data);
GBL IntT SplitGroup(NOARG);
GBL VOID SortGroup(IntT NumFiles);
GBL VOID BuildSortedGroupList(IntT NumFiles);
GBL VOID BuildNewGroup(IntT NumFiles);
#endif

#ifdef __FILEIO__
IntT LoadOldNewsRC(NOARG);
VOID BuildGroup(IntT GroupStatus);
VOID SaveNewsRC(NOARG);
IntT ReadGroupMenu(NOARG);
IntT ReadSubjectMenu(ChrP filename);
IntT ReadArticle(ChrP filename);
#else
GBL IntT LoadOldNewsRC(NOARG);
GBL VOID BuildGroup(IntT GroupStatus);
GBL VOID SaveNewsRC(NOARG);
GBL IntT ReadGroupMenu(NOARG);
GBL IntT ReadSubjectMenu(ChrP filename);
GBL IntT ReadArticle(ChrP filename);
#endif

#ifdef __OPTIONS__
VOID CTYP MenuSystem(IntT MenuSelect);
VOID KeySelection(IntT Option);
VOID CTYP CapAll(NOARG);
VOID CTYP CapNew(NOARG);
#else
GBL VOID CTYP MenuSystem(IntT MenuSelect);
GBL VOID KeySelection(IntT Option);
GBL VOID CTYP CapAll(NOARG);
GBL VOID CTYP CapNew(NOARG);
#endif

#ifdef __POST__
IntT PostArticle(IntT PostType);
#else
GBL IntT PostArticle(IntT PostType);
#endif

#ifdef __PROCESS__
IntT ProcessInput(NOARG);
#else
GBL IntT ProcessInput(NOARG);
#endif

#ifdef __SOCKET__
int InitCom(void);
int SetupSockets(char *HostIP, int Socket);
int GetComLine(void);
void PutComLine(char *line);
void CloseCom(void);
#else
extern int InitCom(void);
extern int SetupSockets(char *HostIP, int Socket);
extern int GetComLine(void);
extern void PutComLine(char *line);
extern void CloseCom(void);
#endif

#ifdef __SORTSUBJECT__
VOID FormatSubject(NOARG);
IntT SplitSubject(NOARG);
VOID SortSubject(IntT NumFiles);
VOID BuildSortedList(IntT NumFiles);
VOID BuildSubject(IntT NumFiles);
IntT KillSubjectLine(IntT KillFlag, ChrP Data);
VOID UpdateOldList(BytT Flag, ChrP Article);
#else
GBL VOID FormatSubject(NOARG);
GBL IntT SplitSubject(NOARG);
GBL VOID SortSubject(IntT NumFiles);
GBL VOID BuildSortedList(IntT NumFiles);
GBL VOID BuildSubject(IntT NumFiles);
GBL IntT KillSubjectLine(IntT KillFlag, ChrP Data);
GBL VOID UpdateOldList(BytT Flag, ChrP Article);
#endif

#ifdef __UTILITY__
KeyT MessageWindow(ChrP MsgText, IntT Help);
VOID CTYP FixShadow(NOARG);
VOID CTYP DisplayTime(NOARG);
VOID CloseWind(WndT CloseWho);
VOID PrtStatus(ChrP StatusMsg);
VOID PrtStatusBar(IntT Character);
VOID SpinProp(IntT PropFlag);
VOID CheckPath(ChrP BasePath, ChrP Filename);
IntT VerifyPath(NOARG);
IntT CreatePath(NOARG);
ChrT Rotated(ChrT Character);
VOID Refresh(NOARG);
IntT ProcessWait(NOARG);
VOID CTYP ShowSettings(NOARG);
IntT CTYP ToggleCheck(ChrP b);
VOID CTYP DisplayProgress(IntT status, LngT start, LngT end);
VOID CTYP DebugWindow(NOARG);
#else
GBL KeyT MessageWindow(ChrP MsgText, IntT Help);
GBL VOID CTYP FixShadow(NOARG);
GBL VOID CTYP DisplayTime(NOARG);
GBL VOID CloseWind(WndT CloseWho);
GBL VOID PrtStatus(ChrP StatusMsg);
GBL VOID PrtStatusBar(IntT Character);
GBL VOID SpinProp(IntT PropFlag);
GBL VOID CheckPath(ChrP BasePath, ChrP Filename);
GBL IntT VerifyPath(NOARG);
GBL IntT CreatePath(NOARG);
GBL ChrT Rotated(ChrT Character);
GBL VOID Refresh(NOARG);
GBL IntT ProcessWait(NOARG);
GBL VOID CTYP ShowSettings(NOARG);
GBL IntT CTYP ToggleCheck(ChrP b);
GBL VOID CTYP DisplayProgress(IntT status, LngT start, LngT end);
GBL VOID CTYP DebugWindow(NOARG);
#endif

