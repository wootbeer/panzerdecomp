"""The same game as the Xbox has it: PD1.xbe, from the disc of Panzer Dragoon Orta. It was compiled without optimising, so it shows
the C nearly statement by statement: which locals there are, what is assigned separately, what was a macro.

  python tools/xbox.py PD1.xbe pair              finds which routine is which; writes decomp/xbox.txt (addresses only)
  python tools/xbox.py PD1.xbe ROUTINE...        shows the Xbox's version of a routine of the Saturn's main program (or 0xADDRESS)

It was made from the PC's version, so what draws differs. PD1.xbe is yours to supply; nothing from it belongs here. Needs objdump that
knows i386. Pairs are found by the tables both have, then by the order of calls and of routines in a file, and by constants and offsets."""
import bisect,collections,difflib,heapq,math,os,re,struct,subprocess,sys
import modules
ROOT=modules.disc.ROOT; LIST=os.path.join(ROOT,'decomp','xbox.txt')


class Xbe:
    def __init__(s,path):
        s.path=path; s.b=b=open(path,'rb').read(); u=lambda o:struct.unpack_from('<I',b,o)[0]
        if b[:4]!=b'XBEH': sys.exit(path+' is no XBE')
        s.base=u(0x104); s.sec={}
        for i in range(u(0x11c)):
            f,va,vs,ra,rs,nm=struct.unpack_from('<6I',b,u(0x120)-s.base+i*56); s.sec[b[nm-s.base:nm-s.base+9].split(b'\0')[0].decode('latin1')]=va,ra,rs
        s.va,s.ra,n=s.sec['.text']; s.text=b[s.ra:s.ra+n]
        s.starts=[s.va+m.start() for m in re.finditer(rb'\x55\x8b\xec',s.text)]; s.known=set(s.starts)
    def start(s,a): i=bisect.bisect_right(s.starts,a)-1; return s.starts[i] if i>=0 else 0
    def end(s,g): i=bisect.bisect_right(s.starts,g); return s.starts[i] if i<len(s.starts) else s.va+len(s.text)
    def listing(s,a,z):
        o=subprocess.run(['objdump','-D','-b','binary','-m','i386','-M','intel','--no-show-raw-insn','--adjust-vma=%d'%(s.va-s.ra),
            '--start-address=%d'%a,'--stop-address=%d'%z,s.path],capture_output=True,text=True).stdout
        return [(int(m[1],16),re.sub(r' +',' ',m[2])) for m in re.finditer(r'(?m)^ +([0-9a-f]+):\t(.*)$',o)]
    def calls(s):
        out=collections.defaultdict(list); t=s.text; va=s.va
        for o in range(len(t)-5):
            if t[o]!=0xe8: continue
            a=va+o+5+struct.unpack_from('<i',t,o+1)[0]
            if va<=a<va+len(t)-5 and t[a-va]==0xe9: a+=5+struct.unpack_from('<i',t,a-va+1)[0]
            if a in s.known: out[s.start(va+o)].append(a)
        return out


def tables(m,x,W=20):
    """pieces of data both have, whatever the order of their bytes: (Saturn, length, Xbox)"""
    ix={}
    for n in('.rdata','.data'):
        va,ra,rs=x.sec[n]
        for o in range(ra,ra+rs-W,4):
            w=x.b[o:o+W]
            if len(set(w))>7: ix.setdefault(w,(o,va-ra))
    d=bytes(m.data); out=[]
    for n,al in((1,0),(2,0),(4,0),(4,2)):
        s=b''.join(d[i:i+n][::-1] for i in range(al,len(d)-n+1,n)); i=0
        while i+W<=len(s):
            k=ix.get(s[i:i+W])
            if not k: i+=2; continue
            b,off=k; a=i; e=W
            while a and b and s[a-1]==x.b[b-1]: a-=1; b-=1; e+=1
            while a+e<len(s) and b+e<len(x.b) and s[a+e]==x.b[b+e]: e+=1
            out.append((m.base+al+a,e,b+off)); i=a+e+(a+e)%2
    return sorted(out,key=lambda r:-r[1])


