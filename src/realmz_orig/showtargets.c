/* Realmz 5.1.5 -- showtargets.c */

/****************************** showtargets (CODE 10 + 0x72FA, 602B) **************************/
/* Draws red (hostile) / cyan (friendly) targeting lines from active combatant until keypress */
/* Changed in 5.1.5: skip targeting lines/wait when inspell != 0; wait for mouseDown/keyDown. */
void showtargets(void)
{
	short sx, sy, mx, my;
	char sz;

	for (t = 0; t < nummon; t++) {
		if (monster204[t].stamina > 0) drawbody(t + 10, 1, 0);
	}
	for (t = 0; t <= charnum; t++) {
		if (c[t].inbattle) drawbody(t, 1, 0);
	}
	if (!inspell) {
		sx = pos[charup][0] * 32 + 16;
		sy = pos[charup][1] * 32 + 16;
		SetPort(look);
		PenMode(0);
		for (t = 0; t < nummon; t++) {
			if (monster204[t].stamina > 0) {
				sz = monster204[t].size;
				mx = monpos[t][0] * 32;
				my = monpos[t][1] * 32;
				if (sz < 2) mx += 16;
				if (sz == 2 || sz == 0) my += 16;
				ForeColor(redColor);
				if (!monster204[t].traiter) RGBForeColor(&cyancolor);
				MoveTo(sx, sy);
				LineTo(mx, my);
			}
		}
		for (t = 0; t <= charnum; t++) {
			if (c[t].inbattle) {
				RGBForeColor(&cyancolor);
				if (c[t].traiter) ForeColor(redColor);
				MoveTo(sx, sy);
				LineTo(pos[t][0] * 32 + 16, pos[t][1] * 32 + 16);
			}
		}
		ForeColor(blackColor);
		PenMode(2);
		sound(137);
		FlushEvents(everyEvent, 0);
		do {
			WaitNextEvent(everyEvent, &gTheEvent, 0L, 0L);
			if (gTheEvent.what == mouseDown) return;
		} while (gTheEvent.what != keyDown);
	}
}

/* Realmz 3.3 -- showtargets_seg10.c */

/****************************** showtargets_10 (CODE 10 + 0x146C, 442B) ****************************/
void showtargets_10(where)
char where;
{
	if (spellinfo[23] > 1)
		return;
	if (!targetnum)
		return;
	SetPort(look);

	for (t = 0; t < targetnum; t++) {
		if (target[t][1] == 1) {
			icon.top = 32 * pos[target[t][0]][1];
			icon.left = 32 * pos[target[t][0]][0];
		} else if (target[t][1] == 2) {
			icon.top = 32 * monpos[target[t][0] - 10][1];
			icon.left = 32 * monpos[target[t][0] - 10][0];
			size = monster[target[t][0] - 10].size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		} else if (target[t][0] != -1) {
			icon.top = 32 * (target[t][1] - fieldy);
			icon.left = 32 * (target[t][0] - fieldx);
			size = monpick.size;
			if ((size == 1) || (size == 3))
				icon.top -= 16;
			if (size > 1)
				icon.left -= 16;
		}
		icon.bottom = icon.top + 32;
		icon.right = icon.left + 32;
		fastplot(5, icon, 36, where);
	}
}
