/* Realmz 3.3 -- GWorldInit.c */

/****************************** drawline (CODE 11 + 0x2AAC, 158B) ****************************/
/* Changed in 3.3: also skips drawing if drawline_flag == 0 */
short drawline(void)
{
	if (monpos_flag == 5 || !drawline_flag) return 0;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}

/* Realmz 3.3 -- GWorldInit_seg11.c */

/****************************** saveback (CODE 11 + 0x2D2A, 118B) ****************************/
/* Changed in 3.3: marks back_saved = 1 */
short saveback(void)
{
	Rect r;

	if (!look) return 0;
	r = backrect;
	r.right += 320;
	r.left += 320;
	back_saved = 1;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** restoreback (CODE 11 + 0x2DA0, 144B) *************************/
/* Changed in 3.3: lazily initializes saved backdrop via drawparty(0) + saveback() if !back_saved */
short restoreback(void)
{
	Rect r;

	if (!look) return 0;
	if (!back_saved)
	{
		partyflag_2 = back_saved = 1;
		drawparty(0);
		saveback();
	}
	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
	RGBBackColor(&greycolor);
}

/* Realmz 3.3 -- GWorldInit_seg12.c */

/****************************** allocbuffers (CODE 12 + 0x2090, 428B) ************************/
/* Changed in 3.3: allocates pixel storage for 4 offscreen PixMaps (added gbuff1pm 640x96) */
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

	r = (*gbuff1pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff1pm)->pixelSize * ((w + 15) / 16)) * 2);
	p = NewPtrClear((long)rb * h);
	err = MemError();
	if (!err)
	{
		(*gbuff1pm)->rowBytes = rb | 0x8000;
		(*gbuff1pm)->baseAddr = p;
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

/* Realmz 3.3 -- GWorldInit_seg14.c */

/********************************* Render (CODE 14 + 0x1614, 1406B) **********************/
void Render(void)
{
	Rect source, dest;

	SetRect(&source, 0, 0, 256, 192);
	CopyBits((BitMap *)*gFloorPix, (BitMap *)*gBackPix, &source, &source, srcCopy, 0L);

	if (gPlayer.vWall[0])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[0] - 1][0], &VERTDEST[0], transparent, 0L);
	}
	if (gPlayer.vWall[1])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[1] - 1][1], &VERTDEST[1], transparent, 0L);
	}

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

	if (gPlayer.pillar[2])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &LEFT_PILLAR_RECT[2], transparent, 0L);
	}
	if (gPlayer.pillar[3])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[2], &RIGHT_PILLAR_RECT[2], transparent, 0L);
	}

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

	if (gPlayer.pillar[4])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &LEFT_PILLAR_RECT[1], transparent, 0L);
	}
	if (gPlayer.pillar[5])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[1], &RIGHT_PILLAR_RECT[1], transparent, 0L);
	}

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

	if (gPlayer.pillar[6])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &LEFT_PILLAR_RECT[0], transparent, 0L);
	}
	if (gPlayer.pillar[7])
	{
		CopyBits((BitMap *)*gPillarsPix, (BitMap *)*gBackPix, &PILLAR_RECT_SOURCE[0], &RIGHT_PILLAR_RECT[0], transparent, 0L);
	}

	if (gPlayer.vWall[8])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[8] - 1][8], &VERTDEST[8], transparent, 0L);
	}
	if (gPlayer.vWall[9])
	{
		CopyBits((BitMap *)*gVWallsPix, (BitMap *)*gBackPix, &VERTSOURCE[gPlayer.vWall[9] - 1][9], &VERTDEST[9], transparent, 0L);
	}
}

/* Realmz 3.3 -- GWorldInit_seg14_2.c */

/************************* GWorldInit (CODE 14 + 0x0BF0, 1736B) **************************/
void GWorldInit(void)
{
	PicHandle picture;

	gHilite = GetPixPat(128);
	gNeutral = GetPixPat(129);
	gShadow = GetPixPat(130);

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

	SetRect(&WALL1[0], 0, 0, 192, 144);
	SetRect(&WALL1[1], 128, 225, 320, 369);
	SetRect(&WALL1[2], 320, 0, 512, 144);
	SetRect(&WALL1[3], 448, 225, 640, 369);

	SetRect(&WALL2[0], 0, 144, 128, 240);
	SetRect(&WALL2[1], 192, 129, 320, 225);
	SetRect(&WALL2[2], 320, 144, 448, 240);
	SetRect(&WALL2[3], 512, 129, 640, 225);

	SetRect(&WALL3[0], 0, 240, 96, 312);
	SetRect(&WALL3[1], 224, 57, 320, 129);
	SetRect(&WALL3[2], 320, 240, 416, 312);
	SetRect(&WALL3[3], 544, 57, 640, 129);

	SetRect(&WALL4[0], 0, 312, 57, 369);
	SetRect(&WALL4[1], 244, 0, 320, 57);
	SetRect(&WALL4[2], 320, 312, 396, 369);
	SetRect(&WALL4[3], 564, 0, 640, 57);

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

	for (tt = 0; tt < 3; tt++) {
		for (t = 0; t < 10; t++) {
			VERTSOURCE[tt][t] = VERTDEST[t];
			OffsetRect(&VERTSOURCE[tt][t], 0, 192 * tt);
		}
		OffsetRect(&VERTSOURCE[tt][1], -60, 0);
		OffsetRect(&VERTSOURCE[tt][3], -60, 0);
		OffsetRect(&VERTSOURCE[tt][5], -60, 0);
		OffsetRect(&VERTSOURCE[tt][7], -60, 0);
		OffsetRect(&VERTSOURCE[tt][9], -60, 0);
	}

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

	GetGWorld(&savedPort33, &savedDevice33);

	picture = GetPicture(50);
	NewGWorld(&gBackWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gBackWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gBackPix = gBackWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	NewGWorld(&gFloorWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gFloorWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gFloorPix = gFloorWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(51);
	NewGWorld(&gHWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gHWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gHWallsPix = gHWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(52);
	NewGWorld(&gVWallsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gVWallsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gVWallsPix = gVWallsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	picture = GetPicture(55);
	NewGWorld(&gPillarsWorld, 8, &(**picture).picFrame, 0L, 0L, 0L);
	SetGWorld(gPillarsWorld, 0L);
	ForeColor(blackColor);
	BackColor(whiteColor);
	gPillarsPix = gPillarsWorld->portPixMap;
	DrawPicture(picture, &(**picture).picFrame);

	SetGWorld(savedPort33, savedDevice33);
}
