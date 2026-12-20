#include "../source/engine.hpp"
#include <cassert>
#include <cstdio>
int main(){
 initPads();
 preview=true;pump(true);
 assert(motor[8]>0);
 cfg.select(8,false);pump(true);
 assert(motor[8]==0);
 int before=calls[8];
 preview=true;pump(true);
 assert(calls[8]==before);
 for(unsigned mask=0;mask<512;mask++){
    cfg.targets=mask;
    tick+=300;
    preview=true;pump(true);
    for(int i=0;i<9;i++)assert((motor[i]>0)==bool(mask&(1u<<i)));
    tick+=300;pump(false);
    for(int i=0;i<9;i++)assert(!motor[i]);
    for(auto& p:pads)p.pad.down=1;
    pump(false);
    for(int i=0;i<9;i++)assert((motor[i]>0)==bool(mask&(1u<<i)));
    for(auto& p:pads)p.pad.down=0;
 }
 puts("PASS live disable, preview and gameplay routing for 512 combinations");
}
