// Myogi, wet daylight. The bank and shoulder meet along the tree line.
// Only replace the three grass inks in each BG1 depth band. Keep the
// original forest, rock, sky, road and OBJ indices and projection.
static void wetVerge6(const u16 *p){
    if(p!=rainPal[0])return;
    volatile u16 *out=(volatile u16*)0x05000000;
    for(int bank=6;bank<=12;bank++){
        out[16*bank+7]=p[49];
        out[16*bank+8]=p[51];
        out[16*bank+9]=p[53];
    }
}
