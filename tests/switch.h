#pragma once
#include <stdint.h>
using u32=uint32_t;
using Result=int;
using HidNpadIdType=int;
using HidNpadStyleTag=int;
using HidVibrationDeviceHandle=int;
struct HidVibrationValue {float a,b,c,d;};
struct Stick{int x,y;};
struct PadState{int style,down;Stick stick;};
constexpr int HidNpadIdType_Handheld=32,HidNpadStyleTag_NpadHandheld=2,HidNpadStyleSet_NpadFullCtrl=7,HidNpadStyleSet_NpadStandard=31;
static float motor[9];
static int calls[9];
static uint64_t tick;
uint64_t armTicksToNs(uint64_t t){return t*1000000;}
uint64_t armGetSystemTick(){return tick;}
bool R_FAILED(int rc){return rc!=0;}
void padInitialize(PadState*p,int id){p->style=id==32?2:1;}
void padUpdate(PadState*){}
int padGetStyleSet(PadState*p){return p->style;}
bool padIsHandheld(PadState*p){return p->style==2;}
Stick padGetStickPos(PadState*p,int){return p->stick;}
int padGetButtonsDown(PadState*p){return p->down;}
int hidInitializeVibrationDevices(int*h,int n,int id,int){while(n)h[--n]=id==32?8:id;return 0;}
int hidSendVibrationValue(int h,HidVibrationValue*v){motor[h]=v->a;calls[h]++;return 0;}
