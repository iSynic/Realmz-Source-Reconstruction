/* Realmz 5.1.5 -- new_515_seg02.c */
/* Brand-new CODE 02 functions introduced in Realmz 5.1.5 */

static OSErr set_ind_string_515(StringPtr theString, short strListID, short index)
{
	Handle h;
	short count, i;
	long offset, oldSize, newSize;
	unsigned char *p;

	h = GetResource('STR#', strListID);
	if (ResError() != noErr) return ResError();
	if (!h || !*h) return resNotFound;

	HLock(h);
	HNoPurge(h);
	BlockMove(*h, &count, 2L);
	if (index > count) return resNotFound;

	offset = 2L;
	p = (unsigned char *)(*h) + 2;
	for (i = 1; i < index; i++) {
		offset += (long)(*p) + 1L;
		p += (*p) + 1;
	}

	oldSize = GetHandleSize(h);
	newSize = oldSize - (long)(*p) + (long)theString[0];
	HUnlock(h);
	SetHandleSize(h, newSize);
	if (MemError() != noErr) {
		ReleaseResource(h);
		return -1;
	}

	HLock(h);
	p = (unsigned char *)(*h) + offset;
	BlockMove(p + (*p) + 1,
	          p + theString[0] + 1,
	          oldSize - offset - (long)(*p) - 1L);
	BlockMove(theString, p, (long)theString[0] + 1L);
	ChangedResource(h);
	WriteResource(h);
	HPurge(h);
	ReleaseResource(h);
	return ResError();
}

