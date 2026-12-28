"""The game's programs: the resident one, 1ST_READ.PRG, and the overlays it loads after itself, one at a time.

An overlay file is the program alone, from its first byte; its models, pictures and sound are in files of their own.
"""
import disc

RESIDENT = 0x06004000
OVERLAY = 0x06090000
# name -> file
FILES = {
    'main': '1ST_READ.PRG',
    'segalogo': 'SEGALOGO.PRG',
    'title': 'TITLE.PRG',
    'demo1': 'DEMO1.PRG',
    'demo5': 'DEMO5.PRG',
    'demo8': 'DEMO8.PRG',
    'round0': 'ROUND0.PRG',
    'round1': 'ROUND1.PRG',
    'round2': 'ROUND2.PRG',
    'round3': 'ROUND3.PRG',
    'round4': 'ROUND4.PRG',
    'round5': 'ROUND5.PRG',
    'round8': 'ROUND8.PRG',
    'round10': 'ROUND10.PRG',
}


class Module:
    def __init__(self, name):
        self.name, self.file = name, FILES[name]
        self.data = disc.read(self.file)
        self.base = RESIDENT if name == 'main' else OVERLAY
        self.end = self.base + len(self.data)

    def has(self, a):
        return self.base <= a < self.end

    def half(self, a):
        o = a - self.base
        return self.data[o] << 8 | self.data[o + 1]

    def long(self, a):
        return self.half(a) << 16 | self.half(a + 2)
