/*
 * Realmz 3.3 -- Unified global types & extern declarations (variables.h)
 * Auto-generated for unified multi-segment Classic Mac builds.
 */

#ifndef REALMZ_VARIABLES_H
#define REALMZ_VARIABLES_H

#define REALMZ_UNIFIED_BUILD 1
#ifndef NIL
#define NIL 0L
#endif

#include <Sound.h>
#include <Retrace.h>
#include <OSUtils.h>
#include <DiskInit.h>
#include <time.h>
#include "realmz_globals.h"

typedef struct {
	short battle[13][13];
	char dist;
	char pad;
	short messagebefore;
	short messageafter;
	short battlemacro;
} BattleRec33;

typedef struct {
	char data[0x154];      /* +0x000 .. +0x153 */
	short messagebefore;   /* +0x154 .. +0x155 */
	short pad156;          /* +0x156 .. +0x157 */
	short pad158;          /* +0x158 .. +0x159 */
} BattleRecord;

typedef struct {
	char *maxPtr;           /* +0x00 */
	char *curPtr;           /* +0x04 */
	char *begPtr;           /* +0x08 */
	long loopBeg;           /* +0x0C */
	long loopSize;          /* +0x10 */
	short ins;              /* +0x14 */
	short prevIns;          /* +0x16 */
	short fineTune;         /* +0x18 */
	short note;             /* +0x1A */
	short noteOld;          /* +0x1C */
	short periodOld;        /* +0x1E */
	short period;           /* +0x20 */
	short vibPeriod;        /* +0x22 */
	short vol;              /* +0x24 */
	short cmd;              /* +0x26 */
	unsigned char arg;      /* +0x28 */
	char pad29;             /* +0x29 */
	short arp[3];           /* +0x2A */
	short arpindex;         /* +0x30 */
	short viboffset;        /* +0x32 */
	short vibdepth;         /* +0x34 */
	short slide;            /* +0x36 */
	short pitchgoal;        /* +0x38 */
	short pitchrate;        /* +0x3A */
	short pitchrateOld;     /* +0x3C */
	short volcmd;           /* +0x3E */
	short vibrato;          /* +0x40 */
	short vibOld;           /* +0x42 */
	short ampBits;          /* +0x44 */
	short ID;               /* +0x46 */
	short amp;              /* +0x48 */
	char *samplePtr;        /* +0x4A */
	Boolean loopFlag;       /* +0x4E */
	char pad4f;             /* +0x4F */
} Channel;

typedef struct {
long age;
short tohit;
char dodge, missile, pad0c, traiter, normattacks, pad1a, pad1b, target;
char numitems, weaponsound, pad2_10, staminadice, attackbonus, magco;
char position, maglu, pad3_16, magst, pad3[2];
char st, in, wi, de, co, lu, ch, movebonus, ac, magres, damage, race;
char pad3c_b,gender,level,pad3d,movementmax,pad3b_odd,pad3b[7];
char inbattle;
unsigned short load,loadmax;
short stamina,staminamax,portrait,iconid,spellpoints,spellpointsmax;
long exp;
char name[30];
unsigned short money[3];
char caste,pad5c,condition[40],spellbook[7][12],special[12];
char toggle,pad_f7;
short nohands,armor[20],weaponnum,missilenum;
ItemSlot items[30];
ScrollSlot scrollcase[5];
char hasturned,f1ef,bleeding,f1f1,spec[14],save[8];
} CharRec33;

typedef struct {
	unsigned char ins;
	unsigned char note;
	unsigned char cmd;
	unsigned char arg;
} Cmd;

typedef struct {
	short align;         /* +0x00 */
	short pad02[2];      /* +0x02 .. +0x05 */
	short x;             /* +0x06 */
	short pad08;         /* +0x08 */
	short y;             /* +0x0A */
	short pad0c;         /* +0x0C */
} CombatSlot33;

typedef struct {
	char pad0[3];
	unsigned char pict;
	char pad1[206];
} CustomMon33;

typedef struct {
	unsigned short pict;   /* +0x00 */
	short traiter;         /* +0x02 */
	short eventid;         /* +0x04 */
	long x;                /* +0x06 */
	long y;                /* +0x0A */
} DeathQueueEntry;

typedef struct {
	long loc;            /* +0x00 */
	char level;          /* +0x04 */
	char x;              /* +0x05 */
	char y;              /* +0x06 */
	char pct;            /* +0x07 */
	short op[8];         /* +0x08 */
	short val[8];        /* +0x18 */
} DoorRec;

typedef struct {
	long doorid;
	char landid;
	char landx, landy;
	char percent;
	short code[8];
	short id[8];
} DoorRecord;

typedef struct {
	short pad0;
	char pad2;
	char percent;
	short pad4[2];
	short codes1[8];
	short codes2[8];
} DoorRecord33;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char opt[5];         /* +0x60 */
	char maxchoice;      /* +0x65 */
	char pad[4];         /* +0x66 */
} Enc1Rec;

typedef struct {
	char op[4][8];       /* +0x00 */
	short val[4][8];     /* +0x20 */
	char pad[57];        /* +0x60 */
	char maxchoice;      /* +0x99 */
	char pad2[6];        /* +0x9A */
} Enc2Rec;

typedef struct {
	char pad0[4];          /* +0x00 .. +0x03 */
	char choiceresult;     /* +0x04 */
	char wordresult;       /* +0x05 */
	char group[8];         /* +0x06 .. +0x0D */
	short spellid[10];     /* +0x0E .. +0x21 */
	char spellresult[10];  /* +0x22 .. +0x2B */
	short itemid[5];       /* +0x2C .. +0x35 */
	char itemresult[5];    /* +0x36 .. +0x3A */
	char canbackout;       /* +0x3B */
	char hasthief;         /* +0x3C */
	char pad3d;            /* +0x3D */
	char pad3e;            /* +0x3E */
	char thiefsuccess;     /* +0x3F */
	char pad40;            /* +0x40 */
	char pad41;            /* +0x41 */
	short prompt;          /* +0x42 .. +0x43 */
	char tail[0x5C];       /* +0x44 .. +0x9F */
} Enc2Record;

typedef struct {
	char pad[0x60];        /* +0x00 .. +0x5F */
	char choiceresult[4];  /* +0x60 .. +0x63 */
	char canbackout;       /* +0x64 */
	char pad65;            /* +0x65 */
	char pad66[2];         /* +0x66 .. +0x67 */
	short prompt;          /* +0x68 .. +0x69 */
} EncRecord;

typedef struct {
	char name[32];
	long size;
	unsigned char fineTune;
	unsigned char vol;
	short amp;
	short numSamples;
	unsigned char bits;
	unsigned char pad2b;
	long loopBeg;
	long loopSize;
} InstrData;

typedef struct {
	short ac;            /* +0x00 */
	short pad02;         /* +0x02 */
	short damage;        /* +0x04 */
	short pad06[24];     /* +0x06 .. +0x35 */
	short vssmall;       /* +0x36 */
	short pad38;         /* +0x38 */
	short heat;          /* +0x3A */
	short cold;          /* +0x3C */
	short electric;      /* +0x3E */
	short vsundead;      /* +0x40 */
	short vsdd;          /* +0x42 */
	short vsevil;        /* +0x44 */
} Item33;

