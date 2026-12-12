#pragma once
#include "model.h"
#include <mmsystem.h>

class Audio {
    using Wave=std::vector<BYTE>;
    Wave samples[3][2];
public:
    static void amplify(Wave& wave,int gain){
        for(size_t i=44;i+1<wave.size();i+=2){
            short value;
            memcpy(&value,&wave[i],2);
            value=short(std::clamp(int(value)*gain,-32768,32767));
            memcpy(&wave[i],&value,2);
        }
    }
    bool load(){
        for(int on=0;on<2;++on){
            auto res=FindResourceW(nullptr,MAKEINTRESOURCEW(on?102:103),RT_RCDATA);
            if(!res||SizeofResource(nullptr,res)!=30764)return false;
            auto raw=static_cast<const BYTE*>(LockResource(LoadResource(nullptr,res)));
            if(!raw||memcmp(raw,"RIFF",4)||memcmp(raw+8,"WAVEfmt ",8)||memcmp(raw+36,"data",4)
               ||raw[20]!=1||raw[22]!=1||raw[34]!=16)return false;
            for(int i=0;i<3;++i){
                auto& wave=samples[i][on];
                wave.assign(raw,raw+30764);
                if(i)amplify(wave,1<<i);
            }
        }
        return true;
    }
    const Wave& data(int volume,bool on)const{return samples[volume-1][on];}
    bool play(int volume,bool on){
        if(!volume)return PlaySoundW(nullptr,nullptr,0)!=0;
        auto& wave=data(volume,on);
        return !wave.empty()&&PlaySoundW(reinterpret_cast<LPCWSTR>(wave.data()),nullptr,
            SND_ASYNC|SND_NODEFAULT|SND_MEMORY);
    }
    ~Audio(){play(0,false);}
};
