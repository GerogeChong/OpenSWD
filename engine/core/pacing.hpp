#pragma once
#include <cstdint>
#include <algorithm>
#include "controls.hpp"

namespace story4 {
// One clock for both models. Catch up after a slow frame, never after a load
// or resume. A button edge sampled between ticks belongs to exactly one tick.
struct FrameClock {
    std::uint64_t last=0,credit=0;
    alley::Input pending{};
    void collect(const alley::Input& k){
        pending.dx=k.dx;pending.dy=k.dy;
        pending.menu|=k.menu;pending.action|=k.action;
        pending.confirm|=k.confirm;pending.cancel|=k.cancel;
        pending.zoomIn|=k.zoomIn;pending.zoomOut|=k.zoomOut;
        pending.quickSave|=k.quickSave;
        if(k.tapX>=0){pending.tapX=k.tapX;pending.tapY=k.tapY;}
    }
    alley::Input take(){
        auto k=pending;pending={};pending.dx=k.dx;pending.dy=k.dy;return k;
    }
    int advance(std::uint64_t now,unsigned hz,bool loading){
        auto elapsed=now-last;
        bool restart=!last || elapsed>hz/4;
        last=now;
        if(loading){credit=0;return 0;}
        credit=restart?hz:credit+elapsed*60;
        unsigned n=credit/hz;
        credit%=hz;
        return std::min(n,4u);
    }
};
struct FrameMeter {
    unsigned since=0,shown=0,fps=0;
    bool started=false;
    void record(unsigned ms,bool complete){
        if(!started){started=true;since=ms;return;}
        if(complete)++shown;
        unsigned duration=ms-since;
        if(duration>=1000){
            fps=(1000*shown+duration/2)/duration;
            since=ms;shown=0;
        }
    }
};
}
