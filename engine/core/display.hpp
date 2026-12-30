#pragma once
#include <cstdint>

enum class Surface { World, Panel };
enum class Format { RGB565, RGBA4 };
constexpr int worldWidth=400, panelWidth=320, screenHeight=240;
using Color=std::uint32_t;
constexpr Color rgba(unsigned r,unsigned g,unsigned b,unsigned a) {
    return r|(g<<8)|(b<<16)|(a<<24);
}

// Single-screen ports may fit either surface into any available rectangle.
// The same viewport must be used for rendering and pointer conversion.
struct Viewport {
    int x,y,w,h;
    static Viewport fit(Surface s,int width,int height) {
        const int sw=s==Surface::World?worldWidth:panelWidth;
        if(width<=0 || height<=0) return {};
        int w=width,h=height;
        if(width*screenHeight>height*sw) w=height*sw/screenHeight;
        else h=width*screenHeight/sw;
        return {(width-w)/2,(height-h)/2,w,h};
    }
    bool panelPoint(int px,int py,int& tx,int& ty) const {
        if(px<x || px>=x+w || py<y || py>=y+h) return false;
        tx=(px-x)*panelWidth/w;
        ty=(py-y)*screenHeight/h;
        return true;
    }
};
