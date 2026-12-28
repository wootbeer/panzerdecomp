"""How close is an SHC, with these options and settings, to the one the game was built with? Compiles Sega's file library GFS
with the rebuilt SHC (tools/shcbuild.py) and compares every routine that has a name in decomp/symbols.txt with the game's.

  python tools/shcscore.py "OPTIONS" [NAME=VALUE...] [ROUTINE...]     such as "-nospeed" ASM_READY_WAVES=1 GFTR_Setup

Routines named are shown side by side, ours on the left. Every routine is first put where the game has it, modulo 4, because the
scheduler looks at that. The same variables as tools/shctest.py. See docs/MATCHING.md.
"""
import sys,os,re,subprocess,glob,struct,shutil,hashlib,difflib
from concurrent.futures import ThreadPoolExecutor
import disc,modules,codemap,sh2,shctest as T
m=modules.Module('main'); c=codemap.CodeMap(m); F=sorted(c.functions); order=sorted(c.ins); names={}
for l in open(os.path.join(disc.ROOT,'decomp','symbols.txt')):
    q=re.match(r'(060\w{5}) (\w+)(.*)',l)
    if q and '?' not in q[3]: names[q[2]]=int(q[1],16)
W=os.path.join(disc.ROOT,'build','shcscore'); BASE='-cpu=sh2 -optimize=1 -define=_SH '.split()
RULES="""SWITCH_ARCADE_BRANCH SWITCH_ARCADE_JUMP XJUMP_OFF PEP_R0_FORGET SLOT_NO_STACK PEP_NO_THREAD GEN_TST_R0 GEN_MUL_L
MDL_ARG_CONST MDL_CAST_CSE MDL_ARG_CAST MDL_GCSE ASM_SPECREG ASM_MULWAIT PEP_AUTOINC MDL_IV GEN_POOL_MOVLOC MDL_LOOP_INV
GEN_RELOAD GEN_EVICT_ORDER MDL_CAST_MUL MDL_MUL_CONST GEN_MEM_INDEX GEN_R0VAR PEP_RET_R0 PEP_RETURN_EXIT MDL_IMM_REG
MDL_MASK_AND MDL_IV_BASE MDL_IV_TEMP GEN_JUMP_TEMP MDL_TEST_REPLACE MDL_MUL_ONE MDL_TEMP_EXPR GEN_CHAIN_SCRATCH_R0
GEN_NARROW_CONST GEN_OR_INDEX_EARLY PEP_CASE_WORD PEP_RET_MAC GEN_NARROW_NORMALIZE GEN_RIGHT_FIRST_DROP GEN_STORE_INDEX
GEN_COND_PREF""".split()       # the rebuilt SHC's settings: all off is Release 26
import bisect
def nw(w,at=0):
    i=sh2.decode(w,at)
    if i is None: return '?'
    return i.text.split()[0] if i.kind in('pcl','pcw','bra','bt','bts','bf','bsr','mova') else i.text.format('')
def ops(w):
    i=sh2.decode(w,0); return i.text.split()[0] if i else '?'
G={}
for n,a in names.items():
    if a in c.functions:
        k=bisect.bisect(F,a); e=F[k] if k<len(F) else m.end
        G[n]=[c.ins[x].word for x in order[bisect.bisect_left(order,a):bisect.bisect_left(order,e)]]
def moved(x,pads):          # the gap before a routine that SHC_ALIGN_FILE moved is listed as .ALIGN
    return re.sub(r'\.ALIGN +\d+[^\n]*(\n(?:\s*;[^\n]*\n|\s*\n)*_(\w+):)',lambda m:('.RES.W 1' if pads.get(m[2]) else '.ALIGN 4')+m[1],x)
