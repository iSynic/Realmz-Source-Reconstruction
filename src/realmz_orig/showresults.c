/* Realmz 5.1.5 -- showresults.c */

/****************************** showpartyinfo (CODE 9 + 0x5890, 1478B) ************************/
/* Popup menu (MENU 131): conditions (0), inventory (1), specials (2), item types (3), usable PCs (4) */
short showpartyinfo(unused_start, mode, who)
short unused_start;
short mode;
short who;
{
	short count = 0;
	short defitem = 0;
	MenuHandle menu;
	short mark;
	char buf[50];

	(void)unused_start;
	sound(609);
	BitAnd(gTheEvent.modifiers, cmdKey);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	for (tt = 0; tt <= charnum; tt++) {
		if (mode != 4 && mode != 3) {
			CtoPstr(c[tt].name);
			AppendMenu(menu, (StringPtr)c[tt].name);
			PtoCstr((StringPtr)c[tt].name);
			count++;
			SetItemIcon(menu, count, c[tt].portrait);
		}
		switch (mode) {
			case 0:
				for (t = 0; t < 40; t++) {
					if (c[tt].condition[t]) {
						count++;
						GetIndString(tempstr, 133, t + 1);
						AppendMenu(menu, tempstr);
						if (c[tt].condition[t] > 0) SetItemMark(menu, count, -41);
						else SetItemMark(menu, count, 19);
					}
				}
				break;
			case 1:
				for (t = 0; t < 30; t++) {
					if (c[tt].items[t].id) {
						count++;
						loaditem_515(c[tt].items[t].id);
						getselection(item.itemid);
						if ((!item.pad1a[3]) || (c[tt].items[t].equip)) {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.itemid - tempselection + 1);
						} else {
							GetIndString(tempstr, tempselection + c[tt].items[t].ident, item.pad1a[3] + 1);
						}
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
					}
				}
				break;
			case 2:
				for (t = 0; t < 12; t++) {
					if (c[tt].special[t]) {
						strcpy(buf, "");
						count++;
						if (c[tt].special[t] > 0) strcpy(buf, " +");
						else strcpy(buf, " ");
						NumToString(c[tt].special[t], tempstr);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						GetIndString(tempstr, 132, t + 1);
						PtoCstr(tempstr);
						strcat(buf, (char *)tempstr);
						CtoPstr(buf);
						AppendMenu(menu, (StringPtr)buf);
					}
				}
				break;
			case 3:
				load_race_caste_515(c[who].race, c[who].caste);
				AppendMenu(menu, "\pThis character can use items of type:");
				SetItemIcon(menu, 1, c[who].portrait);
				defitem = 1;
				for (t = 0; t < 58; t++) {
					GetIndString(tempstr, 6, t + 1);
					if (StringWidth(tempstr)) {
						if (BitTst(&caste_rec_515[0x1B4], (long)t) && BitTst(&race_rec_515[0x150], (long)t)) {
							AppendMenu(menu, tempstr);
						}
						if (BitTst(&((char *)&item)[0x24], (long)t)) {
							defitem = t + 2;
							SetItemIcon(menu, defitem, 379);
						}
					}
				}
				break;
			case 4:
				defitem = 1;
				gTheEvent.where.v = GlobalTop - 5;
				gTheEvent.where.h = GlobalLeft + 335;
				AppendMenu(menu, "\pCharacters Who Can Use This Item.");
				SetItemIcon(menu, 1, 379);
				for (tt = 0; tt <= charnum; tt++) {
					CtoPstr(c[tt].name);
					AppendMenu(menu, (StringPtr)c[tt].name);
					SetItemIcon(menu, tt + 2, c[tt].portrait);
					PtoCstr((StringPtr)c[tt].name);
					if (!canuseitem(item.itemid, c[tt].race, c[tt].caste)) {
						DisableItem(menu, tt + 2);
					}
				}
				SetItemMark(menu, who + 2, 19);
				break;
		}
	}
	if (mode == 3 || mode == 4) {
		count = PopUpMenuSelect(menu, gTheEvent.where.v, gTheEvent.where.h - 50, defitem);
	} else {
		count = PopUpMenuSelect(menu, 50, 400, defitem);
	}
	GetItemMark(menu, count, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)menu);
	temp = c[0].armor[2];
	sound(607);
	return count - 2;
}

/* Realmz 3.3 -- showresults_seg09.c */

