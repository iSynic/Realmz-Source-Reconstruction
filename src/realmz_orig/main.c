/* Realmz 2.0.4 -- main.c */
/**************************** shopchoice (CODE 3 + 0x3D26, 4056B) ****************************/
/* Handles all shop/inventory window button clicks, scrollbar tracking, and item actions     */
short shopchoice(short key)
{
	Rect pickrect;
	register char update = FALSE;
	register short idx;

	didattack = FALSE;
	SetPort(gshop);

	if (!key)
	{
		point = gTheEvent.where;
		GlobalToLocal(&point);
		thePart = FindControl(point, gshop, &gCurCtrl);
	}

	c[cl] = characterl;
	if (cr != -1)
		c[cr] = characterr;

	if ((gCurCtrl != shopitemsvert) && (gCurCtrl != charitemsvert))
	{
		temp = shopselection;
		if ((gCurCtrl == goitems) || (key == 0x2269))
		{
			ploticon3(132, (**goitems).contrlRect);
			if (canshop)
				saveshop(1, "");
			if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
			{
				c[cl] = characterl;
				if (cr != -1) c[cr] = characterr;
				shop_flag_a9f0 = 1;
				if (question(-6))
					swap_money();
			}
			DisposeWindow(gshop);
			charselectnew = cl;
			inshop = FALSE;
			moneypool[0] = moneypool[1] = moneypool[2] = 0;
			return -1;
		}

		if ((gCurCtrl == moneybut) || (key == 0x2e6d))
		{
			sound(141);
			ploticon3(132, (**moneybut).contrlRect);
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			swap_money();
			characterl = c[cl];
			if (cr != -1) characterr = c[cr];
			Showitems(1);
		}

		if (canshop)
		{
			if ((gCurCtrl == shopctl_f17e) && (cr != -1))
			{
				gCurCtrl = weapons;
				SetRect(&itemRect, 0, 387, 640, 460);
				pict(148, itemRect);
				itemRect.top = 402;
				itemRect.left = 17;
				itemRect.bottom = 434;
				plotportrait(characterl.portrait, itemRect, characterl.caste);
			}
			if (gCurCtrl == weapons)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**weapons).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 0;
				update = TRUE;
			}
			if (gCurCtrl == helms)
			{
				sound(141);
				didattack = 4;
				buttonrect = (**helms).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 400;
				update = TRUE;
			}
			if (gCurCtrl == armor)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**armor).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 200;
				update = TRUE;
			}
			if (gCurCtrl == magic)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**magic).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 600;
				update = TRUE;
			}
			if (gCurCtrl == supplies)
			{
				sound(141);
				didattack = 1;
				buttonrect = (**supplies).contrlRect;
				ploticon3(129, buttonrect);
				shopselection = 800;
				update = TRUE;
			}
		}

		if (shop)
			SetCtlMax(shopitemsvert, 191);

		if ((gCurCtrl == poolshop) || (key == 0x2370))
		{
			ploticon3(133, (**poolshop).contrlRect);
			pool();
			showgold();
			ploticon3(134, (**poolshop).contrlRect);
		}

		if ((gCurCtrl == shareshop) || (key == 0x0173))
		{
			ploticon3(133, (**shareshop).contrlRect);
			share();
			showgold();
			ploticon3(134, (**shareshop).contrlRect);
		}

		if (gCurCtrl == rightarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 314, 388, 336, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(142);
					}
					else
					{
						if (cr != -1) {
							c[cr] = characterr;
							movecalc(cr);
							compactitems(cr);
						}
						cr = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftarrow)
		{
			GetMouse(&point);
			SetRect(&pickrect, 262, 388, 284, 410);
			for (idx = 0; idx <= charnum; idx++)
			{
				if (idx == 3) OffsetRect(&pickrect, 24, -71);
				if (PtInRect(point, &pickrect))
				{
					if ((cl == idx) || (cr == idx) || (idx > charnum))
					{
						sound(142);
					}
					else
					{
						c[cl] = characterl;
						movecalc(cl);
						compactitems(cl);
						cl = idx;
						change(1, 0);
						SetPort(gshop);
					}
				}
				OffsetRect(&pickrect, 0, 24);
			}
		}

		if (gCurCtrl == leftcharacter)
		{
			ploticon3(129, (**leftcharacter).contrlRect);
			sound(141);
			charselectnew = cl;
			movecalc(cl);
			viewcharacter(cl, 0);
			Showitems(1);
		}

		if ((gCurCtrl == rightcharacter) && (shop == FALSE))
		{
			ploticon3(129, (**rightcharacter).contrlRect);
			sound(141);
			charselectnew = cr;
			movecalc(cr);
			viewcharacter(cr, 0);
			charselectnew = cl;
			Showitems(1);
		}

		if ((update) && (cr > -1) && (canshop))
		{
			gCurCtrl = rightarrow;
			SetCtlValue(gCurCtrl, 0);
			cr = -1;
			change(1, 0);
		}

		if (((temp != shopselection) && (cr == -1)) || (update))
		{
			gCurCtrl = shopitemsvert;
			SetCtlValue(shopitemsvert, 0);
			Display(0);
		}
	}

	if ((gCurCtrl == departshop) || (key == 0x240D) || (key == 0x351B))
	{
		sound(141);
		ploticon3(129, (**departshop).contrlRect);
		if (canshop)
			saveshop(1, "");
		if ((moneypool[0]) || (moneypool[1]) || (moneypool[2]))
		{
			c[cl] = characterl;
			if (cr != -1) c[cr] = characterr;
			if (question(6))
				swap_money();
		}
		moneypool[0] = moneypool[1] = moneypool[2] = 0;
		DisposeWindow(gshop);
		inshop = FALSE;
		if (indung)
		{
			updatemain(TRUE, -1);
		threed(-1L, 0L, 0L);
		}
		mainloop2(-1);
		return 1;
	}

	if (gCurCtrl == shopitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(shopitemsvert, point, 0L);
			skip = TRUE;
			Display(0);
			skip = FALSE;
		}
		else
			thePart = TrackControl(shopitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (gCurCtrl == charitemsvert)
	{
		if (thePart == inThumb)
		{
			thePart = TrackControl(charitemsvert, point, 0L);
			skip = TRUE;
			Display(0);
			skip = FALSE;
		}
		else
			thePart = TrackControl(charitemsvert, point, (ProcPtr)scrollitems);
	}
	else if (((point.h > 389) && (point.h < 423)) || ((point.h > 9) && (point.h < 43)))
	{
		gshopitem = 0;
		curControlValue = GetCtlValue(shopitemsvert);
		ischar = FALSE;
		if (point.h < 320)
		{
			ischar = TRUE;
			curControlValue = GetCtlValue(charitemsvert);
		}

		if ((point.v > 15) && (point.v < 48)) gshopitem = 1;
		if ((point.v > 55) && (point.v < 88)) gshopitem = 2;
		if ((point.v > 95) && (point.v < 128)) gshopitem = 3;
		if ((point.v > 135) && (point.v < 168)) gshopitem = 4;
		if ((point.v > 175) && (point.v < 208)) gshopitem = 5;
		if ((point.v > 215) && (point.v < 248)) gshopitem = 6;
		if ((point.v > 255) && (point.v < 288)) gshopitem = 7;
		if ((point.v > 295) && (point.v < 328)) gshopitem = 8;
		if ((point.v > 335) && (point.v < 368)) gshopitem = 9;

		itemidx = gshopitem + curControlValue;
		if ((gshopitem > characterl.numitems) && (ischar))
			gshopitem = 0;
		if ((gshopitem > characterr.numitems) && (!ischar) && (shop == FALSE))
			gshopitem = 0;
		if ((!theshop_num[shopselection + gshopitem + curControlValue - 1]) && (!ischar) && (cr == -1))
			gshopitem = 0;

		if ((gshopitem) && (!ischar))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (cr != -1)
				{
					if (c[cr].items[itemidx - 1].equip)
						removeitem(cr, itemidx - 1, TRUE, FALSE);
					else
						wear(cr, itemidx - 1, TRUE, FALSE);
					characterr = c[cr];
					gCurCtrl = rightarrow;
					change(FALSE, TRUE);
					select[cr] = TRUE;
				}
			}
			else if ((cr != -1) && (!c[cr].items[itemidx - 1].equip))
			{
				moveicon();
				ischar = FALSE;
			}
			else if ((cr != -1) && (c[cr].items[itemidx - 1].equip))
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}

		if ((gshopitem) && (ischar))
		{
			if (BitAnd(gTheEvent.modifiers, cmdKey))
			{
				if (c[cl].items[itemidx - 1].equip)
				{
					removeitem(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
				else
				{
					wear(cl, itemidx - 1, TRUE, FALSE);
					characterl = c[cl];
					gCurCtrl = leftarrow;
					change(FALSE, TRUE);
				}
			}
			else if (c[cl].items[itemidx - 1].equip)
			{
				if (BitAnd(gTheEvent.modifiers, optionKey))
					moveicon();
				else
					warn(60);
			}
			else
				moveicon();
		}
	}
	return 0;
}

