#ifndef TOUR_TA_RETURN32_H
#define TOUR_TA_RETURN32_H
#include "timer.h"
static __attribute__((noinline)) int waitPost32(int rank){
    Post32 v={rank?31:0,0,0,0};
    int choices=0,mark=0;
    for(;;){
        blank();
        // The CPU draws between blanks. Only dirty rows use the VBlank DMA.
        if(choices)dma(screen+80*240,VR(80*480),54*480);
        else if(mark)dma(screen+114*240,VR(114*480),2*480);
        int prior=v.no,shown=postMark32(v.confirm);
        int edge=postStep32(&v,rank,taButtons());
        if(rank)REG(0x54)=rankDim32(&v);
        if(edge)return edge==B?-1:v.no;
        choices=!rank&&(prior!=v.no||v.confirm==1);
        if(choices){
            fillBox(0,80,240,54,NAVY);
            taChoice32(v.no);
            soundChime(v.confirm?1936:1870,3);
        }
        mark=!rank&&shown!=postMark32(v.confirm);
        if(mark)fillBox(24+105*v.no,114,84,2,shown?NAVY:GOLD);
    }
}
#endif