/****************************** NEW_515_seg02_0C4E (CODE 02 + 0x0C4E, 914B) ******************/
/* Install (mode != 0) or uninstall (mode == 0) a scenario in STR# -6003 (0xE88D) & gGame. */
short NEW_515_seg02_0C4E(short mode)
{
	DialogPtr dlg;
	Str255 nameBuf;
	Boolean gotEvt;
	short res;

	if (mode == 0) {
		ParamText("\pEnter the name of the scenario you wish to uninstall and click OK.",
		          "\p", "\p", "\p");
	} else {
		ParamText("\pEnter the name of the scenario you wish to install and click OK.",
		          "\p", "\p", "\p");
	}

	dlg = GetNewDialog(405, 0L, (WindowPtr)-1L);
	gCurrent = dlg;
	SetPort(dlg);
	BackPixPat(greyPat);
	TextFont(font);
	ForeColor(yellowColor);
	MoveWindow(dlg, GlobalLeft + 132, GlobalTop + 125, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	sound(30005);
	DrawDialog(dlg);
	FlushEvents(everyEvent, 0);

	do {
		do {
			SystemTask();
			gotEvt = GetNextEvent(everyEvent, &gTheEvent);
		} while (!IsDialogEvent(&gTheEvent));

		if (gTheEvent.what == keyDown && (gTheEvent.message & 0xFFL) == 13) {
			itemHit = 1;
			FlushEvents(everyEvent, 0);
			gTheEvent.what = 0;
			gTheEvent.message = 0;
			gTheEvent.when = 0;
		} else {
			gotEvt = DialogSelect(&gTheEvent, &dummy_dlg, &itemHit);
		}
		t = (short)gotEvt;
	} while (itemHit != 1);

	GetIndString(nameBuf, 3, 1);
	GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
	GetIText(itemHandle, nameBuf);
	temp = StringWidth(nameBuf);

	if (temp != 0) {
		if (mode == 0) {
			for (t = 1; t < 101; t++) {
				GetIndString(tempstr, 3, 1);
				GetIndString(tempstr, -6003, t);
				GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
				GetIText(itemHandle, nameBuf);
				PtoCstr(tempstr);
				PtoCstr(nameBuf);
				if (strcmp((char *)tempstr, (char *)nameBuf) == 0) {
					set_ind_string_515((StringPtr)"\p ", -6003, t);
					flashmessage("\pScenario has been removed, Note: It will still appear in the menu until the next time you play.",
					             135, 132, 0, 6000);
					goto done;
				}
			}
			flashmessage("\pThere is no scenario by that name so nothing has changed.",
			             135, 80, 0, 6000);
		} else {
			for (t = 1; t < 101; t++) {
				GetIndString(tempstr, 3, 1);
				GetIndString(tempstr, -6003, t);
				temp = StringWidth(tempstr);
				if (temp == 0) {
					GetDItem(dlg, 4, &itemType, &itemHandle, &itemRect);
					GetIText(itemHandle, tempstr);
					strcpy(filename, (char *)tempstr);
					PtoCstr((unsigned char *)filename);
					res = openscenario(filename, 0);
					if (res != 0) {
						set_ind_string_515(tempstr, -6003, t);
						flashmessage("\pScenario has been added.", 135, 80, 180, 5000);
						AppendMenu(gGame, tempstr);
					}
					goto done;
				}
			}
			flashmessage("\pMaximum of 100 scenarios can be installed. You will have to remove one before you can add another.",
			             135, 132, 0, 6000);
		}
	}

done:
	DisposDialog(dlg);
	return 0;
}

/****************************** NEW_515_seg02_1348 (CODE 02 + 0x1348, 88B) *******************/
/* Set or adjust character XP requirement from caste_rec_515 XP table (replaces getexp). */
short NEW_515_seg02_1348(short lvl, short casteId, short who)
{
	long xp;

	NEW_515_seg02_355C(0, casteId);
	if (lvl > 30) lvl = 30;
	xp = -(*(long *)(&caste_rec_515[0x104] + lvl * 4));
	if (who == -1) {
		characterl.exp = xp;
	} else {
		c[who].exp += xp;
	}
	return 0;
}

/****************************** NEW_515_seg02_3256 (CODE 02 + 0x3256, 70B) *******************/
/* Check whether copy is registered (Bit 6 of reg_serial_33 clear and non-zero). */
short NEW_515_seg02_3256(void)
{
	if (BitTst(&reg_serial_33, 6L) || reg_serial_33 == 0)
		return 0;
	if (!BitTst(&reg_serial_33, 6L) && reg_serial_33 != 0)
		return 1;
	exit(0);
	return 0;
}

/****************************** NEW_515_seg02_329C (CODE 02 + 0x329C, 132B) ******************/
/* Set dialog item text to signed integer ("+N", "-N", or "" for 0). */
void NEW_515_seg02_329C(short itemNum, short val)
{
	GetDItem(gCurrent, itemNum, &itemType, &itemHandle, &itemRect);
	if (val == 0) {
		SetIText(itemHandle, "\p");
	} else {
		if (val > 0) {
			NumToString((long)(-val), tempstr);
			tempstr[1] = '+';
		} else {
			NumToString((long)val, tempstr);
		}
		SetIText(itemHandle, tempstr);
	}
}

/****************************** NEW_515_seg02_3502 (CODE 02 + 0x3502, 90B) *******************/
/* Remove resource (rtype, resId) from resFile if present, else SysBeep(20). */
short NEW_515_seg02_3502(short resFile, ResType rtype, short resId)
{
	Handle h = 0L;
	short savedRes, id;
	ResType type;
	Str255 name;

	savedRes = CurResFile();
	UseResFile(resFile);
	h = Get1Resource(rtype, resId);
	if (h != 0L) {
		GetResInfo(h, &id, &type, name);
		RmveResource(h);
		DisposHandle(h);
		UpdateResFile(resFile);
	} else {
		SysBeep(20);
	}
	UseResFile(savedRes);
	return 0;
}

/****************************** NEW_515_seg02_3472 (CODE 02 + 0x3472, 144B) ******************/
/* Copy resource (rtype, srcId) from srcRes to dstRes as (rtype, dstId). */
short NEW_515_seg02_3472(short srcRes, short dstRes, ResType rtype, short dstId, short srcId)
{
	Handle srcH, existingH;
	short savedRes, attrs, id;
	ResType type;
	Str255 name;

	savedRes = CurResFile();
	UseResFile(srcRes);
	srcH = Get1Resource(rtype, srcId);
	GetResInfo(srcH, &id, &type, name);
	attrs = GetResAttrs(srcH);
	DetachResource(srcH);

	UseResFile(dstRes);
	existingH = Get1Resource(rtype, dstId);
	if (existingH != 0L) {
		NEW_515_seg02_3502(dstRes, rtype, dstId);
	}
	AddResource(srcH, rtype, dstId, name);
	SetResAttrs(srcH, attrs);
	ChangedResource(srcH);
	WriteResource(srcH);
	ReleaseResource(srcH);
	UseResFile(savedRes);
	return 0;
}

/****************************** NEW_515_seg02_3320 (CODE 02 + 0x3320, 338B) ******************/
/* Drag-and-drop custom portrait/tactical icon in dialog gCurrent and copy 'cicn' resource. */
short NEW_515_seg02_3320(short id, short mode)
{
	Rect limitR;
	RgnHandle rgn;
	short s, slot = 0;

	SetRect(&limitR, -32000, -32000, 32000, 32000);
	rgn = NewRgn();
	GetDItem(gCurrent, itemHit, &itemType, &itemHandle, &itemRect);
	RectRgn(rgn, &itemRect);
	point.v = itemRect.top + 25;
	point.h = itemRect.left + 25;
	while (StillDown()) {
		DragGrayRgn(rgn, point, &limitR, &limitR, 0, 0L);
	}
	GetMouse(&point);
	for (s = 3; s <= 63; s++) {
		GetDItem(gCurrent, s, &itemType, &itemHandle, &itemRect);
		if (PtInRect(point, &itemRect)) {
			slot = s - 2;
			if (mode == 0) {
				NEW_515_seg02_3472(res_file_403a, res_file_4052, 'cicn', s + 254, id);
			} else {
				NEW_515_seg02_3472(res_file_403c, res_file_4054, 'cicn', s + 8997, id);
			}
			break;
		}
	}
	DisposeRgn(rgn);
	if (slot < 1) return 0;
	if (mode == 0) return slot + 257;
	return slot + 8999;
}

/****************************** NEW_515_seg02_4D1A (CODE 02 + 0x4D1A, 62B) *******************/
/* Open scenario or default Data Race file into race_caste_fp. */
short NEW_515_seg02_4D1A(void)
{
	makepath("Data Race");
	race_caste_fp = fopen(filename, "rb");
	if (race_caste_fp == NULL) {
		race_caste_fp = fopen(":Data Files:Data Race", "rb");
	}
	return 0;
}

/****************************** NEW_515_seg02_4D58 (CODE 02 + 0x4D58, 62B) *******************/
/* Open scenario or default Data Caste file into race_caste_fp. */
short NEW_515_seg02_4D58(void)
{
	makepath("Data Caste");
	race_caste_fp = fopen(filename, "rb");
	if (race_caste_fp == NULL) {
		race_caste_fp = fopen(":Data Files:Data Caste", "rb");
	}
	return 0;
}

/****************************** NEW_515_seg02_355C (CODE 02 + 0x355C, 152B) ******************/
/* Load 0x198-byte race record and/or 0x240-byte caste record into race_rec_515/caste_rec_515. */
short NEW_515_seg02_355C(short raceId, short casteId)
{
	if (raceId != 0) {
		NEW_515_seg02_4D1A();
		if (race_caste_fp != NULL) {
			fseek(race_caste_fp, (long)(raceId - 1) * 0x198L, SEEK_SET);
			fread(race_rec_515, 0x198, 1, race_caste_fp);
			fclose(race_caste_fp);
		}
	}
	if (casteId != 0) {
		NEW_515_seg02_4D58();
		if (race_caste_fp != NULL) {
			fseek(race_caste_fp, (long)(casteId - 1) * 0x240L, SEEK_SET);
			fread(caste_rec_515, 0x240, 1, race_caste_fp);
			fclose(race_caste_fp);
		}
	}
	return 0;
}

/****************************** NEW_515_seg02_388C (CODE 02 + 0x388C, 130B) ******************/
/* Verify character integrity checksums on c[who]; returns 0 if valid, 1 if mismatch. */
short NEW_515_seg02_388C(short who)
{
	short bad = 0;

	if ((short)(c[who].level + c[who].staminamax + c[who].magco) != c[who].pad6a2)
		bad = 1;
	if ((short)(c[who].tohit + c[who].spellpointsmax + c[who].st + c[who].in) != c[who].weaponnum)
		bad = 1;
	if ((short)(c[who].magres + c[who].de + c[who].staminamax * 2 + c[who].ac) != c[who].pad_515_align)
		bad = 1;
	return bad;
}

/****************************** NEW_515_seg02_373A (CODE 02 + 0x373A, 338B) ******************/
/* Compute character checksums and copy quickspells into c[who].quickspell[0..9]. */
short NEW_515_seg02_373A(short who)
{
	short i;

	if (who == -1) {
		characterl.pad6a2 = characterl.level + characterl.staminamax + characterl.magco;
		characterl.weaponnum = characterl.tohit + characterl.spellpointsmax + characterl.st + characterl.in;
		characterl.pad_515_align = characterl.magres + characterl.de + characterl.staminamax * 2 + characterl.ac;
	} else {
		c[who].pad6a2 = c[who].level + c[who].staminamax + c[who].magco;
		c[who].weaponnum = c[who].tohit + c[who].spellpointsmax + c[who].st + c[who].in;
		c[who].pad_515_align = c[who].magres + c[who].de + c[who].staminamax * 2 + c[who].ac;
		for (i = 0; i < 10; i++) {
			short *qs = (short *)((char *)(char_extra_1e0) + who * 80 + i * 8);
			c[who].quickspell_515[i][0] = qs[0];
			c[who].quickspell_515[i][1] = qs[1];
			c[who].quickspell_515[i][2] = qs[2];
			c[who].quickspell_515[i][3] = qs[3];
		}
	}
	return 0;
}

/****************************** NEW_515_seg02_35F4 (CODE 02 + 0x35F4, 326B) ******************/
/* Validate loaded party characters (items, turn_pct, spellcaste, format check). */
short NEW_515_seg02_35F4(void)
{
	Boolean badItems;
	Boolean oldFormat;
	short s, i;

	badItems = FALSE;
	oldFormat = FALSE;

	if (charnum >= 0) {
		setspellsmenu();
		for (s = 0; s <= charnum; s++) {
			NEW_515_seg02_388C(s);
			NEW_515_seg02_355C(c[s].race, c[s].caste);
			temp = *(short *)(&caste_rec_515[0x1A]) +
			       *(short *)(&race_rec_515[0x2A]) +
			       (c[s].level - 1) * (*(short *)(&caste_rec_515[0x36]));
			if (c[s].spec[13] < temp) {
				c[s].spec[13] = temp;
			}
			for (i = c[s].numitems - 1; i >= 0; i--) {
				if (c[s].items[i].id != 0) {
					NEW_515_seg06_6478(c[s].items[i].id);
					if (item.icon == 0) {
						badItems = TRUE;
						dropitem(s, c[s].items[i].id, i, 0);
					}
				}
			}
			if ((short)(*(short *)(&caste_rec_515[0x62]) +
			            *(short *)(&caste_rec_515[0x5C]) +
			            *(short *)(&caste_rec_515[0x56])) == 0) {
				c[s].spellcaste = 0;
				c[s].spellpoints = 0;
				c[s].spellpointsmax = 0;
			}
			if (*(short *)&c[s] > -3) {
				oldFormat = TRUE;
			}
		}
		if (badItems) {
			flashmessage("\pSome of these characters have invalid items.  Those items have been deleted. (Click)",
			             40, 0, 0, 5000);
		}
		if (oldFormat) {
			flashmessage("\pSome of these characters are of the old format and are not compatible with this version. (Click)",
			             40, 0, 0, 6000);
			flashmessage("\pYou will have to create new characters.  This program must now quit. (Click)",
			             40, 50, 0, 6000);
			exit(0);
		}
	}
	return 0;
}

/****************************** NEW_515_seg02_3F00 (CODE 02 + 0x3F00, 192B) ******************/
/* Select overland/dungeon/boat music track (5.1.5 replacement for selectmusic in CODE 02). */
void NEW_515_seg02_3F00(void)
{
	if (inboat) {
		music(-2, 9);
	} else if (indung && !incombat) {
		music(-2, 2);
	} else if (!incombat) {
		switch (land_type_515) {
			case 0:  music(-2, 1);  break;
			case 3:  music(-2, 4);  break;
			case 4:  music(-2, 3);  break;
			case 5:  music(-2, 12); break;
			case 9:  music(-2, 13); break;
			case 10: music(-2, 14); break;
		}
	}
}

/* Realmz 5.1.5 -- new_515_seg03.c */

/****************************** NEW_515_seg03_2748 (CODE 03 + 0x2748, 326B) ******************/
/* Checks scenario Layout grid (8x16 shorts) for adjacent land level when crossing map edge. */
short NEW_515_seg03_2748(long cur_land)
{
	FILE *fp;
	short cur_id, row, col;

	cur_id = -1;
	if (cur_land != 0) cur_id = (short)cur_land;
	getfilename("Layout");
	fp = fopen(filename, "rb");
	if (!fp) return -2;
	fread(mapgrid_515, 256, 1, fp);
	fclose(fp);

	for (row = 0; row < 8; row++) {
		for (col = 0; col < 16; col++) {
			if (cur_id == mapgrid_515[row][col]) goto found;
		}
	}
found:
	if (deltax != 0) {
		if (lookx == 0) col--;
		if (lookx == 9) col++;
	}
	if (deltay != 0) {
		if (looky == 0) row--;
		if (looky == 9) row++;
	}
	if (col < 0 || row < 0 || col > 15 || row > 7) return -2;
	if (mapgrid_515[row][col] == 0 || mapgrid_515[row][col] == cur_id) return -2;
	if (mapgrid_515[row][col] == -1) return 0;
	return mapgrid_515[row][col];
}

/****************************** NEW_515_seg03_3472 (CODE 03 + 0x3472, 102B) ******************/
/* Counts total charges of item `itemid` across all party members. */
short NEW_515_seg03_3472(short itemid)
{
	short total = 0;
	short i, j;

	for (i = 0; i <= charnum; i++) {
		for (j = 0; j < c[i].numitems; j++) {
			if (c[i].items[j].id == itemid)
				total += c[i].items[j].charge;
		}
	}
	return total;
}

/****************************** NEW_515_seg03_4598 (CODE 03 + 0x4598, 1844B) *****************/
/* Interactive Caste Info browser dialog (DLOG 131 + popup MENU 131). */
short NEW_515_seg03_4598(short mode)
{
	DialogPtr dlg;
	MenuHandle popup;
	short icons[30];
	short cond_cnt, val;
	short *crec;
	long sel;

	dlg = GetNewDialog(131, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	DrawDialog(dlg);
	BeginUpdate(dlg);
	EndUpdate(dlg);

	if (mode == 0) {
		characterl.caste = 1;
		characterl.portrait = 257;
	}
	for (t = 0; t < 30; t++) {
		load_race_caste_515(0, t + 1);
		icons[t] = *(short *)(caste_rec_515 + 0x1BC);
	}

redraw:
	GetDItem(dlg, 74, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);
	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(gBackPat);
	TextSize(20);
	load_race_caste_515(0, characterl.caste);
	crec = (short *)caste_rec_515;

	for (t = 2; t < 14; t++)
		DialogNum(t, *(short *)(caste_rec_515 + 0x68 + t * 2));
	for (t = 14; t < 20; t++)
		DialogSignedNum(t, *(short *)(caste_rec_515 + 0x2C + t * 2));

	GetIndString(tempstr, 131, characterl.caste);
	DialogStr(58, tempstr);
	cond_cnt = 0;
	DialogSignedNum(44, *(short *)(caste_rec_515 + 0xFC));
	DialogNum(45, *(short *)(caste_rec_515 + 0xFE));
	DialogSignedNum(46, *(short *)(caste_rec_515 + 0x100));

	TextSize(16);
	val = *(short *)(caste_rec_515 + 0xFA);
	switch (val) {
		case 2: DialogStr(47, "\pYoung"); break;
		case 3: DialogStr(47, "\pPrime"); break;
		case 4: DialogStr(47, "\pAdult"); break;
		case 5: DialogStr(47, "\pSenior"); break;
		default: DialogStr(47, "\pYouth"); break;
	}

	val = *(short *)(caste_rec_515 + 0x104);
	switch (val) {
		case 1: DialogStr(49, "\p1/2"); break;
		case 2: DialogStr(49, "\p1"); break;
		case 3: DialogStr(49, "\p1 1/2"); break;
		case 4: DialogStr(49, "\p2"); break;
		default: DialogStr(49, "\p0"); break;
	}

	TextSize(20);
	DialogNum(50, *(short *)(caste_rec_515 + 0x106));
	DialogNum(51, *(short *)(caste_rec_515 + 0x102));

	if (*(short *)(caste_rec_515 + 0xD4)) DialogStr(37, "\pYes");
	else DialogStr(37, "\pNo");
	if (*(short *)(caste_rec_515 + 0xD6)) DialogStr(38, "\pYes");
	else DialogStr(38, "\pNo");

	DialogNum(39, *(short *)(caste_rec_515 + 0xD8));
	DialogNum(89, *(short *)(caste_rec_515 + 0xDA));
	DialogNum(40, *(short *)(caste_rec_515 + 0xE4));
	DialogNum(90, *(short *)(caste_rec_515 + 0xE6));
	DialogNum(41, *(short *)(caste_rec_515 + 0xE8));
	DialogNum(91, *(short *)(caste_rec_515 + 0xEA));
	DialogNum(42, *(short *)(caste_rec_515 + 0xE0));
	DialogNum(92, *(short *)(caste_rec_515 + 0xE2));
	DialogNum(43, *(short *)(caste_rec_515 + 0xEC));
	DialogNum(93, *(short *)(caste_rec_515 + 0xEE));

	if (*(short *)(caste_rec_515 + 0x54)) {
		DialogNum(94, *(short *)(caste_rec_515 + 0x56));
		DialogNum(97, *(short *)(caste_rec_515 + 0x58));
	} else {
		DialogStr(94, "\p");
		DialogStr(97, "\p");
	}
	if (*(short *)(caste_rec_515 + 0x5A)) {
		DialogNum(95, *(short *)(caste_rec_515 + 0x5C));
		DialogNum(98, *(short *)(caste_rec_515 + 0x5E));
	} else {
		DialogStr(95, "\p");
		DialogStr(98, "\p");
	}
	if (*(short *)(caste_rec_515 + 0x60)) {
		DialogNum(96, *(short *)(caste_rec_515 + 0x62));
		DialogNum(99, *(short *)(caste_rec_515 + 0x64));
	} else {
		DialogStr(96, "\p");
		DialogStr(99, "\p");
	}

	for (t = 59; t < 73; t++) {
		DialogNum(t, *(short *)(caste_rec_515 + (t - 59) * 2));
		DialogSignedNum(t + 16, *(short *)(caste_rec_515 + 0x1C + (t - 59) * 2));
	}

	TextSize(16);
	for (t = 28; t < 36; t++)
		DialogSignedNum(t, crec[t]);

	TextSize(14);
	for (t = 0; t < 4; t++) {
		DialogStr(t + 52, "\p");
		DialogStr(t + 100, "\p");
	}
	for (t = 0; t < 40; t++) {
		if (*(short *)(caste_rec_515 + 0x84 + t * 2)) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(cond_cnt + 52, tempstr);
			DialogNum(cond_cnt + 100, *(short *)(caste_rec_515 + 0x84 + t * 2));
			cond_cnt++;
			if (cond_cnt == 4) break;
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		if (itemHit == 57 || itemHit == 74) {
			popup = GetMenu(131);
			InsertMenu(popup, -1);
			for (t = 1; t < 31; t++) {
				GetIndString(tempstr, 131, t);
				if (StringWidth(tempstr)) {
					AppendMenu(popup, tempstr);
					SetItemIcon(popup, t, (unsigned char)icons[t - 1]);
				}
			}
			GetMouse(&point);
			LocalToGlobal(&point);
			sel = PopUpMenuSelect(popup, point.v, point.h, 0);
			itemHit = (short)sel;
			if (itemHit) characterl.portrait = icons[itemHit - 1];
			DeleteMenu(131);
			ReleaseResource((Handle)popup);
			if (itemHit) {
				characterl.caste = itemHit;
				goto redraw;
			}
		}
		if (itemHit == 56 || itemHit == 1) {
			GetDItem(dlg, 56, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			if (background) SetPort(background);
			DisposDialog(dlg);
			if (background) DrawDialog(background);
			return 0;
		}
	}
}

/****************************** NEW_515_seg03_535A (CODE 03 + 0x535A, 282B) ******************/
/* Applies (sign = +1) or reverses (sign = -1) racial age-group stat modifiers to characterl. */
short NEW_515_seg03_535A(short race, short agegroup, short sign)
{
	signed char *mods;
	short i;

	load_race_caste_515(race, 0);
	characterl.agegroup = agegroup;
	getcharrange(characterl.st);
	characterl.tohit -= temp;
	characterl.damage -= damage;

	mods = (signed char *)(race_rec_515 + 0x102 + (agegroup - 1) * 15);
	characterl.st += (char)(mods[0] * sign);
	getcharrange(characterl.st);
	characterl.tohit += temp;
	characterl.damage += damage;

	characterl.in += (char)(mods[1] * sign);
	characterl.wi += (char)(mods[2] * sign);
	characterl.de += (char)(mods[3] * sign);
	characterl.co += (char)(mods[4] * sign);
	characterl.ch += (char)(mods[5] * sign);
	characterl.ch += (char)(mods[6] * sign);
	characterl.movebonus += (char)(mods[7] * sign);
	characterl.movementmax += (char)(mods[8] * sign);
	if (characterl.movementmax < 2) characterl.movementmax = 2;

	for (i = 0; i < 7; i++) {
		characterl.save[i] += (char)(mods[8 + i] * sign);
	}
	return 0;
}

/****************************** NEW_515_seg03_4FC4 (CODE 03 + 0x4FC4, 168B) ******************/
/* Checks whether `age` (in days) crosses a racial age-group boundary for `race`. */
short NEW_515_seg03_4FC4(long age, short race, short cur_agegroup)
{
	short years, i, grp;
	short *ranges;

	load_race_caste_515(race, 0);
	years = (short)(age / 365L);
	ranges = (short *)(race_rec_515 + 0xEE);

	for (i = 0; i < 5; i++) {
		if (twixt(years, ranges[i * 2], ranges[i * 2 + 1])) {
			grp = i + 1;
			if (cur_agegroup != grp) {
				if (cur_agegroup < grp && cur_agegroup < 5) {
					characterl.agegroup++;
					NEW_515_seg03_535A(race, characterl.agegroup, 1);
					return 1;
				}
				if (grp < cur_agegroup && cur_agegroup > 1) {
					NEW_515_seg03_535A(race, characterl.agegroup, -1);
					characterl.agegroup--;
					return -1;
				}
			}
		}
	}
	return 0;
}

/****************************** NEW_515_seg03_506C (CODE 03 + 0x506C, 750B) ******************/
/* Displays character age-group transition dialog (DLOG 192). */
short NEW_515_seg03_506C(short who, short agegroup, short younger)
{
	DialogPtr dlg;
	signed char *mods;
	short i;

	dlg = GetNewDialog(192, 0L, (WindowPtr)-1L);
	gCurrent = dlg;
	SetPort(dlg);
	BackPixPat(gBackPat);
	ForeColor(yellowColor);
	TextFont(defaultfont);
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	DrawDialog(dlg);

	switch (agegroup) {
		case 1: DialogStr(10, "\pYouth"); DialogStr(14, "\pYouth"); break;
		case 2: DialogStr(10, "\pYoung"); DialogStr(14, "\pYoung"); break;
		case 3: DialogStr(10, "\pPrime"); DialogStr(14, "\pPrime"); break;
		case 4: DialogStr(10, "\pAdult"); DialogStr(14, "\pAdult"); break;
		case 5: DialogStr(10, "\pSenior"); DialogStr(14, "\pSenior"); break;
	}

	DialogNum(15, *(short *)(race_rec_515 + 0xEA + agegroup * 4));
	DialogNum(16, *(short *)(race_rec_515 + 0xEC + agegroup * 4));
	GetIndString(tempstr, 129, c[who].race);
	DialogStr(32, tempstr);

	GetDItem(dlg, 5, &itemType, &itemHandle, &itemRect);
	plotportrait(c[who].portrait, itemRect, c[who].caste, who);
	GetDItem(dlg, 7, &itemType, &itemHandle, &itemRect);
	ploticon3(c[who].iconid, itemRect);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(gBackPat);
	TextSize(20);
	load_race_caste_515(c[who].race, 0);

	CtoPstr(c[who].name);
	DialogStr(13, (StringPtr)c[who].name);
	PtoCstr((StringPtr)c[who].name);

	if (younger == 0) {
		mods = (signed char *)(race_rec_515 + 0x102 + (agegroup - 1) * 15);
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)mods[i]);
	} else {
		mods = (signed char *)(race_rec_515 + 0x102 + agegroup * 15);
		for (i = 0; i < 15; i++)
			DialogSignedNum(i + 17, (short)(-mods[i]));
	}

	BeginUpdate(dlg);
	EndUpdate(dlg);
	sound(10002);
	do {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(dlg, itemHit, &itemType, &itemHandle, &buttonrect);
	} while (itemHit == 0);

	DisposDialog(dlg);
	return 0;
}

/* Realmz 6.1.2 -- new_515_seg06.c */

/********************** loadtileset_515 (0xA0050282, 756B) *******************************/
/* Updated in 6.1.2: loads 640x320 tile sheet from PICT (300 + set) in The Family Jewels  */
/* (or scenario resource fork for Custom 1..3) into gthePixels, then loads matching " BD"  */
/* tile definition table (201 x 40 B = 0x1F68 B into tiledef_515[] plus base/alt IDs).     */
short loadtileset_515(short set)
{
	FILE *fp;
	PicHandle pic;
	GWorldPtr gw;
	CGrafPtr oldPort;
	GDHandle oldDev;
	PixMapHandle pm;
	Rect r;
	char path[256];
	Boolean isCustom = FALSE;

	if (set == lastpix) return 0;

	if (set >= 6 && set <= 8) {
		strcpy(path, scenarioname);
		isCustom = TRUE;
	} else {
		strcpy(path, ":Data Files:");
	}
	switch (set) {
	case 0:  strcat(path, "Data P BD"); break;
	case 1:
		flashmessage((StringPtr)"\pOutdated files or scenario. Please udpate.", 50, 50, 0, 5000);
		break;
	case 2:  strcat(path, "Combat Data BD"); break;
	case 3:  strcat(path, "Data SUB BD"); break;
	case 4:  strcat(path, "Data Castle BD"); break;
	case 5:  strcat(path, "Data Desert BD"); break;
	case 6:  strcat(path, "Data Custom 1"); break;
	case 7:  strcat(path, "Data Custom 2"); break;
	case 8:  strcat(path, "Data Custom 3"); break;
	case 9:  strcat(path, "Data Swamp BD"); break;
	case 10: strcat(path, "Data Snow BD"); break;
	}

	pic = GetPicture(300 + set);
	if (pic != 0L) {
		SetRect(&r, 0, 0, 640, 320);
		GetGWorld(&oldPort, &oldDev);
		if (NewGWorld(&gw, 8, &r, 0L, 0L, 0L) == noErr && gw != 0L) {
			SetGWorld(gw, 0L);
			pm = gw->portPixMap;
			LockPixels(pm);
			DrawPicture(pic, &(**pic).picFrame);
			SetGWorld(oldPort, oldDev);
			CopyBits((BitMap *)*pm, (BitMap *)*gthePixels, &r, &r, 0, 0L);
			UnlockPixels(pm);
			DisposeGWorld(gw);
		} else {
			SetGWorld(oldPort, oldDev);
		}
		ReleaseResource((Handle)pic);
	} else {
		flashmessage((StringPtr)"\pCould not locate required map data.", 50, 50, 0, 5000);
		flashmessage((StringPtr)"\pYou need to update your copy of Realmz.", 50, 50, 0, 5000);
		scratch(412);
	}

	if (isCustom) strcat(path, " BD");
	if ((fp = fopen(path, "rb")) == NULL) {
		flashmessage((StringPtr)"\pCould not locate required map data.", 50, 50, 0, 5000);
		flashmessage((StringPtr)"\pYou need to update your copy of Realmz.", 50, 50, 0, 5000);
		scratch(412);
	} else {
		fread(tiledef_515, 0x1F68L, 1, fp);
		fread(&tile_base_515[set], 2, 1, fp);
		fread(&tile_alt_515[set], 2, 1, fp);
		fclose(fp);
	}
	lastpix = (char)set;
	return 0;
}

/* Realmz 5.1.5 -- new_515_seg08.c */
/*
 * Brand-new CODE 08 functions in Realmz 5.1.5:
 *   - clamp_515             (CODE 08 + 0x0A96, 38 B, JT #130)
 *   - equip_start_items_515 (CODE 08 + 0x0ABC, 232 B)
 *   - pickrace_515          (CODE 08 + 0x5A9E, 2008 B, JT #149)
 */

/************************ clamp_515 (CODE 08 + 0x0A96, 38 B) ******************/
short clamp_515(short val, short lo, short hi)
{
	if (val < lo) val = lo;
	if (val > hi) val = hi;
	return val;
}

/******************* equip_start_items_515 (CODE 08 + 0x0ABC, 232 B) **********/
void equip_start_items_515(void)
{
	short i, slot = 0;
	short *start_items = (short *)(caste_rec_515 + 0x182);
	short start_gold = *(short *)(caste_rec_515 + 0x180);

	for (i = 0; i < 20; i++) {
		if (start_items[i] != 0) {
			characterl.numitems++;
			loaditem_515(start_items[i]);
			if ((unsigned short)(item.pad1a[0] + characterl.load + item.pad1a[2] * item.pad60[0]) <= characterl.loadmax) {
				characterl.items[slot].id = start_items[i];
				characterl.items[slot].ident = 1;
				characterl.items[slot].equip = 0;
				characterl.items[slot].charge = item.pad1a[2];
				characterl.load += item.pad1a[0] + item.pad1a[2] * item.pad60[0];
				slot++;
			}
		}
	}

	c[0] = characterl;
	for (i = 0; i < c[0].numitems; i++) {
		wear(0, i, 0);
	}
	characterl = c[0];
	characterl.money[0] = start_gold;
	characterl.load += start_gold;
}

/******************** pickrace_515 (CODE 08 + 0x5A9E, 2008 B) *****************/
/* Interactive Race Info / Selection dialog (DLOG 190) and Age Table sub-dialog (DLOG 191) */
void pickrace_515(short mode)
{
	DialogPtr dlg, agedlg;
	MenuHandle menu;
	short cond_row;
	short race_icon[30];
	char allow_tbl[30][30];
	short *r_short;
	short i, j;

	if (mode == 0) {
		open_data_races_515();
		for (tt = 0; tt < 30; tt++) {
			fread(race_rec_515, 0x198, 1, race_caste_fp);
			for (t = 0; t < 30; t++) {
				allow_tbl[tt][t] = race_rec_515[0xD0 + t];
			}
		}
		fclose(race_caste_fp);
	} else {
		for (tt = 0; tt < 30; tt++) {
			for (t = 0; t < 30; t++) {
				allow_tbl[tt][t] = 1;
			}
		}
	}

	dlg = GetNewDialog(190, 0L, (WindowPtr)-1L);
	SetPort(dlg);
	gCurrent = dlg;
	MoveWindow(dlg, GlobalLeft, GlobalTop, FALSE);
	ShowWindow(dlg);
	EraseRect(&thePort->portRect);
	DrawDialog(dlg);

	if (mode == 0) {
		characterl.race = 1;
	}

	for (t = 1; t < 30; t++) {
		load_race_caste_515(t, 0);
		race_icon[t] = *(short *)(race_rec_515 + 0x14E);
	}

redraw:
	BeginUpdate(dlg);
	EndUpdate(dlg);
	GetDItem(dlg, 74, &itemType, &itemHandle, &itemRect);
	plotportrait(characterl.portrait, itemRect, characterl.caste, -1);

	TextFace(bold);
	TextFont(font);
	ForeColor(yellowColor);
	BackPixPat(base);
	TextSize(20);

	load_race_caste_515(characterl.race, 0);
	r_short = (short *)race_rec_515;

	/* Stat min/max (items 2..13) */
	for (t = 2; t < 14; t++) {
		DialogNum(t, *(short *)(race_rec_515 + 0x44 + t * 2));
	}
	/* Stat modifiers (items 14..19) */
	for (t = 14; t < 20; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x20 + t * 2));
	}
	/* Save modifiers (items 36..43) */
	for (t = 36; t < 44; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x22 - 0x6A + t * 2));
	}

	cond_row = 0;
	DialogNum(44, *(short *)(race_rec_515 + 0xC4));
	DialogSignedNum(45, *(short *)(race_rec_515 + 0xC6));
	DialogSignedNum(46, *(short *)(race_rec_515 + 0xC8));
	DialogSignedNum(47, *(short *)(race_rec_515 + 0xCA));

	if (race_rec_515[0x14D])
		DialogStr(49, (StringPtr)"\pYes");
	else
		DialogStr(49, (StringPtr)"\pNo");

	switch (*(short *)(race_rec_515 + 0xCC)) {
		case 2:
			DialogNum(50, 1);
			DialogNum(51, 1);
			break;
		case 3:
			DialogNum(50, 3);
			DialogNum(51, 2);
			break;
		case 4:
			DialogNum(50, 2);
			DialogNum(51, 1);
			break;
	}

	DialogNum(73, *(short *)(race_rec_515 + 0xCE));
	TextSize(16);

	/* Special abilities (items 59..72) */
	for (t = 59; t < 73; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + 0x10 + (t - 59) * 2));
	}
	/* Extra modifiers (items 28..35) */
	for (t = 28; t < 36; t++) {
		DialogSignedNum(t, *(short *)(race_rec_515 + (t - 28) * 2 + 0x2C));
	}

	GetIndString(tempstr, 129, characterl.race);
	DialogStr(58, tempstr);
	TextSize(14);

	for (t = 0; t < 4; t++) {
		DialogStr(52 + t, (StringPtr)"\p");
	}
	for (t = 0; t < 40; t++) {
		if (*(short *)(race_rec_515 + 0x70 + t * 2) != 0) {
			GetIndString(tempstr, 133, t + 1);
			DialogStr(52 + cond_row, tempstr);
			cond_row++;
			if (cond_row == 4) break;
		}
	}

	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);

		if (itemHit == 75) {
			/* Age table sub-dialog (DLOG 191) */
			sound(3000);
			agedlg = GetNewDialog(191, 0L, (WindowPtr)-1L);
			SetPort(agedlg);
			MoveWindow(agedlg, GlobalLeft, GlobalTop, FALSE);
			ShowWindow(agedlg);
			EraseRect(&thePort->portRect);
			TextFace(bold);
			TextFont(font);
			ForeColor(yellowColor);
			BackPixPat(base);
			TextSize(18);
			DrawDialog(agedlg);
			BeginUpdate(agedlg);
			EndUpdate(agedlg);
			gCurrent = agedlg;

			DialogStr(7, (StringPtr)"\pYouth");
			DialogStr(8, (StringPtr)"\pYoung");
			DialogStr(9, (StringPtr)"\pPrime");
			DialogStr(10, (StringPtr)"\pAdult");
			DialogStr(11, (StringPtr)"\pSenior");

			for (t = 0; t < 5; t++) {
				short cur_age = (short)(c[charselectnew].age / 365L);
				short lo = *(short *)(race_rec_515 + 0xEE + t * 4);
				short hi = *(short *)(race_rec_515 + 0xF0 + t * 4);
				if (twixt(cur_age, lo, hi))
					ForeColor(whiteColor);
				else
					ForeColor(yellowColor);
				DialogNum(t * 17 + 12, lo);
				DialogNum(t * 17 + 13, hi);
				for (tt = 0; tt < 15; tt++) {
					DialogSignedNum(tt + t * 17 + 14, (short)(signed char)race_rec_515[0x102 + t * 15 + tt]);
				}
			}

			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			DisposDialog(agedlg);
			SetPort(dlg);
			gCurrent = dlg;
			DrawDialog(dlg);
			goto redraw;
		}

		if (itemHit == 57 || itemHit == 74) {
			/* Popup race selector menu (MENU 131) */
			menu = GetMenu(131);
			InsertMenu(menu, -1);
			for (t = 1; t < 31; t++) {
				GetIndString(tempstr, 129, t);
				if (StringWidth(tempstr) != 0) {
					AppendMenu(menu, tempstr);
					SetItemIcon(menu, t, race_icon[t] * 6 + 251);
					if (allow_tbl[t - 1][characterl.caste - 1] == 0) {
						DisableItem(menu, t);
					}
				}
			}
			GetMouse(&point);
			LocalToGlobal(&point);
			itemHit = (short)PopUpMenuSelect(menu, point.v, point.h, 0);
			DeleteMenu(131);
			ReleaseResource((Handle)menu);
			if (itemHit != 0) {
				characterl.portrait = itemHit * 6 + 251;
				characterl.race = itemHit;
				goto redraw;
			}
		}

		if (itemHit == 56 || itemHit == 1) {
			GetDItem(dlg, 56, &itemType, &itemHandle, &buttonrect);
			ploticon3(133, buttonrect);
			sound(6001);
			if (background) SetPort(background);
			DisposDialog(dlg);
			if (background) DrawDialog(background);
			return;
		}
	}
}

