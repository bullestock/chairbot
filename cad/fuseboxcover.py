# %%
from build123d import *
from ocp_vscode import *
from epilogue import *

# Overall w/h
ow = 59
oh = 13
oth = 6.5
# Cutout w/h
cw = 53
ch = 10
cth = 5

rr = 2

with BuildPart() as p:
    # overall box
    with BuildSketch(Plane.XY):
        Rectangle(ow, oh)
    extrude(amount=oth)
    # cutout
    with BuildSketch(Plane.XY):
        with Locations((0, (ch-oh-rr)/2)):
            RectangleRounded(cw, ch+rr, rr)
    extrude(amount=cth, mode=Mode.SUBTRACT)
    fillet(p.edges().sort_by(Axis.X)[-3], radius=1)
    fillet(p.edges().sort_by(Axis.X)[0], radius=1)
    #filletz(p, 1)

epilogue(p)