typedef struct {
	short castcaste;
	short castlevel;
	short castnum;
	short powerlevel;
	char pad[72];
} LastSpellSlot;

typedef struct {
	OSType MAD;
	char name[32];
	InstrData fid[64];
	unsigned char numPat;
	unsigned char numPointers;
	unsigned char oPointers[128];
	unsigned char numChn;
	unsigned char padDA7;
} MADSpec;

typedef struct {
	char pad[1056];
} MADSpec33;

typedef struct {
	unsigned char b[4];
} MODCmd;

typedef struct {
	char name[22];
	unsigned short length;
	unsigned char fineTune;
	unsigned char vol;
	unsigned short loopBeg;
	unsigned short loopSize;
} MODSample;

typedef struct {
	char hd;               /* +0x00 */
	char pad01;            /* +0x01 */
	char pad02[0x74];      /* +0x02 .. +0x75 */
	char hidden;           /* +0x76 */
	char pad77;            /* +0x77 */
	char pad78[0x32];      /* +0x78 .. +0xA9 */
	char monname[40];      /* +0xAA .. +0xD1 (total 0xD2 = 210B) */
} MonPickRecord;

typedef struct {
	unsigned char f00;      /* +0x00 */
	char pad0_1;            /* +0x01 */
	char pad0_2;            /* +0x02 */
	unsigned char pict;     /* +0x03 */
	unsigned char hd;       /* +0x04 */
	char ac;                /* +0x05 */
	char movementmax;       /* +0x06 */
	char weaponimmune;      /* +0x07 (Added in 3.3: -1 silver, -2 bludgeon, >0 specific weapon) */
	char traiter;           /* +0x08 */
	char size;              /* +0x09 */
	char type[7];           /* +0x0A .. +0x10 */
	char pad11_a;           /* +0x11 */
	char pad11_b;           /* +0x12 */
	char magres;            /* +0x13 */
	char attacks[5][4];     /* +0x14 .. +0x27 */
	char damplus;           /* +0x28 */
	char pad29_a;           /* +0x29 */
	char pad2a[4];          /* +0x2A .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad3a[26];         /* +0x3A .. +0x53 */
	short items[6];         /* +0x54 .. +0x5F */
	short weapon;           /* +0x60 .. +0x61 */
	short iconid;           /* +0x62 .. +0x63 */
	short pad64[2];         /* +0x64 .. +0x67 */
	short stamina;          /* +0x68 .. +0x69 */
	short staminamax;       /* +0x6A .. +0x6B */
	short underneath[2][2]; /* +0x6C .. +0x73 */
	char target;            /* +0x74 */
	char pad75;             /* +0x75 */
	char pad76;             /* +0x76 */
	char pad77;             /* +0x77 */
	char movement;          /* +0x78 */
	char pad79;             /* +0x79 */
	char condition[40];     /* +0x7A .. +0xA1 */
	char lr;                /* +0xA2 */
	char pad_a3;            /* +0xA3 */
	char pad_a4[6];         /* +0xA4 .. +0xA9 */
	char monname[40];       /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonRec2;

typedef struct {
	char pad0[0x15];
	char undead_flag;       /* +0x15 */
	char attacks[6][4];     /* +0x16 .. +0x2D */
	char save[6];           /* +0x2E .. +0x33 */
	char immune[6];         /* +0x34 .. +0x39 */
	char pad2[0xD2 - 0x3A]; /* total 0xD2 = 210 */
} Monster33;

typedef struct {
	unsigned char hd;          /* +0x00 */
	unsigned char bonus;       /* +0x01 */
	unsigned char dx;          /* +0x02 */
	unsigned char pict;        /* +0x03 */
	unsigned char movementmax; /* +0x04 */
	char ac;                   /* +0x05 */
	char magres;               /* +0x06 */
	char dist;                 /* +0x07 */
	char traiter;              /* +0x08 */
	char size;                 /* +0x09 */
	char type[8];              /* +0x0A .. +0x11 */
	char noofattacks;          /* +0x12 */
	char noofmagattacks;       /* +0x13 */
	char attacks[5][4];        /* +0x14 .. +0x27 */
	char damplus;              /* +0x28 */
	char castpercent;          /* +0x29 */
	char runpercent;           /* +0x2A */
	char surrenderpercent;     /* +0x2B */
	char misslepercent;        /* +0x2C */
	char cansum;               /* +0x2D */
	char save[6];              /* +0x2E .. +0x33 */
	char immune[6];            /* +0x34 .. +0x39 */
	short money[3];            /* +0x3A .. +0x3F */
	short spells[10];          /* +0x40 .. +0x53 */
	short items[6];            /* +0x54 .. +0x5F */
	short weapon;              /* +0x60 .. +0x61 */
	short iconid;              /* +0x62 .. +0x63 */
	short spellpoints;         /* +0x64 .. +0x65 */
	short exp;                 /* +0x66 .. +0x67 */
	short stamina;             /* +0x68 .. +0x69 */
	short staminamax;          /* +0x6A .. +0x6B */
	short underneath[2][2];    /* +0x6C .. +0x73 */
	char target;               /* +0x74 */
	char guarding;             /* +0x75 */
	char notonmenu;            /* +0x76 */
	char beenattacked;         /* +0x77 */
	char movement;             /* +0x78 */
	char magtohit;             /* +0x79 */
	char condition[40];        /* +0x7A .. +0xA1 */
	char lr;                   /* +0xA2 */
	char up;                   /* +0xA3 */
	char attacknum;            /* +0xA4 */
	char bonusattack;          /* +0xA5 */
	short todoondeath;         /* +0xA6 .. +0xA7 */
	short maxspellpoints;      /* +0xA8 .. +0xA9 */
	char monname[40];          /* +0xAA .. +0xD1 */
} MonsterRecord;

typedef MonsterRecord MonsterRec33;
typedef MonsterRecord MonsterRecord33;

typedef struct {
	unsigned char pad0_0;
	char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char pad1;
	char type1;
	char pad2a_0[10];
	char attacks[6][4];
	char save[6];
	char immune[6];
	char pad2b[26];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short underneath[2][2];
	char target;
	char pad4_a;
	char pad4_b;
	char pad4_c;
	char movement;
	char pad5;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6_a5[3];
	short maxsp_33;
	char monname[40];
} MonsterRecordOld;

typedef struct {
	unsigned char pad0_0;
	unsigned char pad0_1;
	unsigned char pad0_2;
	unsigned char pict;
	char pad0_4[4];
	char traiter;
	char size;
	char type0;
	char type1;
	char pad2a_0[10];
	char attacks[5][4];
	char pad2a_28[3];
	char cansum;
	char save[6];
	char immune[6];
	short money[3];
	short spells[10];
	short items[6];
	short weapon;
	short f62;
	short pad64[2];
	short stamina;
	short staminamax;
	short f6c;
	short f6e;
	short f70;
	short f72;
	char target;
	char guarding;
	char notonmenu;
	char beenattacked;
	char movement;
	char magtohit;
	char condition[40];
	char lr;
	char pad6_odd;
	char attacknum;
	char pad6_a5[3];
	short maxsp_33;
	char monname[40];
} MonsterRecord10;

typedef struct {
	char pad0_0;
	char pad0_1;
	char pad0_2;           /* +0x02 agility */
	unsigned char pict;    /* +0x03 */
	char movementmax;      /* +0x04 */
	char pad0_5[3];        /* +0x05 .. +0x07 */
	char traiter;          /* +0x08 */
	char size;             /* +0x09 */
	char type0;            /* +0x0A */
	char type1;            /* +0x0B */
	char pad2a_0[6];       /* +0x0C .. +0x11 */
	char numattacks;       /* +0x12 */
	char pad2a_13;         /* +0x13 */
	char attacks[6][4];    /* +0x14 .. +0x2B */
	char pad2a_2c[2];      /* +0x2C .. +0x2D */
	char save[6];          /* +0x2E .. +0x33 */
	char immune[6];        /* +0x34 .. +0x39 */
	char pad2b[26];        /* +0x3A .. +0x53 */
	short items[6];        /* +0x54 .. +0x5F */
	short weapon;          /* +0x60 .. +0x61 */
	short f62;             /* +0x62 .. +0x63 */
	short spellpoints;     /* +0x64 .. +0x65 */
	short pad66;           /* +0x66 .. +0x67 */
	short stamina;         /* +0x68 */
	short staminamax;      /* +0x6A */
	short f6c;             /* +0x6C */
	short f6e;             /* +0x6E */
	short f70;             /* +0x70 */
	short f72;             /* +0x72 */
	char target;           /* +0x74 */
	char guarding;         /* +0x75 */
	char pad4_b;           /* +0x76 */
	char beenattacked;     /* +0x77 */
	char movement;         /* +0x78 */
	char pad5;             /* +0x79 */
	char condition[40];    /* +0x7A .. +0xA1 */
	char lr;               /* +0xA2 */
	char pad6_odd;         /* +0xA3 */
	char attacknum;        /* +0xA4 */
	char pad6_a5[5];       /* +0xA5 .. +0xA9 */
	char name[40];         /* +0xAA .. +0xD1 (total 0xD2 = 210) */
} MonsterRecord204;

typedef struct {
	VBLTask task;
	long savedA5;
} MyVBLTask;

typedef struct {
	Str255 string;         /* +0x00 .. +0xFF */
	long id;               /* +0x100 .. +0x103 */
	Boolean isdung;        /* +0x104 */
	unsigned char wasdark; /* +0x105 */
	short x;               /* +0x106 */
	short y;               /* +0x108 */
	short level;           /* +0x10A */
} NoteRecord204;

typedef struct {
	unsigned char hd;
	char pad01;
	char pad02[0x62];
	short sp;
	short pad66;
	short stamina;
	short staminamax;
	char pad6c[0x3C];
	short maxsp_33;
	char pad_aa[0x28];
} NpcRecord33;

typedef struct {
	long size;
	char pad[0x20];
	long Cmds[1];
} PatData;

typedef struct {
	long size;
	OSType compMode;
	char name[20];
	long patBytes;
	long unused2;
} PatHeader;

typedef struct {
	Point loc;
	char pillar[8];
	char hWall[15];
	char vWall[10];
} Player3D;

typedef struct {
	char pad[9];           /* +0x00 .. +0x08 */
	char duration;         /* +0x09 */
	char pad2[2];          /* +0x0A .. +0x0B */
	char phase;            /* +0x0C */
	char pad3_odd;         /* +0x0D */
	char pad3[6];          /* +0x0E .. +0x13 (total 0x14 = 20) */
} QueRecord;

typedef struct {
	Rect bounds;           /* +0x00 .. +0x07 */
	short spellnum;        /* +0x08 .. +0x09 */
	short icon;            /* +0x0A .. +0x0B */
	char x;                /* +0x0C */
	char y;                /* +0x0D */
	char shape;            /* +0x0E */
	char active;           /* +0x0F */
	char powerlevel;       /* +0x10 */
	char rotate;           /* +0x11 */
	char pad12;            /* +0x12 */
	char caster;           /* +0x13 (20 bytes) */
} QueRecord33;

typedef struct {
	short caste;
	short level;
	short num;
	short power;
} QuickSpellEntry;

typedef struct {
	char pad0;
	char caste;
	char pad2;
	char level;
	char pad4;
	char num;
	char pad6;
	char power;
} QuickSpellSlot;

typedef struct {
	Rect randrect[20];
	short percent[20];
	short randdoor[20][3];
	short randdoorpercent[20][3];
} RandLevel33;

typedef struct {
	Rect randrect[20];            /* +0x000 .. +0x09F */
	short percent[20];            /* +0x0A0 .. +0x0C7 */
	short battlerange[20][2];     /* +0x0C8 .. +0x117 */
	short randdoor[20][3];        /* +0x118 .. +0x18F */
	short randdoorpercent[20][3]; /* +0x190 .. +0x207 */
	char landlook;                /* +0x208 */
	char pad209;                  /* +0x209 */
	char pad20a;                  /* +0x20A */
	char pad20b;                  /* +0x20B */
	char only[20];                /* +0x20C .. +0x21F */
	char option[20];              /* +0x220 .. +0x233 */
	short sound[20];              /* +0x234 .. +0x25B */
	short text[20];               /* +0x25C .. +0x283 */
} RandLevelFull;

typedef struct {
	long type;
	short count;
	char pad[0x116];
} SndOutParams;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char active2;
	char castlevel;
} SpellField;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char active;
	char powerlevel;
	char rotate;
	char phase;
	char castlevel;
} SpellField204;

