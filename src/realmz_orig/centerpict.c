/* Realmz 2.0.4 -- centerpict.c */

/**************************** animatespell (CODE 3 + 0x14E4, 2468B) ***************************/
/* Animates spell projectile travel across the combat field and resolves hits */
void animatespell(tnum, who)
char tnum;
unsigned char who;
{
	char newhit;
	short t, targetx, targety;
	short times = 128;
	Rect orig, dest, oldorig, store, test, copyrect;
	float deltx, delty, stepx, stepy, partx, party;
	Boolean first, bad;

	store.left = 576;
	store.top = 32;
	store.right = 608;
	store.bottom = 64;

	SetCCursor(sword);
	SetRect(&copyrect, 33, 33, 287, 287);
	blankround = 0;

	center_who(who);

	SetPort(mainwin);
	ForeColor(blackColor);

	if (spellinfo[27] != 9) ploticon3(11992 + spellinfo[19] * 8, spellrect);
	times = 128 + delayspeed;

	if ((showcast) && (spellinfo[23] != 6) && (spellinfo[27] != 9) && (tnum > 1))
		times = 30 + delayspeed;

	curControlValue = spellinfo[10] * powerlevel;
	if (spellinfo[23] == 9) curControlValue = 0;
	if (powerlevel < 1) powerlevel = 1;
	if (spellinfo[23] == 0) curControlValue /= powerlevel;

	for (loop_g = 0; loop_g < tnum; loop_g++) {
		first = bad = 0;
		SetPort(look);
		ForeColor(blackColor);
		BackColor(whiteColor);

recalc:
		if (who < 9) {
			orig.top = pos[charup][1] * 32;
			orig.left = pos[charup][0] * 32;
		} else {
			orig.top = monpos[monsterup][1] * 32;
			orig.left = monpos[monsterup][0] * 32;
			if ((monster[monsterup].size == 1) || (monster[monsterup].size == 3))
				orig.top -= 16;
			if (monster[monsterup].size > 1)
				orig.left -= 16;
		}
		orig.bottom = orig.top + 32;
		orig.right = orig.left + 32;

		if (first) {
			orig.top += stepy * t;
			orig.left += stepx * t;
			partx = orig.left;
			party = orig.top;
			orig.bottom = orig.top + 32;
			orig.right = orig.left + 32;
			goto returncalc;
		}

		if ((spellinfo[23] > 1) || ((spellinfo[24]) && (spellinfo[23] < 2))) {
			dest.top = target_g[loop_g][1] * 32 - 32 * fieldy;
			dest.left = target_g[loop_g][0] * 32 - 32 * fieldx;
			goto bypass;
		} else {
			if (target_g[loop_g][1] == 2) {
				temp = target_g[loop_g][0] - 10;
				dest.top = monpos[temp][1] * 32;
				dest.left = monpos[temp][0] * 32;
				temp = monster[temp].size;
				if ((temp == 1) || (temp == 3)) dest.top -= 16;
				if (temp > 1) dest.left -= 16;
			} else {
				dest.top = pos[target_g[loop_g][0]][1] * 32;
				dest.left = pos[target_g[loop_g][0]][0] * 32;
			}
		}

bypass:
		targetx = dest.left / 32;
		targety = dest.top / 32;

		dest.bottom = dest.top + 32;
		dest.right = dest.left + 32;

		sound(600 + spellinfo[21]);

		deltx = dest.left - orig.left;
		delty = dest.top - orig.top;

		stepx = deltx / times;
		stepy = delty / times;

		partx = orig.left;
		party = orig.top;

		if (SectRect(&orig, &copyrect, &test))
			CopyBits(&thePort->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);

		oldorig = orig;

		for (t = 0; t < times; t++) {
			newhit = abs(field[fieldx + (orig.left + 16) / 32][fieldy + (orig.top + 16) / 32]);

			if ((spellinfo[23] == 6) && (spellinfo[0] + spellinfo[1] > 0)) {
				if (check_43a(newhit, f70e_a, f70f_b)) {
					sound(-10082);
					if (target_g[loop_g][1] < 3) {
						bodyground(target_g[loop_g][0]);
						drawbody(target_g[loop_g][0], 0, 0);
					}
					target_g[loop_g][0] = target_g[loop_g][1] = -1;
					t = 1000;
					bad = 1;
				}
			}

			if (spellinfo[23] == 6) {
				if ((newhit <= 60) && (newhit != q[lightthresh])) {
					if (!track[newhit]) {
						track[newhit] = 1;
						if (SectRect(&oldorig, &copyrect, &test))
							CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);
						resolvespell();
						if (SectRect(&orig, &copyrect, &test))
							CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
						track[newhit] = -1;
					}
				}
			}

			party += stepy;
			partx += stepx;

			orig.top = party;
			orig.left = partx;
			orig.right = orig.left + 32;
			orig.bottom = orig.top + 32;

			if (SectRect(&oldorig, &copyrect, &test))
				CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

			if (!SectRect(&orig, &copyrect, &test)) {
				if (!first) {
					centerfield(targetx, targety);
					SetPort(look);
					showtargets(0);
					first = 1;
					oldorig = orig;
					goto recalc;
				}
				goto pushon;
			}

returncalc:
			if (SectRect(&orig, &copyrect, &test)) {
				CopyBits(&look->portBits, (BitMap *)*gthePixels, &orig, &store, 0, 0L);
				fastplot(spellinfo[19], orig, 36, 0);
			}
pushon:
			oldorig = orig;
		}

		if (SectRect(&oldorig, &copyrect, &test))
			CopyBits((BitMap *)*gthePixels, &look->portBits, &store, &oldorig, 0, 0L);

		if ((spellinfo[23] != 6) && (!bad)) spelltargets(loop_g, -1);

		target_g[loop_g][0] = target_g[loop_g][1] = -1;
		for (t = 0; t < 60; t++) track[t] = 0;
	}
	SetPort(look);
}