/* Realmz 5.1.5 -- new_515_seg09.c
 * New CODE 09 functions in Realmz 5.1.5:
 * - getmovecost_515 (0xA009566C, 80 B): tile movement cost from tiledef_515[tile].movecost
 * - popup_strlist   (0xA0095E56, 132 B): popup menu built from STR# resource
 * - canuseitem      (0xA0096950, 454 B): caste/race/item-type usability check
 * - showiteminfo_515(0xA0096B16, 4128 B): 5.1.5 item info dialog (DLOG 149)
 */

/****************************** getmovecost_515 (CODE 9 + 0x566C, 80B) ***********************/
short getmovecost_515(short tile)
{
	short cost;

	if (tile > 999) tile -= 1000;
	cost = (tiledef_515[tile].movecost / 2) - 1;
	if (cost < 1) cost = 0;
	if (deltax) cost++;
	if (deltay) cost++;
	return cost;
}

/****************************** popup_strlist (CODE 9 + 0x5E56, 132B) ************************/
short popup_strlist(short strListID)
{
	MenuHandle mh;
	long sel;
	short mark;

	mh = GetMenu(131);
	InsertMenu(mh, -1);
	for (t = 1; t < 100; t++) {
		GetIndString(tempstr, strListID, t);
		AppendMenu(mh, tempstr);
	}
	sel = PopUpMenuSelect(mh, 400, 50, 0);
	GetItemMark(mh, found_item_slot_515, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)mh);
	return (short)sel;
}

