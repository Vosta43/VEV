import subprocess
import sys
from pathlib import Path

subprocess.Popen(
    [r"C:\Users\20990\.local\bin\claude.exe"],
    cwd=Path(__file__).parent,
)
