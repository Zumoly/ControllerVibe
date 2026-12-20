#pragma once
#include <switch.h>
#include "feedback.hpp"
static Settings cfg;
static bool preview;
constexpr u32 Magic=0x43564232;
constexpr const char* Port="cvibe";
static uint64_t millis(){return armTicksToNs(armGetSystemTick())/1000000;}
struct Controller {
    PadState pad{};
    unsigned slot=0;
    HidNpadIdType id{};
    HidVibrationDeviceHandle handles[2]{};
    Feedback effect{};
    uint32_t style=0;
    int count=0,last=0;
    uint64_t retry=0;
    bool send(int level){
        float a=level/100.f;
        HidVibrationValue v{a,160.f,a*.65f,320.f};
        bool ok=true;
        for(int i=0;i<count;i++) if(R_FAILED(hidSendVibrationValue(handles[i],&v))) ok=false;
        return ok;
    }
    void stop(){
        if(last) send(0);
        last=count=0;retry=0;effect={};
    }
    bool poll(uint64_t now,bool menu){
        padUpdate(&pad);
        uint32_t current=padGetStyleSet(&pad)&HidNpadStyleSet_NpadStandard;
        if(current!=style){stop();style=current;}
        if(!style) return false;
        const bool attached=slot==8 || (style&HidNpadStyleTag_NpadHandheld) || padIsHandheld(&pad);
        if(!cfg.selected(attached?8:slot)){
            if(count||effect.until)stop();
            return false;
        }
        for(int i=0;i<2;i++){
            auto p=padGetStickPos(&pad,i);
            effect.stick(i,menu?0:p.x,menu?0:p.y);
        }
        int level=effect.tick(cfg,now,menu?0:padGetButtonsDown(&pad),preview);
        if(level==last || now<retry) return true;
        if(!count){
            int n=(style&HidNpadStyleSet_NpadFullCtrl)?2:1;
            Result rc=hidInitializeVibrationDevices(handles,n,id,(HidNpadStyleTag)style);
            if(R_FAILED(rc)&&n==2){
                n=1;rc=hidInitializeVibrationDevices(handles,n,id,(HidNpadStyleTag)style);
            }
            if(R_FAILED(rc)){retry=now+1000;return true;}
            count=n;
        }
        if(send(level)) last=level;
        else {send(0);count=last=0;retry=now+500;}
        return true;
    }
};
static Controller pads[9];
static bool pump(bool menu){
    bool any=false;
    auto now=millis();
    for(auto& p:pads) any|=p.poll(now,menu);
    preview=false;
    return any;
}
static void initPads(){
        for(int i=0;i<9;i++){
            auto& p=pads[i];p.slot=i;p.id=i==8?HidNpadIdType_Handheld:(HidNpadIdType)i;
            padInitialize(&p.pad,p.id);
        }
}
