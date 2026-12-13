#!/usr/bin/env python3
"""Optional Xvfb/XTest desktop smoke test. Run on a dedicated virtual display."""
import os,time,subprocess,tempfile,pathlib,sys,shutil
from Xlib import X, display, XK
from Xlib.ext import xtest
base=pathlib.Path(tempfile.mkdtemp(prefix='gg-ui-test-'))
(base/'home').mkdir()
env={**os.environ,'SDL_AUDIODRIVER':'dummy','SDL_RENDER_DRIVER':'software','HOME':str(base/'home'),'XDG_DATA_HOME':str(base),'GSETTINGS_BACKEND':'memory'}
# A tiny synthetic ROM makes the smoke test independent of proprietary media.
rom=base/'test.gg'
rom.write_bytes(bytes([0x3a,0,0xc0,0x3c,0x32,0,0xc0,0xc3,0,0])+bytes(32768-10))
if len(sys.argv)>1: rom=pathlib.Path(sys.argv[1]).resolve()
project=pathlib.Path(__file__).resolve().parents[1]
p=subprocess.Popen([os.environ.get('CGG_EXECUTABLE',str(project/'build/CipherGameGear')),str(rom)],env=env,stdout=open(base/'stdout.log','w'),stderr=open(base/'stderr.log','w'))
d=display.Display();root=d.screen().root
def getwin(needle):
 for w in root.query_tree().children:
  try:
   if needle in (w.get_wm_name() or '') and w.get_attributes().map_state==X.IsViewable:return w
  except:pass
 return None
for i in range(100):
 w=getwin('CipherGameGear')
 if w:break
 time.sleep(.05)
assert w,'no SDL window'
for _ in range(100):
 if 'ROM LOADED' in (base/'stderr.log').read_text():break
 time.sleep(.1)
w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(1.0)
geo=w.get_geometry();ox,oy=geo.x,geo.y
print('window',ox,oy,geo.width,geo.height,flush=True)
def click(x,y):
 xtest.fake_input(d,X.MotionNotify,x=ox+x,y=oy+y);d.sync();time.sleep(.08)
 xtest.fake_input(d,X.ButtonPress,1);xtest.fake_input(d,X.ButtonRelease,1);d.sync();time.sleep(.16)
def key(k,hold=.35):
 code=d.keysym_to_keycode(XK.string_to_keysym(k));xtest.fake_input(d,X.KeyPress,code);d.sync();time.sleep(hold);xtest.fake_input(d,X.KeyRelease,code);d.sync();time.sleep(.18)
def combo(k):
 code=d.keysym_to_keycode(XK.string_to_keysym('Control_L'));xtest.fake_input(d,X.KeyPress,code);d.sync();key(k);xtest.fake_input(d,X.KeyRelease,code);d.sync()
def files(ext):return list(base.rglob('*'+ext))
def wait_for(predicate, message, seconds=12):
 deadline=time.monotonic()+seconds
 while time.monotonic()<deadline:
  if predicate():return
  if p.poll() is not None:raise AssertionError(f'Emulator exited: {p.returncode}')
  time.sleep(.1)
 raise AssertionError(message)
def choose(title,path):
 wait_for(lambda:getwin(title), 'chooser not visible: '+title)
 dialog=getwin(title);dialog.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.4)
 combo('l');time.sleep(.3)
 for char in str(path):
  names={'/':'slash','-':'minus','_':'underscore','.':'period',' ':'space'}
  sym=names.get(char,char.lower() if char.isupper() else char)
  shift=char.isupper() or char=='_'
  if char=='_':sym='minus'
  code=d.keysym_to_keycode(XK.string_to_keysym(sym));assert code,(char,sym)
  sh=d.keysym_to_keycode(XK.string_to_keysym('Shift_L'))
  if shift:xtest.fake_input(d,X.KeyPress,sh)
  xtest.fake_input(d,X.KeyPress,code);xtest.fake_input(d,X.KeyRelease,code)
  if shift:xtest.fake_input(d,X.KeyRelease,sh)
  d.sync();time.sleep(.015)
 key('Return',.08)
 wait_for(lambda:not getwin(title),'chooser did not close: '+title)
 w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.25)

