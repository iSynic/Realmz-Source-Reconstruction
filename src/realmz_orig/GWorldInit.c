/* Realmz 2.0.4 -- GWorldInit.c */
/****************************** allocbuffers (CODE 12 + 0x1A14, 308B) ************************/
/* Allocates pixel storage for the 3 offscreen Color QuickDraw PixMaps (gthePixels, gbuff2/3) */
short allocbuffers(void)
{
	Rect r;
	long w, h, sz;
	short rb, err;
	Ptr p;

	r = (*gthePixels)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gthePixels)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err)
	{
		(*gthePixels)->rowBytes = rb | 0x8000;
		(*gthePixels)->baseAddr = p;
	}
	else
	{
		memout();
	}

	r = (*gbuff2pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff2pm)->pixelSize * ((w + 15) / 16)) * 2);
	sz = (long)rb * h;
	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff2pm)->rowBytes = rb | 0x8000;
		(*gbuff2pm)->baseAddr = p;
	}
	else
	{
		memout();
	}

	p = NewPtrClear(sz);
	err = MemError();
	if (!err)
	{
		(*gbuff3pm)->rowBytes = rb | 0x8000;
		(*gbuff3pm)->baseAddr = p;
	}
	else
	{
		memout();
	}
	return err;
}

/* Realmz 2.0.4 -- GWorldInit_seg12.c */

/**************************** initbuffers (CODE 12 + 0x1EFA, 700B) ***************************/
/* Allocates and configures the 3 offscreen 8-bit Color QuickDraw PixMaps and color table */
void initbuffers(void)
{
	long unused;
	Rect r;
	register short err;

	r.top = 0;
	r.left = 0;
	r.right = 640;
	r.bottom = 320;
	gMainDevice = GetMainDevice();
	gthePixels = NewPixMap();
	gbuff2pm = NewPixMap();
	gbuff3pm = NewPixMap();
	(**gthePixels).bounds = r;
	(**gthePixels).pixelSize = 8;

	r.top = 0;
	r.left = 0;
	r.right = 320;
	r.bottom = 320;
	(**gbuff2pm).bounds = r;
	(**gbuff2pm).pixelSize = 8;
	(**gbuff3pm).bounds = r;
	(**gbuff3pm).pixelSize = 8;

	allocbuffers();

	gColorTable = (**(**gMainDevice).gdPMap).pmTable;
	err = HandToHand((Handle *)&gColorTable);
	if (err == noErr)
	{
		(**gColorTable).ctFlags = 0;
		for (err = 0; err <= (**gColorTable).ctSize; err++)
			(**gColorTable).ctTable[err].value = err;
		DisposHandle((Handle)(**gthePixels).pmTable);
		(**gthePixels).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff2pm).pmTable);
		(**gbuff2pm).pmTable = gColorTable;
		DisposHandle((Handle)(**gbuff3pm).pmTable);
		(**gbuff3pm).pmTable = gColorTable;
	}
	else
		memout();

	(**gthePixels).pixelType = 0;
	(**gthePixels).cmpCount = 1;
	(**gthePixels).cmpSize = 8;
	(**gthePixels).packType = 0;
	(**gthePixels).packSize = 0;
	(**gthePixels).planeBytes = 0;
	(**gthePixels).pmVersion = 0;

	(**gbuff2pm).pixelType = 0;
	(**gbuff2pm).cmpCount = 1;
	(**gbuff2pm).cmpSize = 8;
	(**gbuff2pm).packType = 0;
	(**gbuff2pm).packSize = 0;
	(**gbuff2pm).planeBytes = 0;
	(**gbuff2pm).pmVersion = 0;

	(**gbuff3pm).pixelType = 0;
	(**gbuff3pm).cmpCount = 1;
	(**gbuff3pm).cmpSize = 8;
	(**gbuff3pm).packType = 0;
	(**gbuff3pm).packSize = 0;
	(**gbuff3pm).planeBytes = 0;
	(**gbuff3pm).pmVersion = 0;

	HNoPurge((Handle)gthePixels);
	HNoPurge((Handle)gbuff2pm);
	HNoPurge((Handle)gbuff3pm);
	HLock((Handle)gthePixels);
	HLock((Handle)gbuff2pm);
	HLock((Handle)gbuff3pm);
}

/****************************** drawline (CODE 12 + 0x21B6, 146B) ****************************/
/* Draws a targeting line from active character to (linex, liney) and XOR-blits reticle */
void drawline(void)
{
	if (monpos_flag == 5) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}

/* Realmz 2.0.4 -- GWorldInit_seg17.c */

