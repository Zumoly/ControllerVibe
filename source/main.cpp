#define TESLA_INIT_IMPL
#include <tesla.hpp>
#include <sys/stat.h>
#include "engine.hpp"
using namespace tsl::elm;
static bool dirty=false,available=false;
static bool mounted, saved=true;
#define FILEPATH "sdmc:/config/ControllerVibe/settings.txt"
static void save(){
    dirty=false; saved=false;
    if(!mounted) return;
    if(auto f=fopen(FILEPATH,"w")){
        bool ok=fprintf(f,"%08x %d %x\n",cfg.mask,cfg.strength,cfg.targets)>0;
        saved=fclose(f)==0 && ok;
    }
}
// One fixed-size request, acknowledged after the worker changes state.
static bool background(bool enable){
    Handle session;
    if(R_FAILED(svcConnectToNamedPort(&session,Port)))return false;
    HipcMetadata m{};m.type=4;m.num_data_words=4;
    auto w=hipcMakeRequest(armGetTls(),m).data_words;
    w[0]=Magic;w[1]=enable?cfg.mask:0;w[2]=cfg.strength;w[3]=cfg.targets;
    Result rc=svcSendSyncRequest(session);
    svcCloseHandle(session);
    if(R_FAILED(rc))return false;
    auto reply=hipcParseResponse(armGetTls());
    return reply.num_data_words==1 && reply.data_words[0]==Magic;
}
static MenuKeys menuKeys;
class Menu:public tsl::Gui {
    ListItem *intensity,*test;
    void adjust(int value){
        value=std::clamp(value,0,100);
        if(value==cfg.strength)return;
        cfg.strength=value;
        intensity->setValue(std::to_string(cfg.strength)+"%");
        dirty=true;preview=true;
    }
public:
    Element* createUI() override{
        auto frame=new OverlayFrame("ControllerVibe","1.1.1   /   + Hide   /   - Overlays");
        auto list=new List();
        auto toggle=[list](const char* name,int bit){
            auto t=new ToggleListItem(name,cfg.on(bit));
            t->setStateChangedListener([bit](bool enabled){
                if(enabled) cfg.mask|=1u<<bit;
                else cfg.mask&=~(1u<<bit);
                save();
            });
            list->addItem(t);
        };
        toggle("Vibration",18);
        intensity=new ListItem("Intensity  ZL / ZR",std::to_string(cfg.strength)+"%");
        intensity->setClickListener([this](u64 k){
            if(!(k&HidNpadButton_A)) return false;
            adjust(cfg.strength>=100?0:cfg.strength+5);return true;
        });
        list->addItem(intensity);
        test=new ListItem("Test vibration");
        test->setClickListener([](u64 k){if(!(k&HidNpadButton_A))return false;preview=true;return true;});
        list->addItem(test);
        auto quit=new ListItem("Stop and exit", "Hold -");
        quit->setClickListener([](u64 k){if(!(k&HidNpadButton_A))return false;tsl::Overlay::get()->close();return true;});
        list->addItem(quit);
        list->addItem(new ListItem("Background",available?"Ready":"Offline"));
        list->addItem(new CategoryHeader("Controllers"));
        auto target=[list](const std::string& name,unsigned slot){
            auto t=new ToggleListItem(name,cfg.selected(slot));
            t->setStateChangedListener([slot](bool enabled){
                cfg.select(slot,enabled);
                save();
            });
            list->addItem(t);
        };
        target("Attached Joy-Cons",8);
        for(unsigned i=0;i<8;i++)target("Player "+std::to_string(i+1),i);
        list->addItem(new CategoryHeader("Input groups"));
        toggle("Stick movement",19);toggle("D-pad",20);toggle("Buttons",21);
        list->addItem(new CategoryHeader("Stick movement"));
        toggle("Left stick",16);toggle("Right stick",17);
        list->addItem(new CategoryHeader("D-pad directions"));
        toggle("Up",13);toggle("Down",15);toggle("Left",12);toggle("Right",14);
        list->addItem(new CategoryHeader("Buttons"));
        const char *names[]={"A","B","X","Y","Left stick click","Right stick click","L","R","ZL","ZR","Plus","Minus"};
        for(int i=0;i<12;i++)toggle(names[i],i);
        list->addItem(new CategoryHeader("Joy-Con rails"));
        toggle("Left SL",24);toggle("Left SR",25);toggle("Right SL",26);toggle("Right SR",27);
        frame->setContent(list);return frame;
    }
    bool handleInput(u64 down,u64 held,const HidTouchState&,HidAnalogStickState,HidAnalogStickState) override{
        const u64 keys=down|held;
        switch(menuKeys.read(millis(),down&HidNpadButton_Minus,held&HidNpadButton_Minus,
                             keys&(HidNpadButton_ZL|HidNpadButton_Left),
                             keys&(HidNpadButton_ZR|HidNpadButton_Right),down&HidNpadButton_Plus)){
            case MenuKeys::Hide: tsl::Overlay::get()->hide();break;
            case MenuKeys::Back:
                if(dirty)save();
                for(auto& p:pads)p.stop();
                available=background(true);
                if(!available && cfg.on(18) && cfg.strength) {
                    tsl::Overlay::get()->hide();break;
                }
                tsl::setNextOverlay("sdmc:/switch/.overlays/ovlmenu.ovl","ovlmenu.ovl");
                tsl::Overlay::get()->close();break;
            case MenuKeys::Close: tsl::Overlay::get()->close();break;
            case MenuKeys::Less: adjust(cfg.strength-5);break;
            case MenuKeys::More: adjust(cfg.strength+5);break;
            default:
                if(dirty&&!menuKeys.direction)save();
                return menuKeys.tracking||menuKeys.direction;
        }
        return true;
    }
    void update() override{
        bool any=pump(true),error=false;
        for(auto& p:pads) error|=p.retry>millis();
        test->setValue(!saved?"SD error":!any?"No target":error?"HID error":!cfg.on(18)||!cfg.strength?"Muted":"");
    }
};
class ControllerVibe:public tsl::Overlay {
public:
    void onHide() override{if(dirty)save();}
    void onShow() override{menuKeys={};}
    void initServices() override{
        initPads();
        available=background(false);
        mounted=R_SUCCEEDED(fsdevMountSdmc());
        if(!mounted){saved=false;return;}
        mkdir("sdmc:/config",0777);mkdir("sdmc:/config/ControllerVibe",0777);
        auto f=fopen(FILEPATH,"r");
        if(!f) f=fopen("sdmc:/config/PulseNX/settings.txt","r");
        if(f){
            unsigned mask,targets=0x1ff;int level;
            if(fscanf(f,"%x %d %x",&mask,&level,&targets)>=2&&level>=0&&level<=100) cfg={mask,level,targets&0x1ff};
            fclose(f);
        }
    }
    u64 idle() override{
        bool any=pump(false);
        if(!cfg.on(18)||!cfg.strength)return UINT64_MAX;
        return any?8000000:100000000;
    }
    void exitServices() override{
        if(dirty)save();
        for(auto& p:pads)p.stop();
        if(mounted)fsdevUnmountDevice("sdmc");
    }
    std::unique_ptr<tsl::Gui> loadInitialGui() override{return initially<Menu>();}
};
int main(int argc,char**argv){return tsl::loop<ControllerVibe,tsl::impl::LaunchFlags::None>(argc,argv);}
