from pathlib import Path
from build123d import *
from ocp_vscode import *
from epilogue import *

th = 3.5
pcb_th = 1.75
pcb_clearance = 2
pcb_w = 20
pcb_len = 80 + 0.5
length = pcb_len + 5

with BuildPart() as p:
    with BuildSketch():
        Rectangle(pcb_w, length)
    extrude(amount=th + 2*pcb_clearance + pcb_th)
    with BuildSketch(Plane.XY.offset(th)):
        Rectangle(pcb_w, pcb_len - 2*pcb_clearance)
    extrude(amount=2*pcb_clearance + pcb_th, mode=Mode.SUBTRACT)
    with BuildSketch(Plane.XY.offset(th + pcb_clearance)):
        Rectangle(pcb_w, pcb_len)
    extrude(amount=pcb_th, mode=Mode.SUBTRACT)
    filletx(p, 0.5)
    filletz(p, 0.5)
    with Locations(last_z(p).offset(-(2*pcb_clearance + pcb_th))):
        with Locations((0, -length/2+2.25)):
            with GridLocations(1, 50, 1, 2):
                CounterSinkHole(3.5/2, 6.5/2, th+10)

show(p)

export_step(p.part, f'{Path(__file__).stem}.step')