/************************************** Render (CODE 17 + 0x02D8, 1406B) *******************************/
void Render(void)
{
	Rect source, dest;

	SetRect(&source, 0, 0, 256, 192);
	CopyBits((BitMap *)*gFloorPix, (BitMap *)*gBackPix, &source, &source, srcCopy, 0L);

	/* vwalls 5th row */
	if (gPlayer.vWall[0])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[0] - 1][0], &VERTDEST[0], transparent, 0L);
	}
	if (gPlayer.vWall[1])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[1] - 1][1], &VERTDEST[1], transparent, 0L);
	}

	/* 4th row */
	for (t = 0; t < 5; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL4[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	if (gPlayer.pillar[0])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[3], &LEFT_PILLAR_RECT[3], transparent, 0L);
	}
	if (gPlayer.pillar[1])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[3], &RIGHT_PILLAR_RECT[3], transparent, 0L);
	}

	/* vwalls 4th row */
	if (gPlayer.vWall[2])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[2] - 1][2], &VERTDEST[2], transparent, 0L);
	}
	if (gPlayer.vWall[3])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[3] - 1][3], &VERTDEST[3], transparent, 0L);
	}

	for (t = 5; t < 8; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL3[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 3rd row */
	if (gPlayer.pillar[2])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &LEFT_PILLAR_RECT[2], transparent, 0L);
	}
	if (gPlayer.pillar[3])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &RIGHT_PILLAR_RECT[2], transparent, 0L);
	}

	/* vwalls 3rd row */
	if (gPlayer.vWall[4])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[4] - 1][4], &VERTDEST[4], transparent, 0L);
	}
	if (gPlayer.vWall[5])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[5] - 1][5], &VERTDEST[5], transparent, 0L);
	}

	for (t = 8; t < 11; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL2[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 2nd row */
	if (gPlayer.pillar[4])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &LEFT_PILLAR_RECT[1], transparent, 0L);
	}
	if (gPlayer.pillar[5])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &RIGHT_PILLAR_RECT[1], transparent, 0L);
	}

	/* vwalls 2nd row */
	if (gPlayer.vWall[6])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[6] - 1][6], &VERTDEST[6], transparent, 0L);
	}
	if (gPlayer.vWall[7])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[7] - 1][7], &VERTDEST[7], transparent, 0L);
	}

	for (t = 11; t < 14; t++)
	{
		if (gPlayer.hWall[t])
		{
			CopyBits((BitMap *)*gHWallsPix, (BitMap *)*gBackPix, &WALL1[gPlayer.hWall[t] - 1], &WALLDEST[t], transparent, 0L);
		}
	}

	/* 1st row */
	if (gPlayer.pillar[6])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &LEFT_PILLAR_RECT[0], transparent, 0L);
	}
	if (gPlayer.pillar[7])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &RIGHT_PILLAR_RECT[0], transparent, 0L);
	}

	/* vwalls 1st row */
	if (gPlayer.vWall[8])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[8] - 1][8], &VERTDEST[8], transparent, 0L);
	}
	if (gPlayer.vWall[9])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[9] - 1][9], &VERTDEST[9], transparent, 0L);
	}
}

/* Realmz 2.0.4 -- GWorldInit_seg17_2.c */

