# pla.py PALFILE_DIR PAL +idx -idx ... : edit the window-light sidecar of one tileset palette
import sys, os
def edit(d, pal, add=(), rem=()):
    f = os.path.join(d, 'palettes', '%02d.pla' % pal)
    cur = set()
    if os.path.exists(f): cur = {int(l) for l in open(f) if l.strip() and not l.startswith('#')}
    cur = (cur | set(add)) - set(rem)
    if cur: open(f, 'w').write('# Window glass lit at night (Super Emerald)\n' + ''.join('%d\n' % i for i in sorted(cur)))
    elif os.path.exists(f): os.remove(f)
    pf = os.path.join(d, 'palettes', '%02d.pal' % pal); os.utime(pf, None)
    return sorted(cur)
if __name__ == '__main__':
    d, pal = sys.argv[1], int(sys.argv[2])
    add = [int(a[1:]) for a in sys.argv[3:] if a[0] == '+']; rem = [int(a[1:]) for a in sys.argv[3:] if a[0] == '-']
    print(d, pal, edit(d, pal, add, rem))
