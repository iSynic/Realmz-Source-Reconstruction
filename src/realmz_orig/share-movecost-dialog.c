/* Realmz 5.1.5 -- share-movecost-dialog.c */

/****************************** shareware (CODE 13 + 0x06D4, 1606B) ***************************/
/* Displays registration/about dialog (DLOG 166); updated for 5.1.5 bit-6 registration & codes. */
void shareware(void)
{
	GrafPtr oldport;
	long num = 0;
	short icons[10] = { 738, 752, 724, 741, 755, 790, 718, 713, 731, 0 };

	for (;;) {
		sound(10107);
		GetPort(&oldport);
		if (look) saveback();
		savepref();
		getpref();
		regserial = regnum;
		BitClr(&regserial, 6L);
		NumToString(regserial, tempstr);
		if (BitTst(&regnum, 6L)) {
			ParamText(tempstr, "\pUnregistered", versionstr, "\pX");
		} else {
			ParamText(tempstr, (StringPtr)regname_buf, versionstr, "\pX");
		}

		about_dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
		SetPort(about_dlg);
		BackPixPat(backpat);
		TextFont(font);
		ForeColor(yellowColor);
		MoveWindow(about_dlg, leftshift, topshift, 0);
		ShowWindow(about_dlg);
		EraseRect(&thePort->portRect);
		DrawDialog(about_dlg);
		GetDItem(about_dlg, 3, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		gCurrent = about_dlg;
		ploticon3(icons[Rand(9) - 1], itemRect);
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
				if (itemHit == 13) {
					orderform();
					itemHit = 0;
					DisposDialog(about_dlg);
					about_dlg = 0L;
					goto restart;
				}
				if (itemHit == 11) {
					TickCount();
					GetDItem(about_dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					if (StringWidth(tempstr) != 0) break;
				}
				if (itemHit == 12) goto done;
			}
		}

		if (num == 911) {
rereg_notice:
			BitSet(&regnum, 8L);
			BitSet(&regnum, 6L);
			savepref();
			flashmessage((char *)"\pIf you have registered your copy with Fantasoft, contact us to get your new codes for this version.", 150, 50, 0, 1101);
			flashmessage((char *)"\pRead the document 'Re-Registration Request' that is in your Realmz folder for details.", 150, 50, 0, 1100);
			goto done;
		} else if (num > 0 && num < 700) {
			flashmessage((char *)"\pEnter the SERIAL NUMBER, (Not registration code) of your old copy.", 40, 30, -1, 5000);
			getword();
			flashmessage((char *)"\p", 40, 30, -1, 0);
			StringToNum((StringPtr)demodata, &templong);
			if (templong % 666 != num) {
				flashmessage((char *)"\pWrong...", 150, 50, 0, 5000);
				goto rereg_notice;
			}
			checkpirate(templong);
			if (!BitTst(&templong, 8L)) {
				warn(77);
				DisposDialog(about_dlg);
				about_dlg = 0L;
				continue;
			}
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			regnum = templong;
			BitSet(&regnum, 8L);
			BitSet(&regnum, 6L);
			regserial = regnum;
			getappname();
			TickCount();
			if ((reg_fp = fopen((char *)tempstr, "r+b")) != NULL) {
				fwrite(&regserial, 4, 1, reg_fp);
				fclose(reg_fp);
			}
			savepref();
			getpref();
			flashmessage((char *)"\pResetting this copy to the old serial number.  You may now register with your old registration codes.", 40, 30, 0, 5000);
			flashmessage((char *)"\pRealmz will now quit.  Run again to register.", 40, 30, 0, 5000);
			exit(0);
		}

		Name(1);
		templong = (regserial / 24 + 24) * 15 - 256;
		if (num == templong) {
			flashmessage((char *)"\pWrong...", 150, 50, 0, 5000);
			goto rereg_notice;
		}
		templong = (regserial / 24 + 24) * 15 - 156;
		if (num == templong) {
			FlushEvents(everyEvent, 0);
			GetNextEvent(everyEvent, &gTheEvent);
			BitClr(&regnum, 6L);
			checkscenarios();
			savepref();
			flashmessage((char *)"\pCopy down your Serial Number and Registration Codes.  You will need them to re-register future versions.", 150, 50, 0, 1101);
			flashmessage((char *)"\pWe are really serious. You will NEED those codes. Copy them down and put them under your pillow.", 150, 50, 0, 1100);
			break;
		} else {
			GetIndString(tempstr, 3, 1);
			GetIndString(tempstr, 6002, 2);
			flashmessage((char *)tempstr, 150, 50, 400, 6000);
			DisposDialog(about_dlg);
			about_dlg = 0L;
		}
restart:;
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
		if (!incombat) updatemain(0, -1);
	}
	FlushEvents(everyEvent, 0);
}

/* Realmz 3.3 -- share-movecost-dialog_seg09.c */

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

/****************************** seg09_15ae (CODE 9 + 0x1FA6, 202B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
/* Changed in 3.3: normalizes tile IDs > 999 by subtracting 1000. */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (who > 999) who -= 1000;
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
