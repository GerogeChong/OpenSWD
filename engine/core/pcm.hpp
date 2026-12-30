#pragma once
#include "resources.hpp"
#include <algorithm>

// Stereo signed 16-bit PCM. Positions and the exclusive loop end count frames.
struct PcmStream {
    FILE* file=nullptr;
    char io[4096]{};
    unsigned pos=0, loopStart=0, loopEnd=0;
    bool paused=false;
    void close() {
        if(file) std::fclose(file);
        file=nullptr;
    }
    bool open(const Assets& assets,const char* name,unsigned start,unsigned end,unsigned first=0) {
        close();
        if(start>=end || first>=end) return false;
        file=assets.open(name);
        if(!file) return false;
        std::setvbuf(file,io,_IOFBF,sizeof(io));
        loopStart=start;
        loopEnd=end;
        pos=first;
        paused=false;
        if(first && std::fseek(file,first*4L,SEEK_SET)) close();
        return file!=nullptr;
    }
    unsigned read(void* dest,unsigned frames) {
        if(!file || paused || !frames) return 0;
        if(pos==loopEnd) {
            if(std::fseek(file,loopStart*4L,SEEK_SET)) {close();return 0;}
            pos=loopStart;
        }
        unsigned n=std::min(frames,loopEnd-pos);
        if(std::fread(dest,4,n,file)!=n) {close();return 0;}
        pos+=n;
        return n;
    }
};
