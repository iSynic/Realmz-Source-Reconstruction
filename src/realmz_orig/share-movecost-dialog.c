/* Realmz 1.2.2 -- share-movecost-dialog.c */
/****************************** shareware (CODE 9 + 0x182A, 1240B) ***************************/
/* Displays the registration/about dialog (DLOG 166) and validates serial code in Data D */
void shareware(void)
{
	GrafPtr oldport;
	long unused;
	long num;
	DialogPtr dlg;
	FILE *fp;
	Boolean created = 0;

	sound(10107);
	GetPort(&oldport);
	if (look) saveback();
	num += Rand(32000);
	templong = num;
	fp = fopen(":Data Files:Data D", "rb");
	if (!fp) {
		fp = fopen(":Data Files:Data D", "w+b");
		if (!fp) scratch();
		created = 1;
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
	if (created) setfiletype(":Data Files:Data D", "data");

	dlg = GetNewDialog(166, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	ForeColor(yellowColor);
	GetDItem(dlg, 3, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, "\p");
	ploticon3(417, itemRect);
	sound(30000);
	delay(20);
	sound(10141);
	FlushEvents(everyEvent, 0);

	for (;;) {
		WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
		if (IsDialogEvent(&gTheEvent)) {
			if (DialogSelect(&gTheEvent, &gCurrent, &itemHit)) {
				if (itemHit == 11) {
					Name(1);
					GetDItem(dlg, 16, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					StringToNum(tempstr, &num);
					fp = fopen(":Data Files:Data D", "rb");
					if (!fp) scratch();
					fread(&templong, 4, 1, fp);
					fclose(fp);
					BitSet(&templong, 8);
					templong /= 24;
					templong += 24;
					templong *= 15;
					templong -= 256;
					if (num == templong) {
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						flashmessage((char *)"\pThanks for supporting Realmz!", 50, 50, 180, 20004);
						fp = fopen(":Data Files:Data D", "rb");
						if (!fp) scratch();
						fread(&templong, 4, 1, fp);
						fclose(fp);
						BitClr(&templong, 8);
						fp = fopen(":Data Files:Data D", "w+b");
						if (!fp) scratch();
						fwrite(&templong, 4, 1, fp);
						fwrite(demodata, 40, 1, fp);
						fclose(fp);
						for (t = 6; t < 20; t++) {
							GetIndString(tempstr, 3, 1);
							GetIndString(tempstr, 6000, t - 5);
							PtoCstr(tempstr);
							if (openscenario((char *)tempstr, 0)) EnableItem(gGame, t);
						}
						DrawMenuBar();
						break;
					} else {
						flashmessage((char *)"\pSorry That is incorrect", 50, 50, 400, 6000);
					}
				}
				if (itemHit == 12) break;
			}
		}
	}
	DisposDialog(dlg);
	SetPort(oldport);
	if (!look) {
		SetPort(background);
		BackColor(blackColor);
		DrawDialog(background);
	} else {
		updatemain(1, 1);
	}
	FlushEvents(everyEvent, 0);
}

/* Realmz 1.2.2 -- share-movecost-dialog_seg09.c */

/****************************** Rand (CODE 9 + 0x14A6, 56B) **********************************/
/* Returns a uniform random integer in [1, range] using QuickDraw Random() */
short Rand(register short range)
{
	long rawResult;

	rawResult = Random();
	if (rawResult < 0) rawResult *= -1;
	return(1 + (rawResult * range) / 32768);
}

/****************************** DialogNumLong (CODE 9 + 0x14DE, 78B) *************************/
/* Formats a 32-bit integer into a dialog text item in gCurrent */
void DialogNumLong(register short item, register long val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogNum (CODE 9 + 0x152C, 80B) *****************************/
/* Formats a 16-bit integer into a dialog text item in gCurrent */
void DialogNum(register short item, register short val)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	NumToString(val, tempstr);
	SetIText(itemHandle, tempstr);
}

/****************************** DialogStr (CODE 9 + 0x157C, 50B) *****************************/
/* Writes a Pascal string into a dialog text item in gCurrent */
void DialogStr(short item, Str255 str)
{
	GetDItem(gCurrent, item, &itemType, &itemHandle, &itemRect);
	SetIText(itemHandle, str);
}

/****************************** seg09_15ae (CODE 9 + 0x15AE, 226B) ***************************/
/* Tallies ranged/line-of-sight obstruction weight for target tile */
short seg09_15ae(short who)
{
	char cnt = 0;

	if (check_43a(who, f712_a, f712_b)) cnt++;
	if (check_43a(who, f714_a, f714_b)) cnt++;
	if (check_43a(who, f716_a, f716_b)) cnt++;
	if (check_43a(who, f718_a, f718_b)) cnt += 2;
	if (check_43a(who, f71a_a, f71a_b + f721_off)) cnt++;
	if (flag_e74c) cnt++;
	if (flag_e74d) cnt++;
	return cnt;
}

/****************************** scatter (CODE 9 + 0x1690, 410B) ******************************/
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
