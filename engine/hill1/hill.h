#ifndef HILL1_H
#define HILL1_H
// PROTOTYPE. Bend the finished flat road vertically. Each far display line
// picks the flat row that a car on the height profile would see there.
// visualX, visualScale and the other per-row tables stay in FLAT rows, so
// gameplay and sprite scale are untouched. Only final screen Y moves.
// Rows count from horizon+1. Road nearer than 3 m is never bent.
#ifndef HILL_FINE
#define HILL_FINE 20  // row where the fine sampling ends, a multiple of 4
#endif
#ifndef HILL_BEND
#define HILL_BEND 5   // gain on local dips and crests, 1 = real size
#endif
#ifndef HILL_RISE
#define HILL_RISE 170 // far-field pixels per 100% of average grade ahead
#endif
typedef struct {u16 p; i16 gain,base,metres;} HillRay; // p Q8 metres
static HillRay hillRay[HILL_NEAR];
static u16 hillInv[64];
typedef struct {u32 pa;int x;} HillPix; // flat rows, y texel in the top 10 bits
static HillPix hillPix[HILL_NEAR] __attribute__((section(".data.hill")));
static i16 hillLift[HILL_ROWS+1];        // Q4 pixels, positive up, by flat row
static int hillView=-1,hillEnd;
static u8 hillKept;
// On the way down the camera rises and tips forward, to look over the roof.
// A higher eye stretches the whole flat road by one factor from the horizon.
#ifndef HILL_EYE
#define HILL_EYE 67   // Q8, 26% higher
#endif
#ifndef HILL_SINK
#define HILL_SINK 10  // rival races have no time for more road: 10 rows, no tip
#endif
#ifndef HILL_PITCH
#define HILL_PITCH 8  // rows the horizon moves up
#endif
enum { HILL_FOOT=65 }; // the player's wheels, rows below the horizon
static int hillLook,hillEye,hillEyeInv; // Q12 0..1, and the Q8 stretch now in use
#ifndef HILL_KEEP
#define HILL_KEEP (pending<=0)
#endif
static u8 hillRace1; // set when a rival race starts
static inline int hillMakeView(void){return frontView+2*hillMode1(hills34);}
static HILL_ROM void hillTables(void){
    hillView=hillMakeView();hillEnd=3;hillEye=hillLook=0;
    for(int r=3;r<HILL_NEAR-1;r++){
        const Lens *l=lens[r]+(frontView?2:0);
        int d=l->tex-120; // 1/40 m beyond the 3 m level strip
        if(d<=0)break;
        hillEnd=r+1;
        int gain=hillLevel1(l->scale*HILL_BEND*16)/(frontView?62:70); // Q12, chase has 9/8
        hillRay[r].p=(u16)((l->tex*32+2)/5);
        hillRay[r].gain=(i16)(gain<32767?gain:32767);
        hillRay[r].base=(i16)(hillLevel1(d*HILL_RISE/(d+600))*16); // Q10 of 16/1000
        hillRay[r].metres=(i16)l->tex;
    }
    for(int r=0;r<=HILL_ROWS;r++)hillLift[r]=0;
    for(int y=0;y<HILL_UP+HILL_ROWS+8;y++)hillRow[y]=(i16)((y-HILL_UP)*256);
    for(int i=1;i<64;i++)hillInv[i]=(u16)(4096/i);
}
// Set every lift. Below row HILL_FINE it is almost linear: take every fourth row.
static HILL_ROM void hillLifts(const int *high,int f,int near,int mean){
    int end=hillEnd,eye=frontView?0:(hillLook*(hillRace1?HILL_SINK*256/HILL_FOOT:HILL_EYE))>>12,after;
    if(eye!=hillEye){
        hillEye=eye;
        // 65536/(1+eye) as a series: no division helper in Thumb code.
        hillEyeInv=65536-256*eye+eye*eye-((eye*eye*eye*(256-eye))>>16);
        for(int r=HILL_NEAR-3;r<=HILL_ROWS;r++)hillLift[r]=(i16)(-(r*eye)>>4);
    }
    after=-(HILL_NEAR*eye)>>4;
    for(int r=(HILL_NEAR-4);r>=3;r-=r>HILL_FINE?4:1){
        int lift=0;
        if(r<end){
            const HillRay *h=hillRay+r;
            int p=f+h->p;
            const int *at=high+(p>>9);
            int e=at[0]+(((at[1]-at[0])*(p&511))>>9)-((near*h->metres)>>8);
            lift=((e*h->gain)>>12)+((mean*h->base)>>10);
            if(lift>256)lift=256;
            if(lift<-288)lift=-288;
        }
        lift-=(r*eye)>>4;
        i16 *out=hillLift+r;
        out[0]=(i16)lift;
        if(r>=HILL_FINE){
            int step=after-lift;
            out[1]=(i16)(lift+(step>>2));out[2]=(i16)(lift+(step>>1));out[3]=(i16)(lift+((3*step)>>2));
        }
        after=lift;
    }
}
// Walk the display lines: the stretched near road from the bottom up, in
// place, then the bent road above it from a copy.
static FAST void hillBend(Scan *row,int bottom){
    static int was;
    int end=hillEnd,eye=hillEye;
    HillPix *a=hillPix+end;
    for(int r=end;r>=3;r--,a--){
        const Scan *o=row+r;
        a->pa=o->pa|(o->y<<14); // y is a whole texel <<8, below 1024 texels
        a->x=o->x;
    }
    int last=16*end-hillLift[end],line=(last-1)&~15;
    if(eye|was){
        was=eye;
        int inv=hillEyeInv,at=bottom*inv;
        i16 *map=hillRow+HILL_UP+bottom;
        for(int y=bottom;y>line>>4;y--,at-=inv){
            const Scan *n=row+(at>>16);
            int part=(at>>8)&255;
            Scan *o=row+y;
            u32 tex=n->y;
            *map--=(i16)(at>>8);
            o->pa=n->pa+(((int)(n[1].pa-n->pa)*part)>>8);
            o->x=n->x+(((int)(n[1].x-n->x)*part)>>8);
            o->y=tex;
        }
    }
    a=hillPix+end;
    unsigned pa1=a->pa&0x3fffff;
    int x1=a->x;
    for(int r=end-1;r>=3;r--){
        int y=16*r-hillLift[r];
        a--;
        unsigned word=a->pa,pa=word&0x3fffff;
        int x=a->x;
        if(line>=y){
            int gap=last-y,inv=gap<64?hillInv[gap]:64;
            int dpa=(int)(pa1-pa),dx=x1-x;
            Scan *o=row+(line>>4);
            i16 *map=hillRow+HILL_UP+(line>>4);
            do{
                int part=((line-y)*inv)>>4;
                if(part>255)part=255;
                *map--=(i16)(r*256+part);
                o->pa=pa+((dpa*part)>>8);
                o->x=(u32)(x+((dx*part)>>8));
                o->y=(word>>22)<<8;
                o--;
                line-=16;
            }while(line>=y);
        }
        if(y<last)last=y;
        pa1=pa;x1=x;
    }
    hillTop=(line>>4)+1;
}
static HILL_ROM int hillPitch1(void){return hillRace1?0:(hillLook*HILL_PITCH+2048)>>12;}
// Lower the panorama with the road when its far end drops, so the gap shows
// the finished shoulder. Lines keep skyRows[] when the road is level or higher.
static HILL_ROM void hillSky(void){
    int drop=clamp(hillTop-3,0,HILL_DROP);
    hillLook+=((frontView?0:(drop<10?drop:10)*410)-hillLook)>>4;
    hillSink=(hillEye*HILL_FOOT+128)>>8;
    carY+=hillSink; // project() has just set it from the horizon
    if(drop!=hillDrop){
        hillDrop=drop;
        for(int y=0;y<160;y++)hillSkyRows[y]=(u8)(y<drop?skyRows[0]-y:skyRows[y-drop]-drop);
    }
    if(drop!=hillBankDrop[bank]){hillBankDrop[bank]=(u8)drop;skyLines33[bank]=0;}
}
static HILL_ROM void hillApply(Scan *row){
    // Heights change slowly. Keep them for one frame while the panorama
    // does its heavier half, unless the view or the car has jumped.
    static int station;
    int view=hillMakeView();
    if(hillMode1(hills34)==HILLS_OFF1){
        if(hillView!=view){hillTables();hillTop=3;}
        hillSky();
        return;
    }
    int moved=car.s-station;
    if(hillView==view && HILL_KEEP && moved>=0 && moved<2*4096 && !hillKept){
        hillKept=1;
        hillBend(row,158-horizon);
        for(int y=-HILL_UP;y<hillTop;y++){row[y].pa=row[y].x=row[y].y=0;hillRow[y+HILL_UP]=0;}
        hillSky();
        return;
    }
    hillKept=0;station=car.s;
    if(hillView!=view)hillTables();
    // Height in 1/1000 m every 2 m, relative to the car.
    int high[HILL_STEPS+2],m=car.s>>12,f=(car.s&8191)>>4,sum=0;
    m&=~1;
    const Route *g=route+m;
    int room=(ROAD_END-m)>>1;
    for(int k=0;k<HILL_STEPS+2;k++){
        high[k]=sum;
        sum-=2*g->grade;
        if(k<room)g+=2;
    }
    int here=(high[1]*f)>>9;
    for(int k=0;k<HILL_STEPS+2;k++)high[k]-=here;
    // Mean slopes over the next 8 m (Q8 per 1/40 m) and 32 m.
    int near=(high[4]+(((high[5]-high[4])*f)>>9))*256/320;
    int mean=(high[16]+(((high[17]-high[16])*f)>>9))>>5;
    hillLifts(high,f,near,mean);
    hillBend(row,158-horizon);
    for(int y=-HILL_UP;y<hillTop;y++){row[y].pa=row[y].x=row[y].y=0;hillRow[y+HILL_UP]=0;}
    hillSky();
}
static FAST int hillShift(int r){ // Q8 flat row to whole pixels
    int k=clamp(r>>8,3,HILL_ROWS-1);
    int a=hillLift[k];
    return (a+(((hillLift[k+1]-a)*(r&255))>>8)+8)>>4;
}
// Q8 pixels for a car. Beyond a crest it rides on the visible road line
// instead of sinking through the nearer surface.
static HILL_ROM int hillCar(int r){
    if(r>=hillEnd*256)return -((r*hillEye)>>8);
    if(r<768)r=768;
    int k=r>>8,a=hillLift[k];
    int y=r-(a*16+(((hillLift[k+1]-a)*(r&255))>>4));
    int top=y;
    for(int j=k+1;j<=hillEnd;j++){
        int near=j*256-hillLift[j]*16;
        if(near<top)top=near;
    }
    return r-top;
}
#endif
