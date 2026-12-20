#include "engine.hpp"
extern "C" {
u32 __nx_applet_type=AppletType_None;
extern char *fake_heap_start,*fake_heap_end;
void __libnx_initheap(){
    static char heap[0x10000] __attribute__((aligned(0x1000)));
    fake_heap_start=heap;fake_heap_end=heap+sizeof(heap);
}
void __appInit(){}
void __appExit(){}
}
static bool ready=false;
static bool prepare(){
    if(ready)return true;
    if(R_FAILED(smInitialize()))return false;
    if(R_SUCCEEDED(setsysInitialize())){
        SetSysFirmwareVersion fw{};
        if(R_SUCCEEDED(setsysGetFirmwareVersion(&fw)))
            hosversionSet(MAKEHOSVERSION(fw.major,fw.minor,fw.micro));
        setsysExit();
    }
    Result rc=hidInitialize();
    smExit();
    if(R_FAILED(rc))return false;
    // The overlay has already configured the system Npad input resource.
    initPads();
    ready=true;
    return true;
}
static void request(Handle client){
    s32 index;
    auto tls=armGetTls();
    __builtin_memset(tls,0,0x100);
    if(R_FAILED(svcReplyAndReceive(&index,&client,1,INVALID_HANDLE,50000000)))return;
    auto header=(HipcHeader*)tls;
    if(header->has_special_header || header->num_send_statics || header->num_send_buffers ||
       header->num_recv_buffers || header->num_exch_buffers || header->num_data_words!=4 ||
       header->type!=4)return;
    auto words=hipcParseRequest(tls).data.data_words;
    const u32 tag=words[0],mask=words[1],level=words[2],targets=words[3];
    if(tag!=Magic||level>100||targets>0x1ff)return;
    bool ok=prepare();
    if(ok){
        for(auto& p:pads)p.stop();
        cfg={mask,(int)level,targets};
        if(cfg.on(18)&&cfg.strength)pump(true);
    }
    HipcMetadata reply{};reply.num_data_words=1;
    hipcMakeRequest(tls,reply).data_words[0]=ok?Magic:0;
    svcReplyAndReceive(&index,nullptr,0,client,0);
}
int main(){
    cfg.mask=0;
    Handle port;
    if(R_FAILED(svcManageNamedPort(&port,Port,2)))return 1;
    while(true){
        bool active=ready&&cfg.on(18)&&cfg.strength;
        u64 wait=active?(pump(false)?8000000:100000000):UINT64_MAX;
        if(R_FAILED(svcWaitSynchronizationSingle(port,wait)))continue;
        Handle client;
        if(R_SUCCEEDED(svcAcceptSession(&client,port))){
            request(client);
            svcCloseHandle(client);
        }
    }
}
