void initialization(void);
void graphic_setup(void);
void graphic_clear(void);
void init_screen(char *);
void print_graph(int, char *, int, int);

int fillcolor = 0;
int domain_picked = 0;
int mode_picked = 0;
int monitor = 0;
int monitorcga = 0;
int monitortype = 0;
int quitprogram = 0;
int server_picked = 0;
char organization[20];
char final[20];
int last_domain = 1;
int domains;
char excluded_servers[50][50];
int excluded = 0;


int main()
{
	msinit();
	delay(0);
	initialization();
	screen_setup();
	while (quitprogram == 0) selection_menu();
	wclose();
	textattr(LGREY + (BLACK << 4));
	clrscr();
	setlines(25);
	showcur();
    return 0;
}

void initialization()
{
    /*  Get the video type from the TCXL Functions  */
    if (VidHdw == 4 || VidHdw == 11) {
		monitorvga = 1;
		monitorega = 1;
		monitorcga = 1;
	}
    if (VidHdw == 2 || VidHdw == 9) {
		monitorega = 1;
		monitorcga = 1;
	}
    if (VidHdw > 6) monitor = 1;

	/*  Initialize the Graphics Functions used by TurboC  */
	detectgraph(&g_driver, &g_mode);
    switch (g_driver) {
        case IBM8514  : 
        case VGA      : bottom_limit = 480;
                        g_driver = VGA;
                        g_mode = VGAHI;
                        break;

        default       : g_driver = 0;
                        break;
    }

    registerbgifont(small_font);
    registerbgidriver(EGAVGA_driver);
}

void graphic_setup()
{
	int j, g_error;

    wintodisk(0, 0, 49, 79, "NetCD.Scn");
	initgraph(&g_driver, &g_mode, "");
	g_error = graphresult();
	if (g_error < 0) {
		cprintf("initgraph error: %s.\n", grapherrormsg(g_error));
		exit(1);
	}
}

void graphic_clear()
{
	closegraph();
    disktowin("NetCD.Scn");
	unlink("NetCD.Scn");
}

void init_screen(char *str_passed)
{
	int j, twidth;
	char buffer[20];
	char *strptr;

	strptr = malloc(20);

    setcolor(WHITE);
	setbkcolor((monitor==0 ? BLACK : BLUE));
	setusercharsize(2, 3, 1, 1);
	settextstyle(SMALL_FONT, HORIZ_DIR, 0);
	rectangle(3, 3, 637, (bottom_limit - 3));
	line( 3, bottom_limit - 33, 637, bottom_limit - 33);
	line(20, bottom_limit - 40, 630, bottom_limit - 40);
	line(24,  10,  24, bottom_limit - 40);
	for (j = (bottom_limit - 40); j > 5; j-=5) {
		if (j / 10 == (float) j / 10) {
			strptr = itoa((bottom_limit - 40) - j, buffer, 10);
			twidth = textwidth(strptr);
			outtextxy(18 - twidth, j - 5, strptr);
		}
		line( 19,   j,  24,   j);
	}
	setusercharsize(3, 2, 1, 1);
	twidth = textwidth(str_passed);
	outtextxy(630 - twidth, bottom_limit - 20, str_passed);
	setusercharsize(1, 1, 1, 1);
	strptr = "Total Available Space";
	outtextxy(30, bottom_limit - 30, strptr);
	strptr = "Total Space in Use";
	outtextxy(30, bottom_limit - 18, strptr);
    setfillstyle(SOLID_FILL, (monitor==0 ? BLACK : RED));
	setcolor(WHITE);
	bar3d( 10, bottom_limit - 7, 20, (bottom_limit - 18), 6, 0);
    setfillstyle(SOLID_FILL, (monitor==0 ? BLACK : LIGHTMAGENTA));
	setcolor(WHITE);
	bar3d( 10, bottom_limit - 18, 20, (bottom_limit - 28), 6, 1);
}

void print_graph(int which, char *s_name, int s_total, int s_used)
{
	int temp1 = (bottom_limit - 40) - s_total;
	int temp2 = (bottom_limit - 40) - s_used;
    int twidth = 0;
	int startloc = which * 25 + 2;
	char tempa[20] = "0", tempb[20] = "0";
	char *aptr, *bptr;

	settextstyle(SMALL_FONT, VERT_DIR, 0);
	if (temp1 < 10) {
		aptr = itoa(s_total, tempa, 10);
		temp1 = 10;
		twidth = textwidth(aptr);
	}
	if (temp2 < (twidth + 12)) {
		bptr = itoa(s_used, tempb, 10);
		temp2 = twidth + 12;
	}
    setfillstyle(SOLID_FILL, (monitor==0 ? BLACK : RED));
	setcolor(WHITE);
	bar3d(startloc, temp2, startloc + 15, (bottom_limit - 40), 6, 0);
	if (s_used > (bottom_limit - 50)) {
        setcolor((monitor==0 ? WHITE : WHITE));
		outtextxy(startloc + 2, temp2, bptr);
	}

    setfillstyle(SOLID_FILL, (monitor==0 ? BLACK : LIGHTMAGENTA));
	setcolor(WHITE);
	bar3d(startloc, temp1, startloc + 15, temp2, 6, 1);
	if (s_total > (bottom_limit - 40)) {
        setcolor((monitor==0 ? WHITE : YELLOW));
		outtextxy(startloc + 2, temp1, aptr);
	}

    setcolor((monitor==0 ? WHITE : WHITE));
	twidth = textwidth(s_name);
	outtextxy(startloc + 2, (bottom_limit - 45) - twidth, s_name);
}

