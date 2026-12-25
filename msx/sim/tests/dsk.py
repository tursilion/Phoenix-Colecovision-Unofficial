#!/usr/bin/env python3
"""dsk.py list disk.dsk | get disk.dsk NAME out | put disk.dsk NAME file:
files on a disk image, or (with card.img:MSX/X.DSK) on one on a card."""
import os
import sys
import tempfile

from pyfatfs.PyFatFS import PyFatFS

cmd, disk = sys.argv[1:3]
if ':' in disk:
    card, inner = disk.split(':')
    data = PyFatFS(card, read_only=True).readbytes('/' + inner)
    if cmd == 'extract':
        open(sys.argv[3], 'wb').write(data)
        sys.exit()
    disk = os.path.join(tempfile.mkdtemp(), 'x.dsk')
    open(disk, 'wb').write(data)
fs = PyFatFS(disk, read_only=cmd != 'put')
if cmd == 'list':
    for n in fs.listdir('/'):
        print('%-14s %d' % (n, fs.getsize('/' + n)))
elif cmd == 'get':
    open(sys.argv[4], 'wb').write(fs.readbytes('/' + sys.argv[3]))
else:
    fs.writebytes('/' + sys.argv[3], open(sys.argv[4], 'rb').read())
fs.close()
