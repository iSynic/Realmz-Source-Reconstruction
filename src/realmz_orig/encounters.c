/* Realmz 3.3 -- encounters.c */
/**************** encounter2 (CODE 16 + 0x0C06, 5114 B) **********************/
short encounter2(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	long val1, val2, val3;
	short spell, loc_t, knockchance;
	short loc_y, loc_id;
	char loc_reply, encsuccess, tag, goodword = TRUE;
	unsigned char oldindung;
	char word[256];

	encsuccess = tag = FALSE;
	SetCCursor(sword);
	in_func();

	win = GetNewDialog(153, 0L, (WindowPtr)-1L);
	if (!enc2.canbackout) SizeWindow(win, 300, 50, 0);
	else SizeWindow(win, 350, 50, 0);
	MoveWindow(win, GlobalLeft - 1, GlobalTop + 270, FALSE);
	ShowWindow(win);
	SetPort(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);
	FlushEvents(everyEvent, 0);

backup:
	SelectWindow(win);
	SetPort(win);
	TextFont(defaultfont);
	DrawDialog(win);
	SetCCursor(sword);

	GetDItem(win, 3, &itemType, &itemHandle, &itemRect);
	pict(151, itemRect);
	if (!checkfortype(-1, 13, FALSE) || !enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 6, &itemType, &itemHandle, &itemRect);
	pict(201, itemRect);
	if (!enc2.hasthief) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	pict(143, itemRect);
	if (!enc2.wordresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 5, &itemType, &itemHandle, &itemRect);
	pict(171, itemRect);
	if (!enc2.choiceresult) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(162, itemRect);
	if (!enc2.spellid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	GetDItem(win, 4, &itemType, &itemHandle, &itemRect);
	pict(172, itemRect);
	if (!enc2.itemid[0]) {
		InsetRect(&itemRect, 9, 9);
		ploticon3(0, itemRect);
	}

	textbox(-1, -(abs(enc2.prompt)), 0, 0, 0);
	sound(20005);
	delay(15);
	SetPort(win);
	ForeColor(yellowColor);
	encountflag = 2;

tryagain:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);
	GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);
	ploticon3(129, buttonrect);

	if (itemHit == 7) {
		if (!enc2.wordresult) goto nochoice;
		getword();
		sound(1101);
		if (!(short)strlen(gotword)) {
			centerpict();
			goto backup;
		}
		PtoCstr((unsigned char *)gotword);
		PtoCstr((unsigned char *)str_buf[8]);
		strcpy(word, str_buf[8]);
		CtoPstr(str_buf[8]);
		for (loc_t = 0; loc_t < 40; loc_t++) {
			if (word[loc_t] != 32 && word[loc_t] != 0) {
				gotword[loc_t] = tolower(gotword[loc_t]);
				if (word[loc_t] != gotword[loc_t]) {
					goodword = FALSE;
					goto done;
				}
			} else goto done;
		}
	done:
		if (!strcmp(gotword, "home")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			landlevel = 0;
			indung = partyx = partyy = 0;
			GetItem(gScenMenu, currentscenario, tempstr);
			PtoCstr(tempstr);
			makepath((char *)tempstr);
			if ((fp = fopen(filename, "rb")) == NULL) scratch(300);
			fread(startinfo, 4, 5, fp);
			fclose(fp);
			lookx = 0;
			looky = 0;
			loadland(landlevel, 1);
			needupdate_flag = 1;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "boat")) {
			drawstr("\p0 = Leave Boat", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			cheat_666_515 = (freemem == 666);
			centerpict();
			in_func();
			goto out;
		} else {
			if (!strcmp(gotword, "turn")) {
				drawstr("\pTurning Enabled.", 40, 20, 6000, -1);
				needupdate_flag = 1;
			}
			if (!strcmp(gotword, "give item")) {
				drawstr("\pItem ID Number:", 40, 20, 6000, -1);
				getword();
				for (loc_t = 0; loc_t < 20; loc_t++) booty_items[loc_t] = 0;
				StringToNum((unsigned char *)gotword, (long *)booty_items);
				drawstr("\p", 40, 20, 0, -1);
				booty(1);
				updatemain(FALSE, -1);
				SetMenuBar(gMenuBar);
				InsertMenu(gMenu1, -1);
				InsertMenu(gMenu2, -1);
				DrawMenuBar();
				goto out;
			} else if (!strcmp(gotword, "camp")) {
				save_flag_88ec = 0;
				updatemain(FALSE, -1);
				SetMenuBar(gMenuBar);
				InsertMenu(gMenu1, -1);
				InsertMenu(gMenu2, -1);
				DrawMenuBar();
				goto out;
			} else if (!strcmp(gotword, "change land")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			oldindung = indung;
			drawstr("\pLand level: X: Y: ID/Bit:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			getword();
			StringToNum((unsigned char *)gotword, &val3);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem < 1) indung = 1;
			else indung = 0;
			loadland(abs((short)freemem) - 1, 1);
			temp = (short)val1;
			loc_y = (short)val2;
			loc_id = (short)val3;
			if (field[temp][loc_y] < 1000 && !indung) {
				field[temp][loc_y] = loc_id;
			}
			saveland(abs((short)freemem) - 1);
			indung = oldindung;
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "reset door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			oldindung = indung;
			drawstr("\pLand Level:   Door Number:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem < 1) indung = 1;
			else indung = 0;
			loadland(abs((short)freemem) - 1, 1);
			temp = (short)val1;
			if (freemem < 0) makepath("Data DDD");
			else makepath("Data DD");
			fp = fopen(filename, "rb");
			fseek(fp, (freemem - 1) * 0x516cL + temp * 0x28L, SEEK_SET);
			fread(&door_buf, 0x28, 1, fp);
			fclose(fp);
			for (tt = 0; tt < 8; tt++) {
				doors[temp].codes1[tt] = door_buf.codes1[tt];
				doors[temp].codes2[tt] = door_buf.codes2[tt];
			}
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			indung = oldindung;
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "activate door")) {
			if (indung) saveland(dunglevel);
			else saveland(landlevel);
			drawstr("\pLand Level:   Door Number:    New Percent:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 40, 20, 0, -1);
			if (freemem > 0) loadland(freemem - 1, 1);
			else loadland(freemem - 1, 1);
			doors[val1].percent = (char)val2;
			if (temp > 0) saveland(freemem - 1);
			else saveland(freemem - 1);
			loadland(landlevel, 1);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger time")) {
			drawstr("\pTime Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
			fread(&timeenc, 0x28, 1, fp);
			fclose(fp);
			timeenc.day = tyme_day + 1;
			timeenc.f08 = timeenc.f0a = timeenc.f0c = timeenc.f0e = timeenc.f10 = timeenc.f12 = -1;
			timeenc.chance = 100;
			fp = fopen(":Data Files:CTD3", "r+b");
			fseek(fp, freemem * 0x28L, SEEK_SET);
			fwrite(&timeenc, 0x28, 1, fp);
			fclose(fp);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger simple")) {
			drawstr("\pSimple Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)freemem;
			runencounter(0L, 0L, 2, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "trigger complex")) {
			drawstr("\pComplex Encounter:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &freemem);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)freemem;
			runencounter(0L, 0L, 3, temp, 0);
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "set quest")) {
			drawstr("\pQuest ID:   1 = Set, 0 = Clear", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			getword();
			StringToNum((unsigned char *)gotword, &val2);
			drawstr("\p", 40, 20, 0, -1);
			if (val1 == 127) val2 = 0;
			questflags[val1] = (char)val2;
			centerpict();
			in_func();
			goto out;
		} else if (!strcmp(gotword, "give creature")) {
			drawstr("\pCreature ID:", 40, 20, 6000, -1);
			getword();
			StringToNum((unsigned char *)gotword, &val1);
			drawstr("\p", 40, 20, 0, -1);
			temp = (short)val1;
			makepath("Data MD");
			fp = fopen(filename, "rb");
			fseek(fp, temp * sizeof(MonsterRecord33), SEEK_SET);
			fread(&temp_mon, sizeof(MonsterRecord33), 1, fp);
			fclose(fp);
			numnpc++;
			temp_mon.stamina = temp_mon.staminamax = temp_mon.hd * 6 + temp_mon.bonus;
			temp_mon.f_a8 = temp_mon.pad64[0];
			temp_mon.traiter = 0;
			npc[numnpc - 1] = temp_mon;
			updatenpcs();
			centerpict();
			in_func();
			goto out;
		} else if (goodword) {
			encsuccess = enc2.wordresult;
		} else {
			encsuccess = 4;
		}
		}
		goto out;
	}

	if (itemHit == 2) {
		if (!enc2.spellid[0]) goto nochoice;
		scribing33 = 1;
		spell = castspell();
	tryspell:
		updatemain(TRUE, -1);
	tryspell2:
		inspell33 = FALSE;
		if (spell < 1101) goto backup;

		updatecontrols();
		updatecharshort(charselectnew);
		cleartarget();
		sound(spellinfo2.sound2 + 600);

		if ((spellinfo2.special == 65 || spellinfo2.special == 70) && enc2.hasthief) {
			if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(54);
			fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
			fread(&thief, sizeof(ThiefRecord), 1, fp);
			fclose(fp);

			if (thief.sound[2] && spellinfo2.special == 65) {
				if (Rand(100) < thief.sound[2] * powerlevel) {
					thief.type[9] = FALSE;
					sound(thief.sounds[2]);
					textbox(-1, thief.texts[2], 0, 0, 0);
					loc_reply = thief.codes[2];
					encsuccess = loc_reply;
					goto out;
				} else {
					loc_reply = thief.codef[2];
					sound(thief.soundf[2]);
					textbox(-1, thief.textf[2], 0, 0, 0);
					spellinfo2.special = 70;
				}
			}

			if (thief.sound[1] && spellinfo2.special == 70) {
				knockchance = thief.sound[1] * powerlevel;
				if (thief.type[9]) {
					textbox(3, 55, TRUE, 0, 0);
					thief.type[9] = thief.type[1] = 0;
					if (thief.lowdamage) {
						if (thief.type[8]) {
							sound(thief.prompt[1]);
							temp = randrange(thief.lowdamage, thief.highdamage);
							heal(charselectnew, -temp, TRUE);
						} else {
							for (loc_t = 0; loc_t <= charnum; loc_t++) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(loc_t, -temp, TRUE);
							}
						}
					}
					if (thief.spell) {
						if (thief.type[8]) track[charselectnew] = 1;
						else for (loc_t = 0; loc_t <= charnum; loc_t++) track[loc_t] = 1;
						loadspell2(thief.spell);
						powerlevel = thief.prompt[2];
						resolvespell();
					}
					thief.type[6] = TRUE;
				}
				if (Rand(100) < thief.sound[2] * powerlevel) {
					thief.type[9] = FALSE;
					sound(thief.sounds[6]);
					textbox(-1, thief.texts[6], 0, 0, 0);
					loc_reply = thief.codes[6];
					encsuccess = loc_reply;
				} else {
					loc_reply = thief.codef[6];
					sound(thief.soundf[6]);
					textbox(-1, thief.textf[6], 0, 0, 0);
				}
				goto out;
			}
		}

		if (spellinfo2.targettype == 7) {
			resolvespell();
			tickcheck();
		}

		for (loc_t = 0; loc_t < 10; loc_t++) {
			if (spell == enc2.spellid[loc_t]) {
				encsuccess = enc2.spellresult[loc_t];
				goto out;
			}
			if (enc2.spellid[loc_t] != 0 && enc2.spellid[loc_t] < 7) {
				loadspell3(spell);
				if (spellinfo2.caste == enc2.spellid[loc_t]) {
					encsuccess = enc2.spellresult[loc_t];
					goto out;
				}
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 3) {
		if (checkfortype(-1, 13, FALSE) && enc2.spellid[0]) {
			if (getscroll()) {
				spell = 1000 * castcaste + 100 * castlevel + castnum + 1101;
				loadspell2(spell);
				inspell33 = FALSE;
				goto tryspell;
			} else goto backup;
		} else {
		nochoice:
			sound(6000);
			goto backup;
		}
	}

	if (itemHit == 4) {
		if (!enc2.itemid[0]) goto nochoice;
		in_func();
		itemused = items_func();
		updatemain(FALSE, -1);
		if (!itemused) goto backup;

		if (item.type == 20) {
			spell = item.sp2;
			loadspell2(item.sp2);
			goto tryspell2;
		}
		if (item.type == 23) {
			itemused = -(item.sp5 + 100);
			encsuccess = -1;
			goto out;
		}
		for (loc_t = 0; loc_t < 5; loc_t++) {
			if (itemused == enc2.itemid[loc_t]) {
				encsuccess = enc2.itemresult[loc_t];
				goto out;
			}
		}
		encsuccess = 4;
		goto out;
	}

	if (itemHit == 6) {
		if (!enc2.hasthief) goto nochoice;
		loc_reply = thiefenc();
		if (!loc_reply) goto backup;
		else encsuccess = loc_reply;
		goto out;
	}

	if (itemHit == 5) {
		if (!enc2.choiceresult) goto nochoice;
		loc_reply = actionpicker();
		updatemain(TRUE, -1);
		if (!loc_reply) goto backup;
		temp = 0;
		encsuccess = TRUE;
		for (loc_t = 0; loc_t < 8; loc_t++) if (enc2.group[loc_t]) temp++;
		if (!temp) {
			encsuccess = 4;
			goto out;
		}
		for (loc_t = 0; loc_t < 8; loc_t++) {
			if (actiontaken[loc_t] && !enc2.group[loc_t]) encsuccess = 0;
			if (!actiontaken[loc_t] && enc2.group[loc_t]) encsuccess = 0;
		}
		if (encsuccess) encsuccess = enc2.choiceresult;
		else encsuccess = 4;
		goto out;
	}

out:
	SetCCursor(sword);
	DisposDialog(win);
	updatefat(1, 0, 0);
	centerpict();
	return (encsuccess);
}

/* Realmz 4.1.2 -- encounters_seg16.c */
/******************* thiefenc (CODE 16 + 0x0D3E, 2450 B) *********************/
short thiefenc(void)
{
	FILE *fp = NULL;
	DialogPtr win;
	char type, try = 0;
	Boolean first = 0, drawn = 0;

	SetCCursor(sword);
	needdungeonupdate = TRUE;
	SetRect(&buttonrect, 0, 0, 0, 0);

	if ((fp = fopen(":Data Files:CT", "rb")) == NULL) scratch(51);
	fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
	fread(&thief, sizeof(ThiefRecord), 1, fp);
	fclose(fp);

	win = GetNewDialog(162, 0L, (WindowPtr)-1L);
	MoveWindow(win, GlobalLeft + 7, GlobalTop + 7, FALSE);
	ShowWindow(win);
	SetPort(win);
	gCurrent = win;
	BackPixPat(backpat);
	sound(6001);
	in_func();

bigupdate:
	if (thief.sound[0]) sound(thief.sound[0]);
	textbox(-1, -(abs(thief.prompt[0])), 0, 0, 0);
	charselectnew--;
	goto tryover;

update:
	drawn = TRUE;
	SelectWindow(win);
	SetPort(win);
	gCurrent = win;
	TextFont(defaultfont);
	ForeColor(yellowColor);
	TextFont(font);
	TextSize(14);
	TextFace(bold);
	EraseRect(&thePort->portRect);
	DialogStr(2, "\p");
	DrawDialog(win);
update_char:
	GetDItem(win, 2, &itemType, &itemHandle, &itemRect);
	pict(0, itemRect);
	GetDItem(win, 7, &itemType, &itemHandle, &itemRect);
	plotportrait(c[charselectnew].portrait, itemRect, c[charselectnew].caste, -1);
	ForeColor(yellowColor);
	CtoPstr(c[charselectnew].name);
	DialogStr(41, (unsigned char *)c[charselectnew].name);
	PtoCstr((unsigned char *)c[charselectnew].name);

	for (t = 24; t < 32; t++) {
		GetDItem(win, t, &itemType, &itemHandle, &itemRect);
		GetDItem(win, t - 16, &itemType, &itemHandle, &buttonrect);
		GetIndString(tempstr, 1201, t - 18);
		if ((c[charselectnew].spec[t - 19] + thief.modifer[t - 24] > 0) &&
		    thief.type[t - 24] && c[charselectnew].spec[t - 19]) {
			upbutton(FALSE);
			if (!first) ForeColor(yellowColor);
		} else {
			downbutton(FALSE);
		}
		DialogStr(t, tempstr);
		if (c[charselectnew].spec[t - 19])
			DialogNum(t + 8, c[charselectnew].spec[t - 19] + thief.modifer[t - 24]);
		else
			DialogNum(t + 8, 0);
		GetDItem(win, t - 8, &itemType, &itemHandle, &buttonrect);
		downbutton(FALSE);
	}

	first = TRUE;
	ForeColor(yellowColor);
	for (;;) {
		FlushEvents(everyEvent, 0);
		ModalDialog(0L, &itemHit);
		GetDItem(win, itemHit, &itemType, &itemHandle, &buttonrect);

		if (itemHit > 7 && itemHit < 16 &&
		    c[charselectnew].spec[itemHit - 3] > 0 && thief.type[itemHit - 8]) {
			downbutton(FALSE);
			sound(10129);
			type = itemHit - 8;
			thief.type[type] = FALSE;
			if (type == 4 && thief.type[9]) thief.type[4] = TRUE;

			if (type != 2 && type != 6 && type != 7 && type != 4) {
				if (Rand(100) <= (c[charselectnew].spec[itemHit - 3] + thief.modifer[itemHit - 8])) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 1 && thief.type[9]) {
						thief.type[2] = TRUE;
						first = FALSE;
					}
					if (thief.codes[type]) {
						reply33 = thief.codes[type];
						goto out;
					} else goto update;
				} else if (type == 1) {
					textbox(-1, thief.textf[1], 0, 0, 0);
					if (thief.codef[1]) {
						reply33 = thief.codef[1];
						goto out;
					} else goto update;
				} else {
					goto dotrap;
				}
				if (thief.codef[type]) {
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			} else {
				if (thief.type[9] && type != 2) goto sprungtrap;
				if (picklock(charselectnew, type)) {
					sound(thief.sounds[type]);
					textbox(-1, thief.texts[type], 0, 0, 0);
					if (type == 2) thief.type[9] = 0;
					if (thief.codes[type]) {
						reply33 = thief.codes[type];
						if (reply33 != 4)
							c[charselectnew].exp += (300 * thief.tumblers);
						goto out;
					}
				} else {
				dotrap:
					sound(thief.soundf[type]);
					textbox(-1, thief.textf[type], 0, 0, 0);
					if (thief.type[9]) {
					sprungtrap:
						textbox(3, 55, TRUE, 0, 0);
						thief.type[9] = thief.type[1] = 0;
						if (thief.lowdamage) {
							if (thief.type[8]) {
								sound(thief.prompt[1]);
								temp = randrange(thief.lowdamage, thief.highdamage);
								heal(charselectnew, -temp, TRUE);
								SetPort(win);
								gCurrent = win;
							} else {
								for (t = 0; t <= charnum; t++) {
									sound(thief.prompt[1]);
									temp = randrange(thief.lowdamage, thief.highdamage);
									heal(t, -temp, TRUE);
									SetPort(win);
									gCurrent = win;
								}
							}
						}
						if (thief.spell) {
							if (thief.type[8]) track[charselectnew] = 1;
							else for (t = 0; t <= charnum; t++) track[t] = 1;
							loadspell2(thief.spell);
							powerlevel = thief.prompt[2];
							resolvespell();
						}
						thief.type[6] = TRUE;
						if (c[charselectnew].stamina < 1) {
							itemHit = 4;
							goto tryover;
						}
						goto update;
					}
				}
				if (thief.codef[type]) {
					reply33 = thief.codef[type];
					goto out;
				} else goto update;
			}
		}

		if (itemHit == 5 || itemHit == 1) {
			GetDItem(win, 5, &itemType, &itemHandle, &buttonrect);
			sound(141);
			ploticon3(129, buttonrect);
			reply33 = 0;
		out:
			if (enc2.thiefsuccess) {
				if ((fp = fopen(":Data Files:CT", "r+b")) == NULL) scratch(52);
				fseek(fp, enc2.thiefsuccess * sizeof(ThiefRecord), SEEK_SET);
				fwrite(&thief, sizeof(ThiefRecord), 1, fp);
				fclose(fp);
			}
			DisposDialog(win);
			centerpict();
			return (reply33);
		}

		if (itemHit == 3 || itemHit == 4) {
			ploticon3(135, buttonrect);
			sound(141);
		tryover:
			charselectnew++;
			if (itemHit == 3) charselectnew -= 2;
			if (charselectnew > charnum) charselectnew = 0;
			if (charselectnew < 0) charselectnew = charnum;
			if (c[charselectnew].stamina < 1 || c[charselectnew].condition[25]) goto tryover;
			ploticon3(136, buttonrect);
			if (drawn) goto update_char;
			goto update;
		}

		if (itemHit == 2) {
			ploticon3(129, buttonrect);
			viewcharacter(charselectnew, 0);
			updatemain(FALSE, -1);
			DrawDialog(win);
			in_func();
			goto update;
		}
	}
}

/**************** encounter (CODE 16 + 0x0984, 642 B) ************************/
short encounter(short id, short mode)
{
	FILE *fp = NULL;
	DialogPtr win;
	long grow;

	freemem = MaxMem(&grow);
	needdungeonupdate = TRUE;
	SetCCursor(sword);
	if (mode) {
		sound(20005);
		if ((fp = fopen(":Data Files Data:CE", "rb")) == NULL) scratch(53);
		fseek(fp, id * (sizeof(EncRecord) + 320), SEEK_SET);
		fread(&enc, sizeof(EncRecord), 1, fp);
		for (t = 0; t < 4; t++) {
			GetIndString((unsigned char *)str_buf[t], 3, 1);
			fread(str_buf[t], 80, 1, fp);
		}
		fclose(fp);
	}

	for (t = 0; t < 4; t++)
		if (!enc.choiceresult[t]) GetIndString((unsigned char *)str_buf[t], 3, 1);

	ParamText((unsigned char *)str_buf[0], (unsigned char *)str_buf[1],
	          (unsigned char *)str_buf[2], (unsigned char *)str_buf[3]);
	textbox(-1, -(abs(enc.prompt)), 0, 0, 0);

	in_func();
	SetCCursor(sword);
	win = GetNewDialog(147, 0L, (WindowPtr)-1L);
	SetPort(win);
	TextFont(defaultfont);
	ForeColor(yellowColor);
	if (!enc.canbackout) SizeWindow(win, 259, 267, 0);
	else SizeWindow(win, 259, 320, 0);
	MoveWindow(win, GlobalLeft + 30, GlobalTop, FALSE);
	ShowWindow(win);
	BackPixPat(backpat);
	EraseRect(&thePort->portRect);

	FlushEvents(everyEvent, 0);
	delay(15);
over:
	SelectWindow(win);
	SetPort(win);
	FlushEvents(everyEvent, 0);
	ModalDialog(0L, &itemHit);

	if (itemHit == 9) reply33 = 0;
	else if (enc.choiceresult[itemHit - 1]) reply33 = itemHit;
	else {
		sound(6000);
		goto over;
	}

	DisposDialog(win);
	SetCCursor(sword);
	centerpict();
	EraseRect(&textrect);
	if (reply33) return (enc.choiceresult[reply33 - 1]);
	else return (0);
}
