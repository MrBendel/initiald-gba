#ifndef HILL_FEEL_H
#define HILL_FEEL_H
// Display-only extras for the chase view: rail sparks and brake glow.
// They keep their own random numbers and never touch the race state.
// Dry races leave OBJ tiles 352..383 unused. The full Myogi bird sheet covers
// them in daylight, but ends at tile 499. Wet races have no spare tiles.
enum { SPARKS1=12, SPARK_LIFE1=16, FEEL_TILE1=352, FEEL_TILE_BIRDS1=500, GLOW_TILE1=8 };
typedef struct {i16 x,y;signed char vx,vy;u8 age;} Spark1; // x,y Q4 pixels
static Spark1 spark1[SPARKS1];
static unsigned sparkSeed1=1;
static int sparkFrame1,sparkNext1,feelTile1,sparkTicks1; // ticks until all are out
static HILL_ROM void feelUpload1(void){
    // Bank 13: 6 red, 7 orange, 8 yellow, in every course and at night.
    // Then two leaves, a far leaf and a firefly.
    static const u32 dots[6][8]={
        {0,0,0x00080000,0x00888000,0x00887000,0x00077000,0,0},
        {0,0,0,0x00080000,0x00077000,0,0,0},
        {0,0x00770000,0x00777000,0x00677700,0x00067700,0x00006670,0,0},
        {0,0,0x00000700,0x00778870,0x07888700,0x00077000,0,0},
        {0,0,0,0x00077000,0x00067000,0,0,0},
        {0,0,0x00070000,0x00788000,0x00088700,0x00007000,0,0}};
    for(int i=0;i<SPARKS1;i++)spark1[i].age=SPARK_LIFE1;
    feelTile1=sparkTicks1=0;
    if(ROAD_WET)return;
    feelTile1=courseId<2 && !night && !BATTLE && !ghost31Available()?FEEL_TILE_BIRDS1:FEEL_TILE1;
    volatile u32 *out=(volatile u32*)VR(0x10000+feelTile1*32);
    for(int i=0;i<48;i++)*out++=dots[i>>3][i&7];
    if(!night)return;
    // 32x16 half ellipse, dithered. The other half is the same tiles flipped.
    out=(volatile u32*)VR(0x10000+(feelTile1+GLOW_TILE1)*32);
    for(int t=0;t<8;t++)for(int y=0;y<8;y++){
        u32 bits=0;
        for(int x=0;x<8;x++){
            int px=(t&3)*8+x,py=(t>>2)*8+y;
            int far=px*px+4*py*py; // 32 px wide, 16 px deep
            int on=far<256?(px+py)&1:far<620?!((px&1)|((py+(px>>1))&1)):0;
            if(on)bits|=6u<<(4*x);
        }
        *out++=bits;
    }
}
// Falling leaves by day, fireflies beside the road by night. Each belongs to a
// point on the course and repeats every 16 m, so it passes with the scenery.
// Solo races only. Position follows place() and the bent road.
enum { LEAVES1=6, LEAF_SPAN1=16*4096 };
static HILL_ROM void leafDraw1(void){
    static unsigned clock;
    if(!feelTile1 || (state!=RUN && state!=COUNT))return;
    if(state==RUN || !(tick&1))clock++;
    // Headlights leave little time. Akagi (4, 5) has none to spare at night.
    if(night && (courseId>>1==2 || (LINE>=115 && LINE<160)))return;
    for(int i=0;i<LEAVES1 && items<120;i++){
        int gap=(i*(LEAF_SPAN1/LEAVES1)-car.s)&(LEAF_SPAN1-1);
        if(gap<2*4096)continue;
        unsigned seed=(unsigned)((car.s+gap)>>12)*40503u;
        seed^=seed>>7;
        unsigned phase=clock+(seed&255);
        int idx=(gap>>10)+12;
        int ra=frontView?depth[idx][2]:mix(depth[idx][0],depth[idx][1]);
        int rb=frontView?depth[idx+1][2]:mix(depth[idx+1][0],depth[idx+1][1]);
        int r=ra+(((rb-ra)*(gap&1023))>>10);
        if(r<768)continue;
        int row=horizon+1+(r>>8);
        if(row>=158)continue;
        int pixels=visualScale[row-VERGE_TOP]; // Q8 pixels per metre
        int side=(int)(seed>>8&1023)-512,high,tile; // Q7 metres, then Q7 height
        if(night){
            if((phase&127)>80)continue;
            side+=side<0?-560:560;
            high=70+(int)(seed>>4&63)+(sines[phase&255]>>4);
            side+=sines[(phase*2+64)&255]>>3;
            tile=5;
        }else{
            int fall=(int)(phase*2&511);
            side+=side<0?-420:420; // beside the lanes, clear of the road ahead
            high=448-((fall*448)>>9);
            side+=sines[(phase*5)&255]>>2;
            tile=pixels<8*256?4:2+(phase>>4&1);
        }
        int x=(visualX[row-VERGE_TOP]+((side*pixels)>>7))>>8;
        int y=row-hillShift(r)-((high*pixels)>>15);
        if((unsigned)x>=240 || y<0)continue;
        Obj *o=obj+items++;
        o->a=(y-4)&255;
        o->b=((x-4)&511)|((phase>>5&1)<<12);
        o->c=0xd400|(feelTile1+tile);
    }
}
static HILL_ROM void feelDraw1(void){
    if(!feelTile1 || frontView || state!=RUN)return;
    int glow=night && (autoBrake || (key&B));
    if(!glow && !sparkTicks1 && !car.wall)return;
    int d=(angle-192)&255;
    int rx=carX-((sines[d]*41)>>8),ry=carY+((sines[(d+64)&255]*25)>>8);
    int step=car.frames!=sparkFrame1;
    sparkFrame1=car.frames;
    if(step && sparkTicks1)sparkTicks1--;
    if(step && car.wall && car.v>30*256){
        int side=car.x>0?1:-1,burst=hillRace1?(sparkTicks1?!(car.frames&7):3):sparkTicks1?2:6; // more on the first touch
        sparkTicks1=SPARK_LIFE1;
        for(int n=0;n<burst;n++){
            sparkSeed1=sparkSeed1*1103515245u+12345u;
            unsigned q=sparkSeed1>>16;
            Spark1 *p=spark1+sparkNext1;
            if(++sparkNext1==SPARKS1)sparkNext1=0;
            p->x=(i16)((rx+side*(31+(int)(q&3)))*16);
            p->y=(i16)((ry-8-(int)(q>>2&7))*16);
            p->vx=(signed char)(side*((int)(q>>5&31)-4)); // outward, clear of the car
            p->vy=(signed char)(-(int)(6+(q>>10&31)));
            p->age=0;
        }
    }
    if(sparkTicks1)for(int i=0;i<SPARKS1;i++){
        Spark1 *p=spark1+i;
        if(p->age>=SPARK_LIFE1)continue;
        if(step){p->x+=p->vx;p->y+=p->vy;p->vy+=4;p->age++;}
        int x=p->x>>4,y=p->y>>4;
        if((unsigned)x>=240 || (unsigned)y>=160 || items>=126)continue;
        Obj *o=obj+items++;
        o->a=(y-4)&255;o->b=(x-4)&511;
        o->c=0xd400|(feelTile1+(p->age>7));
    }
    if(glow && items<125){
        int y=ry+4;
        for(int half=0;half<2;half++){
            Obj *o=obj+items++;
            o->a=0x4000|(y&255);
            o->b=0x8000|(half?0:0x1000)|((rx-(half?0:32))&511);
            o->c=0xd400|(feelTile1+GLOW_TILE1);
        }
    }
}
#endif