typedef struct {
	char pad[10];
	short icon;
	char x;
	char y;
	char shape;
	char phase;
	char pad10;
	char pad11;
	char active;
	char pad13;
} SpellField33;

typedef struct {
	char sound2;           /* +0x00 */
	char pad01;            /* +0x01 */
	char targettype;       /* +0x02 */
	char pad03;            /* +0x03 */
	char special;          /* +0x04 */
	char pad05;            /* +0x05 */
	char caste;            /* +0x06 */
	char pad07;            /* +0x07 */
	char pad08[22];        /* +0x08 .. +0x1D */
} SpellInfo33;

typedef struct {
	char data[30];
} SpellRec;

typedef struct {
	char type[10];         /* +0x00 .. +0x09 */
	char modifer[8];       /* +0x0A .. +0x11 */
	char codes[8];         /* +0x12 .. +0x19 */
	char codef[8];         /* +0x1A .. +0x21 */
	short texts[8];        /* +0x22 .. +0x31 */
	short textf[8];        /* +0x32 .. +0x41 */
	short sounds[8];       /* +0x42 .. +0x51 */
	short soundf[8];       /* +0x52 .. +0x61 */
	short spell;           /* +0x62 .. +0x63 */
	short lowdamage;       /* +0x64 .. +0x65 */
	short highdamage;      /* +0x66 .. +0x67 */
	short tumblers;        /* +0x68 .. +0x69 */
	short prompt[3];       /* +0x6A .. +0x6F */
	short sound[3];        /* +0x70 .. +0x75 */
} ThiefRecord;

