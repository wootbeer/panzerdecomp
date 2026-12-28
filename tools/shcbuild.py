"""Builds the four stages of Hitachi's SHC 5.0 Release 26 that gibletto/shc-5r26-decomp-sf3 has in C, with MinGW.

  python tools/shcbuild.py CLONE OUT [STAGE...]        CLONE: that repository, after its own tools/setup.py

That project builds with Visual C++ and is only read here: the work is done in OUT/work, and OUT/bin gets a whole
SHC with the four rebuilt stages. Its settings (SF3.md there) come from the environment. See docs/MATCHING.md.
"""
import re,shutil,subprocess,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
CC='i686-w64-mingw32-gcc'
FL=['-c','-w','-O0','-std=gnu89','-fcommon','-fno-strict-aliasing','-fwrapv','-fno-builtin','-mno-ms-bitfields','-DSHC_REBUILD_UPDATED=1','-DSHC_REBUILD_DIAG=1','-fno-stack-protector','-mno-sse','-fno-omit-frame-pointer']
# Settings of our own for an SHC older than 5.0; each is off unless set. (stage, file, text, instead of it)
OLD=[
    # GEN_OLD_RANK=1: a scratch register that still holds a known value is as good as an empty one; 2: r1 comes after r2 and r3;
    # 4: the register chosen last is as good as any; 8: so are those of the last operator
    ('shcgen','rank_register_choice',"""  if (((contents[reg_id].flags & 0x40) != 0) || (contents[reg_id].value != 0)) {
    rank = 4;
  }
""","""  if ((((contents[reg_id].flags & 0x40) != 0) || (contents[reg_id].value != 0)) && !(old_setting("GEN_OLD_RANK") & 1)) {
    rank = 4;
  }
  if ((reg == 1) && (old_setting("GEN_OLD_RANK") & 2)) {
    return 5;
  }
"""),
    # ASM_OLD_ISSUE, the scheduler's choice of the next instruction: 1: it does not wait for a loaded register; 2: at an
    # address divisible by 4 anything may come, not only an access to memory; 4: the comparison before a conditional
    # branch stays last; 8: after each instruction the search starts again from the first one;
    # 16: a load from the literal pool is an access to memory like any other, and stays behind a store;
    # 32: a block that runs into a label keeps its order; 64: so does one that ends in jmp
    ('shcgen','rank_register_choice',"if (g_last_chosen_reg == reg_id) {","if (g_last_chosen_reg == reg_id && !(old_setting(\"GEN_OLD_RANK\") & 4)) {"),
    ('shcgen','rank_register_choice',"((bit & (int)g_avoid_reg_mask) != 0)) {","((bit & (int)g_avoid_reg_mask) != 0) && !(old_setting(\"GEN_OLD_RANK\") & 8)) {"),
    ('shcasm','can_schedule_pipeline_entry_now',"""  uint uVar1;
  
""","""  uint uVar1;
  int old = old_setting("ASM_OLD_ISSUE");
  
  if (old & 1) {
    g_pipeline_load_result_regs[0] = g_pipeline_load_result_regs[1] = 0;
  }
"""),
    ('shcasm','can_schedule_pipeline_entry_now',"uses_memory == 0)))))) {","uses_memory == 0 && !(old & 2))))))) {"),
    ('shcasm','compute_pipeline_operand_masks',"if ((((cur_entry->rec).ea1)->type & 0x1f) == 10) {",'if ((((cur_entry->rec).ea1)->type & 0x1f) == 10 && !(old_setting("ASM_OLD_ISSUE") & 16)) {'),
    ('shcasm','build_pipeline_dependency_graph',"""    }
  }
  return;
#undef to_ix""","""    }
  }
  {
    int old = old_setting("ASM_OLD_ISSUE"), last = (short)g_pipeline_window_last_index, k, keep = 0;
    psd_op op = g_pipeline_window[last].rec.op;
    if (op == OP_JMP) keep = old & 64;
    else if (last < 31 && op != OP_BRA && op != OP_BT && op != OP_BF && op != OP_BSR && op != OP_BT_S && op != OP_BF_S && op != OP_BSRF &&
             op != OP_BRAF && op != OP_JSR && op != OP_RTS && op != OP_RTE && op != OP_TRAPA && op != OP_B_ASM && op != OP_C_JMP) keep = old & 32;
    if (keep) for (k = 0; k < last; k++) add_pipeline_dependency_edge(k, k + 1);
  }
  return;
#undef to_ix"""),
    ('shcasm','mark_pipeline_tail_barrier',"""    g_pipeline_window[last_index].flags = g_pipeline_window[last_index].flags | 0x4000;
""","""    g_pipeline_window[last_index].flags = g_pipeline_window[last_index].flags | 0x4000;
    if ((old_setting("ASM_OLD_ISSUE") & 4) && (last_op == OP_BT || last_op == OP_BF || last_op == OP_BT_S || last_op == OP_BF_S)) {
      psd_op cmp = g_pipeline_window[last_index - 1].rec.op;
      if (cmp == OP_TST || (OP_CMP_EQ <= cmp && cmp <= OP_CMP_STR)) {
        g_pipeline_window[last_index - 1].setreg[0] = 0xffffffff;
        g_pipeline_window[last_index - 1].setreg[1] = 0xffffffff;
        g_pipeline_window[last_index - 1].flags = g_pipeline_window[last_index - 1].flags | 0x4000;
      }
    }
"""),
    ('shcasm','schedule_pipeline_window',"""          commit_scheduled_pipeline_entry(i);
        }
""","""          commit_scheduled_pipeline_entry(i);
          if (old_setting("ASM_OLD_ISSUE") & 8) position = -1;
        }
"""),
    # GEN_OLD_LEFT, operators with both sides in memory: the left side is loaded first and gets the first register.
    # 1: == != < <= > >=; 2: + (not -); 4: *; 8: & | ^; 16: << by a variable; 32: both copies are noted as known, not only the first
    ('shcgen','generate_operator_by_template','// entry: 00422180',"""static void left_first(unsigned a, int both) {
  tmpl_header *t = (tmpl_header *)SD(a); tmpl_entry *e = t->entries; unsigned short k; int i;
  k = e[0].opnd[0]; e[0].opnd[0] = e[1].opnd[0]; e[1].opnd[0] = k;
  for (e += 2; e->op != 0xff00; e++)
    for (i = 0; i < 2; i++) e->opnd[i] = e->opnd[i] == 0x5e ? 0x5f : e->opnd[i] == 0x5f ? 0x5e : e->opnd[i];
  t->reg_spec[0] = t->reg_spec[0] & ~0x80 | 0x40; t->reg_spec2[0] = t->reg_spec2[0] & ~0x80 | 0x40;
  if (t->result == 4) { t->result = 3; t->opnd_spec_left = 0; t->opnd_spec_right = 4; }
  else { t->opnd_spec_left = 3; t->opnd_spec_right = both ? 4 : 0; }
}
static void old_templates(void) {
  static int done; int v = old_setting("GEN_OLD_LEFT"), b = v & 32;
  if (done++) return;
  if (v & 1) { left_first(0x457bb0, b); left_first(0x4580f0, b); }
  if (v & 2) left_first(0x44d220, b);
  if (v & 4) left_first(0x44dde8, b);
  if (v & 8) left_first(0x450058, b);
  if (v & 16) left_first(0x44f5a8, b);
}
// entry: 00422180"""),
    ('shcgen','generate_operator_by_template',"  left_target_reg = -1;\n  right_target_reg = -1;","  old_templates();\n  left_target_reg = -1;\n  right_target_reg = -1;"),
    # GEN_OLD_PICK, choices of a register: 1: a value to be tested goes to r0, even if r0 was chosen last; 2: the address of a
    # routine to call goes to r3, even if r3 was chosen last
    ('shcgen','assign_condition_value_registers',"      uVar4 = reg_bits;\n      excluded_mask = result_reg_exclusion_mask(node);\n      regtrace","      uVar4 = reg_bits | old_setting(\"GEN_OLD_PICK\") & 1;\n      excluded_mask = result_reg_exclusion_mask(node);\n      regtrace"),
    ('shcgen','choose_call_registers',"    reg = choose_general_register(1,0,'\\0');\n    arg_list->desc->regs_2c[0] = (char)reg;","    if (old_setting(\"GEN_OLD_PICK\") & 2) g_last_chosen_reg = -1;\n    reg = choose_general_register(1,0,'\\0');\n    arg_list->desc->regs_2c[0] = (char)reg;"),
    # 4: a variable is loaded through the register it is loaded to
    ('shcgen','choose_move_entry_register',"      uVar2 = ea_register_mask(dst);\n      reg = choose_general_register(avoid_mask | (ushort)uVar2,reg,(char)reg);","      uVar2 = ea_register_mask(dst);\n      if (old_setting(\"GEN_OLD_PICK\") & 4 && (dst->type & 0x1f) == 1 && dst->base >= 0 && dst->base < 15 && !(excluded & 1 << dst->base)) reg = dst->base;\n      else reg = choose_general_register(avoid_mask | (ushort)uVar2,reg,(char)reg);"),
    # PEP_OLD_JUMP, what is not done to jumps: 1: sent on where their target only jumps; 2: that for bt and bf only; 4: bt over a bra
    # turned into one bf; 8: a jump to what follows dropped; 16: a block moved to behind the jump to it
    ('shcpep','rewrite_branch_target_chains','  prev_block = (code_node *)0x0;\n  if (((byte)g_stage','  if (old_setting("PEP_OLD_JUMP") & 1 || old_setting("PEP_OLD_JUMP") & 2 && rec && (rec->op == OP_JUMPT || rec->op == OP_JUMPF)) return 0;\n  prev_block = (code_node *)0x0;\n  if (((byte)g_stage'),
    ('shcpep','invert_cond_branch_over_jump','  if (((byte)g_stage_flags & 2) != 0) {\n    _printf(s_d_condbr_start','  if (old_setting("PEP_OLD_JUMP") & 4) return 0;\n  if (((byte)g_stage_flags & 2) != 0) {\n    _printf(s_d_condbr_start'),
    ('shcpep','delete_branch_to_next_label','  release_mode = 2;\n  rec = ','  if (old_setting("PEP_OLD_JUMP") & 8) return 0;\n  release_mode = 2;\n  rec = '),
    ('shcpep','move_target_block_after_jump',"  if ((op == OP_JUMP) || (op == OP_RETURN)) {\n    ok = rec","  if (old_setting(\"PEP_OLD_JUMP\") & 16) return 0;\n  if ((op == OP_JUMP) || (op == OP_RETURN)) {\n    ok = rec"),
    # SHC_ALIGN_FILE: 32 + n: the routine starts at an address that is n modulo 4
    ('shcasm','run_layout_passes',"b <= 0 || b > 30 ||","b <= 0 || b > 34 ||"),
    ('shcasm','run_layout_passes',"int __cdecl run_layout_passes","int gap_before(symbol *y,int shrink) { int n=ALIGN_PAD(y); return n < 32 ? 0 : (n - (y->value - shrink)) & 3; }\nint __cdecl run_layout_passes"),
    ('shcasm','run_layout_passes',"g_layout_shrink_pass0 - ALIGN_PAD(g_layout_symbol_pass0)","g_layout_shrink_pass0 - (ALIGN_PAD(g_layout_symbol_pass0) & 31 & -(ALIGN_PAD(g_layout_symbol_pass0) < 32))"),
    ('shcasm','resolve_next_pending_layout_record',"int __cdecl resolve_next","int gap_before(symbol *y,int shrink);\nint __cdecl resolve_next"),
    ('shcasm','resolve_next_pending_layout_record',"             (g_layout_symbol_pass1 <= g_layout_symbol_pass0))) {\n","             (g_layout_symbol_pass1 <= g_layout_symbol_pass0))) {\n        g_layout_shrink_pass1 = g_layout_shrink_pass1 - gap_before(g_layout_symbol_pass1,g_layout_shrink_pass1);\n"),
    ('shcasm','resolve_next_pending_layout_record',"      else {\n        g_layout_symbol_pass1->value =","      else {\n        g_layout_shrink_pass1 = g_layout_shrink_pass1 - gap_before(g_layout_symbol_pass1,g_layout_shrink_pass1);\n        g_layout_symbol_pass1->value ="),
    ('shcpep','delete_branch_to_next_label',"      if (*(short *)&label_rec->ea1 == dest_labno) {","      if (*(short *)&label_rec->ea1 == dest_labno && !(op == OP_JUMP && old_setting(\"PEP_OLD_JUMP\") & 32) && !(op == OP_RETURN && old_setting(\"PEP_OLD_JUMP\") & 64)) {"),
]
OLDC="""#include <stdlib.h>
static int old_setting(const char *n) { const char *v = getenv(n); return v ? atoi(v) : 0; }
"""


