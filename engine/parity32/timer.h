#ifndef TOUR_TA_STEPS32_H
#define TOUR_TA_STEPS32_H
// Only the entry and exit animations advance on their own.
typedef struct { int fade,confirm,no,pending; } Post32;
static inline int rankDim32(const Post32 *v){
    // 30-level source ramp, rounded to the LCD's 16 darkening steps.
    int n=v->confirm>1?v->confirm-2:v->fade;
    return (clamp(n,0,30)*16+15)/30;
}
static inline int postStep32(Post32 *v,int rank,int hit){
    if(!v->confirm&&(hit&B))return B; // GBA page history
    if(rank){
        if(v->fade>0)--v->fade;
        if(v->confirm){
            // Last exit fade step doubles as the first settled frame.
            if(++v->confirm>33)return A;
        }else{
            // Latch a tap during fade-in. It can advance just this page.
            if(hit&(A|START))v->pending=1;
            if(v->fade<=1&&v->pending)v->confirm=1;
        }
    }else if(v->confirm){
        if(++v->confirm>41)return A;
    }else{
        if(hit&(LEFT|UP))v->no=0;
        if(hit&(RIGHT|DOWN))v->no=1;
        if(hit&(A|START))v->confirm=1;
    }
    return 0;
}
// original_legend_choice.cpp hides the selected mark when frame&6 is zero.
static inline int postMark32(int confirm){
    return confirm>0&&((confirm-1)&6);
}
#endif
