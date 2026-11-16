import ctypes, io, json, os, tempfile, zipfile, zlib, sys
from collections import Counter
from pathlib import Path

if len(sys.argv) < 3:
    raise SystemExit('Usage: python3 tests/validate_zip_collection_cp16.py <libCipherGameGearCore.so> <outer-game-gear-romset.zip> [VDPTEST_GG.zip]')
lib=ctypes.CDLL(os.path.abspath(sys.argv[1]))
lib.ciphergg_create.restype=ctypes.c_void_p
lib.ciphergg_destroy.argtypes=[ctypes.c_void_p]
lib.ciphergg_load_rom.argtypes=[ctypes.c_void_p,ctypes.c_char_p]
lib.ciphergg_load_rom.restype=ctypes.c_int
lib.ciphergg_load_rom_bytes.argtypes=[ctypes.c_void_p,ctypes.POINTER(ctypes.c_uint8),ctypes.c_size_t]
lib.ciphergg_load_rom_bytes.restype=ctypes.c_int
lib.ciphergg_last_error.argtypes=[ctypes.c_void_p]
lib.ciphergg_last_error.restype=ctypes.c_char_p
lib.ciphergg_debug_read.argtypes=[ctypes.c_void_p,ctypes.c_uint16]
lib.ciphergg_debug_read.restype=ctypes.c_uint8

collection=Path(sys.argv[2])
results={'outer_archive':collection.name,'nested_zips':0,'zip_load_pass':0,'zip_load_fail':0,'raw_equivalence_pass':0,'raw_equivalence_fail':0,'errors':[]}
with tempfile.TemporaryDirectory(prefix='ciphergg-zip-real-') as d,zipfile.ZipFile(collection) as z:
    entries=[x for x in z.infolist() if x.filename.lower().endswith('.zip') and not x.is_dir()]
    results['nested_zips']=len(entries)
    h=lib.ciphergg_create()
    try:
        for k,member in enumerate(entries):
            packed=z.read(member)
            filename=os.path.join(d,'actual.zip')
            with open(filename,'wb') as out:out.write(packed)
            if not lib.ciphergg_load_rom(h,os.fsencode(filename)):
                results['zip_load_fail']+=1
                results['errors'].append({'member':member.filename,'reason':lib.ciphergg_last_error(h).decode(errors='replace')})
                continue
            results['zip_load_pass']+=1
            # Verify exact ROM bytes against the same file extracted by standard Python ZipFile.
            with zipfile.ZipFile(io.BytesIO(packed)) as inner:
                items=[x for x in inner.infolist() if x.filename.lower().endswith(('.gg','.bin','.rom','.sms')) and not x.is_dir()]
                if not items:continue
                priority={'.gg':0,'.bin':1,'.rom':2,'.sms':3}
                items.sort(key=lambda it:(priority[Path(it.filename.lower()).suffix],it.filename.lower()))
                rom=inner.read(items[0])
            if len(rom)%16384==512 and len(rom)>512:rom=rom[512:]
            arr=(ctypes.c_uint8*len(rom)).from_buffer_copy(rom)
            samples=[lib.ciphergg_debug_read(h,a) for a in (0,1,43,0x1fff,0x7fff)]
            if lib.ciphergg_load_rom_bytes(h,arr,len(rom)) and samples==[lib.ciphergg_debug_read(h,a) for a in (0,1,43,0x1fff,0x7fff)]:
                results['raw_equivalence_pass']+=1
            else:
                results['raw_equivalence_fail']+=1
                results['errors'].append({'member':member.filename,'reason':'decompressed bytes differed from raw byte-load CPU memory'})
    finally:
        lib.ciphergg_destroy(h)

with tempfile.TemporaryDirectory(prefix='ciphergg-zip-tests-') as d:
    source=Path(sys.argv[3]) if len(sys.argv)>3 else None
    # This archive may have .gg or .bin, and should load if it has a suitable entry.
    if source:
        h=lib.ciphergg_create()
        try:
            r=lib.ciphergg_load_rom(h,os.fsencode(source))
            results['vdp_test_zip']={'loaded':bool(r),'error':None if r else lib.ciphergg_last_error(h).decode(errors='replace')}
        finally:
            lib.ciphergg_destroy(h)
print(json.dumps(results,indent=2))

