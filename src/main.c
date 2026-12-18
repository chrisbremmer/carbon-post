#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* CARBON POST. Night shift in the pneumatic mailworks.
 * The head of the gold tape is always its oldest step.
 * The cyan tape is an independent copy, read only once, left to right.
 */
typedef uint8_t u8;
typedef uint16_t u16;
#define INK RGB(2,3,6)
#define IVORY RGB(31,29,23)
#define FIRE RGB(31,9,6)
#define SEA RGB(8,30,27)
#define BRASS RGB(31,22,5)
static const u16 paints[] = {
    INK, RGB(4,6,10), RGB(7,11,15), IVORY,
    INK, RGB(15,9,9), RGB(24,16,12), RGB(31,26,18),
    INK, RGB(3,10,15), RGB(5,26,27), SEA,
    INK, RGB(15,6,5), FIRE, IVORY,
    INK, RGB(18,9,4), BRASS, IVORY,
    INK, RGB(3,11,10), RGB(9,24,12), IVORY,
    INK, RGB(5,9,12), RGB(15,21,22), RGB(18,24,21),
    INK, RGB(7,5,13), RGB(10,8,15), RGB(26,20,31)
};
static const u16 dyes[] = {
    INK, INK, FIRE, IVORY,
    INK, INK, RGB(3,15,20), RGB(11,31,31),
    INK, INK, BRASS, IVORY,
    INK, INK, RGB(12,24,27), IVORY
};
/* Five-bit letterpress type. Arrows occupy the last four glyphs. */
static const u8 face[][7] = {
 {0,0,0,0,0,0,0},
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,17,21,17,17,14},{4,12,4,4,4,4,14},{30,1,1,14,16,16,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14},
 {1,1,2,4,8,16,16},{0,0,0,14,0,0,0},{4,4,4,4,4,0,4},
 {0,0,0,0,0,6,6},{4,21,14,31,14,21,4},{0,0,4,14,4,0,0},
 {0,4,2,31,2,4,0},{0,4,8,31,8,4,0},{4,14,21,4,4,4,0},{4,4,4,4,21,14,4},
 {0,31,17,10,4,0,0},{31,17,27,21,17,17,31},
 {0,4,14,31,14,4,0},{0,0,0,31,17,31,0}
};
enum { CASE=64, GEAR=68, PIPE=72, PAPER=76, POOL=80, PRESS=84, SWITCH=88, DOWN=92,
       BARS=96, CLEAR=100, POST=104, STAMP=108, SPIN=112, WAVE=116, LETTER=120,
       WING=124, LOGO=128 };
