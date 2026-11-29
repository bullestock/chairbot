# %%
import math
from build123d import *
from ocp_vscode import *
from epilogue import *

d1 = 8.5
d2 = 14
L = 44

with BuildPart() as p:
    with BuildSketch():
        Circle(radius=d2/2)
    extrude(amount=L)
    with BuildSketch():
        Circle(radius=d1/2)
    extrude(amount=L, mode=Mode.SUBTRACT)

epilogue(p)
        
