/* Realmz 1.2.2 -- showresults.c */

/****************************** showresults (CODE 9 + 0x2BCA, 1938B) *************************/
/* Displays combat/spell outcome banner, target sprite, sound effect, and damage overlay */
void showresults(tar, special, from)
short tar;
char special, from;
{
	short type = 0;
	Rect monrect;

	iconhand = 0L;
	SetPort(mainwin);
	if (incombat) {
		if (damage) ObscureCursor();
		pict(156, infosmall);
		monrect = spellrect;
		if ((targettype != 9) && (targettype != 10) && (targettype != 6)) centeronwho(tar);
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
	}
	TextMode(1);
	TextSize(21);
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
						if (behind) sound(monster[from - 10].attacks[0][0] + 600);
						else sound(monster[from - 10].attacks[attackloop][0] + 600);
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
			if ((tar < 9) && (damage)) {
				updatecharshort(tar, 0);
				if (tar == q[lightthresh]) updatecontrols();
			}
			break;
		case -25:
			DrawString("\p Resisted Casters Spell");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
			break;
		case -24:
			DrawString("\p Save Vs Successfull");
			sound(133);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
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
			break;
		case -17:
			DrawString("\p Lost Spell Points");
			sound(693);
			delay(10);
			break;
		case 29:
			string(damage);
			ForeColor(redColor);
			DrawString("\p Pts from Disease");
			sound(10122);
			if (tar < 9) updatecharshort(tar, 1);
			delay(10);
			break;
		case -15:
			DrawString("\p No Effect");
			sound(698);
			delay(10);
			break;
		case -14:
			sound(132);
			DrawString("\p Destroyed");
			break;
		case -13:
			DrawString("\p Turned");
			spelllook2 = 8;
			break;
		case -12:
			DrawString("\p Summoned");
			break;
		case -11:
			ForeColor(yellowColor);
			DrawString("\p Unconscious");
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
			GetIndString(tempstr, 134, (char)special);
			DrawString(tempstr);
			break;
	}

	if ((!inspell) && (incombat)) {
		if (type) {
			if (type > 161) showresult(tar, type, specdamage);
			else showresult(tar, type, damage);
			delay(0);
			bodyground(tar, 0);
			drawbody(tar, 0, 0);
		} else {
			delay(0);
		}
	}
	ShowCursor();
}

/* Realmz 1.2.2 -- showresults_seg09.c */

/****************************** showpartyinfo (CODE 9 + 0x1D9C, 680B) ************************/
/* Popup menu (MENU 131) showing conditions (mode 0) or quick-equip inventory (mode 1) */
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
						GetIndString(tempstr, tempselection, item.type);
						AppendMenu(menu, tempstr);
						if (c[tt].items[t].equip) SetItemMark(menu, count, 19);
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
	if (mode && count > 1 && single) {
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
		updatecontrols();
	}
	return count - 2;
}

/****************************** showmoninfo (CODE 9 + 0x2044, 416B) **************************/
/* Popup menu (MENU 131) inspecting a monster's active conditions (0) or carried items (1) */
void showmoninfo(mon, mode)
char mon;
char mode;
{
	short count = 0;
	MenuHandle menu;

	mon -= 10;
	sound(609);
	menu = GetMenu(131);
	InsertMenu(menu, -1);
	GetIndString(tempstr, 5000, monster[mon].pict + 1);
	AppendMenu(menu, tempstr);
	count++;
	SetItemIcon(menu, count, monster[mon].f62);
	switch (mode) {
		case 0:
			for (t = 0; t < 40; t++) {
				if (monster[mon].condition[t]) {
					count++;
					GetIndString(tempstr, 133, t + 1);
					AppendMenu(menu, tempstr);
				}
			}
			break;
		case 1:
			for (t = 0; t < 6; t++) {
				if (monster[mon].items[t]) {
					count++;
					loaditem(abs(monster[mon].items[t]));
					GetIndString(tempstr, getitemstr(item.itemid), item.type);
					AppendMenu(menu, tempstr);
					if (monster[mon].items[t] < 0) CheckItem(menu, count, 1);
				}
			}
			break;
	}
	itemHit = PopUpMenuSelect(menu, 40, 400, 0);
	DeleteMenu(131);
	sound(607);
	ReleaseResource((Handle)menu);
}

/****************************** showresult (CODE 9 + 0x21E4, 434B) ***************************/
/* Overlays a combat hit/damage/heal icon and value on the target's tile in the look window */
void showresult(register short target, short iconid, short val)
{
	char sz = 0;

	if (target > 9) {
		sz = monster[target - 10].size;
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

/****************************** seg09_2396 (CODE 9 + 0x2396, 98B) ****************************/
/* Loads a 0x2880-byte tile/graphic table block from :Data Files:Data X */
void seg09_2396(short id)
{
	long idx = id;
	FILE *fp;

	fp = fopen(":Data Files:Data X", "rb");
	if (!fp) scratch();
	fseek(fp, idx * 0x2880L, 0);
	fread(buf_ed1c, 0x2880, 1, fp);
	fclose(fp);
	maskbits.baseAddr = buf_ed1c;
	maskbits.rowBytes = 36;
	SetRect(&maskbits.bounds, 0, 0, 288, 288);
}