typedef struct {
	short day;
	short increment;
	short percent;
	short door;
	short reclevel;
	short recrect;
	short recx;
	short recy;
	short recitem;
	short recquest;
	short stuff[10];
} TimeEnc204;

typedef struct {
	short day;
	short pad02;
	short chance;
	short pad06;
	short f08;
	short f0a;
	short f0c;
	short f0e;
	short f10;
	short f12;
	short pad14[10];
} TimeEncRecord33;

typedef struct {
	short frommonid;
	short traiter;
	short doorid;
	long x;
	long y;
} TodoQue33;

typedef struct {
	short sec, min, hour, mday, mon, year, wday, yday, isdst;
} Tyme204;

typedef struct {
	short pad[7];
	short tm_yday;
} TymeStruct33;

typedef struct {
	MADSpec *header;
	PatHeader *partition[200];
	char *sample[64];
} MADMusic;

typedef struct {
	char name[20];
	MODSample fid[31];
	unsigned char numPointers;
	unsigned char restart;
	unsigned char oPointers[128];
	OSType sig;
} MODFile;

typedef struct {
MonsterRecordOld m;
char pad_33[40];
} MonRec33;

extern short Appl_Rsrc_Fork_Ref_Num;
extern MADSpec *CurHeader;
extern short GlobalLeft;
extern short GlobalTop;
extern Rect LEFT_PILLAR_RECT[4];
extern Str255 Name_String;
extern short **NoteTable[10];
extern Rect PILLAR_RECT_SOURCE[4];
extern short PeriodTable[84][16];
extern Rect RIGHT_PILLAR_RECT[4];
extern unsigned char *SamplePtr[10];
extern char Stopmusic;
extern Rect VERTDEST[10];
extern Rect VERTSOURCE[3][10];
extern Rect WALL1[4];
extern Rect WALL2[4];
extern Rect WALL3[4];
extern Rect WALL4[4];
extern Rect WALLDEST[14];
extern DialogPtr about_dlg;
extern short actiontaken[8];
extern short actiontaken_33[8];
extern char active_mon;
extern char active_target;
extern short adjdam;
extern char aimindex;
extern ItemRecord allarmor[200];
extern char allarmor33[20000];
extern ItemRecord allhelms[200];
extern char allhelms33[20000];
extern ItemRecord allmagic[200];
extern char allmagic33[20000];
extern char allowdup;
extern char allowfumble;
extern char allowunique;
extern SpellRec allspells[4][7][15];
extern ItemRecord allsupply[200];
extern ItemRecord allweapons[200];
extern char allweapons33[20000];
extern char alt_cursor_flag;
extern char alt_md_num;
extern CCrsrHandle altcursor;
extern short applResRef;
extern long appnum;
extern long appnum33;
extern char area_data[20][7][7];
extern ControlHandle armor;
extern CCrsrHandle ask;
extern char attackloop;
extern ControlHandle attacks;
extern char auto256;
extern char autocash;
extern char autocombat[10];
extern ControlHandle autoctrl[10];
extern char autoid;
extern char autojoin;
extern char autonote;
extern ControlHandle autoone[6];
extern char autoswitchmelee;
extern char autoweapswitch;
extern char back_saved;
extern PixPatHandle backpat;
extern Rect backrect;
extern long bankmoney[3];
extern ControlHandle barbut;
extern PixPatHandle base;
extern char basepath[64];
extern BattleRecord battle;
extern short battlenum;
extern char behind;
extern Rect bigspellrect;
extern char blank;
extern char blank1;
extern short blank10;
extern char blank2;
extern char blank3;
extern short blank4;
extern short blank5;
extern short blank6;
extern short blank7;
extern short blank8;
extern short blank9;
extern char blankround;
extern short blankround_33;
extern BitMap bm288;
extern short boatbumps;
extern Rect bodyrect;
extern short booty_extra;
extern short booty_items[20];
extern ControlHandle btn_a3ac;
extern ControlHandle btn_a3bc;
extern ControlHandle btn_a3c0;
extern ControlHandle btn_a3c4;
extern ControlHandle btn_a3cc;
extern ControlHandle btn_a3d0;
extern ControlHandle btn_a3e4;
extern ControlHandle btn_a3e8;
extern ControlHandle btn_a3ec;
extern ControlHandle btn_a3f0;
extern ControlHandle btn_items;
extern ControlHandle btn_turn;
extern ControlHandle btn_weapon;
extern char *buf_ed1c;
extern Rect buttons;
extern CharRec33 c33[6];
extern ControlHandle campbut;
extern WindowPtr campwindow;
extern short canundo;
extern short canundo204;
extern char canundo_33;
extern char cast_count_a49b;
extern ControlHandle castbut;
extern char caster_d58;
extern char caster_flag;
extern char castonfriends;
extern ControlHandle castspellsbut;
extern Channel chan[32];
extern char char_casted[10];
extern MonsterRecord char_extra[6];
extern char char_extra6[6];
extern short char_extra_1e0[240];
extern short char_ground[10];
extern char charactive[6];
extern ControlHandle charbut;
extern ControlHandle charitemsvert;
extern ControlHandle charmainbut;
extern Rect charrects[6][10];
extern Rect charselectrect;
extern short charunder[10];
extern short charunder_33[10];
extern Rect chr;
extern char cl;
extern char cleanage;
extern char clerical_ok;
extern char colormenus;
extern char combat_abort;
extern char combat_drawn_flag;
extern short combat_flag_auto;
extern short combat_round;
extern CombatSlot33 combat_slot[20];
extern Rect combatbtnrect;
extern ControlHandle combatitem;
extern char combatround;
extern char commandkey;
extern long compactResult;
extern ControlHandle compbut[6];
extern char compcast;
extern char compctrl[6];
extern ControlHandle condition;
extern MenuHandle copy_menu;
extern Handle copywright;
extern short count;
extern short coward;
extern char cr;
extern char ctd3_buf[0x28];
extern short ctd3_rec[20];
extern ControlHandle ctrl_213a;
extern ControlHandle ctrl_213e;
extern ControlHandle ctrl_2142;
extern ControlHandle ctrl_2146;
extern ControlHandle ctrl_214e;
extern ControlHandle ctrl_2152;
extern ControlHandle ctrl_2156;
extern ControlHandle ctrl_215a;
extern ControlHandle ctrl_215e;
extern ControlHandle ctrl_217a;
extern ControlHandle ctrl_217e;
extern ControlHandle ctrl_2182;
extern ControlHandle ctrl_2186;
extern ControlHandle ctrl_2192;
extern ControlHandle ctrl_21b6;
extern ControlHandle ctrl_21ba;
extern ControlHandle ctrl_21be;
extern ControlHandle ctrl_21c2;
extern ControlHandle ctrl_f17e;
extern short curControlValue;
extern char cur_mode;
extern char curchan;
extern DoorRec curdoor;
extern short curdoor_idx;
extern WindowPtr curitemswindow;
extern char currentDepth;
extern short currentplay;
extern CustomMon33 custom_mon[20];
extern short dam_type;
extern short damage;
extern PixPatHandle dark;
extern Rect dark_src_rect;
extern RGBColor darkgrey;
extern PixPatHandle darkgrey_ppat;
extern DeathQueueEntry deathq[10];
extern short deathq_count;
extern short deathq_flag;
extern short deathq_mon;
extern short defaultfont;
extern char defaultspell;
extern char delaywho;
extern char deltay;
extern char demo;
extern ControlHandle departshop;
extern short depth;
extern char development;
extern short didattack;
extern short didattack204;
extern short didattack_33;
extern short didattack_s;
extern short difficulty;
extern float diffmult;
extern CCrsrHandle dir_cursor;
extern char disarm_ok;
extern char displaytag;
extern DialogPtr dlg_4bca;
extern char doingque;
extern DoorRecord33 door_buf;
extern long door_loc;
extern DoorRec doorlist[100];
extern DoorRecord33 doors[4];
extern short dotime[6];
extern TimeEnc204 dotime204;
extern char dotime_buf[0x28];
extern short downshift;
extern char drawline_flag;
extern char dropitemprotection;
extern short dropped_cnt;
extern short dropped_count;
extern short dropped_items[20];
extern short dropped_items_33[20];
extern DialogPtr dummy;
extern DialogPtr dummyDialog;
extern DialogPtr dummy_dlg;
extern short dung3d_mode;
extern char dung_dark;
extern char dung_dir;
extern char dung_flag_95d4;
extern char dung_flag_98c8;
extern char dung_light;
extern char dung_torch;
extern long dungx;
extern long dungy;
extern short duration;
extern Enc1Rec enc1;
extern Enc2Rec enc2;
extern char enc2_group[8];
extern char enc_left;
extern char enc_mode;
extern char encountflag;
extern short enemy[12];
extern ControlHandle equipbut;
extern long errflags;
extern FILE *errfp;
extern Rect errrect;
extern long exp_dummy;
extern char explored[90][90];
extern char extra_loss_flag;
extern char extra_save33[30];
extern char extra_save_a9d2[10];
extern short extracode[5];
extern unsigned char f70d_solid2;
extern unsigned char f70e_a;
extern unsigned char f70f_b;
extern unsigned char f70f_solid;
extern unsigned char f710_base;
extern unsigned char f712_a;
extern unsigned char f712_b;
extern unsigned char f714_a;
extern unsigned char f714_b;
extern unsigned char f716_a;
extern unsigned char f716_b;
extern unsigned char f718_a;
extern unsigned char f718_b;
extern char f721_off;
extern char fastcombat_flag;
extern char fastquit;
extern char fasttrade;
extern FInfo fileinfo;
extern char filename_33[256];
extern short first_s;
extern char flag_07c1;
extern char flag_07cc;
extern char flag_2240;
extern char flag_3343;
extern char flag_3b3e;
extern char flag_3b3f;
extern char flag_3b42;
extern char flag_3c71;
extern char flag_3c72;
extern char flag_3f8a;
extern short flag_4010;
extern char flag_50e5;
extern char flag_50e9;
extern char flag_5105;
extern char flag_5197;
extern char flag_5198;
extern char flag_51a8;
extern char flag_67d2;
extern char flag_e700;
extern char flag_e74c;
extern char flag_e74d;
extern char flamestage;
extern short flashflag;
extern DialogPtr flashwindow;
extern char fled_flag;
extern long floorx;
extern long floorx204;
extern long floory;
extern long floory204;
extern short font2;
extern char forgettreasure;
extern FILE *fp;
extern FILE *fp2;
extern FILE *fp_global_33;
extern long freemem;
extern char fullcolor;
extern char fumble_disabled;
extern short fumble_idx_33;
extern short fumble_loop;
extern short fumque[20];
extern short fumtotal;
extern Boolean gAntiAliasing;
extern MenuHandle gApple;
extern char gAutoRepeat;
extern PixPatHandle gBackPat;
extern PixPatHandle gBackPat2;
extern PixMapHandle gBackPix;
extern PixPatHandle gBackPixPat;
extern GWorldPtr gBackWorld;
extern long gBaseOffset;
extern MenuHandle gBeast;
extern short gBits;
extern long gBufBytes;
extern long gBufCounter;
extern long gBufSize;
extern short gBufSizeW;
extern Channel gChan[32];
extern short gChanVol[32];
extern unsigned char *gClipTab;
extern CTabHandle gColorTable;
extern ControlHandle gCurCtrl;
extern MADSpec *gCurMusic;
extern long gCurTick;
extern short gCurTime;
extern short gCurTrackCount;
extern SndDoubleBufferHeader gDBHeader;
extern short gDriverMode;
extern char gEndReached;
extern FInfo gFInfo;
extern MenuHandle gFile;
extern PixMapHandle gFloorPix;
extern GWorldPtr gFloorWorld;
extern long gFreqBase;
extern unsigned short **gFreqTable;
extern PixMapHandle gHWallsPix;
extern GWorldPtr gHWallsWorld;
extern char gHasWaitNextEvent;
extern PixPatHandle gHilite;
extern short gInsChan[64];
extern short gInsVol[64];
extern Ptr gIntDataPtr;
extern Ptr gIntDataPtr2;
extern char gLoopMusic;
extern short gMIDIIns[32];
extern short gMIDINote[32];
extern short gMIDIRefNum;
extern short gMIDIVel[32];
extern MADMusic gMadMusic;
extern short gMadSpeed;
extern GDHandle gMainDevice;
extern PicHandle gMainPic;
extern PicHandle gMainPic1;
extern PicHandle gMainPic2;
extern MenuHandle gMapMenu;
extern short gMasterVol1;
extern short gMasterVol2;
extern long gMaxTick;
extern MenuHandle gMenu1;
extern MenuHandle gMenu145;
extern MenuHandle gMenu146;
extern MenuHandle gMenu2;
extern MenuHandle gMenu2216;
extern Handle gMenuBar;
extern long *gMixBuf16;
extern short *gMixBuf8;
extern Ptr gMixOutBuf;
extern Ptr gMixOutBuf2;
extern short gMixTracks;
extern short gMode;
extern MenuHandle gMusic;
extern Boolean gMusicEnd;
extern MenuHandle gNPC;
extern PixPatHandle gNeutral;
extern short gNumTracks;
extern MenuHandle gOptions;
extern MenuHandle gOptionsMenu;
extern short gOrderPos;
extern short gOutBits;
extern short gPL;
extern short gPartitionReader;
extern MenuHandle gParty;
extern MenuHandle gPartyMenu;
extern short gPat;
extern short gPatIdx;
extern short gPatPos;
extern short gPeriodTable[88][16];
extern PixMapHandle gPillarsPix;
extern GWorldPtr gPillarsWorld;
extern Boolean gPlayMode;
extern Player3D gPlayer;
extern char gPlaying;
extern short gQuit33;
extern Boolean gReading;
extern Boolean gRepeatMusic;
extern ControlHandle gRightCtrl;
extern long gSampleRateDiv;
extern MenuHandle gScenMenu;
extern MenuHandle gScenMenu_33;
extern short gScenRes;
extern MenuHandle gScenario;
extern PixPatHandle gShadow;
extern Handle gShopMenuBar;
extern SndChannelPtr gSndChan;
extern SndChannelPtr gSndChanDB;
extern long gSndOutRef;
extern long gSndRateFixed;
extern MenuHandle gSound;
extern MenuHandle gSpeed;
extern short gSpeedCounter;
extern EventRecord gSplashEvent;
extern Boolean gStereo;
extern short gStop204;
extern short gStop33;
extern short gStop_s;
extern short gStop_w;
extern Boolean gSysHeap;
extern short gTempo;
extern short gTempoDiv;
extern long gTickCounter;
extern long gTickDiv;
extern short gTrackPan[32];
extern short gTrackVol[32];
extern char gUseFilter;
extern char gUseSysHeap;
extern Ptr gVBLStubPtr;
extern MyVBLTask gVBLTask;
extern PixMapHandle gVWallsPix;
extern GWorldPtr gVWallsWorld;
extern Ptr gVolTable;
extern WindowPtr gWindow;
extern BitMap **gbuff;
extern BitMap **gbuff1;
extern PixMapHandle gbuff1pm;
extern PixMapHandle gbuff2pm;
extern BitMap **gbuff3d;
extern PixMapHandle gbuff3pm;
extern BitMap **gdarkPixels;
extern PicHandle gen;
extern FILE *gfp;
extern WindowPtr gitems;
extern BitMap gmaps;
extern BitMap gmaps_bm;
extern ControlHandle goitems;
extern long gold_bonus;
extern RGBColor goldcolor;
extern char gotword[256];
extern char gotword_33[40];
extern RGBColor greencolor;
extern PixPatHandle greyPat;
extern PixPatHandle grey_ppat;
extern Rect greybox;
extern PixPatHandle greypat;
extern PixPatHandle greyppat;
extern long grow_g;
extern short gshopitem;
extern BitMap **gstorePixels;
extern PixMapHandle gthePixels2;
extern BitMap **gthePixels_bm;
extern GWorldPtr gw1;
extern GWorldPtr gw2;
extern GWorldPtr gw3;
extern GWorldPtr gw4;
extern GWorldPtr gw5;
extern float hardpercent;
extern char has16Bit;
extern char hasASC;
extern char hasSndMgr3;
extern char hasStereo;
extern short has_action;
extern char head;
extern short heldover;
extern ControlHandle helms;
extern char hide;
extern char hidedesktop;
extern short hm1;
extern short hm2;
extern short hm3;
extern short hm4;
extern MonsterRec33 holdover[10];
extern short holdval;
extern char horseicon;
extern short howhard;
extern short hp1;
extern short hp2;
extern short hp3;
extern short hp4;
extern Rect iconrect33;
extern short identified;
extern char in_enc2;
extern char in_horse;
extern char inbank;
extern char inboat;
extern char inbooty_33;
extern short incombat204;
extern short incombat33;
extern short incombat_33;
extern char incombat_flag;
extern short incombat_s;
extern short incombat_w;
extern short incr_33;
extern short incr_w;
extern char indeathevent;
extern char indung33;
extern Rect info;
extern DialogPtr info2;
extern short infocombat;
extern DoorRecord infodoor;
extern Rect infosmall;
extern char innotes;
extern Boolean inscroll_b;
extern short inspell204;
extern short inspell33;
extern short inspell_33;
extern short inspell_s;
extern short inspell_w;
extern char isbeta;
extern short ischar;
extern short ischar_s;
extern Item33 item33;
extern short item_drop;
extern short item_vslarge;
extern short item_vssmall;
extern short item_weight;
extern short itemidx;
extern char iteminfo;
extern char iteminfo33;
extern ControlHandle itemsbut;
extern short itemstr_offset;
extern short itemused;
extern short itemused204;
extern short journal_idx;
extern char journal_seen[3000];
extern char journalindex2;
extern short key;
extern short key_g;
extern char keypad_flag_a89f;
extern char keypad_flag_a947;
extern unsigned char land_base_hi;
extern unsigned char land_base_lo;
extern char land_chance[8];
extern char land_look_idx;
extern unsigned char land_max_wall;
extern unsigned char land_min_wall;
extern unsigned char land_pair[8][2];
extern unsigned char land_rubble_hi;
extern unsigned char land_rubble_lo;
extern unsigned char land_solid_max;
extern unsigned char land_solid_min;
extern unsigned char land_spec_hi;
extern unsigned char land_spec_lo;
extern char land_tileset;
extern char land_tree_chance;
extern char land_tree_delta;
extern unsigned char land_tree_hi;
extern unsigned char land_tree_lo;
extern char landmap[8100];
extern char landtype33;
extern short last_power[10];
extern char last_spell[10][2];
extern char lastcaste;
extern char lastdeltax;
extern char lastdeltay;
extern char lastgame;
extern short lastkey;
extern short lastpower[10];
extern short lastshown;
extern char lastspell[10][2];
extern ControlHandle leftarrow;
extern ControlHandle leftarrowr;
extern ControlHandle leftcharacter;
extern short leftscroll;
extern short leftshift;
extern char levitate_flag;
extern char levitate_redraw;
extern short lg33;
extern short lg_33;
extern PixPatHandle light;
extern RGBColor lightgrey;
extern PixPatHandle lightgrey_ppat;
extern BitMap linebm;
extern Rect liner1;
extern Rect liner2;
extern char linex;
extern char liney;
extern Rect lookrect;
extern short lookupicontable[25][3];
extern short loop;
extern short loop_g;
extern char lowdisk;
extern char lowdiskspace;
extern char lr_party;
extern char macro;
extern char *madHeaderPtr;
extern ControlHandle magic;
extern char manualbandage;
extern char map_e808[10];
extern char map_e812[10];
extern char map_known[20];
extern Rect maprect;
extern MenuHandle maps_menu;
extern short mapshiftx;
extern short mapshifty;
extern unsigned char mapstats2[22][2];
extern BitMap maskbits;
extern WindowPtr mat;
extern short maxControlValue;
extern char maxchan;
extern long maxlevel;
extern short maxmonsters;
extern char maxsnd;
extern char md_suffix;
extern ControlHandle melee;
extern char memoryspell;
extern short memoryspell204;
extern long menuChoice;
extern short menupos[256];
extern short messageafter;
extern short middle;
extern short midi_vol[32];
extern short minControlValue;
extern MonRec33 mon33[100];
extern char mon_alive_cnt;
extern short mon_group;
extern char mon_target_idx;
extern char mon_turn_idx;
extern ControlHandle moneybut;
extern MonsterRecord33 monpick;
extern MonsterRecord204 monpick204;
extern MonRec33 monpick33;
extern char monpos33[100][2];
extern char monpos_flag;
extern MonRec2 monster2[100];
extern MonsterRecord204 monster204[100];
extern MonsterRec33 monster33[100];
extern ControlHandle monsterbut;
extern short monstercastblock;
extern short monstercasting;
extern char monsterset;
extern short monsterturn204;
extern short monsterturn_33;
extern short monsterturn_s;
extern char monsterup;
extern char monsterup_33;
extern ControlHandle movelook;
extern char multiview;
extern OSType musicFileType;
extern char music_active;
extern char music_disabled;
extern char music_off;
extern char music_on;
extern MenuHandle musicmenu;
extern char musicplaying;
extern short musictoggle[20];
extern unsigned short musictracks;
extern short musicvol;
extern char mute_a4a7;
extern Handle myMenuBar;
extern PixPatHandle myPixPat;
extern char name_extra_str[40];
extern char needdungeonupdate;
extern char needupdate_flag;
extern char no_gamma;
extern char no_moveback;
extern char noattackfriend;
extern char nodelay;
extern char nodispose;
extern char nofade;
extern char nofumble_33;
extern CCrsrHandle nokeys;
extern char nomusic;
extern PicHandle non;
extern char nosound;
extern short nospell204;
extern NoteRecord204 note204;
extern char note_buf204[0x10C];
extern char note_buf33[0x10C];
extern CCrsrHandle notecursor;
extern MonsterRec33 npc[6];
extern NpcRecord33 npc33[6];
extern char nspells[7];
extern char numchannel;
extern char numchannel33;
extern short numdropped_33;
extern char numenemy;
extern short numenemy_w;
extern short numfoes;
extern char numhandles_a49b;
extern char numitems_g;
extern short nummon204;
extern short nummon33;
extern char nummon_33;
extern short nummon_s;
extern short nummon_w;
extern short numnpc;
extern short numnpcs;
extern char numsound;
extern Ptr oldCopyBits;
extern RgnHandle oldGrayRgn;
extern short oldMBarHeight;
extern unsigned long oldflametick;
extern short oldspeed;
extern char oldspellx;
extern char oldspelly;
extern long oldtime;
extern short oldvolume;
extern PicHandle on;
extern char onlynpcs;
extern ControlHandle orderbut;
extern char orderlist[10];
extern short origvol;
extern WindowPtr otherwin_a43c;
extern DialogPtr party;
extern char party_fled;
extern char party_icon_9927;
extern char party_lost;
extern char party_pict;
extern char partyattacked_33;
extern char partyflag;
extern char partyflag_2;
extern char partyicon;
extern PicHandle pic203;
extern PicHandle picButton;
extern PicHandle picGen;
extern PicHandle picLightYellow2;
extern PicHandle pic_handle;
extern short pick;
extern RgnHandle pictbox[6];
extern short poisoned;
extern short poisoned204;
extern long pool_add[3];
extern ControlHandle poolshop;
extern short poss;
extern short poss204;
extern char pref[40];
extern char pref_buf[40];
extern char pref_c75;
extern MenuHandle prefer;
extern short prevtile[10];
extern char prevx;
extern char prevy;
extern char putup;
extern char q33[112];
extern short q_idx;
extern QueRecord que[60];
extern QueRecord33 que33[60];
extern char quest[128];
extern char quest_flag[128];
extern char quest_val;
extern char questflags[130];
extern short quetodo;
extern char quickcast_flag;
extern short quickmode;
extern Rect quickrect;
extern char quickshow;
extern unsigned char quickslot_b;
extern short quickspell;
extern QuickSpellEntry quickspells[10][10];
extern long randSeed;
extern char rand_enabled;
extern short rand_rect[20][4];
extern short rand_tiles[20];
extern short rand_xy[20][2];
extern RandLevel33 randlevel33;
extern char range[112];
extern char reRender;
extern char rec1_0b38[0x6A];
extern char rec2_0b38[0xA0];
extern long reclevel[5];
extern PixPatHandle redpat;
extern char reducesound;
extern char reducesound33;
extern long reg_check_33;
extern char reg_flag;
extern char reg_flag_33;
extern FILE *reg_fp;
extern char reg_name_buf[40];
extern char reg_name_cur[40];
extern long reg_num_33;
extern char reg_ok;
extern char reg_override;
extern long reg_serial;
extern long reg_serial_33;
extern char reg_status_33;
extern short regenerate;
extern short regenerate204;
extern short regflag;
extern long regflags;
extern Str255 regname;
extern char regname33[40];
extern char regname_33[40];
extern char regname_buf[40];
extern long regnum;
extern long regserial;
extern short reply204;
extern short reply33;
extern short reply_33;
extern short reply_s;
extern short resetvolume;
extern Rect resultrect;
extern char revertgame;
extern ControlHandle rightarrow;
extern ControlHandle rightarrowr;
extern ControlHandle rightcharacter;
extern char rotate;
extern short round_trigger;
extern short save_bonus_flag;
extern char save_buf_3000[3000];
extern char save_extra2[0x4EC];
extern short save_extra3[2];
extern char save_flag_c1;
extern short save_opts[20];
extern GDHandle savedDevice33;
extern CGrafPtr savedPort33;
extern GrafPtr savedPortGlobal;
extern short saved_a[8];
extern short saved_b[8];
extern char savemoneyflag;
extern long scen_key1_33;
extern long scen_key2_33;
extern short scen_num_33;
extern char scenario_md_num;
extern unsigned char scenario_title[256];
extern WindowPtr screen;
extern BitMap screenBits;
extern short screenHeight;
extern short screenWidth;
extern short scribing33;
extern short scribing_s;
extern short scribing_w;
extern ControlHandle search;
extern ControlHandle searchbut;
extern char secret_abort_98c9;
extern char seemless;
extern char seen[90][90];
extern char seenit;
extern long serial;
extern long serial33;
extern ControlHandle shareshop;
extern short shop;
extern char shop_counts[1000];
extern char shop_flag_a9f0;
extern short shop_inflation;
extern short shop_items[1000];
extern short shop_step;
extern PixPatHandle shopbgpat;
extern RGBColor shopcolor;
extern ControlHandle shopctl_f17e;
extern char shopdir;
extern short shopindex;
extern short shopitems[1000];
extern ControlHandle shopitemsvert;
extern short shopselection;
extern char showbleedmessage;
extern char showcast;
extern char showcaste;
extern ControlHandle showconditionbut;
extern char showdescript;
extern ControlHandle showitembut;
extern ControlHandle showitems;
extern CIconHandle showmagic;
extern char shownextroundmessage;
extern char showreg;
extern long showserial;
extern Rect showspell;
extern char showspellhelp_a4a8;
extern char site_buf[10][10];
extern Rect sizestore;
extern short skip;
extern short skip_s;
extern short skiptest;
extern SndChannelPtr sndchan[8];
extern short snderr33;
extern Handle sndhandle33[4];
extern char soundchan[4];
extern char soundoff;
extern short soundon;
extern short soundvol;
extern short specdamage;
extern short special_enc;
extern char speedmode;
extern Rect spell;
extern short spell_active_flag;
extern char spell_allow_camp;
extern char spell_bonus;
extern short spell_caste_idx;
extern short spell_cost;
extern char spell_e18;
extern char spell_e1b;
extern char spell_e1c;
extern char spell_f44;
extern char spell_f45;
extern char spell_flag;
extern short spell_lvl_idx;
extern short spell_num_idx;
extern char spellarea33[882];
extern char spelldata33[12600];
extern SpellField204 spellfield204[60];
extern SpellField33 spellfield33[20];
extern char spellinfo_queicon;
extern SpellRec spellinfo_s;
extern char spelllook1;
extern char spellmask[2][7][7];
extern Rect spellrect2;
extern Rect splash_rect_33;
extern WindowPtr splash_win_33;
extern long startinfo[5];
extern char stepdx;
extern char stepdy;
extern CCrsrHandle stop;
extern short stringindex;
extern char summon_mode;
extern char summon_side;
extern char summon_src;
extern char summonid;
extern ControlHandle supplies;
extern char suspended;
extern long swap_pending[3];
extern char swap_pending_flag;
extern ControlHandle swapbut;
extern char swapchar;
extern char target[40][2];
extern char target_g[20][2];
extern char tarindex;
extern MonsterRecord33 temp_mon;
extern short tempfield[1][90];
extern short temple_id;
extern short templecost;
extern MonsterRec33 tempmon;
extern long tempvalue;
extern short textfont204;
extern ControlHandle theControl;
extern short theItem;
extern short theMenu;
extern short thePart;
extern GrafPtr thePort;
extern Str255 theString;
extern short theshop_id[1000];
extern char theshop_num[1000];
extern char thief_mod[6];
extern short thief_tumblers;
extern short tile_base[1][3][3];
extern short tile_custom4[1][3][3];
extern short tile_flag_s;
extern short tile_road[1][3][3];
extern short tile_spec1[1][3][3];
extern short tile_spec2[1][3][3];
extern short tile_spec3[1][3][3];
extern TimeEncRecord33 timeenc;
extern Rect tiny[24];
extern short tm_yday;
extern TodoQue33 todoque33[20];
extern short todoqueindex;
extern short topshift;
extern ControlHandle torch;
extern ControlHandle torchbut;
extern long totalexp;
extern char trace[3][110];
extern char track[112];
extern short track_disable[10];
extern ControlHandle tradebut;
extern char traitorcount;
extern short treasure_data[24];
extern short treasure_exp;
extern short treasure_gems;
extern short treasure_gold;
extern short treasure_items[20];
extern short treasure_jew;
extern short ttt;
extern ControlHandle turn;
extern char turnundead_avail;
extern Tyme204 tyme204;
extern TymeStruct33 tyme33;
extern short tyme_day;
extern short tyme_yday;
extern short undead33;
extern short undead_33;
extern char undox204;
extern char undoy204;
extern char up;
extern char up_g;
extern char updatedir;
extern char use3d;
extern char usedefaultfont;
extern char usehashmarks;
extern char usenpc;
extern char usescroll;
extern char var_07d8[0x28];
extern char var_081c[3000];
extern short var_20ee;
extern char var_3560[6];
extern short var_3b48;
extern char var_41da[0x28];
extern char var_5196[0x1e];
extern char var_51a8;
extern char var_51ba[0x4EC];
extern short var_56a6[2];
extern Str255 versionstr;
extern Str255 verstr33;
extern short vibtab[64];
extern short viewdung[14];
extern char viewtype;
extern short vm1;
extern short vm2;
extern short vm3;
extern short vm4;
extern short volume;
extern short vp1;
extern short vp2;
extern short vp3;
extern short vp4;
extern short vviewdung[10];
extern ControlHandle weapons;
extern DialogPtr whichDialog;
extern short whichchar;
extern PixPatHandle whitepat;
extern short width;
extern WindowPtr win_3f58;
extern WindowPtr win_4052;
extern short winx;
extern short winx_a4c8;
extern short winy;
extern short winy_a4c6;
extern RGBColor yellowcolor_33;
extern PixPatHandle yellowpat;

