/* Realmz 1.2.2 -- portrait-picklock.c */

/****************************** picklock (0xA0070294, 836B) ****************************/
/* Interactive tumbler lock-picking dialog with countdown timer and color progress bars. */
short picklock(short who, short type)
{
	GrafPtr oldPort;
	Rect r1, temprect;
	short one[6];
	long start, limit;
	short temp2, jump, delta;
	register short temp, tumblers, chance, yellow, green;

	tumblers = thief_tumblers;
	chance = c[who].spec[type] + thief_mod[type];
	jump = 20 - c[who].de;
	if (chance > 90) chance = 90;
	if (jump < 5) jump = 5;

	GetPort(&oldPort);
	yellow = 200 - 2 * chance;
	green = 200 - chance;
	for (t = 0; t < 6; t++) one[t] = 8 + yellow / 2;

	gGeneration = GetNewDialog(142, 0L, (WindowPtr)-1L);
	SetPort(gGeneration);
	gCurrent = gGeneration;
	ForeColor(yellowColor);
	SizeWindow(gGeneration, 215, 35 + 35 * tumblers, FALSE);
	MoveWindow(gGeneration, 35, 25, TRUE);
	DrawDialog(gGeneration);
	GetDItem(gGeneration, 1, &itemType, &itemHandle, &temprect);

	FlushEvents(everyEvent, 0);
	start = TickCount();
	limit = (start + tumblers * 120) + 120;

	while (!Button()) {
		delay(2);
		sound(10074);
		temp = (unsigned long)(limit - TickCount()) / 60;
		ForeColor(yellowColor);
		if (temp != temp2) {
			DialogNum(15, temp);
			sound(10129);
		}
		temp2 = temp;
		if (!temp) goto out;

		for (t = 0; t < tumblers; t++) {
			if (one[t] < green) {
				GetDItem(gGeneration, 1 + t, &itemType, &itemHandle, &r1);
				temprect = r1;
				RGBForeColor(&greycolor);
				delta = Rand(jump);
				if (Rand(100) <= 55) {
					one[t] += delta;
					if (one[t] > 208) one[t] = 208;
				} else {
					one[t] -= delta;
					if (one[t] < 10) one[t] = 10;
					temprect.left = one[t];
					EraseRect(&temprect);
				}

				ForeColor(redColor);
				r1.right = 8 + one[t];
				if (r1.right > yellow) r1.right = yellow;
				PaintRect(&r1);

				if (one[t] > yellow) {
					ForeColor(yellowColor);
					r1.right = 8 + one[t];
					if (r1.right > green) r1.right = green;
					r1.left = yellow;
					PaintRect(&r1);
				}

				if (one[t] >= green) {
					ForeColor(greenColor);
					r1.right = 208;
					r1.left = green;
					PaintRect(&r1);
				}
			}
		}
	}

out:
	delay(50);
	reply = TRUE;
	for (t = 0; t < tumblers; t++) {
		if (one[t] < yellow) reply = FALSE;
	}
	DisposDialog(gGeneration);
	SetPort(oldPort);
	return reply;
}

/* Realmz 1.2.2 -- portrait-picklock_seg08.c */

/****************************** pickportrait (CODE 8 + 0x17CC, 470B) *************************/
/* Character portrait browser dialog (DLOG 146, cicn IDs 257..291). */
void pickportrait(void)
{
	GrafPtr oldport;
	DialogPtr dlg;
	short id;

	id = characterl.portrait;
	GetPort(&oldport);
	ParamText("\pSelect a character portrait.", "\p", "\p", "\p");
	dlg = GetNewDialog(146, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(characterl.portrait, itemRect);
	gStop = 0;
	while (!gStop) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit < 3) {
			ploticon3(133, buttonrect);
			gStop = 1;
		}
		if (itemHit > 3) {
			ploticon3(135, buttonrect);
			sound(130);
			if (itemHit == 4) id--;
			if (itemHit == 5) id++;
			if (id > 291) id = 257;
			if (id < 257) id = 291;
			characterl.portrait = id;
			GetDItem(dlg, 8, &itemType, &itemHandle, &itemRect);
			EraseRect(&itemRect);
			ploticon3(characterl.portrait, itemRect);
			ploticon3(136, buttonrect);
		}
	}
	sound(6001);
	DisposDialog(dlg);
	SetPort(oldport);
}
