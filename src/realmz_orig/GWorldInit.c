/* Realmz 1.2.2 -- GWorldInit.c */

/****************************** allocbuffers (CODE 15 + 0x1326, 308B) ************************/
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
	if (!err) {
		(*gthePixels)->rowBytes = rb | 0x8000;
		(*gthePixels)->baseAddr = p;
	} else {
		err_38();
	}

	r = (*gbuff2pm)->bounds;
	w = r.right - r.left;
	h = r.bottom - r.top;
	rb = (((*gbuff2pm)->pixelSize * ((w + 15) / 16)) * 2);
	sz = (long)rb * h;
	p = NewPtrClear(sz);
	err = MemError();
	if (!err) {
		(*gbuff2pm)->rowBytes = rb | 0x8000;
		(*gbuff2pm)->baseAddr = p;
	} else {
		err_38();
	}

	p = NewPtrClear(sz);
	err = MemError();
	if (!err) {
		(*gbuff3pm)->rowBytes = rb | 0x8000;
		(*gbuff3pm)->baseAddr = p;
	} else {
		err_38();
	}
	return err;
}

/****************************** saveback (CODE 15 + 0x145A, 98B) *****************************/
/* Snapshots the right-hand party panel of mainwin into offscreen buffer gbuff1 */
void saveback(void)
{
	Rect r;

	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(&look->portBits, *gbuff1, &r, &backrect, 0, 0L);
	RGBBackColor(&greycolor);
}

/****************************** restoreback (CODE 15 + 0x14BC, 98B) **************************/
/* Blits the cached party panel backdrop from gbuff1 back onto mainwin */
void restoreback(void)
{
	Rect r;

	r = backrect;
	r.right += 320;
	r.left += 320;
	SetPort(mainwin);
	ForeColor(blackColor);
	BackColor(whiteColor);
	CopyBits(*gbuff1, &look->portBits, &backrect, &r, 0, 0L);
	RGBBackColor(&greycolor);
}

/* Realmz 1.2.2 -- GWorldInit_seg15.c */

/****************************** drawline (CODE 15 + 0x1CAA, 146B) ****************************/
/* Draws a targeting line from active character to (linex, liney) and XOR-blits reticle */
void drawline(void)
{
	if (monpos_flag == 5) return;
	SetPort(look);
	MoveTo(pos[charup][0] * 32 + 16, pos[charup][1] * 32 + 16);
	LineTo(linex * 32 + 16, liney * 32 + 16);
	CopyBits(&linebm, &look->portBits, &liner1, &liner2, 2, 0L);
}
