#include "display.h"
#include "core.h"
namespace warble {
namespace {
void number(char* out,unsigned v,bool rate,bool decimal) {
    unsigned at=0;
    if(decimal){out[at++]=char('0'+v/10);out[at++]='.';out[at++]=char('0'+v%10);}
    else {
        if(v>=100)out[at++]=char('0'+v/100);
        if(v>=10)out[at++]=char('0'+v/10%10);
        out[at++]=char('0'+v%10);
    }
    if(rate){out[at++]=' ';out[at++]='h';out[at++]='z';}
    else out[at++]='%';
    out[at]=0;
}
}
void display_reset(DisplayState& st){st=DisplayState{};}
void display(DisplayState& st,const opxy::draw::TelemetryInput& in,Frame& out){
    using namespace opxy::draw;
    if(in.audio_count>=VIEW+1)for(u32 i=0;i<=VIEW;++i)st.words[i]=in.audio_words[i];
    const u32 meta=st.words[VIEW];
    const u32 count=(meta>>8)&255u, valid=count>VIEW?u32(VIEW):count, next=meta&(VIEW-1);
    const bool stereo=(meta&(1u<<16))!=0;
    // Two open 128-point polylines. The native renderer's geometry budget is
    // 256 coordinates total. Retain the original 8-block sampling interval.
    for(unsigned c=0;c<2;++c){
        affine(out,c,{unit,0,0,unit,0,0});
        if(c==0&&!stereo)affine(out,c,{unit,0,0,unit,0,0},0,hidden);
        out.paths[c].key=++st.revision;
        for(u32 i=0;i<VIEW;++i){
            int height=0;
            if(i>=VIEW-valid){
                u32 word=st.words[(next+i)&(VIEW-1)];
                height=opxy::telemetry_lane(c==1?word:word>>16);
                height=height<-82?-82:height>82?82:height;
            }
            out.paths[c].points[i]={int(6*unit+(i*468u*unit)/(VIEW-1)),(137-height)*unit};
        }
    }
    for(unsigned i=0;i<4;++i){
        unsigned slot=in.shown[i]<8?in.shown[i]:i;
        char s[8]={};
        if(slot==4)number(s,1+quantize(in.slots[slot],59),true,true);
        else if(slot==5)number(s,1+quantize(in.slots[slot],39),true,false);
        else number(s,quantize(in.slots[slot],100),false,false);
        header(out,i,s);
    }
}
}
