#!/usr/bin/env python3
"""Generate a real state in v0.3 and load it in v0.3.1 on an isolated Xvfb display."""
import hashlib, os, pathlib, subprocess, sys, tempfile, time
from Xlib import X, display, XK
from Xlib.ext import xtest
if len(sys.argv)!=3:raise SystemExit('Usage: legacy_state_smoke.py OLD_EXECUTABLE NEW_EXECUTABLE')
base=pathlib.Path(tempfile.mkdtemp(prefix='cgg-legacy-')); (base/'home').mkdir()
rom=base/'fixture.gg'; rom.write_bytes(bytes([0x3a,0,0xc0,0x3c,0x32,0,0xc0,0xc3,0,0])+bytes(32768-10))
env={**os.environ,'SDL_AUDIODRIVER':'dummy','SDL_RENDER_DRIVER':'software','HOME':str(base/'home'),'XDG_DATA_HOME':str(base/'data'),'GSETTINGS_BACKEND':'memory'}
d=display.Display(); root=d.screen().root

def wait_for(f,message,seconds=12):
 deadline=time.monotonic()+seconds
 while time.monotonic()<deadline:
  x=f()
  if x:return x
  time.sleep(.1)
 raise AssertionError(message)
def window():
 for w in root.query_tree().children:
  try:
   if 'CipherGameGear' in (w.get_wm_name() or '') and w.get_attributes().map_state==X.IsViewable:return w
  except Exception:pass
 return None
def key(name):
 code=d.keysym_to_keycode(XK.string_to_keysym(name));xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(.5);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.25)
def run(exe,phase,action):
 log=base/(phase+'.log')
 with log.open('w') as f:
  p=subprocess.Popen([str(pathlib.Path(exe).resolve()),str(rom)],env=env,stdout=f,stderr=f)
  try:
   w=wait_for(window,'window missing');wait_for(lambda:'ROM LOADED' in log.read_text(),'ROM failed to load');w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(1)
   key(action);wait_for(lambda:('STATE SAVED' if action=='F5' else 'STATE LOADED') in log.read_text(),'state action failed')
   # SDL reacts to WM_DELETE_WINDOW without an actual window manager.
   from Xlib.protocol import event
   msg=event.ClientMessage(window=w,client_type=d.intern_atom('WM_PROTOCOLS'),data=(32,[d.intern_atom('WM_DELETE_WINDOW'),X.CurrentTime,0,0,0]));w.send_event(msg,event_mask=0);d.sync();p.wait(timeout=8);assert p.returncode==0
  finally:
   if p.poll() is None:p.kill();p.wait()
 print(phase,log.read_text(),flush=True)
old=base/'data/HodgkinsStudios/CipherGameGear';new=base/'data/HodgkinsStudios/CipherGG'
run(sys.argv[1],'v03','F5');states=list(old.glob('SaveState/*.state'));assert len(states)==1
original=states[0].read_bytes();assert original[:4]==b'GGS1';assert not new.exists()
run(sys.argv[2],'v031','F8');assert (new/'SaveState'/states[0].name).read_bytes()==original;assert states[0].read_bytes()==original
assert (new/'config/migration-v031.done').exists();print('LEGACY STATE PASS',hashlib.sha256(original).hexdigest(),base)
