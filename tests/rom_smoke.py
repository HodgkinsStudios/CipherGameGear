import zipfile, io, ctypes, collections, time, pathlib, json
base=str(pathlib.Path(__file__).resolve().parent.parent)
lib=ctypes.CDLL(base+'/build/libCipherGameGearCore.so')
lib.ciphergg_create.restype=ctypes.c_void_p
lib.ciphergg_destroy.argtypes=[ctypes.c_void_p]
lib.ciphergg_load_rom_bytes.argtypes=[ctypes.c_void_p,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t]
lib.ciphergg_load_rom_bytes.restype=ctypes.c_int
lib.ciphergg_run_frame.argtypes=[ctypes.c_void_p]
lib.ciphergg_run_frame.restype=ctypes.c_int
lib.ciphergg_framebuffer.argtypes=[ctypes.c_void_p]
lib.ciphergg_framebuffer.restype=ctypes.POINTER(ctypes.c_uint32)
lib.ciphergg_debug_pc.argtypes=[ctypes.c_void_p]
lib.ciphergg_debug_pc.restype=ctypes.c_uint16
lib.ciphergg_cpu_cycles.argtypes=[ctypes.c_void_p]
lib.ciphergg_cpu_cycles.restype=ctypes.c_uint64
lib.ciphergg_debug_unsupported_opcodes.argtypes=[ctypes.c_void_p]
lib.ciphergg_debug_unsupported_opcodes.restype=ctypes.c_uint32
lib.ciphergg_load_bios_bytes.argtypes=[ctypes.c_void_p,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t]
lib.ciphergg_load_bios_bytes.restype=ctypes.c_int
import sys
if len(sys.argv)!=2:raise SystemExit("Usage: python3 tests/rom_smoke.py '/path/to/your-gamegear-romset.zip'")
romset=sys.argv[1]
with zipfile.ZipFile(romset) as zz:
  files=zz.namelist()
  choices=['Super Columns (USA, Europe).zip','Ms. Pac-Man (USA).zip','Sonic The Hedgehog (World).zip','Batman Returns (World).zip','KLAX (USA, Europe).zip']
  results=[]
  for choice in choices:
    if choice not in files:
       continue
    inner=zipfile.ZipFile(io.BytesIO(zz.read(choice)))
    romname=next((n for n in inner.namelist() if n.lower().endswith(('.gg','.bin'))),None)
    if not romname:continue
    rom=inner.read(romname)
    handle=lib.ciphergg_create()
    try:
       raw=(ctypes.c_uint8*len(rom)).from_buffer_copy(rom)
       assert lib.ciphergg_load_rom_bytes(handle,raw,len(rom))==1
       frame_counts=[]; pcs=[]; succeeded=0
       start=time.time()
       for fr in range(90):
         if not lib.ciphergg_run_frame(handle):break
         succeeded+=1
         if fr in (0,14,29,59,89):
           pix=lib.ciphergg_framebuffer(handle)
           n=sum(pix[i]!=0xff000000 for i in range(160*144))
           frame_counts.append([fr+1,n])
           pcs.append(lib.ciphergg_debug_pc(handle))
       result={'rom':choice,'bytes':len(rom),'frames':succeeded,'frame_nonblack':frame_counts,'pc_samples':pcs,'z80_cycles':lib.ciphergg_cpu_cycles(handle),'unsupported_count':lib.ciphergg_debug_unsupported_opcodes(handle),'elapsed_s':round(time.time()-start,2)}
       print(json.dumps(result),flush=True)
       results.append(result)
    finally:lib.ciphergg_destroy(handle)
print('Completed',len(results),'tests. Save stdout for your own records.')
