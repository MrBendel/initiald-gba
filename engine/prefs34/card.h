#ifndef TOUR_PREFS34
#define TOUR_PREFS34
enum { OPT_MUTE34=1,OPT_REPEAT34=2,OPT_HIDE34=4,OPT_CUP34=8,OPT_NAV34=12,OPT_SIMPLE34=16,OPT_RETIRE34=32 };
static u8 options34;
// One hill choice for all cards: strength + 3 when slopes change speed.
enum { HILLS_NORMAL1,HILLS_OFF1,HILLS_STRONG1,HILLS_SPEED1=3,HILLS_CHOICES1=6 };
static u8 hills34;
// No % here: on ARMv4T the toolchain's remainder helper returns in ARM state,
// which breaks the Thumb functions in hill1/hill.h.
static inline int hillMode1(unsigned choice){return (int)(choice>=HILLS_SPEED1?choice-HILLS_SPEED1:choice);}
static inline int hillLevel1(int v){
    int k=hillMode1(hills34);
    return k==HILLS_OFF1?0:k==HILLS_STRONG1?v+(v>>1):v;
}
#endif
