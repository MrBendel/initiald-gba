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
#if defined(__arm__) && !defined(__thumb__)
#define HILL_ROM __attribute__((noinline,target("thumb"))) // 16-bit ROM bus
#else
#define HILL_ROM __attribute__((noinline))
#endif
static HILL_ROM void hillTables(void){
    hillView=frontView;hillEnd=3;
    for(int r=3;r<HILL_NEAR-1;r++){
        const Lens *l=lens[r]+(frontView?2:0);
        int d=l->tex-120; // 1/40 m beyond the 3 m level strip
        if(d<=0)break;
        hillEnd=r+1;
        int gain=l->scale*HILL_BEND*16/(frontView?62:70); // Q12, chase has 9/8
        hillRay[r].p=(u16)((l->tex*32+2)/5);
        hillRay[r].gain=(i16)(gain<32767?gain:32767);
        hillRay[r].base=(i16)(d*HILL_RISE/(d+600)*16); // Q10 of 16/1000
        hillRay[r].metres=(i16)l->tex;
    }
    for(int r=0;r<=HILL_ROWS;r++)hillLift[r]=0;
    for(int y=0;y<HILL_UP+HILL_ROWS+8;y++)hillRow[y]=(i16)((y-HILL_UP)*256);
    for(int i=1;i<64;i++)hillInv[i]=(u16)(4096/i);
}
// First set every lift, then walk the display lines upward from the near road.
// Below row HILL_FINE the lift is almost linear: take every fourth row.
static FAST void hillBend(Scan *row,const int *high,int f,int near,int mean){
    int end=hillEnd,after=0;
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
        i16 *out=hillLift+r;
        out[0]=(i16)lift;
        if(r>=HILL_FINE){
            int step=after-lift;
            out[1]=(i16)(lift+(step>>2));out[2]=(i16)(lift+(step>>1));out[3]=(i16)(lift+((3*step)>>2));
        }
        after=lift;
    }
    HillPix *a=hillPix+end;
    for(int r=end;r>=3;r--,a--){
        const Scan *o=row+r;
        a->pa=o->pa|(o->y<<14); // y is a whole texel <<8, below 1024 texels
        a->x=o->x;
    }
    int line=16*end-16,last=16*end;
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
// Lower the panorama with the road when its far end drops, so the gap shows
// the finished shoulder. Lines keep skyRows[] when the road is level or higher.
static HILL_ROM void hillSky(void){
    int drop=clamp(hillTop-3,0,HILL_DROP);
    if(drop!=hillDrop){
        hillDrop=drop;
        for(int y=0;y<160;y++)hillSkyRows[y]=(u8)(y<drop?skyRows[0]-y:skyRows[y-drop]-drop);
    }
    if(drop!=hillBankDrop[bank]){hillBankDrop[bank]=(u8)drop;skyLines33[bank]=0;}
}
static HILL_ROM void hillApply(Scan *row){
    if(hillView!=frontView)hillTables();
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
    hillBend(row,high,f,near,mean);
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
    if(r>=hillEnd*256)return 0;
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
