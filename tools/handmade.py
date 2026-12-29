"""Routines that were written in assembly: they hold something SHC doesn't write from C. No C will ever match those.

  python tools/handmade.py [MODULE...]     lists them, by program
  python tools/handmade.py test            tries the signs on Sega's libraries, where the source tells which is which (SBL_DIR, as in shcfit.py)

A routine without a sign can still be one. The idea, and most of the signs, are from `shckit inspect` (github.com/reshaped/shckit),
which is about the Dreamcast's SHC; these are the ones that hold for the compiler of 1994.
"""
import bisect
import collections
import glob
import os
import sys

import sh2

OPS = set('rotcl rotcr swap.b swap.w dmuls.l dmulu.l sett cmp/str xtrct mac.l mac.w clrmac div1 tas.b'.split())


def sign(i, constant):
    """What gives an instruction away, or None. constant: gives the 32-bit literal at an address, None if it is an address"""
    op = i.text.split()[0]
    if op in OPS:
        return op
    if '@(0,' in i.text:
        return '@(0,rN)'
    if i.kind == 'pcl':
        v = constant(i.target)
        if v is not None and -32768 <= v - (v >> 31 << 32) <= 32767:
            return 'mov.l of a small constant'
    return None


def game(wanted):
    import codemap
    import modules
    for name in wanted or modules.FILES:
        m = modules.Module(name)
        c = codemap.CodeMap(m)
        starts = sorted(c.functions)
        found = collections.defaultdict(set)
        size = collections.Counter()
        for a, i in c.ins.items():
            f = starts[bisect.bisect_right(starts, a) - 1]
            size[f] += 2
            s = sign(i, m.long)
            if s:
                found[f].add(s)
        print(f'{name}: {len(found)} of {len(starts)} routines')
        for f in sorted(found):
            print(f'  {f:08x} {size[f]:4} bytes  {", ".join(sorted(found[f]))}')


def test():
    import match            # noqa: F401  (finds saturn-shc)
    import shcfit
    import sysrof
    lib = os.environ['SBL_DIR']
    n, marked = collections.Counter(), collections.Counter()
    for p in sorted(glob.glob(lib + '/LIB/*.LIB')):
        have = {os.path.basename(q).upper() for q in glob.glob(lib + '/' + os.path.basename(p)[5:-4] + '/*')}
        for m in sysrof.load(p):
            kind = 'C' if m.name.upper() + '.C' in have else 'assembly' if m.name.upper() + '.SRC' in have else None
            for k, (section, b) in enumerate(m.sections):
                if not kind or not b or kind == 'C' and not section.endswith('_P'):
                    continue
                c = shcfit.Code(b, {r.address: '' for r in m.relocs if r.section == k}, {})
                starts = sorted({a for s, a, x in m.exports if s == k} | {0})

                def constant(t):
                    return None if t in c.rel or t + 4 > len(c.b) else int.from_bytes(c.b[t:t + 4], 'big')
                for a, z in zip(starts, starts[1:] + [len(b)]):
                    ins = [sh2.decode(c.w[q // 2], q) for q in range(a, z - 1, 2) if q not in c.pool]
                    n[kind] += 1
                    marked[kind] += any(i and sign(i, constant) for i in ins)
    for kind in n:
        print(f'{kind}: {marked[kind]} of {n[kind]} routines have a sign')


if __name__ == '__main__':
    if sys.argv[1:] == ['test']:
        test()
    elif sys.argv[1:2] in (['-h'], ['--help']):
        sys.exit(__doc__)
    else:
        game(sys.argv[1:])
