/* Realmz 4.1.2 -- showitems-showspecial.c */

/****************************** showspecial (CODE 9 + 0x34D0, 302B) **************************/
/* Displays a character's non-zero special abilities (STR# 1201) in DLOG 160 */
void showspecial(void)
{
	short count = 1;
	DialogPtr dlg;

	dlg = GetNewDialog(160, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	TextFont(font);
	gCurrent = dlg;
	BackPixPat(backpat);
	ForeColor(yellowColor);
	if (!soundoff) sound(647);
	for (t = 17; t < 31; t++) {
		if (characterl.spec[t - 17]) {
			GetIndString(tempstr, 1201, t - 16);
			/* Added in 4.1.2: skip empty special ability strings */
			if (StringWidth(tempstr)) {
				DialogStr(count + 16, tempstr);
				DialogNum(count++ + 29, characterl.spec[t - 17]);
			}
		}
	}
	SizeWindow(dlg, 300, count * 32, false);
	MoveWindow(dlg, leftshift + 150, topshift + 10, false);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &temp);
	sound(141);
	DisposDialog(dlg);
}

/****************************** drawspellfields (CODE 9 + 0x3ACC, 326B) **********************/
/* Renders up to 60 active area-of-effect spell fields using in-memory 7x7 shape masks */
/* Changed in 3.3: 60 spellfields (up from 20) and uses preloaded spellmask[][7][7] array. */
void drawspellfields(void)
{
	short t, sx, sy;
	char x, y;
	Rect r;

	for (t = 0; t < 60; t++) {
		if (spellfield[t].active) {
			sx = spellfield[t].x;
			sy = spellfield[t].y;
			r.top = ((sy - fieldy) * 32) - 32;
			r.bottom = r.top + 32;
			for (y = 0; y < 7; y++) {
				r.top += 32;
				r.bottom += 32;
				r.left = ((sx - fieldx) * 32) - 32;
				r.right = r.left + 32;
				for (x = 0; x < 7; x++) {
					r.left += 32;
					r.right += 32;
					if (spellmask[spellfield[t].shape - 1][y][x]) {
						if (!check_43a(field[sx + x][sy + y], f70e_a, f70f_b)) {
							fastplot(spellfield[t].icon, r, 36, 1);
						}
					}
				}
			}
		}
	}
}

/* Realmz 4.1.2 -- showitems-showspecial_seg12.c */

/****************************** showitemstats (CODE 16 + 0x0924, 368B) ***********************/
/* Updated in 4.1.2 (moved CODE 12 -> CODE 16): takes `ident` flag, shows positive AC */
void showitemstats(short ident)
{
	if ((!iteminfo33) || (!ident)) return;

	MoveTo(iconrect33.left + 34, iconrect33.top + 30);
	ForeColor(blackColor);
	TextSize(10);
	TextMode(1);
	TextFont(3);

	if (item33.vssmall > 0)
	{
		ForeColor(redColor);
		DrawString("\pDamage ");
		string(item33.damage + 1);
		DrawString("\p to ");
		string(item33.vssmall + item33.damage);
		if (item33.heat + item33.cold + item33.electric +
			item33.vsundead + item33.vsdd + item33.vsevil)
			DrawString("\p + Special  ");
		else
			DrawString("\p  ");
	}

	if (item33.damage > 0)
	{
		if (!item33.vssmall)
		{
			ForeColor(redColor);
			DrawString("\pDamage +");
			string(item33.damage);
			DrawString("\p  ");
		}
		ForeColor(blackColor);
		DrawString("\pHit +");
		string(item33.damage * 5);
		DrawString("\p%");
		DrawString("\p   ");
	}
	else if (item33.vssmall)
	{
		DrawString("\p  ");
	}

	if (item33.ac > 0)
	{
		ForeColor(blueColor);
		DrawString("\pAC ");
		string(item33.ac);
	}

	ForeColor(blackColor);
	TextFont(font);
	TextFace(0);
	TextSize(15);
	TextMode(0);
}
