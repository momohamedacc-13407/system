#!/usr/bin/env python3
import struct, sys
p=sys.argv[1]
data=open(p,'rb').read()
magic=0xE85250D6
found=False
for off in range(0,min(len(data),32768)-16,8):
    m,a,n,c=struct.unpack_from('<IIII',data,off)
    if m==magic:
        if a!=0 or n<16 or off+n>len(data) or ((m+a+n+c)&0xffffffff)!=0:
            raise SystemExit('Invalid Multiboot2 header')
        found=True
        break
if not found: raise SystemExit('Multiboot2 header not found in first 32 KiB')
print(f'Multiboot2 header verified at file offset 0x{off:x}')