def pair(x):
    import match
    m,c,st=match.game('main'); g=match.Program('main'); m=modules.Module('main')
    order=sorted(a for a in g.st if a<0x6032000); txt={a:g.theirs(a) for a in order}
    P=tables(m,x); tox=lambda a: next((v+a-q for q,e,v in P if q-8<=a<q+e),None)
    sat={}; sc={}; fs={}
    for f,t in txt.items():
        lit={}; sc[f]=[]; sat[f]=set(); k=fs[f]=collections.Counter()
        for i in t:
            q=re.match(r'mov\.l =([0-9a-f]{8}),(r\d+)$',i)
            if q:
                a=int(q[1],16); lit[q[2]]=a
                if a<0x6000000: k[a]+=1
                elif tox(a): sat[f].add(tox(a))
            q=re.match(r'(?:jsr|jmp) @(r\d+)',i)
            if q: sc[f].append(lit.get(q[1]))
            q=re.match(r'(?:bsr|bra) ([0-9a-f]{8})$',i)
            if q: sc[f].append(int(q[1],16))
            q=re.match(r'(?:mov|add|and|or|tst|cmp/eq) #(-?\d+),(?!r15)',i)
            if q and abs(int(q[1]))>2: k[abs(int(q[1]))]+=1
            for v in re.findall(r'@\((\d+),r(?!15)',i):
                if int(v): k[int(v)]+=1
            q=re.match(r'mov\.w =([0-9a-f]{4}),',i)
            if q: v=int(q[1],16); k[v if v<32768 else 65536-v]+=1
    xc=x.calls(); fx=collections.defaultdict(collections.Counter); refs=collections.defaultdict(set); wanted={v for q in sat.values() for v in q}
    for a,i in x.listing(x.va,x.va+len(x.text)):
        h=x.start(a)
        for v in re.findall(r'0x([0-9a-f]+)',i):
            if int(v,16) in wanted: refs[int(v,16)].add(h)
        if i.startswith(('call','j')): continue
        for v in re.findall(r'\[e(?!bp|sp)\w\w\+0x([0-9a-f]+)\]',i): fx[h][int(v,16)]+=1
        q=None if 'esp' in i else re.search(r',0x([0-9a-f]+)$|^push 0x([0-9a-f]+)$',i)
        if q:
            v=int(q[1] or q[2],16); v=v if v<2**31 else 2**32-v
            if 2<v<0x6000000: fx[h][v]+=1
    df=collections.Counter(v for h in fx for v in fx[h]); idf=lambda v: max(0,math.log(4000/(1+df[v])))
    def sim(f,h):
        a,b=fs[f],fx[h]; k=set(a)|set(b); part=lambda p,q:(min(p,q)+1)/(max(p,q)+1)
        num=.5 if not k else sum(idf(v) for v in a if v in b)/max(1e-6,sum(idf(v)*(1 if v in a else .7) for v in k))
        return .5*num+.25*part(len(txt[f]),(x.end(h)-h)/3.2)+.25*part(len(sc[f]),len(xc[h])),sum(idf(v) for v in a if v in b)
    alike={}
    for f in order:
        if sum(idf(v) for v in fs[f])<12: continue
        z=heapq.nlargest(2,((sim(f,h),h) for h in list(fx) if any(v in fx[h] and idf(v)>4 for v in fs[f])))
        if z and z[0][0][0]>.78 and z[0][0][1]>12 and(len(z)<2 or z[0][0][0]-z[1][0][0]>.08): alike[f]=z[0][1]
    done={}; used={}
    for turn in range(40):
        p=collections.defaultdict(collections.Counter)
        def say(f,h,w):
            if f in txt and f not in done and h not in used: p[f][h]+=w
        for f,h in alike.items(): say(f,h,2)
        for f in sat:
            for v in sat[f]:
                for h in refs[v]: say(f,h,3/len(refs[v]))
        for f,h in done.items():
            a,b=sc[f],xc[h]
            if len(a)==len(b):
                for q,r in zip(a,b):
                    if q in txt and sim(q,r)[0]>.4: say(q,r,1.5)
            for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[done.get(q,-1) for q in a],b,False).get_opcodes():
                if tag=='replace' and i2-i1==j2-j1:
                    for q,r in zip(a[i1:i2],b[j1:j2]):
                        if q in txt and sim(q,r)[0]>.45: say(q,r,1)
            i=order.index(f); j=x.starts.index(h)
            for s in(-1,1):
                for k in range(1,4):
                    for l in range(1,4):
                        if 0<=i+s*k<len(order) and 0<=j+s*l<len(x.starts):
                            q,r=order[i+s*k],x.starts[j+s*l]; z,w=sim(q,r)
                            if z>.62 and(w>3 or k==l==1): say(q,r,2.2*z-.15*(k+l-2))
        n=len(done)
        for f,k in sorted(p.items(),key=lambda z:-z[1].most_common(1)[0][1]):
            k=[z for z in k.most_common(4) if z[0] not in used]
            if k and k[0][1]>=1.5 and(len(k)==1 or k[0][1]>=1.5*k[1][1]) and .25<len(txt[f])*4/max(x.end(k[0][0])-k[0][0],1)<4: done[f]=k[0][0]; used[k[0][0]]=f
        if len(done)==n: break
    with open(LIST,'w') as o:
        o.write('# tools/xbox.py: a routine of the main program, where the Xbox has it, and how alike the two are\n')
        for f in sorted(done): o.write('%08X %06X %.2f\n'%(f,done[f],sim(f,done[f])[0]))
    print('%d of %d routines found; see decomp/xbox.txt'%(len(done),len(order)))


