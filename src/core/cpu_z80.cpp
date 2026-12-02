#include "ciphergg/core/cpu_z80.hpp"
#include <algorithm>
#include <cstdint>
#include <utility>
#include <cassert>
namespace ciphergg::core {
namespace {
constexpr unsigned S=0x80,Z=0x40,Y=0x20,H=0x10,X=0x08,P=0x04,N=0x02,C=0x01;
unsigned parity(unsigned v){v^=v>>4;v^=v>>2;v^=v>>1;return !(v&1);}
unsigned szp(unsigned v){v&=255;return (v&(S|Y|X))|(v?0:Z)|(parity(v)?P:0);}
}
unsigned CpuZ80::step(const Reader& rawMem,const Writer& rawWrite,const Reader& rawIn,const Writer& rawOut,const Clock& clock){
    unsigned elapsed=0;
    auto advance=[&](unsigned n){if(n){elapsed+=n;if(clock)clock(n);}};
    auto finish=[&](unsigned total){assert(elapsed<=total);if(elapsed<total)advance(total-elapsed);cycles_+=total;return total;};
    // Complete a memory or I/O transaction after its bus phase; no wait-state
    // insertion or pin-level sampling is modeled yet.
    auto mem=[&](std::uint16_t addr){advance(3);return rawMem(addr);};
    auto wr=[&](std::uint16_t addr,std::uint8_t v){advance(3);rawWrite(addr,v);};
    auto inp=[&](std::uint16_t port){advance(4);return rawIn(port);};
    auto out=[&](std::uint16_t port,std::uint8_t v){advance(4);rawOut(port,v);};
    auto& s=r_;
    const bool previousLdAIR=lastLdAIR_;lastLdAIR_=false;
    bool flagWritten=false;
    auto a=[&]()->unsigned{return s.af>>8;};
    auto f=[&]()->unsigned{return s.af&255;};
    auto AF=[&](unsigned aa,unsigned ff){s.af=std::uint16_t((aa<<8)|(ff&255));flagWritten=true;};
    auto F=[&](unsigned ff){s.af=(s.af&0xff00)|(ff&255);flagWritten=true;};
    auto A=[&](unsigned aa){s.af=(s.af&255)|((aa&255)<<8);};
    auto fetch=[&](){auto v=mem(s.pc++);advance(1);s.r=(s.r&0x80)|((s.r+1)&0x7f);return unsigned(v);};
    auto byte=[&](){return unsigned(mem(s.pc++));};
    auto word=[&](){unsigned v=byte();return v|(byte()<<8);};
    auto push=[&](unsigned n){wr(--s.sp,n>>8);wr(--s.sp,n);};
    auto pushInstruction=[&](unsigned n){advance(1);push(n);};
    auto readWord=[&](std::uint16_t addr){const unsigned lo=mem(addr);const unsigned hi=mem(std::uint16_t(addr+1));return lo|(hi<<8);};
    auto pop=[&](){const unsigned n=readWord(s.sp);s.sp+=2;return n;};
    std::uint16_t* indexPtr=nullptr;
    bool dispReady=false;
    std::uint16_t dispAddress=0;
    auto addressHL=[&](unsigned internal=5)->std::uint16_t {
        if(!indexPtr)return s.hl;
        if(!dispReady){const auto displacement=std::int8_t(byte());
            dispAddress=std::uint16_t(unsigned(*indexPtr)+int(displacement));dispReady=true;
            memptr_=dispAddress;advance(internal);}
        return dispAddress;
    };
    auto rp=[&](unsigned i)->unsigned {switch(i&3){case 0:return s.bc;case 1:return s.de;case 2:return indexPtr?*indexPtr:s.hl;default:return s.sp;}};
    auto setrp=[&](unsigned i,unsigned v){switch(i&3){case 0:s.bc=v;break;case 1:s.de=v;break;case 2:if(indexPtr)*indexPtr=std::uint16_t(v);else s.hl=v;break;default:s.sp=v;}};
    auto readreg=[&](unsigned i,bool indexedRegisters=true)->unsigned{
        switch(i&7){case 0:return s.bc>>8;case 1:return s.bc&255;
        case 2:return s.de>>8;case 3:return s.de&255;
        case 4:return (indexPtr&&indexedRegisters)?(*indexPtr>>8):(s.hl>>8);
        case 5:return (indexPtr&&indexedRegisters)?(*indexPtr&255):(s.hl&255);
        case 6:return mem(addressHL());default:return a();}
    };
    auto setreg=[&](unsigned i,unsigned v,bool indexedRegisters=true){v&=255;
        switch(i&7){case 0:s.bc=(s.bc&255)|(v<<8);break;case 1:s.bc=(s.bc&0xff00)|v;break;
        case 2:s.de=(s.de&255)|(v<<8);break;case 3:s.de=(s.de&0xff00)|v;break;
        case 4:if(indexPtr&&indexedRegisters)*indexPtr=std::uint16_t((*indexPtr&0x00ff)|(v<<8));
               else {s.hl=(s.hl&255)|(v<<8);}break;
        case 5:if(indexPtr&&indexedRegisters)*indexPtr=std::uint16_t((*indexPtr&0xff00)|v);
               else {s.hl=(s.hl&0xff00)|v;}break;
        case 6:wr(addressHL(),v);break;case 7:A(v);break;}
    };
    auto cond=[&](unsigned index){switch(index&7){case 0:return !(f()&Z);case 1:return !!(f()&Z);case 2:return !(f()&C);case 3:return !!(f()&C);case 4:return !(f()&P);case 5:return !!(f()&P);case 6:return !(f()&S);default:return !!(f()&S);}};
    auto alu=[&](unsigned kind,unsigned value){unsigned av=a(),b=value&255,carry=(kind==1||kind==3)?(f()&C):0;
        unsigned x=(kind==2||kind==3||kind==7)?(av-b-carry):(kind<4?av+b+carry:0);
        unsigned flags=0;
        if(kind<4||kind==7){
            unsigned sub=(kind==2||kind==3||kind==7);
            flags=(x&0x80?S:0)|((x&255)?0:Z)|((kind==7?b:x)&0x28)|(sub?N:0);
            if(((av^b^x)&16)!=0)flags|=H;
            if(sub?((av^b)&(av^x)&128):((~(av^b))&(av^x)&128))flags|=P;
            if(sub?(x&0x100):x>255)flags|=C;
            if(kind!=7)A(x);
        }else {
            x=kind==4?(av&b):kind==5?(av^b):(av|b);
            A(x);flags=szp(x)|(kind==4?H:0);
        }
        F(flags);
    };
    auto incdec=[&](unsigned x,bool dec){unsigned result=(x+(dec?255:1))&255;
        unsigned flags=(f()&C)|(result&(S|X|Y))|(result?0:Z)|(dec?N:0);
        if(dec){if((x&15)==0)flags|=H;if(x==0x80)flags|=P;}
        else{if((x&15)==15)flags|=H;if(x==0x7f)flags|=P;}
        F(flags);return result;};
    auto addhl=[&](unsigned other){unsigned x=rp(2), v=x+other;memptr_=std::uint16_t(x+1);F((f()&(S|Z|P))|((v>>8)&(X|Y))|(((x^other^v)&0x1000)?H:0)|(v>65535?C:0));setrp(2,v);};
    auto rotate=[&](unsigned op,unsigned v){unsigned cy=f()&C,carry=0,result=v;
        switch(op&7){case 0:carry=(v>>7)&1;result=(v<<1)|carry;break;
            case 1:carry=v&1;result=(v>>1)|(carry<<7);break;
            case 2:carry=(v>>7)&1;result=(v<<1)|cy;break;
            case 3:carry=v&1;result=(v>>1)|(cy<<7);break;
            case 4:carry=(v>>7)&1;result=v<<1;break;
            case 5:carry=v&1;result=(v>>1)|(v&0x80);break;
            case 6:carry=(v>>7)&1;result=(v<<1)|1;break;
            case 7:carry=v&1;result=v>>1;break;}
        F(szp(result)|(carry?C:0));return result&255;};
    auto cbop=[&](unsigned op,unsigned val,bool indexedBit=false,unsigned bitAddress=0)->std::pair<unsigned,bool>{
        unsigned group=op>>6,y=(op>>3)&7,rr=val;
        if(group==0)return {rotate(y,val),true};
        if(group==1){F((f()&C)|H|((indexedBit?(bitAddress>>8):val)&(X|Y))|((val&(1u<<y))?0:Z|P)|((y==7 && (val&0x80))?S:0));return {val,false};}
        if(group==2)rr=val&~(1u<<y);else rr=val|(1u<<y);
        return {rr,true};
    };
    unsigned ticks=0;
    if(nmi_){
        nmi_=false;s.halted=false;s.iff1=false;
        s.r=(s.r&0x80)|((s.r+1)&0x7f);
        // NMI acknowledges with a discarded memory opcode read at the unchanged PC.
        // The remaining two acknowledge T-states precede the stack writes.
        (void)mem(s.pc);advance(2);push(s.pc);s.pc=0x66;memptr_=s.pc;q_=0;
        ticks=11;return finish(ticks);
    }
    bool injectedOpcode=false;
    if(irq_&&s.iff1&&eiDelay_==0){
        // On NMOS Z80, accepting INT immediately after LD A,I/R clears
        // IFF2 before the parity flag transfer has settled.
        if(previousLdAIR)s.af&=~std::uint16_t(P);
        s.halted=false;s.iff1=s.iff2=false;
        s.r=(s.r&0x80)|((s.r+1)&0x7f);
        q_=0; // Interrupt acknowledge resets the Q latch.
        if(s.interruptMode==0){
            // IM0's *first opcode* comes from the data bus, not memory at PC.
            // Additional operands (if any) come from the original PC.
            injectedOpcode=true;advance(6);
        }else{
            advance(7);push(s.pc);
            if(s.interruptMode==2){
                const std::uint16_t vector=std::uint16_t((unsigned(s.i)<<8)|interruptDataBus_);
                s.pc=readWord(vector);
                ticks=19;
            }else{s.pc=0x38;ticks=13;}
            memptr_=s.pc;return finish(ticks);
        }
    }
    if(s.halted){
        // HALT cycles repeatedly fetch at the next PC, discard the byte,
        // then refresh. PC remains fixed until an interrupt is accepted.
        (void)mem(s.pc);advance(1);
        s.r=(s.r&0x80)|((s.r+1)&0x7f);q_=0;return finish(4);
    }
    unsigned op=injectedOpcode?unsigned(interruptDataBus_):fetch();
    unsigned prefixCycles=0;
    // DD/FD prefixes are overridable: last one wins. Unaffected opcodes still execute.
    // Bound a malformed prefix-only stream so it cannot hang an emulator frame.
    while((op==0xdd||op==0xfd) && prefixCycles<256){
        indexPtr=(op==0xdd)?&s.ix:&s.iy;
        prefixCycles+=4;
        op=fetch();
    }
    if(op==0xdd||op==0xfd){unsupported_++;ticks=4;return finish(ticks+prefixCycles+(injectedOpcode?2u:0u));}
    if(op==0xcb){
        if(indexPtr){
            const int displacement=std::int8_t(byte());
            const unsigned addr=std::uint16_t(unsigned(*indexPtr)+displacement);
            const unsigned code=byte(); // DDCB final opcode is not an M1 opcode-fetch cycle.
            memptr_=std::uint16_t(addr);
            advance(2);const auto result=cbop(code,mem(addr),true,addr);advance(1);
            if(result.second){wr(addr,result.first);if((code&7)!=6)setreg(code&7,result.first,false);}
            ticks=((code>>6)==1)?16:19; // plus one DD/FD prefix = 20/23 T-states
        }else{
            const unsigned code=fetch(),reg=code&7;
            // Memory BIT takes the X/Y flags from WZ high, not the byte at (HL).
            const auto result=cbop(code,readreg(reg),reg==6,memptr_);if(reg==6)advance(1);if(result.second)setreg(reg,result.first);
            ticks=reg==6?((code>>6)==1?12:15):8;
        }
    }else if(op==0xed){indexPtr=nullptr; // DD/FD never affect an ED instruction.
        unsigned code=fetch(),x=code>>6,y=(code>>3)&7,z=code&7;
        ticks=8;
        if(x==1){
            if(z==0){memptr_=std::uint16_t(s.bc+1);unsigned v=inp(s.bc);if(y!=6)setreg(y,v);F((f()&C)|szp(v));ticks=12;}
            else if(z==1){memptr_=std::uint16_t(s.bc+1);out(s.bc,y==6?0:readreg(y));ticks=12;}
            else if(z==2){unsigned b=rp(y>>1);unsigned c=f()&C;unsigned v=(y&1)?s.hl+b+c:s.hl-b-c;
                unsigned sub=!(y&1);memptr_=std::uint16_t(s.hl+1);F(((v>>8)&(S|X|Y))|((v&65535)?0:Z)|(((s.hl^b^v)&0x1000)?H:0)|
                   ((sub?((s.hl^b)&(s.hl^v)&0x8000):(~(s.hl^b)&(s.hl^v)&0x8000))?P:0)|(sub?N:0)|((sub?(v&0x10000):(v>65535))?C:0));s.hl=v;ticks=15;}
            else if(z==3){unsigned address=word();memptr_=std::uint16_t(address+1);if(y&1){unsigned v=readWord(address);setrp(y>>1,v);}else{unsigned v=rp(y>>1);wr(address,v);wr(address+1,v>>8);}ticks=20;}
            else if(z==4){unsigned val=a(),res=-val;AF(res,(res&0x80?S:0)|((res&255)?0:Z)|(res&0x28)|(val?C:0)|((val&15)?H:0)|(val==0x80?P:0)|N);ticks=8;}
            else if(z==5){s.pc=pop();memptr_=s.pc;s.iff1=s.iff2;ticks=14;}
            else if(z==6){s.interruptMode= (y==2||y==6)?1:(y==3||y==7)?2:0;ticks=8;}
            else if(z==7){switch(y){
                case 0:s.i=a();ticks=9;break;
                case 1:s.r=a();ticks=9;break;
                case 2:{lastLdAIR_=true;const auto val=s.i;A(val);F((f()&C)|(val&(S|X|Y))|(val?0:Z)|(s.iff2?P:0));ticks=9;break;}
                case 3:{lastLdAIR_=true;const auto val=s.r;A(val);F((f()&C)|(val&(S|X|Y))|(val?0:Z)|(s.iff2?P:0));ticks=9;break;}
                case 4:case 5:{ // RRD / RLD: exchange accumulator low nibble and (HL) nibbles.
                    const unsigned v=mem(s.hl), av=a();
                    const unsigned newMem=(y==4)?((av<<4)|(v>>4)):((v<<4)|(av&15));
                    const unsigned newA=(y==4)?((av&0xf0)|(v&15)):((av&0xf0)|(v>>4));
                    advance(4);wr(s.hl,newMem);A(newA);memptr_=std::uint16_t(s.hl+1);F((f()&C)|szp(newA));ticks=18;break;}
                default:ticks=8;break; // undocumented ED aliases are NOPs
            }}
        }else if(x==2 && y>=4 && z<=3){ // Block transfer/compare, simplified repeat timing.
            const bool decrement=y==5||y==7,repeat=y>=6;
            if(z==0){unsigned v=mem(s.hl);wr(s.de,v);s.hl+=decrement?-1:1;s.de+=decrement?-1:1;s.bc--;
                const unsigned sum=(a()+v)&255;
                // LDx: undocumented flag 5 comes from bit 1, not bit 5.
                F((f()&(S|Z|C))|(s.bc?P:0)|(sum&X)|((sum&2)?Y:0));ticks=16;
                if(repeat&&s.bc){s.pc-=2;memptr_=std::uint16_t(s.pc+1);F((f()&~(X|Y))|((s.pc>>8)&(X|Y)));ticks=21;}
            }else if(z==1){unsigned v=mem(s.hl),res=(a()-v)&255;s.hl+=decrement?-1:1;s.bc--;
                const unsigned half=((a()^v^res)&16)?H:0;
                const unsigned adjusted=(res-(half?1u:0u))&255;
                F((f()&C)|(res&S)|(res?0:Z)|N|half|(s.bc?P:0)|(adjusted&X)|((adjusted&2)?Y:0));ticks=16;
                if(repeat&&s.bc&&res){s.pc-=2;memptr_=std::uint16_t(s.pc+1);F((f()&~(X|Y))|((s.pc>>8)&(X|Y)));ticks=21;}
                else memptr_=std::uint16_t(memptr_+(decrement?-1:1));
            }else if(z==2 || z==3){ // INI/IND/INIR/INDR and OUTI/OUTD/OTIR/OTDR
                advance(1);const unsigned beforeB=s.bc>>8;
                const unsigned port=s.bc;
                const unsigned value=z==2?inp(port):mem(s.hl);
                if(z==2)wr(s.hl,value);
                s.hl=std::uint16_t(s.hl+(decrement?-1:1));
                const unsigned newB=(beforeB-1)&255;
                s.bc=std::uint16_t((s.bc&255)|(newB<<8));
                if(z==3)out(s.bc,value); // B is decremented before the OUT bus cycle.
                // Zilog undocumented block-I/O flags: carry/half-carry from
                // value+adjusted C (IN) or value+new L (OUT), and parity
                // from low three sum bits XOR decremented B.
                const unsigned added=z==2?((s.bc+(decrement?-1:1))&255):(s.hl&255);
                const unsigned sum=value+added;
                F((newB&(S|X|Y))|(newB?0:Z)|((value&0x80)?N:0)|
                  (sum>255?(H|C):0)|(parity(((sum&7)^newB)&255)?P:0));
                ticks=16;
                if(repeat&&newB){
                    s.pc-=2;memptr_=std::uint16_t(s.pc+1);ticks=21;
                    // The extra five T-states overwrite X/Y from the rewound
                    // ED address, and on block I/O also alter H and P/V.
                    // Hardware observations: David Banks, Z80Decoder Undocumented Flags.
                    unsigned flags=(f()&~(X|Y))|((s.pc>>8)&(X|Y));
                    unsigned parityInput=newB;
                    if(flags&C){
                        const bool negative=(value&128)!=0;
                        parityInput=negative?newB-1:newB+1;
                        flags&=~H;
                        if((newB&15)==(negative?0u:15u))flags|=H;
                    }
                    if(!parity(parityInput&7))flags^=P;
                    F(flags);
                }
                else memptr_=std::uint16_t((z==2?port:s.bc)+(decrement?-1:1));
            }
        }
        // All other ED opcodes are documented hardware two-byte NOPs (8T),
        // including DD/FD-prefixed ED sequences. Do not report them as
        // unsupported: doing so breaks real games that rely on ED aliases.
    }else{
        unsigned x=op>>6,y=(op>>3)&7,z=op&7,p=y>>1,q=y&1;
        if(x==0){
            if(z==0){if(y==0)ticks=4;
                else if(y==1){std::swap(s.af,s.af2);ticks=4;}
                else if(y==2){int8_t d=std::int8_t(byte());s.bc=std::uint16_t((((s.bc>>8)-1)&255)<<8|(s.bc&255));if(s.bc&0xff00){s.pc+=d;memptr_=s.pc;ticks=13;}else ticks=8;}
                else if(y==3){s.pc+=std::int8_t(byte());memptr_=s.pc;ticks=12;}
                else{int8_t d=std::int8_t(byte());if(cond(y-4)){s.pc+=d;memptr_=s.pc;ticks=12;}else ticks=7;}
            }else if(z==1){if(!q){setrp(p,word());ticks=10;}else{addhl(rp(p));ticks=11;}}
            else if(z==2){
                if(!q){
                    if(p<=1){const unsigned addr=p==0?s.bc:s.de;wr(addr,a());
                        memptr_=std::uint16_t((a()<<8)|((addr+1)&255));}
                    else if(p==2){const unsigned addr=word();wr(addr,rp(2));wr(std::uint16_t(addr+1),rp(2)>>8);
                        memptr_=std::uint16_t(addr+1);}
                    else {const unsigned addr=word();wr(addr,a());
                        memptr_=std::uint16_t((a()<<8)|((addr+1)&255));}
                }else{
                    if(p<=1){const unsigned addr=p==0?s.bc:s.de;A(mem(addr));memptr_=std::uint16_t(addr+1);}
                    else if(p==2){const unsigned addr=word();setrp(2,readWord(addr));
                        memptr_=std::uint16_t(addr+1);}
                    else {const unsigned addr=word();A(mem(addr));memptr_=std::uint16_t(addr+1);}
                }
                ticks=p==2?16:p==3?13:7;
            }
            else if(z==3){setrp(p,rp(p)+(q?-1:1));ticks=6;}
            else if(z==4){const auto v=incdec(readreg(y),false);if(y==6)advance(1);setreg(y,v);ticks=y==6?11:4;if(indexPtr&&y==6)ticks+=8;}
            else if(z==5){const auto v=incdec(readreg(y),true);if(y==6)advance(1);setreg(y,v);ticks=y==6?11:4;if(indexPtr&&y==6)ticks+=8;}
            else if(z==6){if(indexPtr&&y==6){addressHL(0);const auto v=byte();advance(2);setreg(y,v);}else setreg(y,byte());ticks=y==6?10:7;if(indexPtr&&y==6)ticks+=5;}
            else {unsigned av=a(),carry=0,res=av;
                switch(y){case 0:carry=(av>>7)&1;res=((av<<1)|carry)&255;break;
                  case 1:carry=av&1;res=(av>>1)|(carry<<7);break;
                  case 2:carry=(av>>7)&1;res=((av<<1)|(f()&C))&255;break;
                  case 3:carry=av&1;res=(av>>1)|((f()&C)<<7);break;
                  case 4:{unsigned correction=0;bool c=f()&C;
                      // NMOS Z80 chooses the correction from the original A,
                      // H and C in BOTH directions. N only chooses add/sub.
                      if((f()&H)||(av&15)>9)correction|=6;
                      if(c||av>0x99){correction|=0x60;c=true;}
                      res=(av+((f()&N)?-int(correction):int(correction)))&255;
                      F((f()&N)|(c?C:0)|szp(res)|(((av^res)&16)?H:0));A(res);ticks=4;break;}
                  case 5:A(~av);F((f()&(S|Z|P|C))|H|N|((~av)&(X|Y)));ticks=4;break;
                  case 6:carry=1;F((f()&(S|Z|P))|(((((prefixCycles?0u:q_)^f())|av))&(X|Y))|C);ticks=4;break;
                  case 7:carry=(f()&C)==0;F((f()&(S|Z|P))|(((((prefixCycles?0u:q_)^f())|av))&(X|Y))|(carry?C:0)|((f()&C)?H:0));ticks=4;break;}
                if(y<4){A(res);F((f()&(S|Z|P))|(res&(X|Y))|(carry?C:0));ticks=4;}
            }
        }else if(x==1){
            if(op==0x76){s.halted=true;ticks=4;}
            else{ // With (IX+d), the other operand H/L is the *real* H/L.
                const bool memReg=y==6||z==6;
                setreg(y,readreg(z,!memReg),!memReg);
                ticks=memReg?7:4;
                if(indexPtr&&memReg)ticks+=8;
            }
        }else if(x==2){alu(y,readreg(z));ticks=z==6?7:4;if(indexPtr&&z==6)ticks+=8;}
        else {
            if(z==0){if(cond(y)) {advance(1);s.pc=pop();memptr_=s.pc;ticks=11;}else ticks=5;}
            else if(z==1){if(!q){unsigned n=pop();switch(p){case 0:s.bc=n;break;case 1:s.de=n;break;case 2:setrp(2,n);break;case 3:s.af=n;break;}ticks=10;}
                else{if(p==0){s.pc=pop();memptr_=s.pc;ticks=10;}else if(p==1){std::swap(s.bc,s.bc2);std::swap(s.de,s.de2);std::swap(s.hl,s.hl2);ticks=4;}
                    else if(p==2){s.pc=rp(2);ticks=4;}else{s.sp=rp(2);ticks=6;}}}
            else if(z==2){unsigned addr=word();memptr_=std::uint16_t(addr);if(cond(y))s.pc=addr;ticks=10;}
            else if(z==3){switch(y){case 0:s.pc=word();memptr_=s.pc;ticks=10;break;
                case 2:{unsigned port=byte()|(a()<<8);out(port,a());memptr_=std::uint16_t((a()<<8)|((port+1)&255));ticks=11;break;}
                case 3:{unsigned port=byte()|(a()<<8);A(inp(port));memptr_=std::uint16_t(port+1);ticks=11;break;}
                case 4:{unsigned n=readWord(s.sp);const unsigned old=rp(2);advance(1);wr(std::uint16_t(s.sp+1),old>>8);wr(s.sp,old);setrp(2,n);memptr_=std::uint16_t(n);ticks=19;break;}
                case 5:std::swap(s.de,s.hl);ticks=4;break; // DD/FD intentionally ignored
                case 6:s.iff1=s.iff2=false;ticks=4;break;
                case 7:s.iff1=s.iff2=true;eiDelay_=2;ticks=4;break;
                default:unsupported_++;ticks=4;break;}}
            else if(z==4){unsigned adr=word();memptr_=std::uint16_t(adr);if(cond(y)){pushInstruction(s.pc);s.pc=adr;ticks=17;}else ticks=10;}
            else if(z==5){if(!q){pushInstruction(p==0?s.bc:p==1?s.de:p==2?rp(2):s.af);ticks=11;}
                else if(p==0){unsigned adr=word();pushInstruction(s.pc);s.pc=adr;memptr_=s.pc;ticks=17;}
                else {unsupported_++;ticks=4;}}
            else if(z==6){alu(y,byte());ticks=7;}
            else {pushInstruction(s.pc);s.pc=y*8;memptr_=s.pc;ticks=11;}
        }
    }
    if(eiDelay_)eiDelay_--;
    // The interrupt acknowledge M1 is six T-states versus the ordinary
    // four-T opcode fetch. IM0 substitutes the supplied opcode for fetch.
    ticks+=prefixCycles+(injectedOpcode?2u:0u);
    // For a non-flag-changing instruction Q is cleared even when F itself
    // is preserved (notably POP AF and EX AF,AF').
    q_=flagWritten?std::uint8_t(f()):0;
    return finish(ticks);
}
}
