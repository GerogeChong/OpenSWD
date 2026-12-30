#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>

// The platform owns the backing allocation and its lifetime.
struct Pool {
    unsigned char* base;
    size_t capacity, used=0;
    void* take(size_t bytes) {
        if(!base || !bytes || used>capacity || bytes>capacity-used) return nullptr;
        const size_t pad=(128-bytes%128)%128;
        if(pad>capacity-used-bytes) return nullptr;
        void* out=base+used;
        used+=bytes+pad;
        return out;
    }
};

struct Assets {
    const char* root;
    FILE* open(const char* name) const {
        char path[1024];
        int n=std::snprintf(path,sizeof(path),"%s/%s",root,name);
        return n>0 && size_t(n)<sizeof(path) ? std::fopen(path,"rb") : nullptr;
    }
    bool load(const char* name,void* dest,size_t bytes) const {
        FILE* f=open(name);
        if(!f) return false;
        bool ok=std::fread(dest,1,bytes,f)==bytes && std::fgetc(f)==EOF && !std::ferror(f);
        std::fclose(f);
        return ok;
    }
};
