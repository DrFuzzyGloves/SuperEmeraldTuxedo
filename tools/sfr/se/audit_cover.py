#!/usr/bin/env python3
"""List reachable, walkable cells whose top metatile layer is (almost) opaque.

The top layer is drawn over the player, so the player vanishes on such a cell.
Roofs and bridges that the player walks under are correct; floors, piers and
steps drawn on the top layer are bugs (fix with fix_cover_layers.py). Cells
where the same metatile is also used at a bridge elevation (4+) are skipped.
Output: map, metatile, count, first cells.
"""
import sys,json,struct,os,collections
ROOT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','..')
sys.path.insert(0,os.path.join(ROOT,'tools/sfr/window_lights'))
os.chdir(ROOT)
from tslib import Pair
L={l['id']:l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}
pairs={}; hits=collections.defaultdict(list)
def opaque(p,e):
    n=0
    for k in range(4):
        v=e[8+k]
        if v&0x3ff==0: continue
        t=p.tile(v&0x3ff); n+=sum(1 for r in t for c in r if c)
    return n/256
used=set()
for m in sorted(os.listdir('data/maps')):
    try: j=json.load(open('data/maps/%s/map.json'%m))
    except: continue
    l=L.get(j['layout']); 
    if not l: continue
    key=(l['primary_tileset'],l['secondary_tileset'],l.get('layout_version'))
    if key not in pairs:
        try: pairs[key]=Pair(key[0],key[1],key[2]=='frlg')
        except Exception as ex: pairs[key]=None
    p=pairs[key]
    if not p: continue
    d=open(l['blockdata_filepath'],'rb').read();W=l['width'];H=len(d)//2//W
    B=[struct.unpack_from('<H',d,k*2)[0] for k in range(W*H)]
    seen=set();st=[(w['x'],w['y']) for w in j.get('warp_events',[]) if 0<=w['x']<W and 0<=w['y']<H]
    seen=set(st)
    while st:
        x,y=st.pop(); e0=B[y*W+x]>>12
        for dx,dy in ((1,0),(-1,0),(0,1),(0,-1)):
            nx,ny=x+dx,y+dy
            if not(0<=nx<W and 0<=ny<H) or (nx,ny) in seen: continue
            v=B[ny*W+nx]
            if (v>>10)&3: continue
            e1=v>>12
            if e0 and e1 and e0!=15 and e1!=15 and e0!=e1: continue
            seen.add((nx,ny)); st.append((nx,ny))
    for i in range(len(d)//2):
        if (i%W,i//W) not in seen: continue
        v=struct.unpack_from('<H',d,i*2)[0]
        if (v>>10)&3: continue
        mt=v&0x3ff
        if v>>12 not in (1,2,3,5,7,9,11): continue
        e=p.entries(mt)
        if len(e)<12: continue
        o=opaque(p,e)
        if o>=0.9 and not any((b&0x3ff)==mt and (b>>12) in (4,6,8,10,12) for b in B): hits[(m,mt)].append((i%W,i//W))
for (m,mt),c in sorted(hits.items()):
    print(m,hex(mt),len(c),c[:3])