extern MonsterRecord monster[100];
extern SpellField spellfield[60];
extern MCEntryPtr oldmcinfo;
extern MCEntryPtr newmcinfo;
extern LastSpellSlot lastspell33[6];

#define CHAR_EXP(idx)    (*(long *)((char *)&c[idx] + 0x44))
#define CHAR_TOGGLE(idx) (*(char *)&c[idx].pad6a2)

#define LINE_SPACING_TEXT 15
#define PREF_RES_ID 128

typedef struct {
	short delayspeed;
	short oldspeed;
	short oldvolume;
	short volume;
	char defaultspell;
	char showcast;
	char usehashmarks;
	char numchannel;
	char lastgame;
	char horseicon;
	char dropitemprotection;
	char forgettreasure;
	char fasttrade;
	char autocash;
	char autojoin;
	char autoid;
	char usedefaultfont;
	char colormenus;
	char showcaste;
	char reducesound;
	char showdescript;
	char quickshow;
	char hidedesktop;
	char manualbandage;
	char showbleedmessage;
	char shownextroundmessage;
	char auto256;
	char iteminfo;
	char autoweapswitch;
	char nomusic;
	char usenpc;
	char castonfriends;
	char allowfumble;
	char allowunique;
	short defaultfont;
	long serial;
	Str255 name_str;
	char autonote;
	char blank1;
	char blank2;
	char blank3;
	short blank4;
	short blank5;
	short blank6;
	short blank7;
	short blank8;
	short blank9;
	short blank10;
} PrefRecord33, *PrefPtr33, **PrefHandle33;

