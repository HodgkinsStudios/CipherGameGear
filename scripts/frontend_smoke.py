#!/usr/bin/env python3
"""Optional Xvfb/XTest desktop smoke test. Run on a dedicated virtual display."""
import os,time,subprocess,tempfile,pathlib,sys,shutil
from Xlib import X, display, XK
from Xlib.ext import xtest
base=pathlib.Path(tempfile.mkdtemp(prefix='gg-ui-test-'))
env={**os.environ,'SDL_AUDIODRIVER':'dummy','XDG_DATA_HOME':str(base),'GSETTINGS_BACKEND':'memory'}
# A tiny synthetic ROM makes the smoke test independent of proprietary media.
rom=base/'test.gg'
rom.write_bytes(bytes([0x3a,0,0xc0,0x3c,0x32,0,0xc0,0xc3,0,0])+bytes(32768-10))
if len(sys.argv)>1: rom=pathlib.Path(sys.argv[1]).resolve()
project=pathlib.Path(__file__).resolve().parents[1]
p=subprocess.Popen([str(project/'build/CipherGameGear'),str(rom)],env=env,stdout=open(base/'stdout.log','w'),stderr=open(base/'stderr.log','w'))
d=display.Display();root=d.screen().root
def getwin(needle):
 for w in root.query_tree().children:
  try:
   if needle in (w.get_wm_name() or ''):return w
  except:pass
 return None
for i in range(100):
 w=getwin('CipherGameGear')
 if w:break
 time.sleep(.05)
assert w,'no SDL window'; w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.3)
geo=w.get_geometry();ox,oy=geo.x,geo.y
print('window',ox,oy,geo.width,geo.height,flush=True)
def click(x,y):
 xtest.fake_input(d,X.MotionNotify,x=ox+x,y=oy+y);d.sync();time.sleep(.08)
 xtest.fake_input(d,X.ButtonPress,1);xtest.fake_input(d,X.ButtonRelease,1);d.sync();time.sleep(.16)
def key(k,hold=.14):
 code=d.keysym_to_keycode(XK.string_to_keysym(k));xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(hold);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.12)
def combo(k):
 code=d.keysym_to_keycode(XK.string_to_keysym('Control_L'));xtest.fake_input(d,X.KeyPress,code);d.sync();key(k);xtest.fake_input(d,X.KeyRelease,code);d.sync()
def files(ext):return list(base.rglob('*'+ext))
try:
 key('F5');assert files('.state'),'state missing';key('F8');key('F9');assert files('.png'),'screenshot missing';key('r',.3);key('t',.3)
 key('F10');time.sleep(.6);key('F12');assert files('.avi'),'AVI missing'
 # input menu -> controller panel; remap button 1, persist.
 click(123,18);click(123,54);click(100+900*42//100+40,183+4*29+10);key('c');click(685,655);click(940,655)
 # Settings -> hardware panel, switch Japan then return.
 click(240,18);click(240,86);click(100,200);click(550,655)
 # TAS record and stop.
 click(625,18);click(625,54);time.sleep(.5);click(625,18);click(625,86);assert files('.tas'),'TAS missing'
 # Native chooser lifecycle cancel via Escape.
 combo('o');time.sleep(.7)
 print('windows:',[(x.id,x.get_wm_name()) for x in root.query_tree().children],flush=True)
 chooser=getwin('Load Sega Game Gear ROM');assert chooser,'chooser not visible'
 chooser.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.3);key('Escape');time.sleep(.7)
 assert not getwin('Load Sega Game Gear ROM'),'chooser still visible'
 # Restore SDL input focus after helper on bare Xvfb (no WM).
 w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.2)
 # Fullscreen cycle; test real window transitions.
 key('Escape');time.sleep(.2);key('Escape');time.sleep(.2);key('Escape');time.sleep(.2)
 # Re-find geometry after fullscreen changes.
 geo=w.get_geometry();ox,oy=geo.x,geo.y
 click(38,18);click(38,150);p.wait(timeout=5)
 assert p.returncode==0
 log=(base/'stderr.log').read_text()
 for expected in ('STATE SAVED','STATE LOADED','SCREENSHOT SAVED','VIDEO SAVED','BINDINGS SAVED','HARDWARE CONFIGURATION UPDATED','TAS SAVED'):
  assert expected in log,expected
 print(log)
 if shutil.which('ffprobe'):
  subprocess.run(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,sample_rate,channels','-of','compact',str(files('.avi')[0])],check=True)
 print('UI smoke PASS; isolated outputs:',base)
finally:
 if p.poll() is None:p.kill();p.wait(timeout=4)