/* Realmz 2.0.4 -- main_seg07.c */

/****************************** scrollitems (0xA00714C6, 1774B) ************************/
/* Control action callback for scrolling shop and character inventory item lists. */
pascal void scrollitems(ControlHandle dummycontrol, short theCode)
{
	Rect rect;
	register Boolean isshop = 0;
	register short scroll;
	register short charge;

	curControlValue = GetCtlValue(gCurCtrl);
	maxControlValue = GetCtlMax(gCurCtrl);
	minControlValue = GetCtlMin(gCurCtrl);

	rect.left = 390;
	if (gCurCtrl == charitemsvert)
		rect.left = 10;
	rect.right = rect.left + 250;

	switch (theCode)
	{
	case inPageDown:
		rect.top = 16;
		rect.bottom = 386;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue < maxControlValue)
			{
				curControlValue++;
				ScrollRect(&rect, 0, -40, 0L);
				icon.top = 336;
				if (shop == TRUE)
				{
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						loaditem(tempid);
						isshop = 1;
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue + 8].id;
					identified = characterr.items[curControlValue + 8].ident;
					charge = characterr.items[curControlValue + 8].charge;
					shopequip = characterr.items[curControlValue + 8].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue + 8].id;
					identified = characterl.items[curControlValue + 8].ident;
					charge = characterl.items[curControlValue + 8].charge;
					shopequip = characterl.items[curControlValue + 8].equip;
					isshop = 0;
				}
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[curControlValue - 1].ident;
					charge = characterl.items[curControlValue - 1].charge;
					shopequip = characterl.items[curControlValue - 1].equip;
				}
				ploticon(tempid, isshop);
				if (tempid) showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;

	case inDownButton:
		rect.top = 16;
		rect.bottom = 386;
		if ((curControlValue < maxControlValue) || (skip == TRUE))
		{
			curControlValue++;
			scroll = TRUE;
			if ((gCurCtrl == charitemsvert) && (characterl.numitems < 10))
				scroll = FALSE;
			if ((gCurCtrl == shopitemsvert) && (characterr.numitems < 9) && (cr != -1))
				scroll = FALSE;
			if (scroll == TRUE)
				for (t = 0; t < 4; t++)
					ScrollRect(&rect, 0, -10, 0L);
			icon.top = 336;
			if (gCurCtrl == shopitemsvert)
			{
				if (cr == -1)
				{
					tempid = theshop_id[shopselection + curControlValue + 8];
					if (tempid < 2000)
					{
						isshop = 1;
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				else
				{
					icon.top = 16 + 40 * characterr.numitems;
					if (icon.top > 336)
						icon.top = 336;
					tempid = characterr.items[8 + middle + curControlValue].id;
					identified = characterr.items[8 + middle + curControlValue].ident;
					charge = characterr.items[8 + middle + curControlValue].charge;
					shopequip = characterr.items[8 + middle + curControlValue].equip;
				}
			}
			else
			{
				icon.top = 40 * characterl.numitems - 24;
				if (icon.top > 336)
					icon.top = 336;
				tempid = characterl.items[8 + middle + curControlValue].id;
				identified = characterl.items[8 + middle + curControlValue].ident;
				charge = characterl.items[8 + middle + curControlValue].charge;
				shopequip = characterl.items[8 + middle + curControlValue].equip;
				if (skip == TRUE)
				{
					tempid = characterl.items[characterl.numitems - 1].id;
					identified = characterl.items[characterl.numitems - 1].ident;
					charge = characterl.items[characterl.numitems - 1].charge;
				}
			}
			ploticon(tempid, isshop);
			if (tempid) showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inUpButton:
		rect.top = 6;
		rect.bottom = 368;
		if ((curControlValue > minControlValue) || (skip == TRUE))
		{
			curControlValue--;
			for (t = 0; t < 4; t++)
				ScrollRect(&rect, 0, 10, 0L);
			icon.top = 16;
			if (shop == TRUE)
			{
				tempid = theshop_id[shopselection + curControlValue];
				if (tempid < 2000)
				{
					isshop = 1;
					loaditem(tempid);
					charge = item.pad1a[2];
				}
				identified = TRUE;
			}
			if ((shop == FALSE) && (cr > -1))
			{
				tempid = characterr.items[curControlValue].id;
				identified = characterr.items[curControlValue].ident;
				charge = characterr.items[curControlValue].charge;
				shopequip = characterr.items[curControlValue].equip;
			}
			if (gCurCtrl == charitemsvert)
			{
				tempid = characterl.items[curControlValue].id;
				identified = characterl.items[curControlValue].ident;
				charge = characterl.items[curControlValue].charge;
				shopequip = characterl.items[curControlValue].equip;
			}
			ploticon(tempid, isshop);
			if (tempid) showcharge2(charge);
			shopequip = FALSE;
		}
		break;

	case inPageUp:
		rect.top = 6;
		rect.bottom = 368;
		for (tt = 0; tt < 9; tt++)
		{
			charge = 0;
			if (curControlValue > minControlValue)
			{
				curControlValue--;
				ScrollRect(&rect, 0, 40, 0L);
				icon.top = 16;
				if (shop == TRUE)
				{
					tempid = theshop_id[shopselection + curControlValue];
					if (tempid < 2000)
					{
						isshop = 1;
						loaditem(tempid);
						charge = item.pad1a[2];
					}
					identified = TRUE;
				}
				if ((shop == FALSE) && (cr > -1))
				{
					tempid = characterr.items[curControlValue].id;
					identified = characterr.items[curControlValue].ident;
					charge = characterr.items[curControlValue].charge;
					shopequip = characterr.items[curControlValue].equip;
				}
				if (gCurCtrl == charitemsvert)
				{
					tempid = characterl.items[curControlValue].id;
					identified = characterl.items[curControlValue].ident;
					charge = characterl.items[curControlValue].charge;
					shopequip = characterl.items[curControlValue].equip;
					isshop = 0;
				}
				ploticon(tempid, isshop);
				if (tempid) showcharge2(charge);
				shopequip = FALSE;
			}
		}
		break;
	}

	SetCtlValue(gCurCtrl, curControlValue);
}

/* Realmz 2.0.4 -- main_seg12.c */

/****************************** drawparty (CODE 12 + 0x1B48, 72B) ****************************/
/* Redraws all active party members (0..charnum) in the right-hand roster panel */
void drawparty(mode)
char mode;
{
	short m;

	partyflag = 0;
	updateprep();
	for (t = 0, m = mode; t <= charnum; t++) updatechar(t, m);
}