def show(x,want):
    names={}
    for l in open(os.path.join(ROOT,'decomp','symbols.txt'),encoding='utf-8'):
        q=l.split()
        if len(q)>1 and re.fullmatch('[0-9A-F]{8}',q[0]): names[int(q[0],16)]=q[1].rstrip('?')
    P={int(a,16):int(h,16) for a,h,_ in(l.split() for l in open(LIST) if l[0]!='#')}; back={h:names.get(f,'sub_%08X'%f) for f,h in P.items()}
    for w in want:
        h=int(w,16) if w.startswith('0x') else next((h for f,h in P.items() if w.lower()=='%08x'%f or back[h]==w),None)
        if h is None: print(w,'has not been found in it'); continue
        L=x.listing(h,x.end(h)); T={int(q[1],16) for q in(re.match(r'j\w+ 0x([0-9a-f]+)',i) for _,i in L) if q}; out='%s %x\n'%(back.get(h,''),h)
        for k,i in L:
            i=re.sub(r'\bD?WORD PTR |BYTE PTR ',lambda q:{'D':'','W':'w','B':'b'}[q[0][0]],i)
            i=re.sub(r'\[ebp\+0x([0-9a-f]+)\]',lambda q:'arg%d'%((int(q[1],16)-8)//4),i); i=re.sub(r'\[ebp-0x([0-9a-f]+)\]',r'loc\1',i)
            i=re.sub(r'^call 0x([0-9a-f]+)',lambda q:'call '+back.get(int(q[1],16),q[1]),i)
            out+=('\n%x: '%k if k in T else '')+i+('\n' if re.match(r'(j|call|ret|mov [wb]?(\[|loc|arg))',i) else '; ')
        print(out)


if __name__=='__main__':
    if len(sys.argv)<3: sys.exit(__doc__)
    x=Xbe(sys.argv[1]); pair(x) if sys.argv[2]=='pair' else show(x,sys.argv[2:])
