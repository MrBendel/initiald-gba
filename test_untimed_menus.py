"""Host regression tests for input-owned menus. No ROM or save required."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parent
KEYS = """
#include <assert.h>
enum { A=1,B=2,START=8,RIGHT=16,LEFT=32,UP=64,DOWN=128 };
static int clamp(int n,int lo,int hi) { return n<lo?lo:n>hi?hi:n; }
#include "engine/parity32/timer.h"
#include "engine/result34/timer.h"
"""


@unittest.skipUnless(shutil.which('cc'), 'requires a host C compiler')
class MenuTests(unittest.TestCase):
    def check_c(self, code):
        with tempfile.TemporaryDirectory() as temp:
            exe = Path(temp) / 'menu'
            subprocess.run(['cc', '-std=c11', '-I', str(ROOT), '-x', 'c', '-',
                            '-o', str(exe)], input=KEYS + code, text=True, check=True)
            subprocess.run([str(exe)], check=True, timeout=5)

    def test_idle_and_explicit_choices(self):
        self.check_c("""
        int main(void) {
            Visit34 card={0};
            Post32 rank={.fade=31}, retry={0};
            for (int i=0;i<36000;++i) {
                assert(!step34(&card,0,0));
                assert(!postStep32(&rank,1,0));
                assert(!postStep32(&retry,0,0));
            }
            assert(!dim34(&card) && !rankDim32(&rank));
            assert(!card.exit && !rank.confirm && !retry.confirm && !retry.no);
            assert(!postStep32(&retry,0,RIGHT) && retry.no);
            for (int i=0;i<36000;++i) assert(!postStep32(&retry,0,0) && retry.no);
            assert(!postStep32(&retry,0,LEFT) && !retry.no);
            assert(!step34(&card,A,0) && card.exit);
            assert(!postStep32(&rank,1,START) && rank.confirm);
            assert(!postStep32(&retry,0,A) && retry.confirm);
            for (int i=1;i<=41;++i) {
                if (i<=20) assert(step34(&card,0,0)==(i==20?A:0));
                if (i<=33) assert(postStep32(&rank,1,0)==(i==33?A:0));
                assert(postStep32(&retry,0,0)==(i==41?A:0));
            }
        }
        """)

    def test_back_and_early_input(self):
        self.check_c("""
        int main(void) {
            Visit34 card={0};
            Post32 rank={.fade=31}, retry={0};
            assert(step34(&card,B,0)==B);
            assert(postStep32(&retry,0,B)==B);
            assert(postStep32(&rank,1,B)==B);
            assert(!postStep32(&rank,1,A));
            for (int i=1;i<30;++i) {
                assert(!rank.confirm);
                assert(!postStep32(&rank,1,0));
            }
            assert(rank.confirm && rank.pending);
        }
        """)

    def test_battle_prompts(self):
        # Reuse the engine's choice loop without its GBA drawing routines.
        src = (ROOT / 'engine/scene23/return23.h').read_text()
        choice = src[src.index('static int choose23('):src.index('static int return23(')]
        self.check_c("""
        static int ticks,key,select;
        #define taPresent(...) ((void)0)
        #define drawChoice23(...) ((void)0)
        #define repaint33(...) ((void)0)
        #define soundChime(...) ((void)0)
        static int taButtons(void) {
            ++ticks;
            if (ticks==3) return select;
            return ticks==36000 ? key : 0;
        }
        """ + choice + """
        int main(void) {
            for (int next=0;next<=1;++next) {
                for(int i=0;i<3;++i) {
                    ticks=0;
                    key=i==0?A:i==1?START:B;
                    select=i==1?RIGHT:LEFT;
                    assert(choose23(next)==(i!=0));
                    assert(ticks==36000+(next?41:45));
                }
            }
        }
        """)
