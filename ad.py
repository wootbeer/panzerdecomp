"""ad.py FILE ROUTINE: Sega's code with addresses, ours beside"""
import sys; w,r=sys.argv[1:3]; sys.argv=['refs.py','panzer']+sys.argv[3:]
exec(open('/tmp/claude-0/s/631604866613/scratchpad/refs.py').read().split("if __name__")[0].replace("out.append((f,F.like(A2,B2)","out.append((f,(A,B,x,s) if f==ROUT else 0) if 0 else (f,F.like(A2,B2)").replace("A2=norm(A) ","A2=norm(A) "))
import difflib
j=[j for j in J if w in os.path.basename(j[1]).upper()][0]
K={}
o_=F.pair
def pair(o,g):
    P=o_(o,g); K['P']=(o,g,P); return P
F.pair=pair; one(j); o,g,P=K['P']
for f,x,z,s,e in P:
    if f==r:
        A,_=o.routine(x,z); B,_=g.routine(s,e); a=norm(A); b=norm(B)
        for t,i,k,m,n in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
            for q in range(max(k-i,n-m)):
                u='%04x %s'%(A.at[i+q],a[i+q]) if i+q<k else ''; v='%04x %s'%(B.at[m+q],b[m+q]) if m+q<n else ''
                print(' ' if t=='equal' else '*',u.ljust(34),v)
