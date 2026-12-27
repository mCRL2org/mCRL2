import subprocess
import os

from sys import argv

# Change working dir to the script path.
os.chdir(os.path.dirname(os.path.abspath(__file__)))

subprocess.run(['mcrl22lps', 'first_orchard.mcrl2', 'temp.lps'], check=True)

# Check the maximal winning probability.
subprocess.run(['lps2pres', 'temp.lps', '-fmax_win.mcf', 'temp.pres'], check=True)
print("Maximal winning probability:")
subprocess.run(['pressolve', '-am', 'temp.pres'], check=True)

# Check the minimal winning probability.
subprocess.run(['lps2pres', 'temp.lps', '-fmin_win.mcf', 'temp.pres'], check=True)
print("Minimal winning probability:")
subprocess.run(['pressolve', '-am', 'temp.pres'], check=True)

# Check the maximal expected number of moves.
subprocess.run(['lps2pres', 'temp.lps', '-fmax_turns.mcf', 'temp.pres'], check=True)
print("Maximal expected number of moves:")
subprocess.run(['pressolve', '-am', 'temp.pres'], check=True)

# Check the minimal expected number of moves.
subprocess.run(['lps2pres', 'temp.lps', '-fmin_turns.mcf', 'temp.pres'], check=True)
print("Minimal expected number of moves:")
subprocess.run(['pressolve', '-am', 'temp.pres'], check=True)

subprocess.run(['rm', '-f', 'temp.lps'], check=True)
subprocess.run(['rm', '-f', 'temp.pres'], check=True)