def one(f,opts,env):
    b=os.path.splitext(os.path.basename(f))[0].lower(); d=W+'/base/'+b+hashlib.md5(f.encode()).hexdigest()[:4]; t=f'{W}/{b}'; shutil.rmtree(t,ignore_errors=True); os.makedirs(t)
    e=dict(os.environ,SHC_LIB=T.SHC,SHC_TMP=t,TMP=t,SHC_ALIGN_FILE='pads',**env)
    for h in glob.glob(d+'/*.h')+[d+'/x.c']: os.symlink(h,t+'/'+os.path.basename(h))
    pads={}; out={}
    for turn in range(5):       # until every routine is where the game has it, modulo 4: the scheduler looks at that
        open(t+'/pads','w').write(''.join('%s %d\n'%(k,v) for k,v in pads.items() if v))
        for _ in range(5):
            try: os.path.exists(t+'/x.src') and os.remove(t+'/x.src'); subprocess.run(T.RUN+[T.SHC+'/shc.exe']+opts+['-code=asmcode','x.c'],cwd=t,env=e,capture_output=True,timeout=1.5); break
            except subprocess.TimeoutExpired: pass
        if not os.path.exists(t+'/x.src'): return out
        open(t+'/x.s','w').write(T.togas(moved(open(t+'/x.src',encoding='latin1').read(),pads)))
        if subprocess.run(['sh-elf-as','-big','--isa=sh2','-o',t+'/x.o',t+'/x.s'],capture_output=True).returncode: print('assembler:',f[-12:],env); return out
        subprocess.run(['sh-elf-objcopy','-O','binary','-j','.P',t+'/x.o',t+'/x.b']); code=open(t+'/x.b','rb').read()
        sy=[(int(p[0],16),p[2]) for p in (l.split() for l in subprocess.run(['sh-elf-nm','-n',t+'/x.o'],capture_output=True,text=True).stdout.splitlines()) if len(p)==3 and p[1] in 'tT' and p[2][0]=='_']
        for i,(a,n) in enumerate(sy):
            z=sy[i+1][0] if i+1<len(sy) else len(code); w=list(struct.unpack('>%dH'%((z-a)//2),code[a:a+(z-a)//2*2])); r=[k for k,x in enumerate(w) if x==0xb]; w=w[:r[-1]+2] if r else w
            g=G.get(n[1:])
            if g:
                A=[nw(x) for x in w]; B=[nw(x) for x in g]
                q=(difflib.SequenceMatcher(None,A,B,False).ratio(),len(g),A==B,A,B)
                if turn==0 or (names[n[1:]]-a)%4==0: out[n[1:]]=q
        cum=0; ch=0
        for a,n in sy:
            n=n[1:]
            if n in names and (a+cum-names[n])%4: k=2-pads.get(n,0); cum+=k-pads.get(n,0); pads[n]=k; ch=1
        if not ch: break
    return out


if __name__=='__main__':
    if len(sys.argv)<2: sys.exit(__doc__)
    opts=BASE+sys.argv[1].split(); env={r:'0' for r in RULES}; env.update(a.split('=',1) for a in sys.argv[2:] if '=' in a); want=[a for a in sys.argv[2:] if '=' not in a]
    def prep(f):        # the first compile makes the folder with the headers
        for _ in range(5):
            try: return f if T.compile1(f,opts,([T.STD] if T.STD else [])+[T.LIB+'/INCLUDE'],W+'/base')[1] else print('does not compile:',f)
            except subprocess.TimeoutExpired: pass
    with ThreadPoolExecutor(4) as ex:
        files=[f for f in ex.map(prep,sorted(glob.glob(T.LIB+'/GFS/*.C'))) if f]; r={}
        for q in ex.map(lambda f:one(f,opts,env),files): r.update(q)
    for n in want:
        if n not in r: print(n,'not found'); continue
        A,B=r[n][3:]; print('==',n,'ours | game')
        for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,False).get_opcodes():
            for k in range(max(i2-i1,j2-j1)): print('  ' if t=='equal' else '* ',(A[i1+k] if i1+k<i2 else '').ljust(26),B[j1+k] if j1+k<j2 else '')
    if not want:
        for n,q in sorted(r.items(),key=lambda q:-q[1][0]): print('%.2f %4d %s'%(q[0],q[1],n))
    if r: print('likeness %.4f, the same %d of %d'%(sum(q[0]*q[1] for q in r.values())/sum(q[1] for q in r.values()),sum(q[2] for q in r.values()),len(r)))