try:
 key('F5');assert files('.state'),'state missing';key('F8');key('F9');assert files('.png'),'screenshot missing';key('r',.3);key('t',.3)
 key('F10');time.sleep(.6);key('F12');assert files('.avi'),'AVI missing'
 # Menu navigation is independent of DPI/font metrics.
 def menu(index,row,sub=None):
  combo('F1')
  for _ in range(index):key('Right',.02)
  for _ in range(row):key('Down',.02)
  key('Return',.02)
  if sub is not None:
   for _ in range(sub):key('Down',.02)
   key('Return',.02)
 menu(3,0) # Preferences / General
 click(260,231) # Dark appearance (third row)
 key('Escape')
 menu(3,1) # controller panel
 cw=min(900,geo.width-40);x=(geo.width-cw)//2;rh=min(29,(geo.height-24-235)//15)
 click(x+cw*42//100+40,183+4*rh+rh//2);key('c');click(int(geo.width*.625),geo.height-24-33);click(int(geo.width*.875),geo.height-24-33)
 menu(3,5) # hardware
 click(100,200);click(geo.width//2,geo.height-24-33)
 menu(4,1,0);time.sleep(.5);menu(4,1,1);assert files('.tas'),'TAS missing'
 # Native chooser lifecycle cancel via Escape.
 combo('o')
 for _ in range(100):
  if getwin('Load Sega Game Gear ROM'):break
  time.sleep(.1)
 time.sleep(.5)
 print('windows:',[(x.id,x.get_wm_name()) for x in root.query_tree().children],flush=True)
 chooser=getwin('Load Sega Game Gear ROM');assert chooser,'chooser not visible'
 chooser.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.5);key('Escape')
 for _ in range(100):
  if not getwin('Load Sega Game Gear ROM'):break
  time.sleep(.1)
 assert not getwin('Load Sega Game Gear ROM'),'chooser still visible'
 # Restore SDL input focus after helper on bare Xvfb (no WM).
 w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.2)
 # Playback actual movie recorded by the desktop, including native file selection.
 menu(4,1,2);choose('Open TAS Recording',files('.tas')[0])
 wait_for(lambda:'TAS PLAYBACK COMPLETE' in (base/'stderr.log').read_text(),'movie did not finish')
 # Select a distinct ROM through the real GTK chooser; validate application loaded it.
 second=base/'second.gg';second.write_bytes(rom.read_bytes())
 combo('o');choose('Load Sega Game Gear ROM',second)
 wait_for(lambda:'ROM LOADED: second.gg' in (base/'stderr.log').read_text(),'selected ROM not loaded')
 # Fullscreen cycle; test real window transitions.
 key('Escape');time.sleep(.2);key('Escape');time.sleep(.2);key('Escape');time.sleep(.2)
 # Re-find geometry after fullscreen changes.
 geo=w.get_geometry();ox,oy=geo.x,geo.y
 menu(0,2);p.wait(timeout=5)
 assert p.returncode==0
 log=(base/'stderr.log').read_text()
 for expected in ('STATE SAVED','STATE LOADED','SCREENSHOT SAVED','VIDEO SAVED','BINDINGS SAVED','HARDWARE CONFIGURATION UPDATED','TAS SAVED','TAS PLAYBACK','TAS PLAYBACK COMPLETE','ROM LOADED: second.gg'):
  assert expected in log,expected
 print(log)
 if shutil.which('ffprobe'):
  subprocess.run(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,sample_rate,channels','-of','compact',str(files('.avi')[0])],check=True)
 cfg=base/'HodgkinsStudios/CipherGG/config/desktop.ini'
 assert cfg.exists()
 assert 'desktop 2 ' in cfg.read_text(), 'dark theme not persisted'
 assert 'bind 4 6 ' in cfg.read_text(), 'remap not persisted'
 print('UI smoke PASS; isolated outputs:',base)
finally:
 if p.poll() is None:p.kill();p.wait(timeout=4)
