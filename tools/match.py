"""Compiles the game's routines from C (src/PROGRAM/*.c) and compares each with the game's own.

  python tools/match.py [FILE.c...] [ROUTINE...] [+OPTION...] [NAME=VALUE...]     a routine's name: ours and the game's, side by side
  +speed +nospeed +size: how to compile; without one, what the file's line "shc: ..." says, or -speed -inline=12

A routine's address comes from decomp/symbols.txt, or from its name if that ends in it: sub_06005100. So does that of data: ram_06076AAC.
"code": the same instructions, constants and addresses included. "bytes": all of it, also where the constants are.

The compiler and most of this are in https://github.com/wootbeer/saturn-shc: a clone of it beside this folder, or where SATURN_SHC says.
SHC_DIR: the compiler its shcbuild.py makes. SHC_RUN: what runs it, such as wibo.
"""
import glob,importlib.util,os,re,signal,sys
import codemap,modules
ROOT=modules.disc.ROOT; SRC=os.path.join(ROOT,'src')
SHC=os.environ.get('SATURN_SHC') or os.path.join(os.path.dirname(ROOT),'saturn-shc')
if not os.path.exists(SHC+'/tools/match.py'): sys.exit('needs https://github.com/wootbeer/saturn-shc in %s, or SATURN_SHC set to where it is'%SHC)
os.environ.setdefault('SHC_WORK',os.path.join(ROOT,'build','shcfit')); sys.path.append(SHC+'/tools')
import shcfit as F                                  # noqa: E402
from profiles import PROFILES                       # noqa: E402
_s=importlib.util.spec_from_file_location('shcmatch',SHC+'/tools/match.py'); M=importlib.util.module_from_spec(_s); _s.loader.exec_module(M)
OFF=M.OFF; GAME=PROFILES['panzer']


def symbols(program):
    out={}; here=None
    for l in open(os.path.join(ROOT,'decomp','symbols.txt'),encoding='utf-8'):
        l=l.split(';')[0].split('#')[0].strip()
        if l.startswith('['): here=l[1:-1]
        elif l and here in('main',program): p=l.split(); out[p[1].rstrip('?')]=int(p[0],16)
    return out


_maps={}
def game(program):
    if program not in _maps: m=modules.Module(program); c=codemap.CodeMap(m); _maps[program]=m,c,sorted(c.functions)
    return _maps[program]


class Program(M.Game):
    """codemap.py knows where the code is, jump tables included"""
    def __init__(s,program):
        m,c,st=game(program); super().__init__(m.data,m.base,symbols(program)); s.c=c
        def after_end(x): return x-2 not in c.ins or x-4 in c.ins and c.ins[x-4].text.startswith(('rts','bra','jmp','rte'))
        def ending(x):      # behind a jump to another routine: the rest of the one before, which frees its frame first if it has one
            if x in c.ins and re.match(r'add #\d+,r15$',c.ins[x].text): x+=2
            return x in c.ins and c.ins[x].text=='lds.l @r15+,pr'
        s.st={x for x in st if after_end(x) and not ending(x)}|{x for x in s.names.values() if x in c.ins}      # codemap also has places in a routine
    def theirs(s,a,end=None):
        z=end or min((x for x in s.st if x>a),default=max(s.c.ins)+2)
        K=[k for k in range(a,z,2) if k in s.c.ins]
        return M.Listing([(k,s.text(s.c.ins[k],a,z)) for k in K],{k:s.c.ins[k].target for k in K if s.c.ins[k].kind in M.JUMPS and a<=s.c.ins[k].target<z})


_programs={}
def match(path,env,opts=None):
    program=os.path.basename(os.path.dirname(os.path.abspath(path)))
    if program not in _programs: _programs[program]=Program(program)
    M.prepare('game_'+program,glob.glob(SRC+'/*.h')+glob.glob(SRC+'/*.inc')+glob.glob(SRC+'/'+program+'/*.[ch]'))
    return M.match(path,_programs[program],'game_'+program,env,opts,('-speed','-inline=12'))


if __name__=='__main__':
    signal.signal(signal.SIGPIPE,signal.SIG_DFL); a=sys.argv[1:]
    if a and a[0] in('-h','--help'): sys.exit(__doc__)
    env,opts,a=M.settings(a,'panzer')
    files=[x for x in a if x.endswith('.c')] or sorted(glob.glob(SRC+'/*/*.c')); want=[x for x in a if not x.endswith('.c')]; tot=[0,0,0]
    for f in files:
        R=match(f,env,opts)
        if isinstance(R,str): print(f,'does not compile:',R); continue
        print(os.path.relpath(f,SRC)); M.show(R,want,tot)
    print('%d routines, %d with the same code, %d with the same bytes'%tuple(tot))
