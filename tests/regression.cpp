// Audio and read-head golden checksum generated from unmodified v20 DSP,
// using OP-XY send 14 as the source place. The display representation differs.
#include "../fx.cpp"
#include <cstdio>
#include <cstdint>
using namespace warble;
static State s;
static int ring[2*N];
static u32 words[129],seed=0x34567890;
static u32 random_word(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static uint64_t hash=1469598103934665603ull;
static void add(u32 n){hash^=n;hash*=1099511628211ull;}
static int raw(unsigned v,unsigned max){return int((uint64_t(v)*0x7fffffffu+max/2)/max);}
int main(){
    int l[64],r[64],v[4]={150,50,50,50};
    unsigned rate=20,surge=50,flut=30,width=50;
    for(unsigned j=0;j<24000;++j){
        if(j==4000){v[0]=300;v[2]=0;v[1]=100;rate=1;flut=1;}
        if(j==8000)v[3]=0;
        if(j==10000){v[0]=0;v[1]=0;v[3]=100;width=0;}
        if(j>=12000&&j<20000&&(j%7)==0){
            v[0]=random_word()%301;v[2]=random_word()%101;v[1]=random_word()%101;v[3]=random_word()%101;
            rate=1+random_word()%60;surge=random_word()%101;flut=1+random_word()%40;width=random_word()%101;
        }
        for(int i=0;i<64;++i){l[i]=(int)random_word();r[i]=(int)random_word();}
        if(j==0||j==12000)initialize(s);
        int p[8]={raw(v[0],300),raw(v[1],100),raw(v[2],100),raw(v[3],100),raw(rate-1,59),raw(flut-1,39),raw(surge,100),raw(width,100)};
        process(s,{ring,2*N},l,r,p,opxy::AudioContext(14,words,129));
        for(int i=0;i<64;++i){add((u32)l[i]);add((u32)r[i]);}
        add((u32)s.last_delay);add((u32)s.last_right);
    }
    std::printf("Audio/read-head checksum: %016llx\n",(unsigned long long)hash);
    return hash!=0xac3bd963dead445aull;
}
