# Super Emerald: builds the PokéNav JOURNAL graphics from the existing ones (same pixel font).
from PIL import Image
D='graphics/pokenav/options/'
def strip(n):
    im=Image.open(D+n+'.png')
    s=Image.new('P',(128,16)); s.putpalette(im.getpalette())
    for k in range(4): s.paste(im.crop((0,16*k,32,16*k+16)),(32*k,0))
    return s,im
def glyph(src,x0):
    px=src.load(); return [[px[x0+dx,4+dy] for dx in range(6)] for dy in range(10)]
rib,ribim=strip('ribbons'); mc,_=strip('match_call'); cu,_=strip('cute')
G={'R':glyph(rib,16),'O':glyph(rib,40),'N':glyph(rib,46),'A':glyph(mc,22),'L':glyph(mc,61),'U':glyph(cu,14)}
J=["    1 ","    12","    12","    12","    12","    12","12  12","12  12","2111 2"," 2222 "]
G['J']=[[{'1':1,'2':2,' ':4}[c] for c in r] for r in J]
out=rib.copy(); px=out.load()
for x in range(16,72):
    for y in range(4,14):
        if px[x,y] in (1,2): px[x,y]=4
for i,ch in enumerate('JOURNAL'):
    g=G[ch]
    for dy in range(10):
        for dx in range(6):
            v=g[dy][dx]
            if v in (1,2): px[16+6*i+dx,4+dy]=v
res=Image.new('P',(32,64)); res.putpalette(ribim.getpalette())
for k in range(4): res.paste(out.crop((32*k,0,32*k+32,16)),(0,16*k))
res.save(D+'journal.png')

# Left header (64x64: the 64x32 bar, then a 32x32 piece), text right-aligned like RIBBONS
H='graphics/pokenav/left_headers/'
hd=Image.open(H+'ribbons.png'); hp=hd.copy(); px=hp.load()
for x in range(16,64):
    for y in range(7,17):
        if px[x,y] in (1,2): px[x,y]=8
for i,ch in enumerate('JOURNAL'):
    g=G[ch]
    for dy in range(10):
        for dx in range(6):
            v=g[dy][dx]
            if v in (1,2) and 22+6*i+dx<64: px[22+6*i+dx,7+dy]=v
hp.save(H+'journal.png')
