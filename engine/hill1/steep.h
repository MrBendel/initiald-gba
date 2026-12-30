#ifndef HILL_STEEP_H
#define HILL_STEEP_H
// Yellow warning signs on the left shoulder before a long steep slope, for
// solo races. Tiles 384..407 belong to the rival car, which is absent there.
// Daytime Myogi needs them for its birds.
#include "steep_art.h"
enum { STEEP_TILE1=384, STEEP_MAX1=12 };
static u16 steepAt1[STEEP_MAX1]; // metre, top bit set for a climb
static u8 steepCount1;
static HILL_ROM void steepLoad1(void){
    steepCount1=0;
    if(BATTLE || vs29.active || (courseId<2 && !night && !rainMode))return;
    dma(steepArt1,VR(0x10000+STEEP_TILE1*32),sizeof(steepArt1));
    int inside=0,next=80;
    for(int m=80;m<ROAD_END-120 && steepCount1<STEEP_MAX1;m+=16){
        int sum=0;
        for(int i=0;i<64;i+=8)sum+=route[m+i].grade;
        int mean=sum/8,way=mean<0?-1:1;
        if(mag(mean)<62)inside=0;
        else if(mag(mean)>=82 && inside!=way){
            inside=way;
            if(m<next)continue;
            next=m+400;
            steepAt1[steepCount1++]=(u16)((m-24)|(way<0?0x8000:0));
        }
    }
}
static HILL_ROM void steepObj1(int x,int y,int size,int shape,int tile,int flip,int rate){
    int half=size>>1,w=shape?4:half;
    if(x<=-w || x>=240+w || y<=-half || y>=160+half || items>=120)return;
    int mat=rate?rate+(flip?15:0):0;
    Obj *o=obj+items++;
    o->a=((y-half)&255)|(shape?0x8000:0)|(mat?256:0);
    o->b=((x-w)&511)|((shape?(size==32):(size==32?2:1))<<14)|(mat?mat<<9:flip?0x1000:0);
    o->c=0xd400|(STEEP_TILE1+tile);
}
static HILL_ROM void steepDraw1(void){
    for(int i=0;i<steepCount1;i++){
        int at=steepAt1[i]&0x7fff,gap=at*4096-car.s;
        if(gap<(frontView?4096:-2*4096) || gap>=70*4096)continue;
        int idx=(gap>>10)+12;
        int ra=frontView?depth[idx][2]:mix(depth[idx][0],depth[idx][1]);
        int rb=frontView?depth[idx+1][2]:mix(depth[idx+1][0],depth[idx+1][1]);
        int r=ra+(((rb-ra)*(gap&1023))>>10);
        if(r<768)continue;
        int row=horizon+1+(r>>8);
        if(row>=158)continue;
        int pixels=visualScale[row-VERGE_TOP]; // Q8 pixels per metre
        int size=((frontView?pixels:(pixels*228)>>8)*435)>>16; // 1.7 m
        if(size<6)continue;
        int full=size>16?32:16;
        if(size>32)size=32;
        int rate=clamp(((full-size)*32)/full,0,15);
        int pos=-edges[at].l-3700;
        int x=(visualX[row-VERGE_TOP]+(int)(((long long)pos*pixels)>>12)+128)>>8;
        int foot=row+1-hillShift(r);
        steepObj1(x,foot-size-(size>>1)+1,full,0,full==32?0:16,steepAt1[i]>>15,rate);
        steepObj1(x,foot-(size>>1),full,1,20,0,rate);
    }
}
#endif
