#pragma once
#include "resources.hpp"
#include <algorithm>
#include <cstring>
#include <climits>

namespace openswd {
// Owned file, borrowed data never escapes a page fill. All offsets in bytes.
template<unsigned block>
class PageReader {
    static_assert(block>0);
    struct Page { uint32_t start=UINT32_MAX; unsigned char bytes[block]; };
    Page pages[2]{};
    FILE* file=nullptr;
    uint32_t length=0;
public:
    unsigned reads=0;
    PageReader()=default;
    ~PageReader(){ close(); }
    PageReader(const PageReader&)=delete;
    PageReader& operator=(const PageReader&)=delete;
    void close(){
        if(file)std::fclose(file);
        file=nullptr;
        length=reads=0;
        for(auto& page:pages)page.start=UINT32_MAX;
    }
    bool open(const Assets& root,const char* name){
        close();
        file=root.open(name);
        if(!file)return false;
        std::setvbuf(file,nullptr,_IONBF,0);
        if(std::fseek(file,0,SEEK_END)!=0){close();return false;}
        long n=std::ftell(file);
        if(n<=0 || n>INT32_MAX){close();return false;}
        length=static_cast<uint32_t>(n);
        return true;
    }
    uint32_t size()const{return length;}
    bool copy(uint32_t pos,void* dest,uint32_t n){
        if(!file || !dest || pos>length || n>length-pos)return false;
        auto* target=static_cast<unsigned char*>(dest);
        while(n){
            uint32_t offset=pos%block,base=pos-offset;
            Page& p=pages[(base/block)%2];
            if(p.start!=base){
                p.start=UINT32_MAX;
                auto amount=std::min<uint32_t>(length-base,block);
                if(std::fseek(file,static_cast<long>(base),SEEK_SET) ||
                   std::fread(p.bytes,1,amount,file)!=amount)return false;
                p.start=base;
                ++reads;
            }
            auto step=std::min<uint32_t>(block-offset,n);
            std::memcpy(target,p.bytes+offset,step);
            target+=step;pos+=step;n-=step;
        }
        return true;
    }
    bool word(uint32_t pos,uint16_t& value){
        uint8_t b[2];
        if(!copy(pos,b,2))return false;
        value=uint16_t(b[0]|(b[1]<<8));
        return true;
    }
    bool number(uint32_t pos,uint32_t& value){
        uint8_t b[4];
        if(!copy(pos,b,4))return false;
        value=uint32_t(b[0])|(uint32_t(b[1])<<8)|(uint32_t(b[2])<<16)|(uint32_t(b[3])<<24);
        return true;
    }
};
using Reader=PageReader<4096>;
static_assert(sizeof(Reader)<8256);
}
