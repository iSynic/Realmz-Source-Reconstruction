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
