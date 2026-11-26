"""Focused server regression cases. Pass the compiled server as argv[1]."""
import subprocess
import sys


def check(data, expected):
    result = subprocess.run([sys.argv[1]], input=data, text=True,
                            capture_output=True, check=True, timeout=2)
    assert result.stdout.split() == expected.split(), result.stdout


check("2 2\nX.\n..\n0 0 0\n", "??\n??\nX?\n??\nGAME OVER!\n0 0")
check("2 2\nX.\n..\n1 1 1\n", "??\n??\n??\n?X\nGAME OVER!\n0 0")
check("2 2\nX.\n..\n0 0 1\n0 0 1\n0 0 0\n1 1 0\n1 1 2\n",
      "?? ?? @? ?? @? ?? @? ?? @? ?1 @1 11 YOU WIN! 3 1")
check("3 3\nX..\n...\n...\n2 2 0\n", "??? ??? ??? @10 110 000 YOU WIN! 8 1")
check("2 2\nX.\n..\n0 0 2\n0 1 0\n0 1 1\n1 0 0\n1 1 0\n",
      "?? ?? ?? ?? ?1 ?? ?1 ?? ?1 1? @1 11 YOU WIN! 3 1")
print("5 server regressions passed")
