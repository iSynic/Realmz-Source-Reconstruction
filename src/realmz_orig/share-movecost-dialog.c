/* Realmz 2.0.4 -- share-movecost-dialog.c */

/****************************** shareware (CODE 9 + 0x201E, 1872B) ***************************/
/* Displays registration/about dialog (DLOG 166), supports serial-number transfer (911) */
void shareware(void)
{
	GrafPtr oldport;
	long num = 0;
	FILE *fp;

	for (;;) {
		sound(10107);
		GetPort(&oldport);
		if (look) saveback();
		num = Rand(32000);
		num *= Rand(1000);
		num += Rand(30000);
		templong = num;
		if ((fp = fopen(":Data Files:Data P", "rb")) == NULL) scratch(250);
		fp = fopen(":Data Files:Data D", "r+b");
		if (!fp) {
			fp = fopen(":Data Files:Data D", "w+b");
			if (!fp) scratch(190);
		}
		if (!fread(&templong, 4, 1, fp)) {
			BitSet(&templong, 8);
			NumToString(templong, tempstr);
			fwrite(&templong, 4, 1, fp);
			ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
		} else {
			if (BitTst(&templong, 8)) {
				NumToString(templong, tempstr);
				ParamText(tempstr, "\pUnregistered Copy", versionstr, "\p");
			} else {
				BitSet(&templong, 8);
				NumToString(templong, tempstr);
				fread(demodata, 40, 1, fp);
				ParamText(tempstr, (StringPtr)demodata, versionstr, "\p");
			}
		}
		fclose(fp);
		setfiletype(":Data Files:Data D", "data");

		about_dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
		SetPort(about_dlg);
		TextFont(font);
		ForeColor(yellowColor);
		MoveWindow(about_dlg, leftshift, topshift + 20, 0);
		ShowWindow(about_dlg);
		DrawDialog(about_dlg);
		GetDItem(about_dlg, 3, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		gCurrent = about_dlg;
		ploticon3(732, itemRect);
		sound(30000);
		delay(20);
		sound(10141);
		BeginUpdate(about_dlg);
		EndUpdate(about_dlg);
		FlushEvents(everyEvent, 0);

		for (;;) {
			SystemTask();
			GetNextEvent(everyEvent, &gTheEvent);
			if (IsDialogEvent(&gTheEvent)) {
				if (BitAnd(gTheEvent.message, 0xFF) == 13) {
					FlushEvents(everyEvent, 0);
					itemHit = 0;
					gTheEvent.what = 0;
					gTheEvent.message = 0;
					gTheEvent.when = 0;
				}
				t = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
				if (itemHit == 11) {
					GetDItem(about_dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					if (StringWidth(tempstr) != 0) break;
				}
				if (itemHit == 12) goto done;
			}
		}

		if (num == 911) {
			flashmessage((char *)"\pEnter the SERIAL NUMBER, (Not registration code) of your old copy.", 40, 23, -1, 0);
			getword();
			flashmessage("", 40, 23, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			setfree(templong);
			if (!BitTst(&templong, 8)) {
				warn(77);
				DisposDialog(about_dlg);
				about_dlg = 0L;
				continue;
			}
			BitSet(&templong, 8);
			if ((fp = fopen(":Data Files:Data D", "w+b")) == NULL) scratch(191);
			fwrite(&templong, 4, 1, fp);
			fclose(fp);
			setfiletype(":Data Files:Data D", "data");
			flashmessage((char *)"\pResetting this copy to the old serial number.  You may now register with your old registration code.", 40, 23, 0, 0);
			DisposDialog(about_dlg);
			about_dlg = 0L;
			continue;
		}

		Name(1);
		if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) scratch(192);
		fread(&templong, 4, 1, fp);
		fclose(fp);
		BitSet(&templong, 8);
		templong /= 24;
		templong += 24;
		templong *= 15;
		templong -= 256;
		if ((num > templong - 15) && (num < templong + 15)) {
			if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) scratch(193);
			fread(&templong, 4, 1, fp);
			fclose(fp);
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, 6002, 1);
			flashmessage((char *)tempstr, 150, 50, 180, 20004);
			if ((fp = fopen(":Data Files:Data D", "rb")) == NULL) scratch(194);
			fread(&templong, 4, 1, fp);
			fclose(fp);
			BitClr(&templong, 8);
			if ((fp = fopen(":Data Files:Data D", "r+b")) == NULL) scratch(195);
			fwrite(&templong, 4, 1, fp);
			fwrite(demodata, 40, 1, fp);
			fclose(fp);
			flashmessage((char *)"\pCopy down your Serial Number and Registration Code.  You will need them to re-register future versions.", 150, 50, 0, 1101);
			flashmessage((char *)"\pWe are really serious. You will NEED those codes. Copy them down and put them under your pillow.", 150, 50, 0, 10141);
			break;
		} else {
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, 6002, 2);
			flashmessage((char *)tempstr, 150, 50, 400, 6000);
			DisposDialog(about_dlg);
			about_dlg = 0L;
		}
	}

