#pragma once
#include <stdint.h>
struct Settings {
    // bits 16/17 represent analog movement. 18..21 gate master and groups.
    uint32_t mask=0x0f3fffff;
    int strength=50;
    unsigned targets=0x1ff;
    bool selected(unsigned slot) const {return slot<9&&(targets&(1u<<slot));}
    void select(unsigned slot,bool enabled){
        if(slot>=9)return;
        if(enabled)targets|=1u<<slot;
        else targets&=~(1u<<slot);
    }
    bool on(int bit) const {return mask & (1u<<bit);}
    uint32_t buttons() const {
        return mask & ((on(20)?0xf000u:0u)|(on(21)?0xf000fffu:0u));
    }
};
struct Feedback {
    uint64_t until=0;
    bool moving[2]={};
    void stick(int i,int x,int y){
        int threshold=moving[i]?5200:7200;
        moving[i]=int64_t(x)*x+int64_t(y)*y>threshold*threshold;
    }
    int tick(const Settings& s,uint64_t ms,uint32_t down,bool preview=false){
        if(preview) until=ms+180;
        if(!s.on(18)||!s.strength){until=0;return 0;}
        if(down&s.buttons() && until<ms+55) until=ms+55;
        if(ms<until) return s.strength;
        if(s.on(19)&&((moving[0]&&s.on(16))||(moving[1]&&s.on(17))))
            return s.strength*3/5;
        return 0;
    }
};
struct MenuKeys {
    enum Action { None,Hide,Back,Close,Less,More };
    bool tracking=false;
    uint64_t start=0,repeatAt=0;
    int direction=0;
    Action read(uint64_t now,bool down,bool held,bool less,bool more,bool plus=false){
        if(plus){*this={};return Hide;}
        if(down&&!tracking){tracking=true;start=now;}
        if(tracking){
            direction=0;
            bool longPress=now-start>=700;
            if(held&&!longPress)return None;
            tracking=false;
            return longPress?Close:Back;
        }
        int next=int(more)-int(less);
        if(!next){direction=0;return None;}
        if(next==direction && now<repeatAt)return None;
        repeatAt=now+(next==direction?90:320);
        direction=next;
        return next<0?Less:More;
    }
};
