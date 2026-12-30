#pragma once
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace openswd {
// Prototype for synthetic, stable exploration checkpoints only.
// Paths must be two dedicated files in the caller's private namespace.
struct Checkpoint {
    uint32_t scene,x,y,flags;
};
class Journal {
    using Byte=unsigned char;
    static constexpr unsigned length=36;
    static void put(Byte* p,uint32_t v){
        for(unsigned i=0;i<4;i++)p[i]=Byte(v>>(8*i));
    }
    static uint32_t get(const Byte* p){
        uint32_t n=0;
        for(unsigned i=0;i<4;i++)n|=uint32_t(p[i])<<(8*i);
        return n;
    }
    static uint32_t checksum(const Byte* p){
        uint32_t h=2166136261u;
        for(unsigned i=0;i<length-4;++i)h=(h^p[i])*16777619u;
        return h;
    }
    enum State { Absent, Valid, Damaged, Foreign, IoError };
    struct Slot {
        State state=Absent;
        uint32_t sequence=0;
        Checkpoint value{};
    };
    const char* names[2];
    uint32_t dataId;
    Slot read(unsigned index)const{
        auto f=std::fopen(names[index],"rb");
        if(!f)return {errno==ENOENT?Absent:IoError};
        Byte b[length];
        bool full=std::fread(b,1,length,f)==length && std::fgetc(f)==EOF;
        bool error=std::ferror(f);
        if(std::fclose(f)||error)return {IoError};
        if(!full||checksum(b)!=get(b+32))return {Damaged};
        if(std::memcmp(b,"OSYC",4)||get(b+4)!=1||get(b+8)!=dataId)return {Foreign};
        uint32_t generation=get(b+12);
        if(!generation)return {Damaged};
        return {Valid,generation,{get(b+16),get(b+20),get(b+24),get(b+28)}};
    }
public:
    Journal(const char* a,const char* b,uint32_t fingerprint):names{a,b},dataId(fingerprint){}
    bool load(Checkpoint& out)const{
        Slot a=read(0),b=read(1);
        if(!a.sequence&&!b.sequence)return false;
        out=(b.sequence>a.sequence?b:a).value;
        return true;
    }
    bool save(const Checkpoint& s,bool stable)const{
        if(!stable||!std::strcmp(names[0],names[1]))return false;
        Slot a=read(0),b=read(1);
        if(a.state==Foreign||b.state==Foreign||a.state==IoError||b.state==IoError)return false;
        unsigned target=a.sequence>b.sequence?1:0;
        uint32_t last=target?a.sequence:b.sequence;
        if(!last && (a.state!=Absent||b.state!=Absent))return false;
        if(last==UINT32_MAX)return false;
        Byte buf[length]={'O','S','Y','C'};
        put(buf+4,1);put(buf+8,dataId);put(buf+12,last+1);
        put(buf+16,s.scene);put(buf+20,s.x);put(buf+24,s.y);put(buf+28,s.flags);
        put(buf+32,checksum(buf));
        auto f=std::fopen(names[target],"wb");
        if(!f)return false;
        bool ok=std::fwrite(buf,1,length,f)==length;
        if(std::fclose(f)||!ok)return false;
        return read(target).sequence==last+1;
    }
};
}
