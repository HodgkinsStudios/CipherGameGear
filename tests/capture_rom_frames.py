#!/usr/bin/env python3
"""Local-only ROM framebuffer diagnostic. Never exports ROM/BIOS bytes."""
import argparse,ctypes as c,io,pathlib,zipfile,collections
from PIL import Image
ap=argparse.ArgumentParser();ap.add_argument('--collection',required=True);ap.add_argument('--game',action='append',required=True);ap.add_argument('--frames',type=int,default=240);ap.add_argument('--output',type=pathlib.Path,required=True);args=ap.parse_args()
lib=c.CDLL(str(pathlib.Path(__file__).resolve().parents[1]/'build/libCipherGameGearCore.so'))
lib.ciphergg_create.restype=c.c_void_p;lib.ciphergg_destroy.argtypes=[c.c_void_p];lib.ciphergg_load_rom_bytes.argtypes=[c.c_void_p,c.POINTER(c.c_uint8),c.c_size_t];lib.ciphergg_run_frame.argtypes=[c.c_void_p];lib.ciphergg_framebuffer.argtypes=[c.c_void_p];lib.ciphergg_framebuffer.restype=c.POINTER(c.c_uint32)
args.output.mkdir(parents=True,exist_ok=True)
with zipfile.ZipFile(args.collection) as z:
    for game in args.game:
        x=next((n for n in z.namelist() if n.startswith(game+' (') and n.lower().endswith('.zip')),None)
        if x is None:print('not found:',game);continue
        with zipfile.ZipFile(io.BytesIO(z.read(x))) as inner:
            rom=inner.read(next(n for n in inner.namelist() if n.lower().endswith(('.gg','.sms','.bin'))))
        raw=(c.c_uint8*len(rom)).from_buffer_copy(rom);h=lib.ciphergg_create()
        try:
            assert lib.ciphergg_load_rom_bytes(h,raw,len(rom))==1
            for i in range(args.frames):assert lib.ciphergg_run_frame(h)==1
            words=lib.ciphergg_framebuffer(h)
            frame=[int(words[j]) for j in range(160*144)]
            counts=collections.Counter(frame)
            im=Image.new('RGB',(160,144));im.putdata([((x>>16)&255,(x>>8)&255,x&255) for x in frame])
            target=args.output/(game.replace(' ','_').replace('.','')+f'_frame{args.frames}.png')
            im.resize((640,576),Image.Resampling.NEAREST).save(target)
            print(game,'unique_colors=',len(counts),'top=',[(hex(k),v) for k,v in counts.most_common(6)],'image=',target)
        finally:lib.ciphergg_destroy(h)
