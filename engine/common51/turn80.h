#ifndef TOUR_TURN80_H
#define TOUR_TURN80_H
// One slot is 360/256 degrees. Chase poses run from 0 to 52.
// Decide from the last submitted pose, never from a camera preview
// that might have been held back. Reset on actor/camera discontinuity.
static inline int track80(int previous,int target){
    int delta=target-previous;
    if(delta>=-2 && delta<=2)return target;
    int toward=(previous>32 && delta<0)||(previous<20 && delta>0);
    int n=(delta>3 || delta< -3 || toward)?3:2;
    return previous+(delta>0?n:-n);
}
#endif
