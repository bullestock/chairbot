# %%
from build123d import *
from ocp_vscode import *
from epilogue import *

# spacing around charging pins
pin_cc = 35
pin_cl_x = 20
pin_cl_y = 15
pin_inset = 10

# wall thickness
wth = 7
inside_h = 5
th = inside_h + 2

mhole_cc = 150
mhole_d = 8.5

# compute outer dimensions

iw = 2 * pin_cl_x + 2 * pin_cc
ow = 2*wth + iw
ih = pin_inset + pin_cl_y
oh = ih + wth

rr = 2

ALIGN_MIN = (Align.MIN, Align.MIN)
ALIGN_X = (Align.MIN, Align.CENTER)

with BuildPart() as p:
    with BuildSketch(Plane.XY):
        RectangleRounded(mhole_cc + 2*mhole_d, oh, rr)
    extrude(amount=th)
    # cutout
    with BuildSketch(Plane.XY):
        with Locations((0, (oh-ih+rr)/2)):
            RectangleRounded(iw, ih+rr, rr)
    extrude(amount=inside_h, mode=Mode.SUBTRACT)
    
    # mount holes
    with BuildSketch(Plane.XY):
        with GridLocations(mhole_cc, 1, 2, 1):
            Circle(radius=mhole_d/2)
    extrude(amount=th, mode=Mode.SUBTRACT)

epilogue(p)