/* Four-color blocks, arranged in reading order. */
static const char blocks[][257] = {
"0000000000000000"
"0222222222222220"
"0211111111111110"
"0212011111112010"
"0210011111110010"
"0211111111111110"
"0211111111111110"
"0211100000111110"
"0211122222111110"
"0211100000111110"
"0211122222111110"
"0211111111111110"
"0211111111111110"
"0111111111111110"
"0000000000000000"
"0111110011111100",

"1111000000001111"
"1100002222000011"
"1000002222000001"
"1022022222202201"
"0022222222222200"
"0002220000222000"
"0222200110022220"
"0222201221022220"
"0222201221022220"
"0111100110011110"
"0002220000222000"
"0022222222222200"
"0011022222201100"
"1000001111000001"
"1100000000000011"
"1111000000001111",

"0000000000000000"
"1111111111111111"
"1111111111111111"
"0000111100001111"
"0000000000000000"
"2222222222222222"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"0000000000000000"
"0000111100001111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"0000000000000000",

"2222222222222221"
"2333333333333331"
"2333333333333331"
"2333333333332331"
"2333333333333331"
"2333333333333331"
"2333333333333331"
"2333333333333331"
"2333333333333331"
"2333333333333331"
"2333333333333331"
"2332333333333331"
"2333333333333331"
"2333333333333331"
"2222222222222221"
"1111111111111111",

"1111111111111111"
"1122211111111121"
"1211122111112211"
"1111111222221111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111221111111111"
"1122112211111111"
"1211111122221121"
"1111111111112211"
"1111111111111111"
"1111111111111111"
"1010111101011111"
"0000000000000000",

"0000000000000000"
"0022222222222200"
"0210000000000120"
"0203333333333020"
"0203300000333020"
"0203333333333020"
"0203300003333020"
"0303333333333030"
"0330000000000330"
"0312222222222130"
"0311111111111130"
"0333333333333330"
"0221111111111220"
"0010000000000100"
"1122111111112211"
"1111222222221111",

"0000000000000000"
"0122222222222210"
"0200000000000020"
"0202222222222020"
"0202220000222020"
"0202222002222020"
"0202222222222020"
"0202220000222020"
"0202222002222020"
"0202222222222020"
"0203333333333020"
"0201111111111020"
"0200000000000020"
"0122222222222210"
"0111111111111110"
"0000000000000000",

"0000000000000000"
"0333333333333330"
"0300000000000030"
"0300000000030030"
"0300000000330030"
"0300000003300030"
"0300330033000030"
"0300033330000030"
"0300003300000030"
"0300000000000030"
"0300000000000030"
"0300000000000030"
"0333333333333330"
"0111111111111110"
"0111111111111110"
"0000000000000000",

"0000000000000000"
"0222002220022200"
"0220022200222000"
"0000000000000000"
"0021000120001200"
"0021000000001200"
"0021003333001200"
"0021030000301200"
"0021030000301200"
"0021033333301200"
"0021033003301200"
"0021033333301200"
"0000000000000000"
"0222002220022200"
"0220022200222000"
"0000000000000000",

"0000000000000000"
"0330033003300330"
"0000000000000000"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"0000000000000000"
"0330033003300330"
"0000000000000000",

"0000000000000000"
"0000222222200000"
"0022333333322000"
"0222222222222200"
"0200000000000200"
"0200000000000200"
"0222222222222200"
"0223333333332200"
"0223033333032200"
"0223300330332200"
"0223333003332200"
"0223333333332200"
"0122222222222100"
"0111111111111100"
"0002200000022000"
"0000000000000000",

"0000000000000000"
"0033033033033000"
"0333333333333300"
"0322222222222300"
"0022200022223000"
"0322203022222300"
"0320033300022300"
"0020333330023000"
"0322033300222300"
"0322030300222300"
"0022002000223000"
"0322222222222300"
"0333333333333300"
"0033033033033000"
"0000000000000000"
"0000000000000000",

"1111000000001111"
"1100220000220011"
"1000220000220001"
"1000222222220001"
"0022222222222200"
"0222220000222220"
"0022200110022200"
"0002201221022000"
"0002201221022000"
"0022200110022200"
"0222220000222220"
"0011222222221100"
"0000222222220000"
"1000110000110001"
"1100000000000011"
"1111000000001111",

"1111111111111111"
"1111111222221111"
"1211122111112211"
"1122211111111121"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1111111122221121"
"1122112211112211"
"1111221111111111"
"1111111111111111"
"1111111111111111"
"1111111111111111"
"1010111101011111"
"0000000000000000",

"0000000000000000"
"0000000000000000"
"0333333333333330"
"0303333333333030"
"0330033333300330"
"0333303333033330"
"0333330220333330"
"0333302222033330"
"0330032222330330"
"0303333223333030"
"0333333333333330"
"0333333333333330"
"0111111111111110"
"0000000000000000"
"0000000000000000"
"0000000000000000",

"0000000000000000"
"0000000000000000"
"3333333333330000"
"0333333333333000"
"0033333333333300"
"0000000033333330"
"0003333333333330"
"0000333333333333"
"0000000000033333"
"0000003333333333"
"0000000333333333"
"0000000000000000"
"0000000000000000"
"0000000000000000"
"0000000000000000"
"0000000000000000"
};
static const char courier[] =
"0000011111000000"
"0001122222110000"
"0012223322221000"
"0122233332221000"
"0122223322222100"
"0111111111111110"
"0011133333133100"
"0011333313313100"
"0111333313313100"
"1221133333331000"
"1231211111110000"
"1231122332211000"
"0111223232223100"
"0011111111111000"
"0013310013310000"
"0011110011110000";

