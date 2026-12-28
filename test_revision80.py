"""Small regression checks with generated data only."""
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

import numpy as np
import rom
from landscape import revision80, codec78


class TestRevision(unittest.TestCase):
    def test_builder_digest(self):
        config = (rom.HERE / 'builder/src/config.h').read_text()
        self.assertIn('#define ROM_SHA256 "' + rom.REFERENCE + '"', config)

    def test_title_digit(self):
        image = np.zeros((160, 240), dtype='<u2')
        for x in [12, 24]:
            image[152:157, x:x+3] = 0x7fdd
            image[153:156, x+1] = 0
        changed = revision80.label(image.tobytes())
        image[152:157, 24:27] = np.array([[1,1,1], [0,0,1], [1,1,1], [1,0,0], [1,1,1]]) * 0x7fdd
        self.assertEqual(image.tobytes(), changed)
        with self.assertRaises(ValueError):
            revision80.label(changed)

    def test_tiles(self):
        data = np.random.default_rng(81).integers(0, 16, (128, 8, 8), dtype=np.uint8)
        raw = revision80.encode4(data)
        np.testing.assert_array_equal(revision80.decode4(raw), data)
        packed = codec78.compress(raw)
        self.assertEqual(len(packed) % 4, 0)
        self.assertEqual(codec78.decompress(b'head' + packed, 4), raw)

    @unittest.skipUnless(shutil.which('cc'), 'needs a host C compiler')
    def test_all_poses(self):
        source = """
        #include "engine/common51/turn80.h"
        #include <assert.h>
        #include <stdlib.h>
        int main(void){
            for (int a=0; a<=52; ++a) for (int b=0; b<=52; ++b){
                int x=track80(a,b);
                assert(0<=x && x<=52 && abs(x-a)<=3);
                assert(x==52-track80(52-a,52-b));
                assert((x-a)*(b-x)>=0);
                if (a!=b) assert(abs(b-x)<abs(b-a));
                if (abs(b-a)<=2) assert(x==b);
            }
            return 0;
        }
        """
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp)/'check'
            subprocess.run(['cc','-std=c11','-x','c','-','-I',str(rom.HERE),'-o',str(exe)],
                           input=source, text=True, check=True)
            subprocess.run([str(exe)], check=True)
