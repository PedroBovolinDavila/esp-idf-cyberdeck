#include "view.h"
void welcome_view(unsigned greeting,uint32_t t){
    static const char *messages[]={"OLA!","BOAS VINDAS!","BOM TE VER!","OI, ESTRELA!"};
    mascot(18,19,0,t);
    box(35,19,90,21,0);
    rect(32,32,4,1); rect(33,31,2,1);
    label(80,26,messages[greeting%4]);
    heart(30,18+t/500%2);
    label(64,44,"APERTE QUALQUER");
    label(64,54,"BOT~O PARA ENTRAR");
    sparkle(5,51,2+t/400%2); sparkle(122,51,3-t/400%2);
}