/****************************** canuseitem (CODE 9 + 0x6950, 454B) ***************************/
short canuseitem(short itemid, short race, short caste)
{
	short i;
	unsigned char *item_bytes = (unsigned char *)&item;
	short caste_only = *(short *)(item_bytes + 0x30);
	short race_only = *(short *)(item_bytes + 0x32);
	short caste_group;

	load_race_caste_515(race, caste);
	if (itemid > 0) loaditem_515(itemid);

	canuse_race_err_515 = 0;
	canuse_caste_err_515 = 0;

	if (caste_only != 0 && race != caste_only)
		canuse_caste_err_515 = 1;
	if (race_only != 0 && caste != race_only)
		canuse_race_err_515 = 1;

	if (canuse_caste_err_515) return 0;

	for (i = 0; i < 58; i++) {
		if (BitTst(item_bytes + 0x24, i)) break;
	}

	if (!BitTst(caste_rec_515 + 0x1B4, i) || !BitTst(race_rec_515 + 0x150, i)) {
		if (!BitTst(caste_rec_515 + 0x1B4, i))
			canuse_race_err_515 = 1;
		else
			canuse_caste_err_515 = 1;
		return 0;
	}

	for (i = 0; i < 9; i++) {
		if (BitTst(item_bytes + 0x2C, i) && BitTst(race_rec_515 + 0x158, i))
			canuse_caste_err_515 = 1;
	}
	for (i = 0; i < 9; i++) {
		if (BitTst(item_bytes + 0x34, i) && !BitTst(race_rec_515 + 0x158, i))
			canuse_caste_err_515 = 1;
	}

	caste_group = *(short *)(caste_rec_515 + 0xF8);
	for (i = 0; i < 7; i++) {
		if (BitTst(item_bytes + 0x2E, i) && (caste_group - 1) == i)
			canuse_race_err_515 = 1;
	}
	if (*(long *)(item_bytes + 0x36) != 0) {
		if (!BitTst(item_bytes + 0x36, caste_group - 1))
			canuse_race_err_515 = 1;
	}

	if (canuse_caste_err_515 || canuse_race_err_515) return 0;
	return 1;
}