done:
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		gCurrent = background;
		DialogStr(2, "\p");
		DialogStr(3, "\p");
		DisposDialog(about_dlg);
		about_dlg = 0L;
		DrawDialog(background);
	} else {
		DisposDialog(about_dlg);
		about_dlg = 0L;
		if (!incombat) updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}

/* Realmz 2.0.4 -- share-movecost-dialog_seg09.c */

/****************************** Rand (CODE 9 + 0x1C42, 56B) **********************************/
/* Returns a uniform random integer in [1, range] using QuickDraw Random() */
short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

/****************************** DialogNumLong (CODE 9 + 0x1C7A, 78B) *************************/
/* Formats a 32-bit integer into a dialog text item in gCurrent */
void DialogNumLong(register short item, register long val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogNum (CODE 9 + 0x1CC8, 80B) *****************************/
/* Formats a 16-bit integer into a dialog text item in gCurrent */
void DialogNum(register short item, register short val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogStr (CODE 9 + 0x1D18, 50B) *****************************/
/* Writes a Pascal string into a dialog text item in gCurrent */
void DialogStr(short item, Str255 str)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** seg09_15ae (CODE 9 + 0x1D4A, 192B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (check_43a(who, f712_a, f712_b)) cnt++;
	if (check_43a(who, f714_a, f714_b)) cnt++;
	if (check_43a(who, f716_a, f716_b)) cnt += 2;
	if (check_43a(who, f718_a, f718_b + f721_off)) cnt++;
	if (flag_e74c) cnt++;
	if (flag_e74d) cnt++;
	return cnt;
}

/****************************** scatter (CODE 9 + 0x1E0A, 410B) ******************************/
/* Randomizes missed missile/spell scatter offset (flag_e74c, flag_e74d) around target */
void scatter(x, y, who)
char x, y, who;
{
	char tx, ty, dx, dy;
	short r;

	if (who < 9) {
		tx = pos[who][0];
		ty = pos[who][1];
	} else {
		tx = monpos[who - 10][0];
		ty = monpos[who - 10][1];
	}
	dx = abs(tx - x);
	dy = abs(ty - y);
	if (dx > dy) {
		if (flag_e74d) {
			if (Rand(2) == 1) {
				flag_e74d = 0;
				return;
			}
		}
		flag_e74d = -1;
		r = Rand(3);
		if (r == 1) flag_e74d = 1;
		if (r == 2) flag_e74d = 0;
		r = Rand(3);
		if (r == 1) flag_e74c = -1;
		if (r == 2) flag_e74c = 1;
		if ((r == 3) && (flag_e74d)) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = 1;
		if (Rand(2) == 1) flag_e74c = -flag_e74c;
	} else {
		if (flag_e74c) {
			flag_e74c = 0;
			return;
		}
		flag_e74c = -1;
		r = Rand(3);
		if (r == 1) flag_e74c = 1;
		if (r == 2) flag_e74c = 0;
		r = Rand(3);
		if (r == 1) flag_e74d = -1;
		if (r == 2) flag_e74d = 1;
		if (r == 3) flag_e74d = 0;
	}
}