static const char carbon[] =
"0000001111000000"
"0000013333100000"
"0000133333310000"
"0001333233331000"
"0013333233333100"
"0111111111111110"
"0011133333133100"
"0011333313313100"
"0011333313313100"
"0111333333331000"
"1222111111110000"
"0111222332221000"
"0012223223222100"
"0122232222322100"
"0133101331013310"
"0111000110001100";

static const char maps[][71]={
    "##########"
    "#####.####"
    "####.$####"
    "#S.....GM#"
    "##########"
    "##N~~P####"
    "##########",
    "##########"
    "#S..$#####"
    "#.#..###M#"
    "#...####G#"
    "###.###..#"
    "#..P#N~.##"
    "##########",
    "##########"
    "#S..##...#"
    "#.#.##.#M#"
    "#...##.###"
    "##.###G###"
    "#P.~N~..$#"
    "##########",
    "##########"
    "#S..#..GM#"
    "#.#.#.####"
    "#...#.~N##"
    "#.#.###~##"
    "#..$##P.##"
    "##########"
};

static const u8 par[] = {10,13,21,20};
static const char *const names[]={"INK RAIL","LIFT","CATWALK","REPRINT"};
static const int8_t delta[] = {0,1,-1,-10,10};
static const u8 buttons[] = {0,J_RIGHT,J_LEFT,J_UP,J_DOWN};
static u8 pixel[64], logo[256], line[20], shade[20];
static u8 screen,room,hero,twin,pad,gate,nozzle,seal,got,total,best;
static u8 tape[4],play[4],length,left,pressed,oldHero,oldTwin;
static u8 timer,bump,facing,ghostDir,spark,fx,fy,blink,beat,tempo,won;
static u8 moves,base,rept,old,tag,tagTime,fanfare;
enum { TITLE,SHIFT,HELP,ARRIVED,END };
enum { OK,LOCKED,WATER,NOCOPY,NOTAPE,TOOSOON,STAMPED,REWIND,COLLIDE,STOP };
static u8 glyph(char c) {
    if(c>='A' && c<='Z') return c-'A'+1;
    if(c>='0' && c<='9') return c-'0'+27;
    if(c=='/')return 37;
    if(c=='-')return 38;
    if(c=='!')return 39;
    if(c=='.')return 40;
    if(c=='*')return 41;
    if(c=='>')return 43;
    return 0;
}

static void pack(const char *p) {
    u8 i,j,x,y,a,b,v;
    for(i=0;i<4;i++){
        const char *part=p+(i&1)*8+(i>>1)*128;
        j=i*16;
        for(y=0;y<8;y++){
            a=b=0;
            for(x=0;x<8;x++){
                v=part[x];
                a=(a<<1)|(v&1);
                b=(b<<1)|((v>>1)&1);
            }
            pixel[j++]=a; pixel[j++]=b;
            part+=16;
        }
    }
}