/****************************** showmoninfo (CODE 9 + 0x2BEE, 466B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	for (t = 0; t <= numhandles_a49b; t++) dispose_handle_idx(t);
	templong = MaxMem(&templong);
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	strcpy(demodata, monster204[mon].name);
	CtoPstr(demodata);
	AppendMenu(menu, (StringPtr)demodata);
	count++;
	SetItemIcon(menu, count, monster204[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster204[mon].condition[t]) {
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster204[mon].items[t]) {
					count++;
					loaditem(monster204[mon].items[t]);
					GetIndString(tempstr, getselection(item.itemid), item.itemid - tempselection + 1);
					AppendMenu(menu, tempstr);
					if (monster204[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x2DC0, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster204[target - 10].size;
		resultrect.top = monpos[target - 10][1] * 32;
		resultrect.left = monpos[target - 10][0] * 32;
	} else {
		resultrect.top = pos[target][1] * 32;
		resultrect.left = pos[target][0] * 32;
	}
	if ((sz == 1) || (sz == 3)) resultrect.top -= 16;
	if (sz > 1) resultrect.left -= 16;
	resultrect.bottom = resultrect.top + 32;
	resultrect.right = resultrect.left + 32;
	SetPort(look);
	ploticon3(iconid, resultrect);
	ForeColor(whiteColor);
	switch (iconid) {
		case 159:
			ForeColor(redColor);
			break;
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			ForeColor(blackColor);
			sound(681);
			break;
		case 165:
			ForeColor(whiteColor);
			sound(640);
			break;
		case 166:
			ForeColor(whiteColor);
			sound(630);
			break;
		case 167:
			ForeColor(blackColor);
			sound(644);
			break;
	}
	MoveTo(resultrect.left + (resultrect.right - resultrect.left) / 2 - 8,
	       resultrect.top + (resultrect.bottom - resultrect.top) / 2 + 3);
	TextSize(12);
	TextFace(bold);
	if (val > 9) TextSize(10);
	string(val);
}

/****************************** seg09_2396 (loaddark, PICT 350..356) *************************/
/* Loads dark torchlight mask PICT 350..356 into 1-bit offscreen GWorld gw1. */
void seg09_2396(short id)
{
	Rect tempRect;
	PicHandle picturehandle;

	if (id < 0) id = 0;
	if (id > 6) id = 6;
	picturehandle = GetPicture(350 + id);
	SetRect(&tempRect, 0, 0, 320 + gHOffset, 320 + gVOffset);
	GetGWorld(&savedPort33, &savedDevice33);
	if (gw1) {
		SetGWorld(gw1, 0L);
		if (picturehandle) DrawPicture(picturehandle, &tempRect);
	}
	SetGWorld(savedPort33, savedDevice33);
}

