#include "ciphergg/core/video_vdp.hpp"
#include <algorithm>
namespace ciphergg::core {
void VideoVdp::reset(){
    vram_.fill(0);cram_.fill(0);regs_.fill(0);pixels_.fill(0xff000000);smsPixels_.fill(0xff000000);
    // No guaranteed boot-time register state; keep zeroed until BIOS/ROM configures VDP.
    address_=0;code_=0;readBuffer_=0;status_=0;firstControl_=0;lineCounter_=0;scrollYLatch_=0;scrollXLatch_=0;
    controlPending_=frameIrq_=lineIrq_=frameComplete_=false;
    hcounterLatched_=0;cramLatch_=0;lineCounterLoaded_=false;
    scanline_=lineCycle_=0;frameNumber_=0;
    spriteIndices_.fill(0);spriteRows_.fill(0);spriteCount_=0;preparedSpriteLine_=~0u;
    collisionDots_.fill(false);spritePixels_.fill(0);
    nextSpriteIndices_.fill(0);nextSpriteRows_.fill(0);nextSpriteCount_=0;nextPreparedSpriteLine_=~0u;
}
void VideoVdp::initializeCartridgeRegisters(){
    // Observed at the real supplied Majesco BIOS cartridge handoff on
    // three different cartridges. Initialize registers only; no BIOS
    // code, logo data, arbitrary RAM contents, or forced IRQ flags.
    regs_={{0x16,0xa0,0xff,0xff,0xff,0xff,0xff,0,0,0,0xff,0,0,0,0,0}};
}
void VideoVdp::writeControl(std::uint8_t n){
    if(!controlPending_){
        // The first byte immediately changes the low address latch, even
        // if a subsequent data/status access cancels the command sequence.
        firstControl_=n;address_=(address_&0x3f00)|n;controlPending_=true;return;
    }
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
        if(smsMode_){
            const unsigned addr=(address_&31)*2;
            cram_[addr]=std::uint8_t((n&3)*5 | (((n>>2)&3)*5)<<4);
            cram_[addr+1]=std::uint8_t(((n>>4)&3)*5);
            address_=(address_+1)&0x3fff;return;
        }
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
    if(targetLine>=activeHeight())return;
    // A Mode 4 VDP selects sprite entries for the upcoming active line
    // before fetching their pixel data. Hidden LCD crop rows participate.
    const unsigned satBase=(regs_[5]&0x7e)<<7;
    const unsigned height=((regs_[1]&0x02)?16u:8u)*((regs_[1]&0x01)?2u:1u);
    for(unsigned s=0;s<64;s++){
        const unsigned sy=vram_[(satBase+s)&0x3fff];
        if(sy==0xd0 && activeHeight()==192)break;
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
// Build a line-local sprite pixel/overlap snapshot from the preceding line's
// SAT Y selection. Pattern/X reads are presently line-start snapshots; a
// future dot-level VDP scheduler must replace this with real fetch slots.
// All 256 physical columns participate, not merely the 160-column GG LCD.
void VideoVdp::prepareSpriteLine(){
    collisionDots_.fill(false);spritePixels_.fill(0);
    if(scanline_>=activeHeight() || spriteCount_==0)return;
    const unsigned satBase=(regs_[5]&0x7e)<<7;
    const bool tall=(regs_[1]&0x02)!=0,zoom=(regs_[1]&0x01)!=0;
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
            unsigned value=0;
            for(unsigned plane=0;plane<4;++plane)
                value|=((vram_[(pat+plane)&0x3fff]>>(7-(col/(zoom?2u:1u))))&1)<<plane;
            if(!value)continue;
            if(spritePixels_[px])collisionDots_[px]=true;
            else spritePixels_[px]=std::uint8_t(value); // first opaque sprite wins
        }
    }
}
void VideoVdp::clockSpriteCollisions(unsigned prevCycle,unsigned nextCycle){
    // The CPU/VDP 2:3 clock ratio gives 342 dots over 228 Z80 T-states.
    // The exact hardware collision pixel latch has additional VDP fetch
    // phase delays not modeled here; this is a monotonic raster approximation.
    if(!(regs_[1]&0x40))return; // display is gated at the emitted dot, not at line start
    const unsigned first=(prevCycle*3u)/2u;
    const unsigned last=std::min(kVdpWidth,(nextCycle*3u)/2u);
    for(unsigned dot=first;dot<last;++dot)
        if(collisionDots_[dot] && !((regs_[0]&0x20)&&dot<8))status_|=0x20;
}
void VideoVdp::renderLine(unsigned line,unsigned firstPixel,unsigned lastPixel){
    if(firstPixel>=lastPixel)return;
    if(line>=activeHeight())return;
    // Sprite evaluation runs on the entire 256x192 active raster, including
    // the 48-pixel horizontal / 24-pixel vertical Game Gear LCD crop.
    // The CP03 renderer returned before evaluating these hidden scanlines,
    // losing overflow and collision status observable by running software.
    const unsigned cropX=smsMode_?0:kCropX,cropY=smsMode_?0:(activeHeight()-kScreenHeight)/2;
    const unsigned width=smsMode_?kVdpWidth:kScreenWidth,height=smsMode_?activeHeight():kScreenHeight;
    auto* target=smsMode_?smsPixels_.data():pixels_.data();
    const bool visible=line>=cropY && line<cropY+height;
    const unsigned y=visible?line-cropY:0;
    const bool enabled=(regs_[1]&0x40)!=0;
    const std::uint32_t bg=color(16+(regs_[7]&15));
    if(visible){
        for(unsigned x=firstPixel;x<lastPixel;x++)target[y*width+x]=bg; // GG blanked display shows the backdrop, not forced black.
    }
    std::array<bool,kVdpWidth> highPriority{};
    if(visible && enabled){
        const bool extended=activeHeight()==224;
        const unsigned tableBase=extended?(((regs_[2]&0x0c)<<10)|0x700):((regs_[2]&0x0e)<<10);
        const unsigned scrollX=scrollXLatch_,scrollY=scrollYLatch_;
        for(unsigned x=firstPixel;x<lastPixel;x++){
            const unsigned px=x+cropX;
            if(smsMode_ && (regs_[0]&0x20) && px<8){highPriority[x]=true;continue;}
            const unsigned effectiveScrollX=((regs_[0]&0x40)&&line<16)?0:scrollX;
            const unsigned xx=(px+256-effectiveScrollX)&255;
            // The vertical lock applies to physical fetched tile columns 24..31.
            // Fine X scroll moves the first fetched column right by 0..7 dots;
            // coarse X scroll changes name-table addresses, not the lock boundary.
            const unsigned lockStart=192+(effectiveScrollX&7);
            const unsigned effectiveScrollY=((regs_[0]&0x80)&&px>=lockStart)?0:scrollY;
            const unsigned yy=(line+effectiveScrollY)%(extended?256u:224u);
            const unsigned nt=(tableBase+((yy>>3)*32+(xx>>3))*2)&0x3fff;
            const unsigned entry=unsigned(vram_[nt])|(unsigned(vram_[(nt+1)&0x3fff])<<8);
            const unsigned tile=entry&0x1ff;
            const unsigned tx=(entry&0x200)?7-(xx&7):(xx&7);
            const unsigned ty=(entry&0x400)?7-(yy&7):(yy&7);
            const unsigned pat=(tile*32+ty*4)&0x3fff;
            unsigned palette=0;
            for(unsigned i=0;i<4;i++)palette|=((vram_[(pat+i)&0x3fff]>>(7-tx))&1)<<i;
            // Background index zero is an actual palette color in Mode 4.
            // It loses foreground priority to sprites, but must not select R7.
            target[y*width+x]=color(palette+((entry&0x800)?16:0));
            highPriority[x]=palette!=0 && (entry&0x1000)!=0;
        }
    }
    // Sprite pattern/X selection is fetched once per scanline, not re-read
    // on every CPU transaction. Collision and rendering consume the same
    // pixel stream; CRAM and display enable are still observed live.
    if(visible && enabled){
        for(unsigned x=firstPixel;x<lastPixel;x++){
            const auto val=spritePixels_[x+cropX];
            if(val&&!highPriority[x])target[y*width+x]=color(16+val);
        }
    }
}

// 240 central columns and 192 active rows, scaled 3:2 with 8 LCD rows
// of border above/below. RGB averaging approximates physical subpixel mapping.
void VideoVdp::scaleSmsFrame(){
    auto mix=[](std::uint32_t a,std::uint32_t b){
        std::uint32_t r=0xff000000;
        for(unsigned shift:{0u,8u,16u})r|=(((2*((a>>shift)&255)+((b>>shift)&255)+1)/3)<<shift);
        return r;
    };
    pixels_.fill(color(16+(regs_[7]&15)));
    // Keep the existing 192-line filter. For 224 lines the center 216
    // source rows fill the visible 144 rows; exact LCD subpixel/edge
    // behavior still requires physical calibration (146 physical rows).
    const bool extended=activeHeight()==224;
    const unsigned rows=extended?144u:128u,srcTop=extended?4u:0u,dstTop=extended?0u:8u;
    for(unsigned y=0;y<rows;y++)for(unsigned x=0;x<160;x++){
        const unsigned sy=srcTop+(y/2)*3+(y%2?2:0),sx=8+(x/2)*3+(x%2?2:0);
        const unsigned my=srcTop+(y/2)*3+1,mx=8+(x/2)*3+1;
        auto a=mix(smsPixels_[sy*256+sx],smsPixels_[sy*256+mx]);
        auto b=mix(smsPixels_[my*256+sx],smsPixels_[my*256+mx]);
        pixels_[(y+dstTop)*160+x]=mix(a,b);
    }
}
void VideoVdp::clock(unsigned cycles){
    // CPU bus phases advance in batches. Split at the late HBlank event
    // and the 228-T-state line boundary, so neither timing event is skipped.
    // This fixes the old boundary-only HINT update. Exact master-clock phase and individual VRAM fetch slots remain unmodeled.
    while(cycles){
        if(lineCycle_==0){
            // Reset has no preceding raster to prime the first line. After
            // that, the previous scanline prepares the next line's SAT slots.
            if(preparedSpriteLine_!=scanline_){
                if(nextPreparedSpriteLine_!=scanline_)evaluateSprites(scanline_);
                spriteIndices_=nextSpriteIndices_;spriteRows_=nextSpriteRows_;spriteCount_=nextSpriteCount_;
                preparedSpriteLine_=scanline_;
            }
            prepareSpriteLine();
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
        // tilemap writes retroactively affect earlier pixels.
        // Sprite Y slots are selected in preceding HBlank and X/patterns
        // are sampled at line start; this
        // is a dot-window approximation rather than true fetch-slot timing.
        if(smsMode_ && scanline_<activeHeight()){
            const auto left=std::min(kVdpWidth,(prev*3u)/2u),right=std::min(kVdpWidth,(lineCycle_*3u)/2u);
            if(right>left)renderLine(scanline_,left,right);
        }else if(!smsMode_ && scanline_>=(activeHeight()-kScreenHeight)/2 && scanline_<(activeHeight()+kScreenHeight)/2){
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
            if(scanline_<=activeHeight()){
                if(lineCounter_==0){lineCounter_=regs_[10];lineIrq_=true;}
                else --lineCounter_;
            }else lineCounter_=regs_[10];
        }
        if(lineCycle_==228){
            lineCycle_=0;
            ++scanline_;
            if(scanline_==activeHeight()){if(smsMode_)scaleSmsFrame();status_|=0x80;frameIrq_=true;frameComplete_=true;}
            if(scanline_>=262){scanline_=0;++frameNumber_;}
        }
    }
}
} // namespace ciphergg::core
