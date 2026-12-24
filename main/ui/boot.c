#include "view.h"
void boot_view(uint32_t t){
    sky(t);
    mascot(64,17+t/260%2,1,t);
    for(int i=0;i<4;i++){
        int x=26+i*10+(i>1?45:0);
        if(t>i*900) heart(x,26+(i%2)*5);
        else sparkle(x,29+(i%2)*5,1+(t/240+i)%3);
    }
    box(12,41,104,9,0);
    for(int i=0;i<20;i++)
        if(t*20>=i*BOOT_MS) rect(15+5*i,43,4,5);
    label(64,54,"CARREGANDO...");
}