/****************************** showiteminfo_515 (CODE 9 + 0x6B16, 4128B) ********************/
short showiteminfo_515(short id, short ident, short charge, short flag)
{
	DialogPtr info;
	WindowPtr clickwin;
	char buf[256];
	short line, nextline;
	Boolean any;

	info = GetNewDialog(149, 0L, (WindowPtr)-1L);
	SetPort(info);
	MoveWindow(info, GlobalLeft + 285, GlobalTop, FALSE);
	ShowWindow(info);
	BackPixPat(backpat);
	DrawDialog(info);

	for (;;) {
		SetPort(info);
		gCurrent = info;
		ForeColor(yellowColor);
		TextFont(defaultfont);
		loaditem_515(id);

		GetDItem(info, 4, &itemType, &itemHandle, &icon);
		if (!item.pad1a[3] || flag) {
			getselection(item.itemid);
			textbox(tempselection + (2 * ident), item.itemid - tempselection + 1, 0, 1, icon);
		} else {
			textbox(getselection(item.itemid) + (2 * ident), item.pad1a[3] + 1, 0, 1, icon);
		}
		if (item.pad1a[3] && !flag) {
			loaditem_515(item.pad1a[3] + getselection(item.itemid));
		}

		TextFont(defaultfont);
		TextSize(12);
		TextFace(0);
		RGBForeColor(&greencolor);
		DialogNum(18, item.pad1a[0] + item.pad60[0] * charge);
		if (item.nohands) DialogNum(21, item.nohands);

		RGBForeColor(&cyancolor);
		if (item.caste[9]) DialogNum(29, item.caste[9]);

		line = 5;
		if (ident) {
			ForeColor(whiteColor);
			if (item.sp1 > 19) {
				GetIndString(tempstr, 136, item.sp1 - 19);
				DialogStr(line++, tempstr);
			}
			if (item.sp1 == -10) {
				strcpy(buf, "This item inflicts the condition:   ");
				GetIndString(tempstr, 133, item.sp2 - 19);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp2 > 1100) {
				loadspell2(item.sp2);
				strcpy(buf, "This item stores the spell:   ");
				GetIndString(tempstr, (spell_caste_idx + 1) * 1000 + spell_lvl_idx, spell_num_idx + 1);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp1 == 122 && item.sp2 > 0) {
				if (item.sp2 == 1)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 1/2 Attack Per Round");
				else if (item.sp2 == 2)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra Attack Per Round");
				else if (item.sp2 == 3)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 1 and 1/2 Attacks Per Round");
				else if (item.sp2 == 4)
					DialogStr(line++, (StringPtr)"\pGives Character An Extra 2 Attacks Per Round");
			}
			if (item.caste[11] + item.caste[12] + item.caste[13] +
			    item.caste[14] + item.caste[15] + item.caste[16]) {
				DialogStr(line++, (StringPtr)"\pThis weapon does special damage.");
			}
			if (item.type < 0 || item.type == 25 || item.type == 23) {
				DialogStr(line++, (StringPtr)"\pThis special item is only available in this scenario.  It will not transfer to other scenarios.");
			}
			if (item.sp1 == 121) {
				DialogStr(line++, (StringPtr)"\pThis weapon gains double magical plus to hit during combat.  Example: A +2 weapon will hit as a +4 weapon but do damage as a +2 weapon.");
			}
			if (item.sp1 == 120) {
				DialogStr(line++, (StringPtr)"\pThis weapon ALWAYS hits in combat.");
			}
			if (item.sp3 < 0) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				GetIndString(tempstr, 132, abs(item.sp3));
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp3 > 0 && item.sp3 < 16) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				strcat(buf, " to ");
				GetIndString(tempstr, 1201, item.sp3);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (item.sp4 > 0 && item.sp4 < 16) {
				strcpy(buf, "");
				if (item.sp5 > 0) strcpy(buf, "+");
				NumToString(item.sp5, tempstr);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				strcat(buf, " to ");
				GetIndString(tempstr, 1201, item.sp4);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}

			RGBForeColor(&greencolor);
			if (item.damage) DialogNum(15, item.damage);
			if (item.st) DialogNum(16, item.st);
			if (item.lu) DialogNum(17, item.lu);
			if (item.ac) DialogNum(19, item.ac);
			if (item.movement) DialogNum(20, item.movement);
			if (item.magres) DialogNum(22, item.magres);
			if (item.spellpoints) DialogNum(23, item.spellpoints);

			RGBForeColor(&cyancolor);
			if (item.caste[11]) DialogNum(9, item.caste[11]);
			if (item.caste[12]) DialogNum(10, item.caste[12]);
			if (item.caste[13]) DialogNum(11, item.caste[13]);
			if (item.caste[14]) DialogNum(12, item.caste[14]);
			if (item.caste[15]) DialogNum(13, item.caste[15]);
			if (item.caste[16]) DialogNum(14, item.caste[16]);

			GetDItem(info, 27, &itemType, &itemHandle, &icon);
			if (item.pad1a[1] < 0) DrawPicture(on, &icon);
			else DrawPicture(non, &icon);
		}

		ForeColor(whiteColor);
		TextFont(defaultfont);
		TextSize(12);
		TextFace(bold);
		if (canuseitem(-1, c[charselectnew].race, c[charselectnew].caste)) {
			DialogStr(25, (StringPtr)"\pY");
		} else {
			if (canuse_caste_err_515) DialogStr(26, (StringPtr)"\pRacial Conflict");
			if (canuse_race_err_515) DialogStr(28, (StringPtr)"\pCaste Conflict");
			ForeColor(redColor);
			DialogStr(25, (StringPtr)"\pN");
		}

		ForeColor(whiteColor);
		TextFace(0);
		{
			unsigned char *ib = (unsigned char *)&item;
			short r_only = *(short *)(ib + 0x32);
			short c_only = *(short *)(ib + 0x30);
			if (r_only) {
				strcpy(buf, "Usable Only To A ");
				GetIndString(tempstr, 131, r_only);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (c_only) {
				strcpy(buf, "Usable Only To A ");
				GetIndString(tempstr, 129, c_only);
				PtoCstr(tempstr);
				strcat(buf, (char *)tempstr);
				CtoPstr(buf);
				DialogStr(line++, (StringPtr)buf);
			}
			if (*(short *)(ib + 0x2E)) {
				any = FALSE;
				strcpy(buf, "This item is not usable by ");
				for (t = 0; t < 7; t++) {
					if (BitTst(ib + 0x2E, t)) {
						GetIndString(tempstr, 141, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x2C)) {
				any = FALSE;
				strcpy(buf, "This item is not usable by ");
				for (t = 0; t < 9; t++) {
					if (BitTst(ib + 0x2C, t)) {
						GetIndString(tempstr, 130, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x36)) {
				any = FALSE;
				strcpy(buf, "This is usable only by ");
				for (t = 0; t < 7; t++) {
					if (BitTst(ib + 0x36, t)) {
						GetIndString(tempstr, 141, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line++, (StringPtr)buf);
				}
			}
			if (*(short *)(ib + 0x34)) {
				any = FALSE;
				strcpy(buf, "This is usable only by ");
				for (t = 0; t < 9; t++) {
					if (BitTst(ib + 0x34, t)) {
						GetIndString(tempstr, 130, t + 1);
						PtoCstr(tempstr);
						if (any) strcat(buf, ", ");
						strcat(buf, (char *)tempstr);
						any = TRUE;
					}
				}
				if (any) {
					CtoPstr(buf);
					DialogStr(line, (StringPtr)buf);
				}
			}
		}

		GetDItem(info, 24, &itemType, &itemHandle, &icon);
		ploticon(lookupicon(item.icon, ident));

		for (;;) {
			BeginUpdate(info);
			EndUpdate(info);
			FlushEvents(everyEvent, 0);

wait_ev:
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if (IsDialogEvent(&gTheEvent)) {
				if (DialogSelect(&gTheEvent, &dummyDialog, &itemHit)) {
					if (itemHit == 2) {
						load_race_caste_515(0, c[charselectnew].caste);
						showpartyinfo(charselectnew, charselectnew, 1, 3, charselectnew);
						continue;
					} else if (itemHit == 1) {
						showpartyinfo(charselectnew, charselectnew, 1, 4, charselectnew);
						continue;
					} else if (itemHit != 0) {
						DisposDialog(info);
						FlushEvents(everyEvent, 0);
						return 0;
					}
				}
				goto wait_ev;
			}

			if (gTheEvent.what != mouseDown) goto wait_ev;

			thePart = FindWindow(gTheEvent.where, &clickwin);
			point = gTheEvent.where;

			if (clickwin == gitems) {
				SetPort(gitems);
				GlobalToLocal(&point);
				if (point.h > 279) {
					DisposDialog(info);
					FlushEvents(everyEvent, 0);
					return 0;
				}
				itemidx = (char)curControlValue + (char)((point.v - 11) / 40);
				if (itemidx >= c[charselectnew].numitems) goto wait_ev;
				id = c[charselectnew].items[itemidx].id;
				ident = c[charselectnew].items[itemidx].ident;
				charge = c[charselectnew].items[itemidx].charge;
				flag = c[charselectnew].items[itemidx].equip;
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			} else if (clickwin == gshop) {
				SetPort(gshop);
				GlobalToLocal(&point);
				if (point.h > 279) goto wait_ev;
				itemidx = (char)GetCtlValue(charitemsvert) + (char)((point.v - 11) / 40);
				SetPort(gshop);
				id = characterl.items[itemidx].id;
				ident = characterl.items[itemidx].ident;
				charge = characterl.items[itemidx].charge;
				flag = characterl.items[itemidx].equip;
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			} else if (clickwin == bootywindow) {
				SetPort(bootywindow);
				GlobalToLocal(&point);
				nextline = (point.h - 10) / 50;
				if (nextline > 5) goto wait_ev;
				/* booty grid click refreshes item info */
				for (t = 4; t < 27; t++) DialogStr(t, (StringPtr)"\p");
				DialogStr(28, (StringPtr)"\p");
				break;
			}
			goto wait_ev;
		}
	}
}

/* Realmz 6.1.2 -- new_515_seg11.c */

/********************** viewcharacter (0xA0080CC8, 4718B) ************************/
/* Updated in 6.1.2: compactheap(), inline character name editing (item 67).       */
void viewcharacter(char who, char mode)
{
	DialogPtr statsdlg, agedlg;
	Boolean nameedit = FALSE;
	long score;
	short age_yr;
	short *race_ages;
	char *race_mods;

	if (!reducesound) sound(647);
	gGeneration = GetNewDialog(138, 0L, (WindowPtr)-1L);

redraw_main:
	for (;;) {
		SetPort(gGeneration);
		TextFont(font);
		BackPixPat(base);
		MoveWindow(gGeneration, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
		ShowWindow(gGeneration);
		EraseRect(&thePort->portRect);
		DrawDialog(gGeneration);
		BeginUpdate(gGeneration);
		EndUpdate(gGeneration);
		gCurrent = gGeneration;
		SetCCursor(sword);

		calcw(who);
		characterl = c[who];
		compactheap();
		charselectnew = who;
		ShowStats(1);

		GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
		plotportrait(c[who].portrait, itemRect, c[who].caste, who);

		GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
		ploticon3(c[who].iconid, itemRect);

		for (t = 0; t <= charnum; t++) {
			GetDItem(gGeneration, t + 73, &itemType, &itemHandle, &itemRect);
			if (who == t) ploticon3(129, itemRect);
			InsetRect(&itemRect, 9, 9);
			plotportrait(c[t].portrait, itemRect, c[t].caste, -1);

			GetDItem(gGeneration, t + 90, &itemType, &itemHandle, &buttonrect);
			downbutton(0);

			GetDItem(gGeneration, t + 84, &itemType, &itemHandle, &itemRect);
			ploticon3(c[t].iconid, itemRect);
		}

		for (;;) {
			FlushEvents(everyEvent, 0);
			ModalDialog(0L, &itemHit);
			GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);

			if (nameedit && (itemHit != 67)) {
				nameedit = FALSE;
				if (!question(-7)) {
					minus(c[who].name, 0);
					GetDItem(gGeneration, 67, &itemType, &itemHandle, &buttonrect);
					GetIText(itemHandle, tempstr);
					PtoCstr(tempstr);
					characterl = c[who];
					strcpy(characterl.name, (char *)tempstr);
					savecharacter(-1);
					c[who] = characterl;
					ShowStats(1);
					needupdate = 1;
					flashmessage("\pYou should save your game now to make changes permient.", 50, 50, 0, 6000);
					goto redraw_main;
				}
			}

			if (itemHit == 67) {
				nameedit = TRUE;
				ForeColor(whiteColor);
				GetDItem(gGeneration, 67, &itemType, &itemHandle, &buttonrect);
				GetIText(itemHandle, tempstr);
				DialogStr(67, tempstr);
			}

			if ((itemHit == 3) && (look)) {
				downbutton(0);
				if (showpartyinfo(who, who, 0, 1, who) >= 0) {
					characterl = c[who];
					ShowStats(1);
				}
				upbutton(0);
			}
			if ((itemHit == 2) && (look)) {
				downbutton(0);
				showpartyinfo(who, who, 0, 0, who);
				upbutton(0);
			}
			if ((itemHit == 4) && (look)) {
				downbutton(0);
				characterl = c[who];
				showspecial();
				gCurrent = gGeneration;
				ShowStats(1);
			}
			if ((itemHit == 5) && (look)) {
				downbutton(0);
				showpartyinfo(who, who, 0, 2, who);
				upbutton(0);
			}

			if ((itemHit > 83) && (itemHit < 90) && (mode != 1) && (itemHit - 84 <= charnum))
				itemHit -= 11;

			if (itemHit == 97) {
				characterl = c[who];
				pickrace_515(1);
				break;
			}
			if (itemHit == 96) {
				characterl = c[who];
				NEW_515_seg03_4598(1);
				break;
			}
			if (itemHit == 100) {
				/* Career Statistics dialog (DLOG 177) */
				if (!reducesound) sound(3000);
				statsdlg = GetNewDialog(177, 0L, (WindowPtr)-1L);
				SetPort(statsdlg);
				BackPixPat(base);
				MoveWindow(statsdlg, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
				ShowWindow(statsdlg);
				EraseRect(&thePort->portRect);
				ForeColor(yellowColor);
				DrawDialog(statsdlg);
				BeginUpdate(statsdlg);
				EndUpdate(statsdlg);
				gCurrent = statsdlg;

				for (t = 0; t <= charnum; t++) {
					GetDItem(statsdlg, t + 78, &itemType, &itemHandle, &itemRect);
					plotportrait(c[t].portrait, itemRect, c[t].caste, -1);
					if (who == t) {
						GetDItem(statsdlg, t + 72, &itemType, &itemHandle, &itemRect);
						ploticon3(129, itemRect);
					}
				}

				for (;;) {
					GetDItem(statsdlg, 86, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					plotportrait(c[who].portrait, itemRect, c[who].caste, who);

					GetDItem(statsdlg, 87, &itemType, &itemHandle, &itemRect);
					EraseRect(&itemRect);
					ploticon3(c[who].iconid, itemRect);

					ForeColor(yellowColor);
					TextSize(20);
					TextFace(bold);
					TextFont(font);
					CtoPstr(c[who].name);
					DialogStr(37, (StringPtr)c[who].name);
					PtoCstr(c[who].name);

					TextFont(defaultfont);
					TextSize(12);
					TextFace(0);

					score = ((c[who].stat_damdealt - c[who].stat_damtaken) / 20)
						- (c[who].stat_unconscious * 35)
						- (c[who].stat_deaths * 75)
						+ (c[who].stat_kills * 3)
						+ (c[who].stat_s10 * 2)
						+ (c[who].stat_s11 * 3)
						- (c[who].stat_spellscast * 3)
						+ c[who].stat_dodges
						- (c[who].stat_misses * 2)
						+ c[who].stat_hits
						- (c[who].stat_timeshit * 2)
						- c[who].stat_s12;
					DialogNumLong(6, score);

					RGBForeColor(&goldcolor);
					DialogNumLong(26, c[who].stat_damdealt);
					DialogNumLong(27, c[who].stat_hits);
					DialogNumLong(42, c[who].stat_dodges);
					DialogNumLong(28, c[who].stat_kills);
					DialogNumLong(30, c[who].stat_s10);
					DialogNumLong(35, c[who].stat_s11);

					ForeColor(whiteColor);
					DialogNumLong(71, -c[who].stat_s12);
					DialogNumLong(33, c[who].stat_spellscast);
					DialogNumLong(31, c[who].stat_damtaken);
					DialogNumLong(32, c[who].stat_timeshit);
					DialogNumLong(43, c[who].stat_misses);
					DialogNumLong(29, c[who].stat_unconscious);
					DialogNumLong(34, c[who].stat_deaths);

					FlushEvents(everyEvent, 0);
					for (;;) {
						ModalDialog(0L, &itemHit);
						if ((itemHit > 71) && (itemHit < 78) && (itemHit - 72 <= charnum))
							break;
						if (itemHit == 58) {
							DisposDialog(statsdlg);
							goto redraw_main;
						}
					}
					GetDItem(statsdlg, itemHit, &itemType, &itemHandle, &buttonrect);
					GetDItem(statsdlg, who + 72, &itemType, &itemHandle, &itemRect);
					ploticon3(130, itemRect);
					ploticon3(129, buttonrect);
					sound(141);
					who = (char)(itemHit - 72);
				}
			}
			if (itemHit == 98) {
				/* Age Chart dialog (DLOG 191) */
				if (!reducesound) sound(3000);
				load_race_caste_515(c[who].race, 0);
				agedlg = GetNewDialog(191, 0L, (WindowPtr)-1L);
				SetPort(agedlg);
				MoveWindow(agedlg, leftshift + gHOffset / 2, downshift + gVOffset / 2, FALSE);
				ShowWindow(agedlg);
				EraseRect(&thePort->portRect);
				TextFace(bold);
				TextFont(font);
				ForeColor(yellowColor);
				BackPixPat(base);
				TextSize(18);
				DrawDialog(agedlg);
				BeginUpdate(agedlg);
				EndUpdate(agedlg);
				gCurrent = agedlg;

				DialogStr(7, (StringPtr)"\pYouth");
				DialogStr(8, (StringPtr)"\pYoung");
				DialogStr(9, (StringPtr)"\pPrime");
				DialogStr(10, (StringPtr)"\pAdult");
				DialogStr(11, (StringPtr)"\pSenior");

				race_ages = (short *)(race_rec_515 + 0xEE);
				race_mods = (char *)(race_rec_515 + 0x102);
				for (t = 0; t < 5; t++) {
					age_yr = (short)(c[who].age / 365L);
					if (twixt(age_yr, race_ages[t * 2], race_ages[t * 2 + 1])) {
						ForeColor(whiteColor);
						c[who].agegroup = t + 1;
					} else {
						ForeColor(yellowColor);
					}
					DialogNum(t * 17 + 12, race_ages[t * 2]);
					DialogNum(t * 17 + 13, race_ages[t * 2 + 1]);
					for (tt = 0; tt < 15; tt++) {
						DialogSignedNum(t * 17 + tt + 14, (short)race_mods[t * 15 + tt]);
					}
				}
				FlushEvents(everyEvent, 0);
				for (;;) {
					ModalDialog(0L, &itemHit);
					if ((itemHit < 73) || (itemHit > 78) || (mode == 1) || (itemHit - 73 > charnum))
						break;
					GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
					GetDItem(gGeneration, who + 73, &itemType, &itemHandle, &itemRect);
					ploticon3(130, itemRect);
					ploticon3(129, buttonrect);
					sound(141);
					who = (char)(itemHit - 73);
					GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
					pict(154, itemRect);
					calcw(who);
					characterl = c[who];
					ShowStats(1);
					GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
					plotportrait(c[who].portrait, itemRect, c[who].caste, who);
					GetDItem(gGeneration, 79, &itemType, &itemHandle, &itemRect);
					pict(154, itemRect);
					GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
					ploticon3(c[who].iconid, itemRect);
				}
				DisposDialog(agedlg);
				break;
			}

			if ((itemHit > 72) && (itemHit < 79) && (mode != 1) && (itemHit - 73 <= charnum)) {
				GetDItem(gGeneration, itemHit, &itemType, &itemHandle, &buttonrect);
				GetDItem(gGeneration, who + 73, &itemType, &itemHandle, &itemRect);
				ploticon3(130, itemRect);
				ploticon3(129, buttonrect);
				sound(141);
				who = (char)(itemHit - 73);
				GetDItem(gGeneration, 15, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				calcw(who);
				characterl = c[who];
				ShowStats(1);
				GetDItem(gGeneration, 68, &itemType, &itemHandle, &itemRect);
				plotportrait(c[who].portrait, itemRect, c[who].caste, who);
				GetDItem(gGeneration, 79, &itemType, &itemHandle, &itemRect);
				pict(154, itemRect);
				GetDItem(gGeneration, 80, &itemType, &itemHandle, &itemRect);
				ploticon3(c[who].iconid, itemRect);
			}

			if ((itemHit == 72) || (itemHit == 1)) {
				GetDItem(gGeneration, 72, &itemType, &itemHandle, &itemRect);
				ploticon3(129, itemRect);
				sound(141);
				DisposDialog(gGeneration);
				charselectnew = who;
				return;
			}
		}
	}
}

/* Realmz 5.1.5 -- new_515_seg14.c */

/****************************** NEW_515_seg14_28A6 (CODE 14 + 0x28A6, 70B) *******************/
/* Serial registration check helper (tests bit 6 of serial). */
short NEW_515_seg14_28A6(void)
{
	if (BitTst(&serial, 6L) || !serial)
		return 0;
	if (!BitTst(&serial, 6L) && serial)
		return 1;
	exit(0);
	return 0;
}
