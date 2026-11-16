#include "ciphergg/core/video_vdp.hpp"
#include <algorithm>
namespace ciphergg::core {
void VideoVdp::reset(){
    vram_.fill(0);cram_.fill(0);regs_.fill(0);pixels_.fill(0xff000000);
    // No guaranteed boot-time register state; keep zeroed until BIOS/ROM configures VDP.
    address_=0;code_=0;readBuffer_=0;status_=0;firstControl_=0;lineCounter_=0;scrollYLatch_=0;scrollXLatch_=0;
    controlPending_=frameIrq_=lineIrq_=frameComplete_=false;
    hcounterLatched_=0;cramLatch_=0;lineCounterLoaded_=false;
    scanline_=lineCycle_=0;frameNumber_=0;
    spriteIndices_.fill(0);spriteRows_.fill(0);spriteCount_=0;preparedSpriteLine_=~0u;
    collisionDots_.fill(false);
    nextSpriteIndices_.fill(0);nextSpriteRows_.fill(0);nextSpriteCount_=0;nextPreparedSpriteLine_=~0u;
}
void VideoVdp::writeControl(std::uint8_t n){
    if(!controlPending_){firstControl_=n;controlPending_=true;return;}
    controlPending_=false;address_=((n&0x3f)<<8)|firstControl_;code_=n>>6;
    if(code_==2){
        // Only VDP registers $00-$0A are decoded in GG mode 4.
        // Above that, the command is ignored (the previous implementation
        // accepted writes to non-existent registers 11..15).
        if((n&0x0f)<=10)regs_[n&0x0f]=firstControl_;
        return;
    }
    if(code_==0){readBuffer_=vram_[address_&0x3fff];address_=(address_+1)&0x3fff;}
}
void VideoVdp::writeData(std::uint8_t n){
    controlPending_=false;readBuffer_=n;
    if(code_==3){
        // GG VDP CRAM is 32x12-bit, written as an even/odd byte pair.
        // Even writes only fill the *single* hardware latch. An odd write
        // commits that latch and its blue nibble together to the indexed
        // palette word; the odd write may target a different address.
        const unsigned addr=address_&0x3f;
        if(!(addr&1))cramLatch_=n;
        else {cram_[addr-1]=cramLatch_;cram_[addr]=n&0x0f;}
    }
    else vram_[address_&0x3fff]=n;
    address_=(address_+1)&0x3fff;
}
std::uint8_t VideoVdp::readData(){
    controlPending_=false;std::uint8_t result=readBuffer_;
    readBuffer_=vram_[address_&0x3fff];address_=(address_+1)&0x3fff;
    return result;
}
std::uint8_t VideoVdp::readControl(){
    controlPending_=false;auto v=status_;status_=0;frameIrq_=lineIrq_=false;return v;
}
std::uint32_t VideoVdp::color(unsigned index)const{
    unsigned addr=(index&31)*2;
    unsigned x=cram_[addr]|(unsigned(cram_[addr+1])<<8);
    unsigned r=(x&0xf)*17,g=((x>>4)&0xf)*17,b=((x>>8)&0xf)*17;
    return 0xff000000u|(r<<16)|(g<<8)|b;
}
std::uint8_t VideoVdp::hcounter()const{
    // VDP pixel counters are sampled on CPU-clock boundaries and wrap mid-line.
    // Coarse approximation; exact 2-pixel phase and H latch pending.
    const unsigned pixel=(lineCycle_*3u)/2u;
    return std::uint8_t((pixel>>1)+((pixel>=296)?0x55:0));
}
void VideoVdp::evaluateSprites(unsigned targetLine){
    nextSpriteCount_=0;
    nextPreparedSpriteLine_=targetLine;
    if(targetLine>=192)return;
    // A Mode 4 VDP selects sprite entries for the upcoming active line
    // before fetching their pixel data. Hidden LCD crop rows participate.
    const unsigned satBase=(regs_[5]&0x7e)<<7;
    const unsigned height=((regs_[1]&0x02)?16u:8u)*((regs_[1]&0x01)?2u:1u);
    for(unsigned s=0;s<64;s++){
        const unsigned sy=vram_[(satBase+s)&0x3fff];
        if(sy==0xd0)break;
        if(((targetLine-(sy+1u))&255u)>=height)continue;
        if(nextSpriteCount_==nextSpriteIndices_.size()){
            status_|=0x40; // Nine visible entries: overflow, even if transparent.
            break;
        }
        nextSpriteIndices_[nextSpriteCount_]=std::uint8_t(s);
        nextSpriteRows_[nextSpriteCount_]=std::uint8_t((targetLine-(sy+1u))&255u);
        ++nextSpriteCount_;
    }
}
// Build a line-local opaque-sprite overlap map from the preceding line's
// SAT Y selection. Pattern/X reads are presently line-start snapshots; a
// future dot-level VDP scheduler must replace this with real fetch slots.
// All 256 physical columns participate, not merely the 160-column GG LCD.
void VideoVdp::prepareSpriteCollisions(){
    collisionDots_.fill(false);
    if(scanline_>=192 || !(regs_[1]&0x40) || spriteCount_<2)return;
    const unsigned satBase=(regs_[5]&0x7e)<<7;
    const bool tall=(regs_[1]&0x02)!=0,zoom=(regs_[1]&0x01)!=0;
    std::array<bool,kVdpWidth> occupied{};
    for(unsigned slot=0;slot<spriteCount_;++slot){
        const unsigned index=spriteIndices_[slot];
        const unsigned row=spriteRows_[slot]/(zoom?2u:1u);
        const unsigned sx=vram_[(satBase+0x80+index*2)&0x3fff];
        unsigned tile=vram_[(satBase+0x81+index*2)&0x3fff];
        if(tall)tile&=0xfe;
        if(regs_[6]&0x04)tile+=256;
        const unsigned pat=((tile+(row>>3))*32+(row&7)*4)&0x3fff;
        for(unsigned col=0;col<(zoom?16u:8u);++col){
            const int px=int(sx)+int(col)-((regs_[0]&0x08)?8:0);
            if(px<0||px>=int(kVdpWidth))continue;
            // Left-column blanking suppresses Mode-4 sprite collision
            // for physical x=0..7, even though this is outside GG LCD crop.
            if((regs_[0]&0x20)&&px<8)continue;
            unsigned value=0;
            for(unsigned plane=0;plane<4;++plane)
                value|=((vram_[(pat+plane)&0x3fff]>>(7-(col/(zoom?2u:1u))))&1)<<plane;
            if(!value)continue;
            if(occupied[px])collisionDots_[px]=true;
            occupied[px]=true;
        }
    }
}
void VideoVdp::clockSpriteCollisions(unsigned prevCycle,unsigned nextCycle){
    // The CPU/VDP 2:3 clock ratio gives 342 dots over 228 Z80 T-states.
    // The exact hardware collision pixel latch has additional VDP fetch
    // phase delays not modeled here; this is a monotonic raster approximation.
    const unsigned first=(prevCycle*3u)/2u;
    const unsigned last=std::min(kVdpWidth,(nextCycle*3u)/2u);
    for(unsigned dot=first;dot<last;++dot)
        if(collisionDots_[dot])status_|=0x20;
}
void VideoVdp::renderLine(unsigned line,unsigned firstPixel,unsigned lastPixel){
    if(firstPixel>=lastPixel)return;
    if(line>=192)return;
    // Sprite evaluation runs on the entire 256x192 active raster, including
    // the 48-pixel horizontal / 24-pixel vertical Game Gear LCD crop.
    // The CP03 renderer returned before evaluating these hidden scanlines,
    // losing overflow and collision status observable by running software.
    const bool visible=line>=kCropY && line<kCropY+kScreenHeight;
    const unsigned y=visible?line-kCropY:0;
    const bool enabled=(regs_[1]&0x40)!=0;
    const std::uint32_t bg=color(16+(regs_[7]&15));
    if(visible){
        for(unsigned x=firstPixel;x<lastPixel;x++)pixels_[y*kScreenWidth+x]=bg; // GG blanked display shows the backdrop, not forced black.
    }
    std::array<bool,kScreenWidth> highPriority{};
    if(visible && enabled){
        const unsigned tableBase=(regs_[2]&0x0e)<<10;
        const unsigned scrollX=scrollXLatch_,scrollY=scrollYLatch_;
        for(unsigned x=firstPixel;x<lastPixel;x++){
            const unsigned px=x+kCropX;
            const unsigned effectiveScrollX=((regs_[0]&0x40)&&line<16)?0:scrollX;
            const unsigned xx=(px+256-effectiveScrollX)&255;
            const unsigned effectiveScrollY=((regs_[0]&0x80)&&px>=248)?0:scrollY;
            const unsigned yy=(line+effectiveScrollY)%224;
            const unsigned nt=(tableBase+((yy>>3)*32+(xx>>3))*2)&0x3fff;
            const unsigned entry=unsigned(vram_[nt])|(unsigned(vram_[(nt+1)&0x3fff])<<8);
            const unsigned tile=entry&0x1ff;
            const unsigned tx=(entry&0x200)?7-(xx&7):(xx&7);
            const unsigned ty=(entry&0x400)?7-(yy&7):(yy&7);
            const unsigned pat=(tile*32+ty*4)&0x3fff;
            unsigned palette=0;
            for(unsigned i=0;i<4;i++)palette|=((vram_[(pat+i)&0x3fff]>>(7-tx))&1)<<i;
            if(palette){
                pixels_[y*kScreenWidth+x]=color(palette+((entry&0x800)?16:0));
                highPriority[x]=(entry&0x1000)!=0;
            }
        }
    }
    const unsigned satBase=(regs_[5]&0x7e)<<7;
    const bool tall=(regs_[1]&0x02)!=0,zoom=(regs_[1]&0x01)!=0;
    std::array<bool,kScreenWidth> drawn{};
    // The Y/SAT selection is taken from the previous line's HBlank,
    // not the SAT contents at the end of the rendered line.
    for(unsigned slot=0;slot<spriteCount_;slot++){
        const unsigned s=spriteIndices_[slot];
        const unsigned ry=spriteRows_[slot];
        const unsigned sx=vram_[(satBase+0x80+s*2)&0x3fff];
        unsigned tile=vram_[(satBase+0x81+s*2)&0x3fff];
        if(tall)tile&=0xfe;
        if(regs_[6]&0x04)tile+=256;
        const unsigned tileRow=ry/(zoom?2u:1u);
        const unsigned pat=((tile+(tileRow>>3))*32+(tileRow&7)*4)&0x3fff;
        for(unsigned col=0;col<(zoom?16u:8u);col++){
            const int physicalX=int(sx)+int(col)-((regs_[0]&0x08)?8:0);
            if(physicalX<0||physicalX>=int(kVdpWidth))continue;
            unsigned val=0;
            for(unsigned plane=0;plane<4;plane++){
                val|=((vram_[(pat+plane)&0x3fff]>>(7-(col/(zoom?2u:1u))))&1)<<plane;
            }
            if(!val)continue;
            if(!visible || !enabled || physicalX<int(kCropX+firstPixel) || physicalX>=int(kCropX+lastPixel))continue;
            const unsigned x=unsigned(physicalX)-kCropX;
            // Sprite order is independent of background priority; a previous
            // sprite masks later sprites even when background obscures it.
            if(!highPriority[x] && !drawn[x])pixels_[y*kScreenWidth+x]=color(16+val);
            drawn[x]=true;
        }
    }
}

void VideoVdp::clock(unsigned cycles){
    // CPU instructions advance in batches. Split at the late HBlank event
    // and the 228-T-state line boundary, so neither timing event is skipped.
    // This fixes the old boundary-only HINT update. Sub-instruction bus timing
    // and the exact master-clock phase are still not emulated.
    while(cycles){
        if(lineCycle_==0){
            // Reset has no preceding raster to prime the first line. After
            // that, the previous scanline prepares the next line's SAT slots.
            if(preparedSpriteLine_!=scanline_){
                if(nextPreparedSpriteLine_!=scanline_)evaluateSprites(scanline_);
                spriteIndices_=nextSpriteIndices_;spriteRows_=nextSpriteRows_;spriteCount_=nextSpriteCount_;
                preparedSpriteLine_=scanline_;
            }
            prepareSpriteCollisions();
            // Power-on has no previous HBlank. On subsequent scanlines
            // R8 is captured during the preceding line's late HBlank,
            // not when the first active pixel of this line is emitted.
            if(scanline_==0 && frameNumber_==0)scrollXLatch_=regs_[8];
            if(scanline_==0)scrollYLatch_=regs_[9];
        }
        const unsigned prev=lineCycle_;
        const unsigned advance=std::min(cycles,228u-lineCycle_);
        lineCycle_+=advance;
        cycles-=advance;
        // Render only the LCD pixels reached during this span. Deferring the
        // entire scanline until HBlank makes late VRAM, palette, display,
        // sprite-X and tilemap writes retroactively affect earlier pixels.
        // The sprite Y slots remain latched from the preceding HBlank; this
        // is a dot-window approximation rather than true fetch-slot timing.
        if(scanline_>=kCropY && scanline_<kCropY+kScreenHeight){
            const unsigned firstDot=(prev*3u)/2u;
            const unsigned lastDot=(lineCycle_*3u)/2u;
            const unsigned left=std::clamp<int>(int(firstDot)-int(kCropX),0,int(kScreenWidth));
            const unsigned right=std::clamp<int>(int(lastDot)-int(kCropX),0,int(kScreenWidth));
            if(right>left)renderLine(scanline_,left,right);
        }
        clockSpriteCollisions(prev,lineCycle_);
        if(prev<kRasterEventCycle && lineCycle_>=kRasterEventCycle){
            // Mode-4 horizontal scroll is latched for the *next* line in
            // late HBlank. R8 writes after this event do not affect that
            // line, but will become visible on the following scanline.
            scrollXLatch_=regs_[8];
            // Prepare sprite Y slots one scanline before their output.
            evaluateSprites((scanline_+1)%262u);
            if(!lineCounterLoaded_){lineCounter_=regs_[10];lineCounterLoaded_=true;}
            if(scanline_<=192){
                if(lineCounter_==0){lineCounter_=regs_[10];lineIrq_=true;}
                else --lineCounter_;
            }else lineCounter_=regs_[10];
        }
        if(lineCycle_==228){
            lineCycle_=0;
            ++scanline_;
            if(scanline_==192){status_|=0x80;frameIrq_=true;frameComplete_=true;}
            if(scanline_>=262){scanline_=0;++frameNumber_;}
        }
    }
}
} // namespace ciphergg::core