static void install(void) {
    u8 i,j,x,y,c,bit;
    const char *word="CARBONPOST";
    static const u8 logoMask[]={0,16,16,16,8,8,4,4,4,2,2,1,1,1,0,0};
    for(i=0;i<sizeof(face)/7;i++){
        for(j=0;j<7;j++){
            pixel[j*2+1]=face[i][j]<<2;
            pixel[j*2]=pixel[j*2+1];
            if(i>=43 || i==41)pixel[j*2]=0;
        }
        pixel[14]=pixel[15]=0;
        set_bkg_data(i,1,pixel);
        for(j=0;j<8;j++)pixel[j*2]=0;
        if(i<41)set_bkg_data(168+i,1,pixel);
    }
    for(i=0;i<16;i++){
        pack(blocks[i]);
        set_bkg_data(CASE+4*i,4,pixel);
    }
    pack(courier); set_sprite_data(0,4,pixel);
    pack(carbon); set_sprite_data(4,4,pixel);
    pack(blocks[14]); set_sprite_data(8,4,pixel);
    for(i=0;i<4;i++){
        for(j=0;j<8;j++){
            u8 v=j==7?0:face[43+i][j]<<2;
            u8 outline=(v<<1)|(v>>1);
            if(j>0)outline|=face[43+i][j-1]<<2;
            if(j<6)outline|=face[43+i][j+1]<<2;
            pixel[2*j]=outline|v;
            pixel[2*j+1]=v;
        }
        set_sprite_data(13+i,1,pixel);
    }
    for(i=0;i<10;i++){
        c=glyph(word[i]);
        for(y=0;y<16;y++){
            u8 mask=0;
            if(y<14)mask=face[c][y>>1];
            for(x=0;x<16;x++){
                bit=logoMask[x];
                j=y*16+x;
                logo[j]='0';
                if(y>1 && logo[j-32]>'1')logo[j]='1';
                if(mask&bit)logo[j]=i<6?'3':'2';
            }
        }
        pack((const char *)logo);
        set_bkg_data(LOGO+4*i,4,pixel);
    }
}
static void block(u8 x,u8 y,u8 t,u8 p) {
    u8 f=(p&32)?1:0;
    set_bkg_tile_xy(x,y,t+f); set_bkg_tile_xy(x+1,y,t+1-f);
    set_bkg_tile_xy(x,y+1,t+2+f); set_bkg_tile_xy(x+1,y+1,t+3-f);
    VBK_REG=1;
    set_bkg_tile_xy(x,y,p); set_bkg_tile_xy(x+1,y,p);
    set_bkg_tile_xy(x,y+1,p); set_bkg_tile_xy(x+1,y+1,p);
    VBK_REG=0;
}
static void clean(void) {
    for(u8 i=0;i<20;i++){line[i]=0;shade[i]=0;}
}
static void print(u8 x,const char *s,u8 p) {
    while(*s && x<20){
        u8 g=glyph(*s++);
        line[x]=g;
        if(g && g<41 && p)line[x]=g+168;
        shade[x++]=p;
    }
}
static void row(u8 y) {
    set_bkg_tiles(0,y,20,1,line);
    set_bkg_attributes(0,y,20,1,shade);
}
static void label(u8 y,const char *s,u8 p) {
    u8 l=0;
    while(s[l])l++;
    clean(); print((20-l)>>1,s,p); row(y);
}
static void number(u8 x,u8 value) {
    line[x]=27+value/100;
    line[x+1]=27+(value/10)%10;
    line[x+2]=27+value%10;
}
static void hide_sprites_range(u8 a,u8 b){while(a<b){hide_sprite(a);a++;}}
static void blank(void) {
    HIDE_SPRITES;
    hide_sprites_range(0,40);
    fill_bkg_rect(0,0,20,18,0);
    VBK_REG=1;fill_bkg_rect(0,0,20,18,0);VBK_REG=0;
}
static void character(u8 id,u8 x,u8 y,u8 tile,u8 pal) {
    u8 flip=(pal&32)?1:0;
    for(u8 i=0;i<4;i++){
        set_sprite_tile(id+i,tile+(i^flip));
        set_sprite_prop(id+i,pal);
        move_sprite(id+i,x+(i&1)*8,y+(i>>1)*8);
    }
}
static void large(u8 x,u8 y,u8 start,u8 n,u8 color) {
    for(u8 i=0;i<n;i++)block(x+2*i,y,LOGO+(start+i)*4,color);
}
static void rails(u8 y) {
    for(u8 i=0;i<10;i++)block(i*2,y,i==0||i==9?GEAR:PIPE,6);
}