/* Realmz 2.0.4 -- centerpict_seg03.c */
/****************************** centerpict (CODE 3 + 0x211A, 1718B) **************************/
/* Center and redraw the overland 10x10 tile viewport (or dungeon walls if indung). */
void centerpict(void)
{
	Boolean isnote = 0;
	Boolean issecret = 0;
	long tempy;
	register short tt, t;
	short tempicon, ten, single;
	Rect source, bitrect, copyrect;

	lookrect.left = 0;
	if (indung) {
		if (editon == 1) {
			templong = themap.startx;
			tempy = themap.starty;
			updatewalls(templong, tempy);
			editon = 0;
		} else if (dung_flag_95d4 == 1 && dung_flag_98c8) {
			UpdateWindow(0);
		} else {
			updatewalls(floorx - 10, floory - 10);
		}
		SetPort(mainwin);
		return;
	}

	if (FrontWindow() != look && FrontWindow() != otherwin_a43c) {
		SelectWindow(look);
	}

	/********** recenter party viewport on (5,5) and clamp to [0..80] **********/
	partyx += lookx - 5;
	partyy += looky - 5;
	lookx = 5;
	looky = 5;

	if (partyx < 0) {
		lookx += partyx;
		partyx = 0;
	} else if (partyx > 80) {
		lookx += partyx - 80;
		partyx = 80;
	}
	if (partyy < 0) {
		looky += partyy;
		partyy = 0;
	} else if (partyy > 80) {
		looky += partyy - 80;
		partyy = 80;
	}
	if (looky > 9) looky = 9;
	else if (looky < 0) looky = 0;
	if (lookx > 9) lookx = 9;
	else if (lookx < 0) lookx = 0;

	xy(0);
	SetPort(look);
	ForeColor(blackColor);
	BackColor(whiteColor);

	/********** render 10x10 overland tile grid into offscreen gbuff1 **********/
	icon.top = -32;
	icon.bottom = 0;
	for (tt = 0; tt < 10; tt++) {
		icon.top += 32;
		icon.bottom += 32;
		icon.left = -32;
		icon.right = 0;
		for (t = 0; t < 10; t++) {
			icon.left += 32;
			icon.right += 32;
			tempicon = field[partyx + t][partyy + tt];
			if (tempicon < 0) {
				if (tempicon < -1999) tempicon += 2000;
				else if (tempicon < -999) tempicon += 1000;
				fastplot(155, icon, 0, 1);
				iconhand = 0L;
				iconhand = GetCIcon(tempicon);
				SetPort(mainwin);
				if (iconhand) PlotCIcon(&icon, iconhand);
				SetPort(look);
				if (iconhand) {
					CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
					DisposCIcon(iconhand);
				}
			} else {
				if (BitTst(&tempicon, 1L)) {
					BitClr(&tempicon, 1L);
					isnote = 1;
				}
				if (tempicon > 999) {
					tempicon -= 1000;
					if (tempicon > 999) {
						tempicon -= 1000;
						issecret = 1;
						if (tempicon > 999) {
							tempicon -= 1000;
							issecret = 0;
						}
					}
				}
				ten = (tempicon - 1) / 20;
				single = tempicon - (ten * 20) - 1;
				source.top = ten * 32;
				source.left = single * 32;
				source.right = source.left + 32;
				source.bottom = source.top + 32;
				CopyBits((BitMap *)*gthePixels, *gbuff1, &source, &icon, 0, 0L);
				if (issecret) {
					fastplot(37, icon, 36, 1);
					issecret = 0;
				}
				if (isnote) {
					fastplot(168, icon, 36, 1);
					isnote = 0;
				}
			}
		}
	}

	/********** compute darkness lantern mask rect if area is dark **********/
	icon.top = looky * 32;
	icon.left = lookx * 32;
	icon.right = icon.left + 32;
	icon.bottom = icon.top + 32;
	if (randlevel.tail_odd) {
		copyrect.top = looky * 32 - 128;
		copyrect.bottom = copyrect.top + 288;
		copyrect.left = lookx * 32 - 128;
		copyrect.right = copyrect.left + 288;
		SectRect(&lookrect, &copyrect, &copyrect);
		SetRect(&bitrect, 0, 0, 288, 288);
		temp = copyrect.bottom - copyrect.top;
		if (temp < 288) {
			if (looky > 5) bitrect.bottom = temp;
			else bitrect.top = 288 - temp;
		}
		temp = copyrect.right - copyrect.left;
		if (temp < 288) {
			if (lookx > 5) bitrect.right = temp;
			else bitrect.left = 288 - temp;
		}
	}

	/********** draw party/camp/boat icon on top of tile buffer **********/
	iconhand = 0L;
	if (charnum > 5) charnum = 5;
	if (charnum < 0) charnum = 0;
	if (party_icon_9927) iconhand = GetCIcon(145);
	else if (incamp) iconhand = GetCIcon(178);
	else if (inboat) iconhand = GetCIcon(175);
	else iconhand = GetCIcon(13000 + charnum - killparty);

	icon.top = looky * 32;
	icon.left = lookx * 32;
	icon.bottom = icon.top + 32;
	icon.right = icon.left + 32;
	SetPort(mainwin);
	if (iconhand) PlotCIcon(&icon, iconhand);
	SetPort(look);
	if (iconhand) {
		CopyBits((BitMap *)*iconhand, *gbuff1, &(**iconhand).iconPMap.bounds, &icon, 36, 0L);
		DisposCIcon(iconhand);
	}

	/********** blit offscreen buffer to look window (with dark mask if needed) **********/
	if (!randlevel.tail_odd) {
		CopyBits(*gbuff1, &look->portBits, &lookrect, &lookrect, 0, 0L);
	} else {
		source.bottom = 320;
		source.top = 288;
		source.left = 192;
		source.right = source.left + 32;
		CopyBits((BitMap *)*gthePixels, *gbuff2, &source, &lookrect, 0, 0L);
		CopyMask(*gbuff1, &maskbits, *gbuff2, &copyrect, &bitrect, &copyrect);
		CopyBits(*gbuff2, &look->portBits, &lookrect, &lookrect, 0, 0L);
	}
	SetPort(mainwin);
}

/****************************** nexttarget (CODE 3 + 0x27D0, 286B) ***************************/
/* Cycle through the combat turn queue (q[1..56]) in direction `dir` and center on target. */
void nexttarget(dir)
char dir;
{
	char who, target;

	/********** find next active combatant in queue ***************/
	do {
		tarindex += dir;
		if (tarindex > 56) tarindex = 1;
		if (tarindex < 1) tarindex = 56;
		who = q[tarindex];
	} while (who == -1);
	target = who;
	/********** center combat viewport on party member or monster **********/
	if (target < 9) {
		centerfield(pos[target][0] - (spellx - 5) * inspell_s, pos[target][1] - (spelly - 5) * inspell_s);
	} else {
		centerfield(monpos[target - 10][0] - (spellx - 5) * inspell_s, monpos[target - 10][1] - (spelly - 5) * inspell_s);
	}
	if (dir) sound(147);
	drawbody(target, 1, 0);
	flashflag = 1;
	combatupdate2(target);
	flashflag = 0;
}
