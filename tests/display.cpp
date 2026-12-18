#include "../display.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace warble;
static void require(bool b,const char* why){if(!b){std::fprintf(stderr,"FAIL %s\n",why);std::exit(1);}}
int main(){
    DisplayState s{};Frame f{};opxy::draw::TelemetryInput in{};
    display_reset(s);
    for(unsigned i=0;i<4;++i){in.shown[i]=i;in.slots[i]=0x40000000;}
    display(s,in,f);
    require(opxy::draw::valid(f),"initial frame valid");
    require(!std::strcmp(f.header[0],"50%"),"percent format");
    require(f.nodes[0].paint==opxy::draw::hidden,"no second trace when mono");
    in.audio_count=129;in.audio_words[128]=128u*256u+65536u;
    for(unsigned i=0;i<128;++i){int l=int(i)-64,r=64-int(i);in.audio_words[i]=(unsigned(l)&65535u)|(unsigned(r)<<16);}
    for(unsigned i=0;i<4;++i){in.shown[i]=i+4;in.slots[i+4]=0x7fffffff;}
    display(s,in,f);
    require(opxy::draw::valid(f),"stereo page valid");
    require(!std::strcmp(f.header[0],"6.0 hz")&&!std::strcmp(f.header[1],"40 hz"),"rate captions");
    require(f.paths[0].points[0].y!=f.paths[1].points[0].y,"separate real scope");
    int y=f.paths[0].points[0].y;in.audio_count=0;display(s,in,f);
    require(f.paths[0].points[0].y==y,"no flash during missing snapshot");
    display_reset(s);display(s,in,f);require(f.nodes[0].paint==opxy::draw::hidden,"reset clears old send");
    std::puts("PASS: native header and valid stereo scope frames, missing-snapshot continuity and reset.");
}
