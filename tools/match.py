"""Compiles the game's routines from C (src/PROGRAM/*.c) and compares each with the game's own.

  python tools/match.py [FILE.c...] [ROUTINE...] [+OPTION...] [NAME=VALUE...]     a routine's name: ours and the game's, side by side
  +speed +nospeed +size: how to compile; without one, what the file's line "shc: ..." says, or -speed -inline=12

A routine's address comes from decomp/symbols.txt, or from its name if that ends in it: sub_06005100. So does that of data: ram_06076AAC.
"code": the same instructions, constants and addresses included. "bytes": all of it, also where the constants are.
Settings as in shcfit.py: SHC_DIR (the compiler shcbuild.py makes), SHC_RUN.
"""
import glob,os,re,signal,sys
import codemap,modules,sh2
import shcfit as F

GAME=dict(PEP_OLD_EXT='68')        # where the game's compiler isn't that of Sega's library: `*p++ = x` steps p before it stores
SRC=os.path.join(modules.disc.ROOT,'src')


def symbols(program):
    out={}; here=None
    for l in open(os.path.join(modules.disc.ROOT,'decomp','symbols.txt'),encoding='utf-8'):
        l=l.split(';')[0].split('#')[0].strip()
        if l.startswith('['): here=l[1:-1]
        elif l and here in('main',program): p=l.split(); out[p[1].rstrip('?')]=int(p[0],16)
    return out


class Names:
    def __init__(s,program): s.t=symbols(program)
    def __call__(s,n):
        if n in s.t: return s.t[n]
        m=re.search(r'_([0-9A-Fa-f]{8})$',n)
        return int(m[1],16) if m else None


_maps={}
def game(program):
    if program not in _maps: m=modules.Module(program); c=codemap.CodeMap(m); _maps[program]=m,c,sorted(c.functions)
    return _maps[program]


def theirs(program,a,end=None):
    """a routine of the game as instructions, with what its constants are"""
    m,c,st=game(program); st=set(st)|{x for x in symbols(program).values() if x in c.ins}; z=end or min((x for x in st if x>a),default=max(c.ins)+2); out=[]
    for k in range(a,z,2):
        i=c.ins.get(k)
        if i is None: continue
        t=i.text
        if i.kind=='pcl': t=t.format('=%08x'%m.long(i.target))
        elif i.kind=='pcw': t=t.format('=%04x'%m.half(i.target))
        elif i.kind=='bsr' or i.kind=='bra' and not a<=i.target<z: t=t.format('%08x'%i.target)
        elif i.target is not None: t=t.format('')
        out.append(t)
    return out


