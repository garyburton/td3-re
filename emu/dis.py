import sys, struct
sys.path.insert(0, '/opt/data/.local/lib/python3.14/site-packages')
import capstone
img = open('/workspace/td3-re/fw/td3_1.3.7_app.bin', 'rb').read(); BASE = 0x08002800
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB | capstone.CS_MODE_MCLASS)
for spec in sys.argv[1:]:
    a, b = [int(x, 16) for x in spec.split('-')]
    print('==', hex(a))
    for i in md.disasm(img[a-BASE:b-BASE], a):
        print(f'{i.address:08x} {i.mnemonic:8} {i.op_str}')
