/* Realmz 2.0.4 -- showresults.c */

/****************************** showpartyinfo (CODE 9 + 0x2832, 956B) ************************/
/* Popup menu (MENU 131) showing conditions (0), inventory (1), or special abilities (2) */
short showpartyinfo(start, end, mode)
char start;
char end;
char mode;
{
	short count = 0;
	Boolean changed = 0;
	Boolean single = 1;
	MenuHandle menu;
	short mark;
	char buf[50];

	sound(609);
	if (BitAnd(gTheEvent.modifiers, cmdKey)) {
		start = 0;
		end = charnum;
		single = 0;
	}
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	for (tt = start; tt <= end; tt++) {
		CtoPstr(c[tt].name);
		AppendMenu(menu, (StringPtr)c[tt].name);
		PtoCstr((StringPtr)c[tt].name);
		count++;
		SetItemIcon(menu, count, c[tt].portrait);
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
						loaditem(c[tt].items[t].id);
						tempselection = getitemstr(item.itemid) + c[tt].items[t].ident;
						if ((!item.pad1a[2]) || (c[tt].items[t].equip)) {
							GetIndString(tempstr, tempselection, item.type);
						} else {
							GetIndString(tempstr, tempselection, item.pad1a[2]);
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
						if (c[tt].special[t] > 0) strcpy(buf, "+ ");
						else strcpy(buf, "- ");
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
		}
		AppendMenu(menu, "\p(-");
		count++;
	}
	count = PopUpMenuSelect(menu, 50, 400, 0);
	GetItemMark(menu, count, &mark);
	DeleteMenu(131);
	ReleaseResource((Handle)menu);
	temp = c[start].armor[2];
	if ((mode == 1) && (count > 1) && (single)) {
		switch (mark) {
			case 19:
				if (removeitem(start, count - 2, 1, 0)) {
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
			case 0:
				if (wear(start, count - 2, 1)) {
					c[start].items[count - 2].equip = 1;
					updatecharshort(start, 3);
					changed = 1;
				}
				break;
		}
	} else {
		sound(607);
	}
	if (incombat && changed) {
		combatupdate2(start);
		updatecontrols(start);
	}
	return count - 2;
}

/* Realmz 2.0.4 -- showresults_seg09.c */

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
					loaditem(abs(monster204[mon].items[t]));
					GetIndString(tempstr, getitemstr(item.itemid), item.type);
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
		case 162:
			ForeColor(blackColor);
			sound(645);
			break;
		case 163:
			ForeColor(blackColor);
			sound(686);
			break;
		case 164:
			sound(681);
			break;
		case 165:
			sound(640);
			break;
		case 166:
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

/****************************** seg09_2396 (CODE 9 + 0x2F72, 106B) ***************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data BM */
void seg09_2396(short id)
{
	FILE *fp = NULL;
	long idx = id;

	fp = fopen(":Data Files:Data BM", "rb");
	if (!fp) scratch(196);
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
	maskbits.baseAddr = buf_ed1c;
	maskbits.rowBytes = 36;
	SetRect(&maskbits.bounds, 0, 0, 288, 288);
}

/* Realmz 2.0.4 -- showresults_seg10.c */
/****************************** showresults (CODE 10 + 0x0004, 2548B) **************************/
void showresults(short tar, short special, short from)
{
	short t = 0;
	short type = 0;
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
		EraseRect(&spellrect);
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
	if (incombat) MoveTo(420, 440);
	else MoveTo(30, 400);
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
						sound(item.sound + 600);
						type = 160;
					} else {
						type = 161;
						if (behind) sound(monster[from - 10].attacks[0][2] + 600);
						else {
							if (monster[from - 10].attacks[attackloop][0])
								sound(monster[from - 10].attacks[attackloop][2] + 600);
							else
								sound(monster[from - 10].attacks[0][2] + 600);
						}
					}
				} else {
					if (behind > 0) {
						if (behind == 2) DrawString("\p Pts Critical Hit");
						else DrawString("\p Pts From Behind");
						behind = 0;
					} else if (behind < 0) {
						switch (behind) {
							case -1: DrawString("\p Pts Backstabing"); break;
							case -2: DrawString("\p Pts Critical Hit"); break;
							default: behind = 0; goto dmg_text;
						}
					}
					sound(c[from].weaponsound + 600);
					if (c[from].armor[2]) type = 160;
					else type = 161;
					if (behind == 1) {
						DrawString("\p Pts From Behind");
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
		case -33:
			DrawString("\pFrightened!");
			sound(651);
			type = 166;
			break;
		case -32:
			DrawString("\pParalyzed!");
			sound(651);
			type = 166;
			break;
		case -31:
			DrawString("\pCursed");
			sound(651);
			type = 166;
			break;
		case -30:
			DrawString("\pStupid");
			sound(651);
			type = 166;
			break;
		case -29:
			DrawString("\pEntangled");
			sound(651);
			type = 166;
			break;
		case -28:
			DrawString("\pYou are poisoned");
			sound(651);
			type = 165;
			break;
		case -27:
			DrawString("\pConfused");
			sound(651);
			type = 166;
			break;
		case -26:
			DrawString("\pCharmed");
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
			DrawString("\pSave Vs Successful");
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
			DrawString("\p Lost Experience");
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
			sound(10122);
			if (tar < 9) updatecharshort(tar, 1);
			delay(0);
			break;
		case -15:
			DrawString("\pNeed Stronger Magic!");
			sound(698);
			delay(60);
			break;
		case -14:
			sound(132);
			DrawString("\p Destroyed");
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
			DrawString("\p Flees From Battle");
			break;
		case -7:
			DrawString("\p Surrenders");
			break;
		case -6:
			DrawString("\p Running Away");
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
				DrawString("\p From Behind");
				ForeColor(blackColor);
			}
			sound(650);
			break;
		default:
			if (!initems) {
				GetIndString(tempstr, 134, special);
				DrawString(tempstr);
				delay(0);
				if (!incombat) EraseRect(&textrect);
			}
			break;
	}

	if ((!inspell) && (incombat)) {
		if (type) {
			if (type > 161) showresult(tar, type, specdamage);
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