def ours(o,name,a,z,where,base):
    """the same of a compiled one, and its bytes with the addresses filled in"""
    raw=bytearray(o.b); out=[]; starts=sorted(o.names)
    def place(t):
        """the game's address for one of ours in the file"""
        r=max((s for s in starts if s<=t),default=0); return where(o.names.get(r,'')) and where(o.names[r])+t-r
    for r,v in o.rel.items():
        m=re.match(r'(.*?)(?:\+([0-9a-f]+))?$',v); add=int(m[2] or '0',16)
        x=place(add) if m[1]=='P' else where(m[1]); raw[r:r+4]=((x or 0)+(add if m[1]!='P' else 0)&0xffffffff).to_bytes(4,'big')
    k=a
    while k<z:
        if k in o.pool: k+=2; continue
        i=sh2.decode(o.w[k//2],k)
        if i is None: k+=2; continue
        t=i.text
        if i.kind in('pcl','pcw'): n=4 if i.kind=='pcl' else 2; t=t.format('='+bytes(raw[i.target:i.target+n]).hex())
        elif i.kind=='bsr' or i.kind=='bra' and not a<=i.target<z: t=t.format('%08x'%(place(i.target) or 0))
        elif i.target is not None: t=t.format('')
        out.append(t); k+=2
    while len(out)>1 and out[-1]=='nop' and not out[-2].startswith(('rts','bra','jmp','bsr','jsr')): out.pop()
    return out,bytes(raw[a:z])


def prepare(program):
    """the sources, and the headers, in the place where the compiler looks"""
    d=F.W+'/src/game_'+program; os.makedirs(d,exist_ok=True)
    for f in glob.glob(F.T.STD+'/*.h')+glob.glob(SRC+'/*.h')+glob.glob(SRC+'/'+program+'/*.[ch]'):
        b=open(f,'rb').read(); p=d+'/'+os.path.basename(f).lower()
        if not os.path.exists(p) or open(p,'rb').read()!=b: open(p,'wb').write(b)


OFF=set()


def match(path,env,opts=None):
    """{name: (likeness, instructions, same code, same bytes, ours, the game's, address)}, or what the compiler says"""
    program=os.path.basename(os.path.dirname(os.path.abspath(path))); name=os.path.splitext(os.path.basename(path))[0].lower()
    prepare(program); where=Names(program); text=open(path,encoding='latin1').read()
    if opts is None: q=re.search(r'shc: (.*?)(?:\*/|\n)',text); opts=q[1].split() if q else ['-speed','-inline=12']
    opts=['-cpu=sh2','-optimize=1']+opts+['-define=_SH']; at={}; m,c,st=game(program)
    for turn in range(8):
        s=F.compile_('game_'+program,name,env,opts,at); o=F.ours(s,at)
        if o is None: return s[:600]
        A=sorted(o.names); new=dict(at); R={}
        for a,z in zip(A,A[1:]+[len(o.b)]):
            n=o.names[a]; g=where(n)
            if g is None: R[n]=(0,0,False,False,[],[],0); continue
            x,b=ours(o,n,a,z,where,0); y=theirs(program,g); h=m.data[g-m.base:g-m.base+len(b)]
            R[n]=(1.0 if x==y else F.like(x,y),len(y),x==y,x==y and b.rstrip(b'\0\t')==h.rstrip(b'\0\t'),x,y,g)
            new[n]=at[n]^2 if n in at and (a-g)%4 else at.get(n,32+g%4)
        if new==at: break
        at=new
    # behind constants the compiler can be two bytes off about where a routine starts, and it schedules by that
    s=F.compile_('game_'+program,name,dict(env,ASM_OLD_ISSUE=str(int(env['ASM_OLD_ISSUE'])^1024)),opts,at); o=F.ours(s,at)
    for a,z in zip(A,A[1:]+[len(o.b)]) if o and sorted(o.names)==A else ():
        n=o.names[a]; g=where(n)
        if g is None or R[n][2]: continue
        x,b=ours(o,n,a,z,where,0); y=theirs(program,g); r=1.0 if x==y else F.like(x,y)
        if r>R[n][0]: R[n]=(r,len(y),x==y,x==y and b.rstrip(b'\0\t')==m.data[g-m.base:g-m.base+len(b)].rstrip(b'\0\t'),x,y,g); OFF.add(n)
    return R


if __name__=='__main__':
    signal.signal(signal.SIGPIPE,signal.SIG_DFL); a=sys.argv[1:]
    if a and a[0] in('-h','--help'): sys.exit(__doc__)
    env=dict(F.FIT,**GAME); env.update(x.split('=',1) for x in a if '=' in x); opts=['-'+x[1:] for x in a if x[0]=='+'] or None
    files=[x for x in a if x.endswith('.c')] or sorted(glob.glob(SRC+'/*/*.c')); want=[x for x in a if '=' not in x and x[0]!='+' and not x.endswith('.c')]; tot=[0,0,0]
    for f in files:
        R=match(f,env,opts)
        if isinstance(R,str): print(f,'does not compile:',R); continue
        print(os.path.relpath(f,SRC))
        for n,v in R.items():
            tot[0]+=1; tot[1]+=v[2]; tot[2]+=v[3]
            if n in want: F.side(n,v)
            print('  %08X %.2f %4d %s %s'%(v[6],v[0],v[1],'bytes' if v[3] else 'code ' if v[2] else '     ',n))
    print('%d routines, %d with the same code, %d with the same bytes'%tuple(tot))
