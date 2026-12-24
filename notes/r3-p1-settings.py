#!/usr/bin/env python3
"""r3-p1-settings.py [--dry]   run in the top folder of a Tricky worktree.
Makes the options from 0x1650 (MasterVolume) to 0x16B8 (Language) of tGameOptions a struct of their own, tGameSettings, and
turns every Options.X / options->X / getOptions()->X of those members into ...Settings.X. Needed by cGame::Init."""
import re,sys,glob
dry='--dry' in sys.argv
H='src/main/gamedata.h'
s=open(H).read()
if 'struct tGameSettings' in s: sys.exit('already done')
a=s.index('    // Descriptive name: The volume of all sound.\n    /* 0x1650 */ float MasterVolume;')
m=re.compile(r'    /\* 0x16B8 \*/ int Language;[^\n]*\n').search(s,a); b=m.end()
block=s[a:b]
names=re.findall(r'/\* 0x16[0-9A-F]{2} \*/ [\w]+ (\w+)',block)
def off(q): return '/* 0x%02X */'%(int(q[1],16)-0x1650)
inner=re.sub(r'/\* 0x(16[0-9A-F]{2}) \*/',off,block)
# the members SSX 3's tBEOptionDB has too: its names (without the i in front)
for old,name,ssx in (('SpeechVolume','CharVolume','iCharVolume'),('SFXVolume','SFXVolume','iSFXVolume'),('SoundMode','SoundMode','iSoundMode'),('Brightness','Brightness','iBrightness'),('Language','Language','iLanguage')):
    inner,c=re.subn(r'// Descriptive name: ([^\n]*\n +/\* 0x\w\w \*/ \w+) %s;'%old,r'// SSX 3 name (%s): \1 %s;'%(ssx,name),inner); assert c==1,old
struct=('// Descriptive name: what the player sets in the options menus: sound, pads, display and language. SSX 3 keeps the same\n'
'// settings in a struct of their own too (tBEOptionDB). cGame::Init makes its address and reads the vibration from it.\n'
'// Size 0x6C.\nstruct tGameSettings {\n'+inner+'};\n\n')
new=s[:a]+'    // Descriptive name: The settings of the options menus.\n    /* 0x1650 */ tGameSettings Settings;\n'+s[b:]
# in front of tGameOptions and the comment lines above it
k=re.search(r'(?:^//[^\n]*\n)*^(?:struct|class) tGameOptions \{',new,re.M).start()
new=new[:k]+struct+new[k:]
g='    tGameOptions* getOptions() { return &Options; } // descriptive name\n'; assert g in new
new=new.replace(g,g+'    tGameSettings* getSettings() { return &Options.Settings; } // descriptive name\n')
print(len(names),'members:',' '.join(names))
if not dry: open(H,'w').write(new)
pat=re.compile(r'\b(Options\.|Options->|getOptions\(\)->|options->)(?=(?:%s)\b)'%'|'.join(names))
tot=0
for f in sorted(glob.glob('src/**/*.cpp',recursive=True)+glob.glob('src/**/*.h',recursive=True)):
    t=open(f,encoding='utf-8',newline='').read(); n,c=pat.subn(r'\1Settings.',t); n=n.replace('Settings.SpeechVolume','Settings.CharVolume')
    if f=='src/main/game.cpp':
        n,q=re.subn(r'setMotorsOn\(table->getOptions\(\)->Settings\.','setMotorsOn(table->getSettings()->',n); assert q==2
        n,q=re.subn(r'// 99\.6%, see doc/problematic_functions\.md\n(?=// Loads a race)','',n); assert q==1
    if c:
        tot+=c; print('%4d %s'%(c,f))
        if not dry: open(f,'w',encoding='utf-8',newline='').write(n)
print(tot,'uses')
if not dry:
    p='doc/problematic_functions.md'; L=open(p).read().splitlines(True); open(p,'w').writelines(l for l in L if not l.startswith('| `Init__5cGame`'))