#define MON monster33
#define MON2 monster2
#define ITEM_ID      (*(short *)((char *)&item + 0x02))
#define ITEM_MAT     (*(short *)((char *)&item + 0x08))
#define ITEM_VSSMALL (*(short *)((char *)&item + 0x46))
#define ITEM_VSLARGE (*(short *)((char *)&item + 0x48))
#define ITEM_HEAT    (*(short *)((char *)&item + 0x4A))
#define ITEM_COLD    (*(short *)((char *)&item + 0x4C))
#define ITEM_ELEC    (*(short *)((char *)&item + 0x4E))
#define ITEM_VSUNDEAD (*(short *)((char *)&item + 0x50))
#define ITEM_VSDD    (*(short *)((char *)&item + 0x52))
#define ITEM_VSEVIL  (*(short *)((char *)&item + 0x54))
#define ITEM_SP3     (*(short *)((char *)&item + 0x5A))
#define ITEM_SP4     (*(short *)((char *)&item + 0x5C))
#define ITEM_SP5     (*(short *)((char *)&item + 0x5E))
#define thief        (*(ThiefRecord *)treasure_buf)
#define spellinfo2   (*(SpellInfo33 *)spellinfo)
#define monsterturn  monsterturn_33




/* Binary-truth shop availability aliases (single flag in original 68k binaries) */
#ifndef canshop
#define canshop logloaded
#endif
#ifndef shopavail
#define shopavail logloaded
#endif
#ifndef shop_s
#define shop_s shop
#endif

#endif /* REALMZ_VARIABLES_H */