/* Tick-tock ostinato in C minor. CH1 plays the bells and footsteps. */
static const u16 notes[] = {0,1046,1205,1298,1379,1485,1547,1627,1673,1714,1767,1798,1837,1860,1881,1907};
static const u8 song[]={
    1,5,8,5, 1,6,8,0, 2,5,9,8, 2,0,6,5,
    3,7,10,7, 3,8,10,0, 4,8,10,9, 4,0,8,7,
    1,6,8,10, 1,5,8,6, 2,5,9,8, 2,6,8,0,
    3,7,10,12, 3,8,7,0, 4,9,8,7, 5,7,6,5
};
static void ding(u8 note,u8 volume,u8 sweep) {
    u16 f=notes[note];
    NR10_REG=sweep; NR11_REG=0x80; NR12_REG=volume;
    NR13_REG=(u8)f; NR14_REG=0x80|(f>>8);
}
static void rattle(u8 vol,u8 pitch) {
    NR41_REG=0;NR42_REG=vol;NR43_REG=pitch;NR44_REG=0x80;
}
static void music(void) {
    if(fanfare){
        fanfare--;
        if(fanfare==20)ding(12,0x93,0);
        if(fanfare==14)ding(13,0x93,0);
        if(fanfare==8)ding(15,0xa4,0);
    }
    if(tempo) {tempo--;return;}
    u16 f=notes[song[beat]];
    tempo=(beat&1)?9:12;
    if(f){
        NR21_REG=(beat&3)?0x40:0x80;
        NR22_REG=(beat&3)?0x32:0x54;
        NR23_REG=(u8)f;NR24_REG=0x80|(f>>8);
    }
    if((beat&7)==4)rattle(0x31,0x23);
    if((beat&3)==2)rattle(0x21,0x13);
    if(screen==TITLE || screen==END){
        if((beat&7)==0)ding(song[beat]+6,0x63,0);
        if((beat&7)==3)ding(song[beat-1]+3,0x42,0);
        if((beat&7)==6)ding(song[beat],0x42,0);
    }
    beat=(beat+1)&63;
}
static u8 ink(u8 p) {return maps[room][p]=='N'||maps[room][p]=='~';}
static u8 xPos(u8 p){return (p%10)*16+8;}
static u8 yPos(u8 p){return (p/10)*16+32;}
static void cell(u8 p) {
    u8 t=PAPER,c=1,x=p%10,y=p/10;
    switch(maps[room][p]){
    case '#':
        if(!(y%6)) {t=(x==1||x==8)?GEAR:PIPE;c=6;}
        else if(!x||x==9){t=(y==3)?GEAR:CASE;c=6;}
        else { t=(x+y)%3?CASE:GEAR; c=room==2?7:0; }
        if(t==GEAR && (blink&16))t=SPIN;
        break;
    case 'M':t=POST;c=5;break;
    case '$':if(!got){t=STAMP;c=4;}break;
    case 'G':t=pressed?CLEAR:BARS;c=pressed?5:3;break;
    case 'P':t=pressed?DOWN:SWITCH;c=pressed?5:4;break;
    case 'N':t=PRESS;c=2;break;
    case '~':t=(blink&16)?WAVE:POOL;c=2;break;
    }
    block(x*2,2+y*2,t,c);
}
static void status(void) {
    clean();
    line[0]=28+room;print(1,"/4",6);print(4,names[room],0);
    line[13]=41;shade[13]=got?4:6;line[14]=27+total+got;
    number(17,moves);
    row(0);clean();
    print(0,"WALK",4);print(10,"COPY",2);
    for(u8 i=0;i<4;i++){
        line[5+i]=i<length?tape[i]+42:42;
        shade[5+i]=i<length?4:6;
        line[15+i]=i<left?play[i]+42:42;
        shade[15+i]=i<left?2:6;
    }
    row(1);
}
static void advice(const char *a,const char *b,u8 color) {
    label(16,a,color);label(17,b,0);
}
static void hints(void) {
    switch(tag){
    case LOCKED:
        if(!room && left)advice("LOCKED - STEP BACK","LET COPY REACH PAD",3);
        else advice("LOCKED","HOLD THE GOLD PAD",3);
        return;
    case WATER:advice("INK IS COPY ONLY","B ON DRY LAND",2);return;
    case NOCOPY:advice("NO COPY YET","A PRINTS YOUR WALK",3);return;
    case NOTAPE:advice("WALK FIRST","A COPIES 4 STEPS",4);return;
    case TOOSOON:advice("COPY STILL WET","MOVE IT ONTO LAND",2);return;
    case STAMPED:advice("STAMP COLLECTED!","DELIVER TO KEEP IT",4);return;
    case REWIND:advice("ROUTE RESET","START FOR HELP",4);return;
    case COLLIDE:advice("BOTH ON SAME TILE","WALK APART FIRST",2);return;
    case STOP:advice("COPY HIT A WALL","ONE STEP USED",3);return;
    }
    if(pressed && twin==pad){
        if(room==3 && hero%10<5)advice("TAKE THE HIGH ROAD","A REPRINTS THE COPY",2);
        else advice("GATE OPEN","REACH GREEN MAILBOX",5);
        return;
    }
    if(twin && ink(twin) && !left){advice("COPY OUT OF STEPS","A PRINTS A NEW ONE",4);return;}
    if(hero==pad && twin && !ink(twin)){advice("B SWAP HERE","LEAVE COPY ON PAD",2);return;}
    if(!room){
        if(!twin){
            if(length>=3 && tape[0]==1 && tape[1]==1 && tape[2]==1)
                advice("A PRINT YOUR WALK","AT THE BLUE PRESS",2);
            else advice("WALK RIGHT 3 STEPS","THEN PRESS A",4);
        }
        else if(!left)advice("NEED 3 RIGHT STEPS","SELECT TO RETRY",4);
        else if(hero==36)advice("STEP BACK OR UP","LET COPY REACH PAD",2);
        else advice("MOVE TO RUN COPY","AIM FOR GOLD PAD",2);
    }
    else if(room==1){
        if(!twin)advice("COPY TWO RIGHTS","WALK TO THE PAD",4);
        else if(!ink(twin))advice("B SWAPS PLACES","TRY IT ON THE PAD",2);
        else advice("WALK TO RUN COPY","LAND IT ON PAPER",2);
    }
    else if(room==2)advice("CROSS THE INK","SWAP FROM THE PAD",2);
    else if(hero%10>=5 && hero/10==5)advice("LOWER BALCONY","B TO SWAP BACK",4);
    else if(hero%10>=5)advice("SEND A SECOND COPY","DOWN TO THE PAD",2);
    else if(!twin || ink(twin))advice("FIND THE HIGH ROAD","A CAN PRINT AGAIN",4);
    else if(twin/10==5)advice("LOWER BALCONY","AIM FOR HIGH ROAD",4);
    else advice("B TO HIGH ROAD","THEN PRINT AGAIN",2);
}
static void note(u8 what) {tag=what;tagTime=70;hints();}
static void draw(void) {
    HIDE_SPRITES;
    hide_sprites_range(0,40);
    for(u8 p=0;p<70;p++)cell(p);
    status();hints();
    SHOW_SPRITES;
}
static void startRoom(void) {
    screen=SHIFT; got=pressed=timer=bump=twin=left=length=tag=spark=facing=ghostDir=0;
    moves=base;
    for(u8 i=0;i<70;i++){
        switch(maps[room][i]){
        case 'S':hero=i;break;case 'N':nozzle=i;break;
        case 'P':pad=i;break;case 'G':gate=i;break;case '$':seal=i;break;
        }
    }
    draw();
}
static void title(void) {
    blank();screen=TITLE;
    rails(0);rails(16);
    label(2,"NIGHT MAIL SERVICE",6);
    large(4,4,0,6,3);large(6,6,6,4,2);
    block(4,6,LETTER,3);block(14,6,LETTER,3);
    block(7,10,WING,2);block(9,10,LETTER,3);block(11,10,WING,34);
    for(u8 i=0;i<3;i++){
        block(0,4+2*i,CASE,0);block(18,4+2*i,CASE,0);
    }
    block(0,10,GEAR,0);block(18,10,GEAR,0);
    label(13,"A  START SHIFT",4);
    label(14,"START  FIELD GUIDE",0);
    SHOW_SPRITES;
}
static void guide(void) {
    blank();screen=HELP;
    label(0,"FIELD GUIDE",4);
    label(2,"WALK TO RECORD",0);
    label(3,"THE LAST 4 STEPS",0);
    label(5,"A PRINT AT PRESS",2);
    label(6,"EACH STEP PLAYS ONE",0);
    label(7,"WALLS USE COPY MOVES",0);
    label(9,"B SWAP ON DRY LAND",2);
    label(10,"HOLD PAD FOR GATE",0);
    label(11,"REACH GREEN MAILBOX",5);
    label(13,"4 STAMPS IN 64",4);
    label(14,"TURNS FOR GOLD",4);
    label(16,"SELECT RETRY ROOM",0);
    label(17,"START RETURN",2);
}
static void finish(void) {
    blank();screen=END;
    rails(0); rails(16);
    label(2,"NIGHT SHIFT OVER",6);
    label(4,"4 LETTERS SENT!",5);
    fanfare=26;
    for(u8 i=0;i<4;i++)block(6+2*i,6,i<total?STAMP:CASE,i<total?4:6);
    clean(); print(3,"TURNS",6);number(9,moves);print(13,"/64",4);row(9);
    won=total==4 && moves<=64;
    if(total==4 && (!best || best>moves))best=moves;
    if(won)label(11,"* GOLD POSTMARK *",4);
    else if(total==4)label(11,"SILVER POSTMARK",2);
    else label(11,"FIND ALL 4 STAMPS",4);
    if(best){
        clean();print(3,"BEST FULL",0);number(13,best);row(12);
    }
    label(14,"A  NEW SHIFT",2);
}
static u8 destination(u8 p,u8 d) {
    u8 n=p+delta[d];
    if(maps[room][n]=='#'||(n==gate && !pressed))return p;
    return n;
}
static void burst(u8 p) {
    fx=xPos(p); fy=yPos(p); spark=11;
}
static void commitTurn(void) {
    u8 open=hero==pad||twin==pad;
    if(open!=pressed){
        pressed=open;
        cell(pad);cell(gate);
        if(open){ding(13,0xb3,0x16);burst(gate);}
        else rattle(0x71,0x47);
    }
    if(moves<255)moves++;
    if(!got && hero==seal){
        got=1;cell(seal);burst(hero);ding(15,0xb4,0);tag=STAMPED;
    }
    status();
    if(maps[room][hero]=='M'){
        screen=ARRIVED; timer=0; total+=got;tagTime=0;
        burst(hero);ding(11,0xc3,0);fanfare=26;
        clean();
        print(0,got?"STAMPED!":"SENT!",got?4:5);
        print(9,"PAR",6);
        number(13,moves-base);
        print(16,"/",6);
        line[17]=27+par[room]/10;
        line[18]=27+par[room]%10;
        row(16);
        label(17,"A NEXT   B RETRY",0);
    }
    else {tagTime=56;hints();}
}
static void failure(u8 what) {
    ding(1,0x82,0x24);
    if(what)note(what);
}
static void printCopy(void) {
    if(!length){failure(NOTAPE);return;}
    twin=nozzle;left=length;ghostDir=0;tag=0;timer=0;
    for(u8 i=0;i<left;i++)play[i]=tape[i];
    burst(twin);ding(6,0xa3,0x16);rattle(0x53,0x32);
    commitTurn();
}
static void swap(void) {
    if(!twin){failure(NOCOPY);return;}
    if(ink(twin)){failure(TOOSOON);return;}
    if(twin==hero){failure(COLLIDE);return;}
    u8 tmp=hero;hero=twin;twin=tmp;
    tmp=facing;facing=ghostDir;ghostDir=tmp;
    tag=0;timer=0;burst(hero);ding(15,0xb3,0x25);
    commitTurn();
}
static void walk(u8 d) {
    u8 n=destination(hero,d);
    if(d<=2)facing=d==2?32:0;
    if(n==hero||ink(n)){
        bump=5;failure(ink(n)?WATER:(hero+delta[d]==gate?LOCKED:OK));return;
    }
    oldHero=hero;oldTwin=twin;hero=n;timer=4;tag=0;
    rattle(0x51,0x43);
    if(left){
        if(play[0]<=2)ghostDir=play[0]==2?32:0;
        twin=destination(twin,play[0]);
        if(twin==oldTwin)tag=STOP;
        for(u8 i=1;i<left;i++)play[i-1]=play[i];
        left--;
    }
    if(length==4){
        for(u8 i=0;i<3;i++)tape[i]=tape[i+1];
        length--;
    }
    tape[length++]=d;
    commitTurn();
}
static u8 glide(u8 now,u8 before) {
    if(now>before)return now-4*timer;
    if(now<before)return now+4*timer;
    return now;
}
static void animate(void) {
    u8 x=xPos(hero),y=yPos(hero);
    if(timer){x=glide(x,xPos(oldHero));y=glide(y,yPos(oldHero))-2;}
    if(bump){x+=(bump&1)?1:-1;bump--;}
    character(0,x,y-(timer?0:(blink>>5)&1),0,facing);
    if(twin && twin!=hero){
        x=xPos(twin);y=yPos(twin);
        if(timer){x=glide(x,xPos(oldTwin));y=glide(y,yPos(oldTwin));}
        character(4,x,y-((blink>>4)&1),4,1+ghostDir);
    }else hide_sprites_range(4,8);
    if(timer)timer--;
    /* Blink the next tape arrow over its destination. A blocked
     * move leaves the copy in place and consumes the instruction. */
    if(twin && left && screen==SHIFT && !(blink&16)){
        u8 d=play[0];
        u8 n=destination(twin,d);
        set_sprite_tile(12,12+d);
        set_sprite_prop(12,n==twin?0:1);
        move_sprite(12,xPos(n)+4,n==twin?yPos(n)-6:yPos(n)+4);
    }else hide_sprite(12);
    if(hero==pad || twin==pad){
        set_sprite_tile(13,12);
        set_sprite_prop(13,2);
        move_sprite(13,xPos(pad)+4,yPos(pad)-6-((blink>>4)&1));
    }else hide_sprite(13);
    if(spark){
        spark--;
        for(u8 i=0;i<4;i++){
            u8 a=8+i;
            set_sprite_tile(a,12); set_sprite_prop(a,i&1?3:2);
            move_sprite(a,fx+4+((i&1)?14-spark:spark-14),fy+4+((i&2)?12-spark:spark-12));
        }
    }else hide_sprites_range(8,12);
    if((blink&15)==0){
        cell(1);cell(8);cell(61);cell(68);cell(30);cell(39);
        set_bkg_palette_entry(2,2,(blink&16)?RGB(5,26,27):RGB(5,24,25));
    }
    if(tag && tagTime && !--tagTime){tag=0;hints();}
}
static void nextRoom(void) {
    base=moves;room++;
    if(room==4)finish();
    else startRoom();
}
static void newGame(void) {
    room=total=base=0; startRoom();ding(11,0x92,0);
}
static void step(u8 held,u8 hit) {
    if(screen==TITLE){
        character(0,80,81-((blink>>4)&1),0,0);
        if(!(blink&31)){
            label(13,"A  START SHIFT",blink&32?4:2);
            block(0,10,blink&32?GEAR:SPIN,0);block(18,10,blink&32?GEAR:SPIN,0);
        }
        for(u8 i=0;i<4;i++){
            set_sprite_tile(i+4,12);
            set_sprite_prop(i+4,i&1?1:2);
            move_sprite(i+4,36+20*i+(i>1?29:0),108-((blink/2+13*i)&31));
        }
        if(hit&J_START){room=255;guide();}
        else if(hit&J_A)newGame();
        return;
    }
    if(screen==END){
        if(hit&(J_A|J_START))newGame();
        return;
    }
    if(screen==HELP){
        if(hit&(J_START|J_B|J_A)){
            if(room==255)title();
            else {screen=SHIFT;draw();}
        }else if(room<4 && (hit&J_SELECT))startRoom();
        return;
    }
    if(screen==ARRIVED){
        if(hit&J_A){nextRoom();return;}
        if(hit&(J_B|J_SELECT)){total-=got;startRoom();return;}
        animate();return;
    }
    if(hit&J_SELECT){
        startRoom();note(REWIND);ding(10,0x82,0x26);return;
    }
    if(hit&J_START){guide();return;}
    if(hit&J_A)printCopy();
    else if(hit&J_B)swap();
    else {
        if(!(held&15))rept=0;
        else if((hit&15)||!rept){
            for(u8 d=1;d<=4;d++)if(held&buttons[d]){walk(d);break;}
            rept=(hit&15)?15:10;
        }else rept--;
    }
    animate();
}
void main(void) {
    DISPLAY_OFF;
    cpu_fast();
    set_bkg_palette(0,8,paints); set_sprite_palette(0,4,dyes);
    install();
    for(u8 i=0;i<16;i++)pixel[i]=0;
    pixel[1]=pixel[3]=pixel[11]=pixel[13]=16;
    pixel[5]=pixel[9]=56;pixel[7]=254;pixel[6]=56;
    set_sprite_data(12,1,pixel);
    title(); SHOW_BKG; DISPLAY_ON;
    NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
    while(1){
        vsync();blink++;music();
        u8 held=joypad();
        step(held,held&~old);old=held;
    }
}