/* Realmz 5.1.5 -- showresults_seg10.c */
/****************************** showresults (CODE 10 + 0x069C, 3496B) **************************/
/* Changed in 5.1.5: PlotCIcon for out-of-combat icon; updatechar(tar, 3) on status changes. */
void showresults(short tar, short special, short from)
{
	short t = 0;
	short type = 0;
	short snd;
	Rect monrect;

	iconhand = 0L;
	canundo = rotate = 0;
	SetPort(mainwin);
	if (incombat) {
		if (damage) HideCursor();
		pict(156, infosmall);
		monrect = spellrect;
		if ((spellinfo[23] != 9) && (spellinfo[23] != 10) && (spellinfo[23] != 6))
			centeronwho(tar);
		if (tar > 9) {
			temp = monster[tar - 10].f62;
			if (monster[tar - 10].lr == 1) temp += 308;
			iconhand = GetCIcon(temp);
			size = monster[tar - 10].size;
		} else {
			size = 0;
			iconhand = GetCIcon(c[tar].iconid);
		}
		if ((size == 2) || (size == 0)) {
			monrect.top += 16;
			monrect.bottom -= 16;
		}
		if ((size == 1) || (size == 0)) {
			monrect.left += 16;
			monrect.right -= 16;
		}
		/* Changed in 3.3: pict(207, spellrect) instead of EraseRect */
		pict(207, spellrect);
		if (iconhand) {
			PlotCIcon(&monrect, iconhand);
			DisposCIcon(iconhand);
		}
	} else {
		TextFace(bold);
		RGBBackColor(&greycolor);
		EraseRect(&textrect);
	}
	TextMode(1);
	TextSize(21);
	TextFont(font);
	if (incombat) MoveTo(420 + gHOffset, 440 + gVOffset);
	else {
		/* Changed in 5.1.5: MoveTo(30, 425); GetCIcon/PlotCIcon for out-of-combat target */
		MoveTo(30, 425 + gVOffset);
		icon.top = 340 + gVOffset;
		icon.left = 24;
		icon.bottom = icon.top + 64;
		icon.right = 88;
		EraseRect(&icon);
		if (tar < 6) {
			icon.top = 356 + gVOffset;
			icon.left = 40;
			icon.bottom = icon.top + 32;
			icon.right = 72;
			iconhand = GetCIcon(c[tar].iconid);
		} else {
			iconhand = GetCIcon(monster[tar - 10].f62);
			size = monster[tar - 10].size;
			if ((size == 2) || (size == 0)) {
				icon.top = 356 + gVOffset;
				icon.bottom = icon.top + 32;
			}
			if ((size == 1) || (size == 0)) {
				icon.left = 40;
				icon.right = 72;
			}
			ForeColor(yellowColor);
			MoveTo(30, 425 + gVOffset);
		}
		if (iconhand) {
			PlotCIcon(&icon, iconhand);
			DisposCIcon(iconhand);
		}
	}
	ForeColor(yellowColor);

	switch (special) {
		case 0:
			string(abs(damage));
			ForeColor(redColor);
			if (poisoned) {
				sound(684);
				DrawString("\p Pts From Poison");
				specdamage = damage;
				type = 165;
				goto bypass;
			}
			if (regenerate) {
				sound(626);
				regenerate = FALSE;
				DrawString("\p Pts Regeneration");
				goto bypass;
			}
			if ((!inspell) && (incombat)) {
				SetPort(mainwin);
				if (from > 9) {
					if (monster[from - 10].weapon) {
						/* Changed in 3.3: weapon sound selection */
						if (item.pad08 == -2)
							sound(randrange(635, 637));
						else {
							if (Rand(100) < 50)
								sound(632);
							else
								sound(639);
						}
						type = 160;
					} else {
						type = 161;
						snd = monster[from - 10].attacks[0][2] + 600;
						if (!behind) {
							if (monster[from - 10].attacks[attackloop][0])
								snd = monster[from - 10].attacks[attackloop][2] + 600;
							else
								snd = monster[from - 10].attacks[0][2] + 600;
						}
						if (snd == 631)
							snd = 632;
						sound(snd);
					}
				} else {
					if (behind > 0) {
						if (behind == 2) DrawString("\p Pts Major Wound");
						else DrawString("\p Pts from Behind");
						behind = 0;
					} else if (behind < 0) {
						switch (behind) {
							case -1: DrawString("\p Pts Sneak Attack"); break;
							case -2: DrawString("\p Pts Major Wound"); break;
							default: behind = 0; goto dmg_text;
						}
					}
					sound(c[from].weaponsound + 600);
					if (c[from].armor[2]) type = 160;
					else type = 161;
					if (behind == 1) {
						DrawString("\p Pts from Behind");
						goto bypass;
					}
				}
			}
		dmg_text:
			if (damage > -1) DrawString("\p Points Damage");
			else if (damage < 0) {
				DrawString("\p Points Healing");
				if ((tar > 9) && (monster[tar - 10].stamina > monster[tar - 10].staminamax)) {
					monster[tar - 10].stamina = monster[tar - 10].staminamax;
				}
			}
		bypass:
			if (damage) {
				if (tar < 9) {
					c[tar].pad1a = TRUE;
					updatecharshort(tar, 0);
					if (tar == q[lightthresh]) updatecontrols();
				} else {
					monster[tar - 10].pad4_c = TRUE;
				}
			}
			break;
		/* Added in 3.3: special item/disease/weapon/status cases */
		case -40:
			GetIndString(tempstr, 134, item.sp3 - 19);
			DrawString(tempstr);
			sound(item.sound + 600);
			type = 159;
			break;
		case -34:
			DrawString("\pDiseased");
			if (tar < 9) updatechar(tar, 3);
			sound(684);
			type = 165;
			break;
		case -33:
			DrawString("\pFrightened!");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -32:
			DrawString("\pParalyzed!");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -31:
			DrawString("\pCursed");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -30:
			DrawString("\pStupid");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -29:
			DrawString("\pEntangled");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -28:
			DrawString("\pYou are poisoned");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 165;
			break;
		case -27:
			DrawString("\pConfused");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -26:
			DrawString("\pCharmed");
			if (tar < 9) updatechar(tar, 3);
			sound(651);
			type = 166;
			break;
		case -25:
			DrawString("\pResists Spell");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			delay(0);
			delay(20);
			if (!incombat) EraseRect(&textrect);
			break;
		case -24:
			DrawString("\pDRVs Successful");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			delay(0);
			delay(20);
			if (!incombat) EraseRect(&textrect);
			break;
		case -23:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Mental Damage");
			type = 166;
			break;
		case -22:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Chemical Burn");
			type = 165;
			break;
		case -21:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Shock Damage");
			type = 164;
			break;
		case -20:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Cold Damage");
			type = 163;
			break;
		case -19:
			string(specdamage);
			ForeColor(redColor);
			DrawString("\p Pts Fire Damage");
			type = 162;
			break;
		case -18:
			DrawString("\p Lost Victory Points");
			sound(693);
			delay(40);
			break;
		case -17:
			DrawString("\p Lost Spell Points");
			sound(693);
			delay(40);
			break;
		case 29:
			string(damage);
			ForeColor(redColor);
			DrawString("\p Pts from Disease");
			sound(684);
			if (tar < 9) updatechar(tar, 3);
			delay(0);
			break;
		/* Added in 4.1.2: creature disarms weapon */
		case -52:
			DrawString("\pCreature Disarms");
			sound(655);
			delay(60);
			break;
		/* Added in 3.3: weapon requirement and combat status messages */
		case -51:
			DrawString("\pNeed Sharp Weapon");
			sound(639);
			delay(60);
			break;
		case -50:
			DrawString("\pNeed Blunt Weapon");
			sound(621);
			delay(60);
			break;
		case -45:
			DrawString("\pNeed Special Weapon");
			sound(698);
			delay(60);
			break;
		case -46:
			if (!fumble_disabled) DrawString("\pFumbled Weapon");
			else DrawString("\pFumble Disabled");
			delay(60);
			break;
		case -47:
			DrawString("\pGoes Blind");
			if (tar < 9) updatechar(tar, 3);
			sound(631);
			break;
		case -48:
			sound(605);
			DrawString("\pGrows Older");
			delay(60);
			break;
		case -49:
			sound(686);
			DrawString("\pTurned to Stone");
			if (tar < 9) updatechar(tar, 3);
			delay(60);
			break;
		case -15:
			DrawString("\pNeed Stronger Magic!");
			sound(698);
			delay(60);
			break;
		case -14:
			DrawString("\p Destroyed");
			sound(132);
			if (tar < 9) updatecharshort(tar, 1);
			break;
		case -13:
			DrawString("\p Turned");
			spellinfo[20] = 8;
			break;
		case -12:
			DrawString("\p Summoned");
			break;
		case -11:
			ForeColor(yellowColor);
			if (!initems) DrawString("\p Unconscious");
			sound(132);
			if (tar < 9) {
				c[tar].traiter = 0;
				updatecharshort(tar, 1);
			}
			break;
		case -10:
			DrawString("\p Dodged Missile");
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -9:
			DrawString("\p Spell Failed");
			break;
		case -8:
			DrawString("\p Flees from Battle");
			break;
		case -7:
			DrawString("\p Surrenders");
			break;
		case -6:
			DrawString("\p Running Away");
			if (tar < 9) updatechar(tar, 3);
			break;
		case -5:
			DrawString("\p Guarding");
			break;
		case -4:
			DrawString("\p Immune");
			sound(133);
			bodyground(t, 0);
			drawbody(t, 0, 0);
			break;
		case -3:
			DrawString("\p Resisted Magic");
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -2:
			DrawString("\p Death");
			sound(132);
			if (tar < 9) updatecharshort(tar, 1);
			break;
		case -1:
			DrawString("\p Miss");
			if (behind) {
				ForeColor(redColor);
				DrawString("\p from Behind");
				ForeColor(blackColor);
			}
			sound(650);
			break;
		default:
			if (!initems) {
				GetIndString(tempstr, 134, special);
				DrawString(tempstr);
				delay(2);
			}
			break;
	}

	if ((!inspell) && (incombat)) {
		if (type) {
			if (type == 159) showresult(tar, 159, item.sp4);
			else if (type > 161) showresult(tar, type, specdamage);
			else showresult(tar, type, damage);
			delay(0);
			delay(30 - oldspeed * 2);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
		} else {
			delay(0);
		}
	}
	poisoned = behind = type = 0;
	ShowCursor();
}
