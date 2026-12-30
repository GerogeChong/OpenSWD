#pragma once
#include <stdint.h>

// One 44,800-byte block per frame, 15 fps. Both 200x224 halves are already
// in 8x8 Morton order. Alternate cache slots so the GPU never sees half a frame.
struct Cinema {
    uint16_t words[22400];
    int id=0,frame=-1,pair=0;
    static uint16_t mix(unsigned a,unsigned b){
        unsigned r=(2*(a>>11)+(b>>11)+1)/3;
        unsigned g=(2*((a>>5)&63)+((b>>5)&63)+1)/3;
        unsigned v=(2*(a&31)+(b&31)+1)/3;
        return uint16_t((r<<11)|(g<<5)|v);
    }
    static void decode(const uint16_t* src,uint16_t* out){
        for(int y=0;y<28;++y){
            auto dst=out+y*32*64;
            for(int i=0;i<25*4;++i,src+=4){
                const uint16_t palette[]={src[0],mix(src[0],src[1]),mix(src[1],src[0]),src[1]};
                unsigned bits=src[2]|(unsigned(src[3])<<16);
                for(int j=0;j<16;++j,bits>>=2)*dst++=palette[bits&3];
            }
        }
    }
};
