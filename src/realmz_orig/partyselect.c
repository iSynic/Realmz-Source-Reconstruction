/* Realmz 3.3 -- partyselect.c */

/****************************** iconselect (CODE 05 + 0x4D62, 1636B) *********/
/* Character combat icon picker dialog (DLOG 170, CIcon IDs 9000..9064). */
void iconselect(short mode)
{
	GrafPtr oldport;
	DialogPtr win;
	short curicon, oldicon;
	long grow;

	freemem = MaxMem(&grow);
	curicon = characterl.iconid;
	GetPort(&oldport);
	if (mode != 2) ParamText("\pSelect Character Combat Icon", "\p", "\p", "\p");
	win = GetNewDialog(170, 0L, (WindowPtr)-1L);
	gCurrent = win;
	SetPort(win);
	BackPixPat(greyPat);
	TextFont(font);
	TextFace(bold);
	TextSize(16);
	ForeColor(yellowColor);
	needdungeonupdate = TRUE;
	MoveWindow(win, GlobalLeft + 15, GlobalTop, FALSE);
	ShowWindow(win);
	EraseRect(&thePort->portRect);
	DrawDialog(win);

	for (t = 3; t < 68; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &buttonrect);
		iconhand = GetCIcon(t + 8997);
		if (iconhand) {
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, 6, 6);
			PlotCIcon(&buttonrect, iconhand);
			if ((*iconhand)->iconBMap.bounds.bottom == 32)
				InsetRect(&buttonrect, -6, -6);
			DisposeCIcon(iconhand);
		}
		upbutton(FALSE);
		if (t + 8997 == characterl.iconid) {
			downbutton(FALSE);
			oldicon = t;
		}
	}

	gStop204 = FALSE;
	if (!mode) {
		for (t = 0; t <= charnum; t++) {
			GetDItem(win, t + 87, &itemType, &itemHandle, &itemRect);
			plotportrait(c[t].portrait, itemRect, c[t].caste);
			GetDItem(win, t + 81, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
			if (charselectnew == t) {
				GetDItem(win, t + 69, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
			}
			CtoPstr(c[t].name);
			ForeColor(yellowColor);
			DialogStr(t + 100, (unsigned char *)c[t].name);
			PtoCstr((unsigned char *)c[t].name);
			GetDItem(win, t + 93, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
		}
	} else if (mode != 2) {
		GetDItem(win, 69, &itemType, &itemHandle, &itemRect);
		pict(154, itemRect);
		GetDItem(win, 81, &itemType, &itemHandle, &itemRect);
		plotportrait(characterl.iconid, itemRect, characterl.caste);
		CtoPstr(characterl.name);
		ForeColor(yellowColor);
		DialogStr(100, (unsigned char *)characterl.name);
		PtoCstr((unsigned char *)characterl.name);
		GetDItem(win, 93, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	} else {
		GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
		ploticon3(partyicon + 9000, itemRect);
	}

	BeginUpdate(win);
	EndUpdate(win);

	while (gStop204 == FALSE) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit < 3) {
			GetDItem(win, 2, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			gStop204 = TRUE;
		}

		if (itemHit > 2 && itemHit < 68) {
			if (mode == 2) {
				GetDItem(win, partyicon + 3, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				partyicon = itemHit - 3;
				GetDItem(win, 87, &itemType, &itemHandle, &itemRect);
				EraseRect(&itemRect);
				ploticon3(partyicon + 9000, itemRect);
			} else {
				GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
				upbutton(FALSE);
				GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
				downbutton(FALSE);
				sound(130);
				characterl.iconid = itemHit + 8997;
				GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(win, charselectnew + 81, &itemType, &itemHandle, &itemRect);
				plotportrait(characterl.iconid, itemRect, characterl.caste);
			}
			oldicon = itemHit;
		}

		if (itemHit > 68 && itemHit < 75 && !mode) {
			sound(141);
			GetDItem(win, oldicon, &itemType, &itemHandle, &buttonrect);
			upbutton(FALSE);
			GetDItem(win, charselectnew + 69, &itemType, &itemHandle, &itemRect);
			ploticon3(130, itemRect);
			GetDItem(win, itemHit, &itemType, &itemHandle, &itemRect);
			ploticon3(129, itemRect);
			c[charselectnew] = characterl;
			charselectnew = itemHit - 69;
			characterl = c[charselectnew];
			GetDItem(win, characterl.iconid - 8997, &itemType, &itemHandle, &buttonrect);
			downbutton(FALSE);
			oldicon = characterl.iconid - 8997;
		}
	}

	sound(141);
	if (mode != 2) c[charselectnew] = characterl;
	DisposDialog(win);
	SetPort(oldport);
}

/* Realmz 4.1.2 -- partyselect_seg08.c */
/****************************** partyselect (CODE 8 + 0x1766, 5784B) *********************/
/* Party selection and difficulty dialog (DLOG 145): add/drop/import/inspect characters. */
void partyselect(short mode)
{
	register Boolean danger = FALSE;
	register short filepick, index, newcharpick, i;
	short level, totallevel;
	float total, required;
	FILE *fp = NULL;
	SFReply SFReplyRecord;
	short oldcharpick;
	char name[30];
	SFTypeList types;
	Point where;

	strcpy((char *)types, "APPL");
	SetCCursor(mouse);
	oldcharpick = newcharpick = index = filepick = totallevel = required = 0;
	needdungeonupdate = 1;
	party = GetNewDialog(145, 0L, (WindowPtr)-1L);
	if (!demo) sound(10004);
	/* Changed in 4.2: SetPort + ForeColor(yellowColor) before MoveWindow/ShowWindow */
	SetPort(party);
	ForeColor(yellowColor);
	MoveWindow(party, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(party);
	BackPixPat(gBackPat);
	EraseRect(&thePort->portRect);

	/* Changed in 4.2: scratch(10) on Data CD open failure (was 131) */
	if ((fp = fopen(":Character Files:Data CD", "rb")) == NULL) {
		if ((fp = fopen(":Character Files:Data CD", "wb")) == NULL) scratch(10);
		fclose(fp);
		setfiletype(":Character Files:Data CD", "CDat");
		flashmessage((StringPtr)"\pYour Data CD file may be damaged or missing. You need to IMPORT your PCs.", 15, 60, 0, 6000);
	}

	GetItem(gGame, currentscenario, tempstr);
	PtoCstr(tempstr);
	getfilename((char *)tempstr);
	if ((fp = fopen(filename, "rb")) == NULL) scratch(130);
	fread(&reclevel, sizeof(long), 1, fp);
	fread(&maxlevel, sizeof(long), 1, fp);
	fclose(fp);
	if (doreg()) maxlevel = 999;
	charselectnew = 0;
	for (i = 0; i <= charnum; i++) c[i].inbattle = 1;
bigupdate:
	SetPort(party);
	BackPixPat(gBackPat);
	TextFont(font);
	ForeColor(yellowColor);
	TextSize(17);
	TextFace(bold);
	gCurrent = party;
	EraseRect(&thePort->portRect);
	DrawDialog(party);
	for (i = 85; i < 88; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &buttonrect);
		downbutton(0);
	}
	GetDItem(party, 67, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 69, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	/* Added in 3.3: item 60 button */
	GetDItem(party, 60, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	for (i = 80; i < 85; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
	/* Added in 3.3: speed/mode radio buttons 54..56 */
	for (i = 54; i < 57; i++) {
		GetDItem(party, i, &itemType, &itemHandle, &itemRect);
		SetIText(itemHandle, "\p");
		pict(179, itemRect);
	}
update:
	SetPort(party);
	ForeColor(yellowColor);
	RGBBackColor(&greycolor);
	if (mode || charnum > 1) DialogStr(89, "\p");
	shortupdate(1);
shortupdate:
	gCurrent = party;
	SetPort(party);
	TextMode(1);
	TextFont(font);
	GetDItem(party, 86, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	GetDItem(party, 87, &itemType, &itemHandle, &buttonrect);
	downbutton(0);
	ForeColor(yellowColor);
	DialogStr(35, "\p");
	pict(160, itemRect);
	if (charnum > 4) {
		ploticon3(2019, itemRect);
		charnum = 5;
	}
	GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(picLightGreen, &itemRect);
	/* Added in 3.3: draw green indicator for speedmode */
	GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
	InsetRect(&itemRect, 2, 2);
	DrawPicture(picLightGreen, &itemRect);
	GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
	DrawPicture(marker, &itemRect);
	totallevel = 0;
	for (i = 0; i <= charnum; i++) {
		DialogNum(61 + i, c[i].level);
		totallevel += c[i].level;
		deletechar(c[i].name, 1);
	}
	DialogNum(75, totallevel);
	DialogNumLong(74, reclevel);
	if (maxlevel == 999) DialogStr(77, "\pNone");
	else DialogNumLong(77, maxlevel);
	total = totallevel;
	required = reclevel;
	hardpercent = 1 + (howhard * 0.33L);
	if (total) {
		percent = (hardpercent * (required / total)) * 100;
		if (percent < 20) percent = 20;
		if (percent > 250) percent = 250;
		temp = percent;
		DialogNum(72, temp);
	} else {
		DialogStr(72, "\p");
	}
	percent /= 100;
	if ((fp = fopen(":Character Files:Data CD", "rb")) == NULL) scratch(131);
	fseek(fp, index * 32, SEEK_SET);
	/* Changed in 3.3: 12 visible roster slots (items 2..13) */
	for (i = 2; i < 14; i++) {
		if (i == filepick) ForeColor(yellowColor);
		else ForeColor(cyanColor); /* Changed in 4.2: cyanColor (0x111) instead of blackColor */
		fread(name, 30, 1, fp);
		fread(&level, 2, 1, fp);
		CtoPstr(name);
		if (!feof(fp)) {
			DialogStr(i, (StringPtr)name);
			if (StringWidth((StringPtr)name)) DialogNum(i + 40, level);
			else DialogStr(i + 40, "\p");
		} else {
			DialogStr(i, "\p");
			DialogStr(i + 40, "\p");
		}
	}
	fclose(fp);
	ForeColor(yellowColor);
	for (;;) {
over:
		gCurrent = party;
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(party, itemHit, &itemType, &itemHandle, &buttonrect);
		if (itemHit > 79 && itemHit < 85) {
			/* Added in 3.3: registration gate for difficulty > 83 */
			if (itemHit > 83) {
				if (!doreg()) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(103);
					goto update;
				}
			}
			sound(144);
			GetDItem(party, 82 + howhard, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightYellow, &itemRect);
			howhard = itemHit - 82;
			goto shortupdate;
		}
		/* Added in 3.3: speedmode radio group 54..56 */
		if (itemHit > 53 && itemHit < 57) {
			if (itemHit == 56 || itemHit == 54) {
				if (!doreg()) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(103);
					goto update;
				}
			}
			sound(144);
			GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightYellow, &itemRect);
			speedmode = itemHit - 55;
			GetDItem(party, 55 + speedmode, &itemType, &itemHandle, &itemRect);
			InsetRect(&itemRect, 2, 2);
			DrawPicture(picLightGreen, &itemRect);
			saveprefs();
		}
		if (itemHit > 37 && itemHit < 40) {
			ploticon3(129, buttonrect);
			sound(141);
			index -= 5;
			if (itemHit == 39) index += 10;
			if (index < 0) index = 0;
			ploticon3(130, buttonrect);
			goto update;
		}
		if (itemHit == 37 && filepick) {
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			ploticon3(130, buttonrect);
			if (!StringWidth(tempstr)) goto update;
			if (yesno(3)) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				deletechar((char *)tempstr, 0);
				SetPort(party);
			}
			filepick = 0;
			goto update;
		}
		if (itemHit == 88) {
			SFGetFile(where, tempstr, 0L, -1, types, 0L, &SFReplyRecord);
			if (!SFReplyRecord.good) goto over;
			GetFInfo(SFReplyRecord.fName, SFReplyRecord.vRefNum, &fileinfo);
			if (fileinfo.fdType == 'Pala' || fileinfo.fdType == 'Figh' || fileinfo.fdType == 'Monk' ||
				fileinfo.fdType == 'Rang' || fileinfo.fdType == 'Thie' || fileinfo.fdType == 'Magi' ||
				fileinfo.fdType == 'Cler' || fileinfo.fdType == 'Ench') {
				ploticon3(129, buttonrect);
				PtoCstr((StringPtr)demodata);
				PtoCstr(SFReplyRecord.fName);
				strcpy(demodata, (char *)SFReplyRecord.fName);
				strcpy(filename, ":Character Files:");
				strncat(filename, demodata, 30);
				ploticon3(130, buttonrect);
				deletechar((char *)SFReplyRecord.fName, 1);
				if ((fp = fopen(filename, "rb")) == NULL) {
charerror:
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
				} else {
					fread(&characterl, sizeof(characterl), 1, fp);
					fclose(fp);
					addcharlist(characterl.name, characterl.level);
				}
				goto update;
			} else {
				goto charerror;
			}
		}
		if (itemHit == 34) {
			ploticon3(129, buttonrect);
			if (charnum > -1) sound(26260);
			for (i = 0; i <= charnum; i++) addcharlist(c[i].name, c[i].level);
			DisposDialog(party);
			/* Added in 4.1.2: convert old-format characters and delete invalid items */
			convertchars();
			return;
		}
		if (itemHit < 14) {
			sound(145);
			if (itemHit == filepick) {
				GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, tempstr);
				PtoCstr(tempstr);
				strcpy(filename, ":Character Files:");
				strncat(filename, (char *)tempstr, 30);
				if ((fp = fopen(filename, "rb")) == NULL) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					goto update;
				}
				characterr = c[0];
				fread(&c[0], sizeof(c[0]), 1, fp);
				fclose(fp);
				viewcharacter(0, 1);
				filepick = 0;
				c[0] = characterr;
				goto bigupdate;
			}
			if (!filepick) filepick = itemHit;
			ForeColor(blackColor);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick, tempstr);
			GetDItem(party, filepick + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(filepick + 40, tempstr);
			ForeColor(yellowColor);
			GetDItem(party, itemHit + 40, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit + 40, tempstr);
			GetDItem(party, itemHit, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			DialogStr(itemHit, tempstr);
			ForeColor(blackColor);
			PtoCstr(tempstr);
			strcpy(name, (char *)tempstr);
			filepick = itemHit;
		}
		if (itemHit > 21 && itemHit < 23 + charnum) {
			ploticon3(129, buttonrect);
			sound(141);
			newcharpick = charselectnew = itemHit - 22;
			GetDItem(party, oldcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(grey, &itemRect);
			GetDItem(party, newcharpick + 28, &itemType, &itemHandle, &itemRect);
			DrawPicture(marker, &itemRect);
			if (newcharpick == oldcharpick) {
				ForeColor(yellowColor);
				viewcharacter(newcharpick, 0);
				filepick = 0;
				goto bigupdate;
			}
			oldcharpick = newcharpick;
			ploticon3(130, buttonrect);
		}
		if (itemHit == 36 && charnum > -1) {
			charselectnew = 0;
			if (mode && !charnum) {
				SetPort(party);
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(67);
				SetPort(party);
				ForeColor(yellowColor);
				RGBBackColor(&greycolor);
			} else {
				danger = FALSE;
				for (i = 0; i < c[newcharpick].numitems; i++) {
					loaditem(c[newcharpick].items[i].id);
					if (item.type == 25 || item.type == 23 || item.type < 0) danger = TRUE;
				}
				if (danger) {
					SetPort(party);
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(100);
					SetPort(party);
					ForeColor(yellowColor);
					RGBBackColor(&greycolor);
					gCurrent = party;
					if (!yesno(13)) goto bigupdate;
					danger = FALSE;
					GetDItem(party, 13, &itemType, &itemHandle, &buttonrect);
				}
				if (!danger) {
					ploticon3(129, buttonrect);
					sound(663);
					addcharlist(c[newcharpick].name, c[newcharpick].level);
					ForeColor(yellowColor);
					savecharacter(newcharpick, 0);
					DialogStr(61 + charnum, "\p");
					if (c[newcharpick].stamina < 1 || c[newcharpick].condition[25]) killparty--;
					for (i = newcharpick; i < charnum; i++) c[i] = c[i + 1];
					GetDItem(party, newcharpick + 22, &itemType, &itemHandle, &itemRect);
					itemRect.top = newcharpick * 50;
					itemRect.bottom = 300;
					itemRect.left -= 10;
					itemRect.right = 640;
					SetPort(party);
					ScrollRect(&itemRect, 0, -50, 0L);
					itemRect.left = 319;
					itemRect.right = 640;
					itemRect.top = 250;
					itemRect.bottom = 300;
					EraseRect(&itemRect);
					charnum--;
					oldcharpick = filepick = 0;
					if (newcharpick > charnum) {
						newcharpick--;
						if (newcharpick < 0) newcharpick++;
					}
					ploticon3(130, buttonrect);
					goto bigupdate;
				}
			}
		}
		if (itemHit == 35 && charnum < 5 && filepick) {
			temp = GetDialogNum(filepick + 40);
			if (total + temp > maxlevel && !mode) {
				ForeColor(blackColor);
				BackColor(whiteColor);
				warn(64);
				goto update;
			}
			ploticon3(129, buttonrect);
			GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
			GetIText(itemHandle, tempstr);
			if (StringWidth(tempstr)) {
				PtoCstr(tempstr);
				sound(662);
				strcpy(filename, ":Character Files:");
				strcat(filename, (char *)tempstr);
				charnum++;
				if ((fp = fopen(filename, "rb")) == NULL) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(38);
					GetDItem(party, filepick, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					deletechar((char *)tempstr, 1);
					goto update;
				}
				fread(&characterl, sizeof(characterl), 1, fp);
				fclose(fp);
				if (characterl.level > 3 && !doreg()) {
					charnum--;
					ForeColor(blackColor);
					BackColor(whiteColor);
					warn(76);
					goto update;
				}
				c[charnum] = characterl;
				deletechar(c[charnum].name, 1);
				filepick = 0;
				GetDItem(party, charnum + 22, &itemType, &itemHandle, &itemRect);
				itemRect.left -= 10;
				pict(1, itemRect);
				updatechar(charnum, 5);
				ploticon3(130, buttonrect);
				if (c[charnum].stamina < 1 || c[charnum].condition[25]) killparty++;
				goto shortupdate;
			} else {
				ploticon3(130, buttonrect);
			}
		}
	}
}

/* Realmz 3.3 -- partyselect_seg11.c */

/****************************** updatepartyselect (CODE 11 + 0x2764, 104B) *******************/
/* Flushes dirty per-character select[] flags via fast partial updatecharshort() redraws */
void updatepartyselect(void)
{
	for (t = 0; t <= charnum; t++)
	{
		if (select[t])
		{
			if (select[t] > 0) updatecharshort(t, 0);
			else updatecharshort(t, 1);
			select[t] = 0;
		}
	}
}

/* Realmz 4.1.2 -- partyselect_seg12.c */

/****************************** selectportrait (CODE 12 + 0x14BC, 480B) **********************/
/* Changed in 4.1.2: records characterl.level = itemHit - 3 on selection */
short selectportrait(void)
{
	register short sel = 0;
	register Boolean first = 1;

	gGeneration = GetNewDialog(161, 0L, (WindowPtr)-1L);
	gStop33 = 0;
	SetPort(gGeneration);
	BackPixPat(base);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	MoveWindow(gGeneration, GlobalLeft + 206, GlobalTop + 134, FALSE);
	ShowWindow(gGeneration);
	EraseRect(&thePort->portRect);
	while (!gStop33)
	{
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit > 2 && itemHit < 15)
		{
			sound(130);
			if (itemHit > 3 && !checkdemo())
			{
				warn(103);
				warn(104);
				goto checkok;
			}
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
			downbutton(0);
			characterl.level = itemHit - 3;
			if (sel != itemHit && !first)
			{
				GetDItem(gGeneration, sel, &itemType, &itemHandle, &buttonrect);
				upbutton(0);
			}
			first = 0;
			sel = itemHit;
		}
	checkok:
		if (itemHit == 1 || itemHit == 29)
		{
			if (sel)
			{
				GetDItem(gGeneration, 29, &itemType, &itemHandle, &buttonrect);
				ploticon3(133, buttonrect);
				sound(6001);
				DisposDialog(gGeneration);
				deletechar(characterl.name, 1);
				addcharlist(characterl.name, sel - 2);
				return sel - 3;
			}
			else
			{
				sound(6000);
			}
		}
	}
}