def build(st):
    D=W/st; shutil.rmtree(D,ignore_errors=True); (D/'o').mkdir(parents=True)
    shutil.copytree(R/st/'src',D/'src'); shutil.copytree(R/st/'include',D/'include')
    f=D/'include/ghidra_stubs.h'; t=f.read_text(encoding='latin1'); a='#if _MSC_VER < 1300'; assert t.count(a)==1
    f.write_text(t.replace(a,'#if defined(_MSC_VER) && _MSC_VER < 1300'),encoding='latin1')
    for f in D.glob('src/*.c'):
        t=f.read_text(encoding='latin1')
        n=t.replace('__asm { mov eax,[ebp+4] } __asm { mov ra_,eax }','ra_ = (unsigned)__builtin_return_address(0);').replace('__asm { mov fp,ebp }','fp = (unsigned *)__builtin_frame_address(0);')
        if n!=t: f.write_text(n,encoding='latin1')
    if st=='shcmdl':     # wibo's setjmp is of no use to a MinGW program: ours keeps ebx esi edi ebp esp and the return address
        for f in D.glob('src/*.c'):
            t=f.read_text(encoding='latin1')
            if '#include <setjmp.h>' in t:
                f.write_text(t.replace('#include <setjmp.h>','#include <setjmp.h>\n#undef setjmp\n#undef longjmp\nint our_setjmp(void *) __attribute__((returns_twice)); void our_longjmp(void *,int) __attribute__((noreturn));\n#define setjmp(b) our_setjmp(b)\n#define longjmp(b,v) our_longjmp(b,v)'),encoding='latin1')
        (D/'src/_setjmp.c').write_text('''__asm__(".text\\n.globl _our_setjmp\\n_our_setjmp:\\n movl 4(%esp),%eax\\n movl %ebx,(%eax)\\n movl %esi,4(%eax)\\n movl %edi,8(%eax)\\n movl %ebp,12(%eax)\\n leal 4(%esp),%ecx\\n movl %ecx,16(%eax)\\n movl (%esp),%ecx\\n movl %ecx,20(%eax)\\n xorl %eax,%eax\\n ret\\n"
".globl _our_longjmp\\n_our_longjmp:\\n movl 4(%esp),%edx\\n movl 8(%esp),%eax\\n testl %eax,%eax\\n jne 1f\\n incl %eax\\n1: movl (%edx),%ebx\\n movl 4(%edx),%esi\\n movl 8(%edx),%edi\\n movl 12(%edx),%ebp\\n movl 16(%edx),%esp\\n jmp *20(%edx)\\n");\n''')
    for stage,name,a,b in OLD:
        if stage!=st: continue
        f,=D.glob('src/*_%s.c'%name); t=f.read_text(encoding='latin1'); assert t.count(a)==1,(name,a)
        t=t.replace(a,b)
        if 'old_setting(const' not in t: i=t.index('\n',t.rindex('\n#include')+1); t=t[:i]+'\n'+OLDC+t[i:]
        f.write_text(t,encoding='latin1')
    def cc(f):
        renamed=[]
        while 1:
            p=subprocess.run([CC,*FL,'-I',str(D/'include'),'-I',str(D/'src'),'-o',str(D/'o'/(f.stem+'.o')),str(f)],capture_output=True,text=True)
            c=[x for x in set(re.findall(r"error: conflicting types for .(\w+)",p.stderr)) if x not in renamed]
            if p.returncode==0 or not c: return f.name,p.returncode,p.stderr,renamed
            # declared f(), defined with char or short parameters: hide the declaration from the file that defines it
            L=f.read_text(encoding='latin1').split('\n'); inc=[i for i,l in enumerate(L) if l.startswith('#include')]
            L[inc[-1]+1:inc[-1]+1]=['#undef '+x for x in c]; L[inc[0]:inc[0]]=['#define %s %s__declared'%(x,x) for x in c]
            f.write_text('\n'.join(L),encoding='latin1'); renamed+=c
    src=sorted(D.glob('src/*.c'))
    with ThreadPoolExecutor(4) as ex: r=list(ex.map(cc,src))
    bad=[x for x in r if x[1]]; print(st,len(src),'files',sum(bool(x[3]) for x in r),'had declarations hidden',len(bad),'failed')
    for b in bad: print(b[0],'\n'.join(l for l in b[2].splitlines() if 'error' in l)[:600])
    if bad: return False
    def ld():
        return subprocess.run([CC,'-static','-o',str(D/(st+'.exe')),*sorted(str(D/'o'/(s.stem+'.o')) for s in src),'-Wl,--image-base=0x10000000','-Wl,--disable-dynamicbase','-Wl,-Map='+str(D/'m.map'),'-ladvapi32','-lshell32','-luser32'],capture_output=True,text=True)
    def reloc():
        addr={}
        for l in re.sub(r'\n +(0x)',r' \1',(D/'m.map').read_text(errors='ignore')).splitlines():
            m=re.match(r'\s*\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)',l)
            if m and int(m[2],16):
                k=re.search(r'004[0-9A-Fa-f]{5}',Path(m[3]).name)
                if k: addr.setdefault(int(k[0],16),int(m[1],16))
            m=re.match(r'\s+0x([0-9a-f]+)\s+_(\S+)$',l)
            if m:
                for k in re.finditer(r'004[0-9A-Fa-f]{5}',m[2]): addr[int(k[0],16)]=int(m[1],16)
        n=[0,0,0]; miss=[]
        def rp(m):
            a=addr.get(int(m[1],16))
            if a is None: miss.append(m[1]); return m[0]
            n[a!=int(m[2],16)]+=1; return '{ 0x%su, 0x%08Xu }'%(m[1],a)
        f=D/'src/_relocs.c'; f.write_text(re.sub(r'\{\s*0x(004[0-9A-Fa-f]{5})u,\s*0x([0-9A-Fa-f]{8})u\s*\}',rp,f.read_text())); return n[1],n[0],miss
    for i in range(4):
        p=ld()
        if p.returncode: print(p.stderr[-3500:]); return False
        moved,same,miss=reloc(); print(st,'linked; addresses moved',moved,'same',same,'not found',len(miss),miss[:8])
        if not moved: break
        print(cc(D/'src/_relocs.c')[1])
    shutil.copy(D/(st+'.exe'),OUT/'bin')
    return True


if __name__=='__main__':
    if len(sys.argv)<3: sys.exit(__doc__)
    CLONE,OUT=Path(sys.argv[1]).resolve(),Path(sys.argv[2]).resolve(); R=CLONE/'rebuild'; W=OUT/'work'
    shutil.copytree(CLONE/'extracted/bin',OUT/'bin',dirs_exist_ok=True)
    sys.exit(not all([build(s) for s in (sys.argv[3:] or ('shcmdl','shcgen','shcpep','shcasm'))]))
