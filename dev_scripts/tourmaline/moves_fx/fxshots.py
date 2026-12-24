"""contact sheets of the new moves' animations. usage: fxshots.py OUTDIR [side] [first last (0-239)]"""
import sys,os,re,struct,subprocess,concurrent.futures as cf
sys.path.insert(0,'dev_scripts/tourmaline'); import ap_screens
from PIL import Image,ImageDraw
AP=os.path.expanduser('~/tvap'); out=sys.argv[1]; side=int(sys.argv[2]) if len(sys.argv)>2 else 0
os.makedirs(out,exist_ok=True)
t=open('include/constants/moves.h').read(); i=t.index('MOVES_COUNT_TOURMALINE')
names=re.findall(r'^\s+MOVE_(\w+)',t[t.index('MOVES_COUNT_GEN9'):i],re.M)
rom=bytearray(open(AP+'/pokeemerald.gba','rb').read()); pos=rom.index(struct.pack('<II',0x5EED1234,1))+4
sym=subprocess.run(['grep','-E',r'MOVES_COUNT_GEN9 *=',"include/constants/moves.h"],capture_output=True,text=True).stdout
src=subprocess.run(['cpp','-P','-I','include','include/constants/moves.h'],capture_output=True,text=True).stdout
# number of MOVE_BRACE_SLAM
body=src[src.index('{')+1:src.index('}')]; v=-1; num={}
for e in body.split(','):
    e=e.strip()
    if not e: continue
    if '=' in e:
        a,b=[x.strip() for x in e.split('=')]; v=num[b] if b in num else eval(b,{},num)
    else: a=e; v+=1
    num[a]=v
base=num['MOVE_'+names[0]]
lo,hi=(int(sys.argv[3]),int(sys.argv[4])) if len(sys.argv)>4 else (0,len(names)-1)
def run(k):
    r=bytearray(rom); n=min(6,hi+1-k); r[pos:pos+4]=struct.pack('<I',(1<<31 if 'double' in sys.argv else 0)|n<<16|(base+k)); f='/tmp/fxs_%d.gba'%k
    open(f,'wb').write(r)
    q=subprocess.run([AP+'/tools/mgba/mgba-rom-test','-l15','-ClogLevel.gba.dma=16','-Rr0',f],capture_output=True,timeout=400).stdout.decode(errors='replace')
    open(f+'.log','w').write(q); os.remove(f)
    res={}
    for s in ap_screens.parse(f+'.log'):
        st=s['step']; m=(st>>12)-base
        if m<0 or (st>>8&15)!=side or len(s['vram'])<0x18000: continue
        res.setdefault(m,[]).append((st&255,ap_screens.render(s).crop((0,0,240,114))))
    os.remove(f+'.log')
    return res, re.findall(r'AP (?:fxfail|animhang|animleak|assert) [^\n|]*',q)
allr={}
with cf.ProcessPoolExecutor(15,mp_context=__import__("multiprocessing").get_context("fork")) as ex:
    for res,err in ex.map(run,range(lo,hi+1,6)):
        allr.update(res)
        for e in err: print(re.sub(r'0x0*([0-9a-f])',r'\1',e))
W=int(os.environ.get('COLS',7)); H=int(os.environ.get('ROWS',12))
ks=sorted(allr)
for p in range(0,len(ks),H):
    im=Image.new('RGB',(W*182,H*96)); d=ImageDraw.Draw(im)
    for y,m in enumerate(ks[p:p+H]):
        fr=allr[m]; step=max(1,-(-len(fr)//W)); fr=[fr[round(i*(len(fr)-1)/max(1,W-1))] for i in range(W)] if len(fr)>W else fr
        for x,(t0,g) in enumerate(fr): im.paste(g.resize((180,86)),(x*182,y*96+10))
        d.text((2,y*96-1),'%d %s (%d)'%(m,names[m],allr[m][-1][0]),fill=(255,255,0))
    im.save('%s/p%02d.png'%(out,p//H))
print(len(ks),'moves')
