#include "source/feedback.hpp"
#include <cassert>
#include <initializer_list>
#include <cstdio>
int main(){
 for(unsigned mask=0;mask<512;mask++){
    Settings t{0,50,mask};
    for(unsigned slot=0;slot<9;slot++){
        bool expected=mask&(1u<<slot);
        assert(t.selected(slot)==expected);
        t.select(slot,!expected);
        assert(t.targets==(mask^(1u<<slot)));
        t.select(slot,expected);
        assert(t.targets==mask);
    }
 }
 Settings old{0,50};
 assert(old.targets==511);
 old.select(8,false);
 assert(!old.selected(8)&&old.targets==255);
 puts("PASS all 512 target combinations and legacy defaults");
 MenuKeys k;
 assert(k.read(0,1,0,0,0)==MenuKeys::Back);
 assert(k.read(10,1,1,0,0)==MenuKeys::None);
 assert(k.read(709,0,0,0,0)==MenuKeys::Back);
 assert(k.read(800,1,1,0,0)==MenuKeys::None);
 assert(k.read(1499,0,1,0,0)==MenuKeys::None);
 assert(k.read(1500,0,1,0,0)==MenuKeys::Close);
 assert(k.read(1600,0,0,0,0)==MenuKeys::None);
 assert(k.read(1700,0,0,1,0)==MenuKeys::Less);
 assert(k.read(1800,0,0,0,1)==MenuKeys::More);
 assert(k.read(2119,0,0,0,1)==MenuKeys::None);
 assert(k.read(2120,0,0,0,1)==MenuKeys::More);
 assert(k.read(2209,0,0,0,1)==MenuKeys::None);
 assert(k.read(2210,0,0,0,1)==MenuKeys::More);
 assert(k.read(2211,0,0,1,0)==MenuKeys::Less);
 assert(k.read(2531,0,0,1,0)==MenuKeys::Less);
 assert(k.read(2621,0,0,1,1)==MenuKeys::None);
 assert(k.read(2700,0,0,0,0,1)==MenuKeys::Hide);
 puts("PASS repeat timing, reversal, cancellation, Plus");
 puts("PASS Minus tap/hold and trigger shortcuts");
 Settings s;
 for(int i=0;i<32;i++){
    Feedback f;
    uint32_t key=1u<<i;
    bool valid=i<16||(i>=24&&i<28);
    assert(f.tick(s,100,key)==(valid?50:0));
    assert(f.tick(s,154,0)==(valid?50:0));
    assert(!f.tick(s,155,0));
    Settings a=s;a.mask&=~key;
    assert(!f.tick(a,200,key));
    a=s;a.mask&=~(1u<<(i>=12&&i<16?20:21));
    assert(!f.tick(a,300,key));
 }
 for(int i=0;i<2;i++){
    Feedback f;
    f.stick(i,6000,0);assert(!f.tick(s,0,0));
    f.stick(i,-32768,-32768);assert(f.tick(s,1,0)==30);
    f.stick(i,6000,0);assert(f.tick(s,2000,0)==30);
    for(int bit:{16+i,19,18}){
        Settings a=s;a.mask&=~(1u<<bit);assert(!f.tick(a,2001,0));
    }
    f.stick(i,5100,0);assert(!f.tick(s,2002,0));
 }
 for(int level=0;level<=100;level+=5){
    Feedback f;s.strength=level;
    assert(f.tick(s,10,0,true)==level);
    assert(f.tick(s,189,0)==level);
    assert(!f.tick(s,190,0));
    assert(f.tick(s,200,1)==level);
    Settings a=s;a.mask&=~(1u<<18);assert(!f.tick(a,201,1,true));
 }
 puts("PASS input filters, groups, dead zone, pulse timing, preview and intensity");
}

