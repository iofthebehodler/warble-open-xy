#include "../fx.cpp"
#include <cstdio>
#include <cstdlib>
#include <climits>
#include <cstring>
#include <initializer_list>
using namespace warble;
using opxy::i32;
static i32 mem[2*N],other[2*N],l[64],r[64],input[64];
static u32 words[129],words2[129];
static State a,b;
static i32 controls[8];
static void require(bool v,const char* why){if(!v){std::fprintf(stderr,"FAIL %s\n",why);std::exit(1);}}
static i32 raw(unsigned v,unsigned max){return i32((static_cast<unsigned long long>(v)*0x7fffffffu+max/2)/max);}
static void configure(unsigned w,unsigned f,unsigned d,unsigned m,unsigned rate,unsigned fr,unsigned surge,unsigned stereo){
    controls[0]=raw(w,300);controls[1]=raw(f,100);controls[2]=raw(d,100);controls[3]=raw(m,100);
    controls[4]=raw(rate-1,59);controls[5]=raw(fr-1,39);controls[6]=raw(surge,100);controls[7]=raw(stereo,100);
}
static u32 seed=0x34567890;
static u32 random_word(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static void run(State& s,i32* ring,u32* scope,unsigned track,bool noise,bool mono=true){
    for(unsigned i=0;i<64;++i){input[i]=l[i]=noise?i32(random_word()):0;r[i]=mono?l[i]:0;}
    const opxy::AudioContext ctx(track,scope,129);
    process(s,{ring,2*N},l,r,controls,ctx);
    require(s.last_delay>=Q&&s.last_delay<=(N-2)*Q,"left delay bound");
    require(s.last_right>=Q&&s.last_right<=(N-2)*Q,"right delay bound");
}
int main(){
    for(unsigned max: {59u,39u,100u,300u}) for(unsigned i=0;i<=max;++i)
        require(quantize(raw(i,max),max)==int(i),"all discrete controls");
    // Uninitialized scratch can contain any data, even full-level samples.
    for(int& x:mem)x=INT_MAX;
    configure(300,100,100,100,1,1,100,100);initialize(a);
    for(unsigned i=0;i<600;++i){run(a,mem,words,14,false);for(unsigned j=0;j<64;++j)require(l[j]==0&&r[j]==0,"no stale scratch leakage");}
    // Empty buffers must output silence, without dereferencing them.
    const opxy::AudioContext ctx(8,nullptr,0);
    for(unsigned i=0;i<64;++i)l[i]=r[i]=INT_MAX;
    process(a,{nullptr,0},l,r,controls,ctx);
    for(unsigned i=0;i<64;++i)require(l[i]==0&&r[i]==0,"absent send silence");
    // Zero MIX is an exact 64-frame delay after initial fade.
    configure(300,100,100,0,1,1,100,100);initialize(a);
    i32 previous[64]={};
    for(unsigned i=0;i<12;++i){run(a,mem,words,14,true);
        if(i>=6)for(unsigned j=0;j<64;++j)require(l[j]==previous[j]&&r[j]==previous[j],"zero mix fixed delay");
        std::memcpy(previous,input,sizeof previous);}
    // No stereo crossfeed; stereo zero gives identical pitch motion.
    configure(150,50,50,100,20,30,50,0);initialize(a);
    for(unsigned i=0;i<900;++i){run(a,mem,words,14,true,false);for(unsigned j=0;j<64;++j)require(r[j]==0,"no crossfeed");require(a.last_delay==a.last_right,"zero stereo shared modulation");}
    // Stereo width separates delays. Separate send instances have separate snapshots.
    configure(150,50,50,100,20,30,50,100);initialize(a);initialize(b);
    unsigned distinct=0;
    for(unsigned i=0;i<900;++i){run(a,mem,words,14,true);distinct+=a.last_delay!=a.last_right;
        run(b,other,words2,15,false);for(unsigned j=0;j<64;++j)require(l[j]==0&&r[j]==0,"second send is independent");}
    require(distinct>800,"stereo movement");require(words[128]&&words2[128],"live scope");
    // Aggressive automated controls and extrema cannot leave the allocated lines.
    for(unsigned i=0;i<5000;++i){
        if(i%7==0)configure(random_word()%301,random_word()%101,random_word()%101,random_word()%101,1+random_word()%60,1+random_word()%40,random_word()%101,random_word()%101);
        run(a,mem,words,14,true);
        for(unsigned k=0;k<128;++k){int x=opxy::telemetry_lane(words[k]),y=opxy::telemetry_lane(words[k]>>16);require(x>=-82&&x<=82&&y>=-82&&y<=82,"bounded scope");}
    }
    std::printf("PASS: sealed delay memory, zero MIX, stereo, send isolation, automation and scope; state %zu bytes\n",sizeof(State));
}