/************************* GWorldInit (CODE 17 + 0x159C, 1754B) ******************************/
void GWorldInit(void)
{
	CGrafPtr savedPort;
	GDHandle savedDevice;
	PicHandle picture;

	gHilite = GetPixPat(128);
	gNeutral = GetPixPat(129);
	gShadow = GetPixPat(130);

	/* horizontal Rectangles */
	SetRect(&WALLDEST[0], -62, 45, 14, 102);
	SetRect(&WALLDEST[1], 14, 45, 90, 102);
	SetRect(&WALLDEST[2], 90, 45, 166, 102);
	SetRect(&WALLDEST[3], 166, 45, 242, 102);
	SetRect(&WALLDEST[4], 242, 45, 318, 102);

	SetRect(&WALLDEST[5], -16, 40, 80, 112);
	SetRect(&WALLDEST[6], 80, 40, 176, 112);
	SetRect(&WALLDEST[7], 176, 40, 272, 112);

	SetRect(&WALLDEST[8], -64, 32, 64, 128);
	SetRect(&WALLDEST[9], 64, 32, 192, 128);
	SetRect(&WALLDEST[10], 192, 32, 320, 128);

	SetRect(&WALLDEST[11], -160, 16, 32, 160);
	SetRect(&WALLDEST[12], 32, 16, 224, 160);
	SetRect(&WALLDEST[13], 224, 16, 416, 160);

	/* Wall1 source rectangles */
	SetRect(&WALL1[0], 0, 0, 192, 144);
	SetRect(&WALL1[1], 128, 225, 320, 369);
	SetRect(&WALL1[2], 320, 0, 512, 144);
	SetRect(&WALL1[3], 448, 225, 640, 369);

	/* Wall2 source rectangles */
	SetRect(&WALL2[0], 0, 144, 128, 240);
	SetRect(&WALL2[1], 192, 129, 320, 225);
	SetRect(&WALL2[2], 320, 144, 448, 240);
	SetRect(&WALL2[3], 512, 129, 640, 225);

	/* Wall3 source rectangles */
	SetRect(&WALL3[0], 0, 240, 96, 312);
	SetRect(&WALL3[1], 224, 57, 320, 129);
	SetRect(&WALL3[2], 320, 240, 416, 312);
	SetRect(&WALL3[3], 544, 57, 640, 129);

	/* Wall4 source rectangles */
	SetRect(&WALL4[0], 0, 312, 76, 369);
	SetRect(&WALL4[1], 244, 0, 320, 57);
	SetRect(&WALL4[2], 320, 312, 396, 369);
	SetRect(&WALL4[3], 564, 0, 640, 57);

	/* perspective walls dest rectangles */
	SetRect(&VERTDEST[0], 90, 45, 98, 102);
	SetRect(&VERTDEST[1], 158, 45, 166, 102);
	SetRect(&VERTDEST[2], 80, 40, 90, 112);
	SetRect(&VERTDEST[3], 166, 40, 176, 112);
	SetRect(&VERTDEST[4], 64, 32, 80, 128);
	SetRect(&VERTDEST[5], 176, 32, 192, 128);
	SetRect(&VERTDEST[6], 32, 16, 64, 160);
	SetRect(&VERTDEST[7], 192, 16, 224, 160);
	SetRect(&VERTDEST[8], 0, 0, 32, 192);
	SetRect(&VERTDEST[9], 224, 0, 256, 192);

	/* perspective walls source rectangles */
	for (tt = 0; tt < 3; tt++)
	{
		for (t = 0; t < 10; t++)
		{
			VERTSOURCE[tt][t] = VERTDEST[t];
			OffsetRect(&VERTSOURCE[tt][t], 0, 192 * tt);
		}
		OffsetRect(&VERTSOURCE[tt][1], -60, 0);
		OffsetRect(&VERTSOURCE[tt][3], -60, 0);
		OffsetRect(&VERTSOURCE[tt][5], -60, 0);
		OffsetRect(&VERTSOURCE[tt][7], -60, 0);
		OffsetRect(&VERTSOURCE[tt][9], -60, 0);
	}

	/* pillar rects */
	SetRect(&PILLAR_RECT_SOURCE[0], 0, 0, 32, 150);
	SetRect(&PILLAR_RECT_SOURCE[1], 32, 0, 48, 96);
	SetRect(&PILLAR_RECT_SOURCE[2], 48, 0, 60, 72);
	SetRect(&PILLAR_RECT_SOURCE[3], 60, 0, 70, 57);

	SetRect(&LEFT_PILLAR_RECT[0], 16, 16, 48, 166);
	SetRect(&LEFT_PILLAR_RECT[1], 56, 32, 72, 128);
	SetRect(&LEFT_PILLAR_RECT[2], 74, 40, 86, 112);
	SetRect(&LEFT_PILLAR_RECT[3], 86, 45, 96, 102);

	SetRect(&RIGHT_PILLAR_RECT[0], 208, 16, 240, 166);
	SetRect(&RIGHT_PILLAR_RECT[1], 184, 32, 200, 128);
	SetRect(&RIGHT_PILLAR_RECT[2], 170, 40, 182, 112);
	SetRect(&RIGHT_PILLAR_RECT[3], 162, 45, 172, 102);

	GetGWorld(&savedPort, &savedDevice);

	/* Back PICT */
	picture = GetPicture(50);
	NewGWorld(&gBackWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gBackWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gBackPix = gBackWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* floor PICT */
	NewGWorld(&gFloorWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gFloorWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gFloorPix = gFloorWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* h wall PICT */
	picture = GetPicture(51);
	NewGWorld(&gHWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gHWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gHWallsPix = gHWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* v wall PICT */
	picture = GetPicture(52);
	NewGWorld(&gVWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gVWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gVWallsPix = gVWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	/* pillars PICT */
	picture = GetPicture(55);
	NewGWorld(&gPillarsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gPillarsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gPillarsPix = gPillarsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	SetGWorld(savedPort, savedDevice);
	SetPort(gWindow);
	ForeColor(blackColor);
	BackColor(whiteColor);
}
