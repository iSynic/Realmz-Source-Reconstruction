/* Realmz 6.1.2 -- files.c */

/****************************** fixup_char_read_612 / fixup_char_write_612 ***************/
/* Original 6.1.2 CW68k packs spellbook[7][12] at +0x20B and name[30] at +0x25F (with 1 pad */
/* byte at +0x27D), whereas THINK C 5.0.1 pads +0x20B so spellbook starts at +0x20C and     */
/* name at +0x260. Shift 0x72 bytes on read/write under THINK C; CW68k stays native.        */
void fixup_char_read_612(CharRecord *ch)
{
#ifndef __MWERKS__
	unsigned char *p = (unsigned char *)ch;
	short i;
	for (i = 0x71; i >= 0; i--) p[0x20C + i] = p[0x20B + i];
	p[0x20B] = 0;
#else
	(void)ch;
#endif
}

void fixup_char_write_612(CharRecord *ch)
{
#ifndef __MWERKS__
	unsigned char *p = (unsigned char *)ch;
	short i;
	for (i = 0; i < 0x72; i++) p[0x20B + i] = p[0x20C + i];
	p[0x27D] = 0;
#else
	(void)ch;
#endif
}

/****************************** savechar (0xA0021F4A, 396B) ****************************/
/* Strips scenario-only/cursed items and writes :Character Files:<name>. */
void savechar(who)
char who;
{
	FILE *fp = NULL;
	short t;
	CharRecord tempchar, tempsave;

	NEW_515_seg02_373A(who);
	if (who < 0) {
		tempchar = characterl;
	} else {
		tempsave = c[who];
		for (t = c[who].numitems - 1; t >= 0; t--) {
			loaditem_515(c[who].items[t].id);
			if (item.type == 25 || item.type == 23 || item.type < 0) {
				item.type = abs(item.type);
				dropitem(who, c[who].items[t].id, t, 0);
			}
		}
		tempchar = c[who];
		c[who] = tempsave;
	}

	deletechar(tempchar.name, 1);
	addcharlist(tempchar.name, tempchar.race);

	if (checkreg_515() || tempchar.level < 4) {
		strcpy(filename, ":Character Files:");
		strcat(filename, tempchar.name);
		if ((fp = fopen(filename, "w+b")) == NULL) scratch(2);
		fixup_char_write_612(&tempchar);
		fwrite(&tempchar, sizeof(tempchar), 1, fp);
		if (fp) fclose(fp);
		setfilekind(filename, tempchar.caste);
	}
}

/****************************** setfiletype (0xA00220D6, 92B) **************************/
/* Sets a file's Mac Finder type and 'RLMZ' creator code. Changed in 5.1.5: restores C-string via PtoCstr. */
void setfiletype(char *name, char *type)
{
	CtoPstr(name);
	GetFInfo((unsigned char *)name, 0, &gFInfo);
	strcpy((char *)&gFInfo.fdType, type);
	strcpy((char *)&gFInfo.fdCreator, "RLMZ");
	SetFInfo((unsigned char *)name, 0, &gFInfo);
	PtoCstr((StringPtr)name);
}

/****************************** setfilekind (0xA0022132, 176B) *************************/
/* Maps character caste via caste_rec_515 (+0xF8) to its 4-char Mac Finder file type. */
void setfilekind(name, kind)
char *name;
char kind;
{
	short fkind;

	load_race_caste_515(0, (short)kind);
	fkind = *(short *)(caste_rec_515 + 0xF8);
	switch (fkind) {
		case 0: break;
		case 1: setfiletype(name, "Warr"); break;
		case 2: setfiletype(name, "Rogu"); break;
		case 3: setfiletype(name, "Arch"); break;
		case 4: setfiletype(name, "Sorc"); break;
		case 5: setfiletype(name, "Prie"); break;
		case 6: setfiletype(name, "Entr"); break;
		case 7: setfiletype(name, "WaWi"); break;
	}
}

/* Realmz 3.3 -- files_seg11.c */

/****************************** checksave (CODE 11 + 0x28AA, 274B) ***************************/
/* Changed in 3.3: gates on inspell, adds +50 save bonus for kind==0 when save_bonus_flag set */
short checksave(short kind, short who)
{
	short avg = 0;
	short mod = 0;
	short roll;

	roll = Rand(100);
	if (kind < 0 || kind > 7) return 1;
	if (inspell_33)
	{
		if (spell_e1c > 1) return 0;
		mod = caster_d58 * spell_e1b + spell_e18;
	}
	if (who < 9)
	{
		if (kind == 0 && save_bonus_flag) mod += 50;
		if (c[who].save[kind] + mod >= roll) return 1;
	}
	else if (kind == 7)
	{
		char *p;
		kind = 0;
		p = mon33[who - 10].save;
		for (; kind < 6; kind++) avg += p[kind];
		avg /= 6;
		if (avg + mod >= roll) return 1;
	}
	else if (kind < 7 && kind > -1)
	{
		if ((mon33[who - 10].save[kind] + mod >= roll) || (mon33[who - 10].immune[kind])) return 1;
		if (mon33[who - 10].undead_flag && (kind == 5 || kind == 4 || kind == 0)) return 1;
	}
	return 0;
}
