#!/usr/bin/env python3
"""Writes src/steps_ae_dg.h: the Aerospace edition's diagrams (focus_steps.cc draw_diag specs, 2 px units, width 146)
as #defines used by src/steps_ae_rows.inc. Run after a change here: python tools/personal/ae_gen.py, then
bash tools/personal/phzip.sh."""
import math, pathlib

OUT = pathlib.Path(__file__).resolve().parents[2] / 'src' / 'steps_ae_dg.h'
D = {}


def seg(c, pts, dx=0, dy=0):
    return ';'.join(f"{c}{round(a+dx)},{round(b+dy)},{round(e+dx)},{round(f+dy)}" for (a, b), (e, f) in zip(pts, pts[1:]))


def hexa(cx, cy, r=5, c='L'):
    return seg(c, [(cx + r * math.cos(math.radians(60 * i)), cy + r * math.sin(math.radians(60 * i))) for i in range(7)])


def j(*a):
    return ';'.join(x for x in a if x)


# ---- airplane, top view (a light twin: nacelles and propellers on the wings), h64
FUS_T = [(6, 32), (14, 28), (100, 30), (122, 31), (122, 33), (100, 34), (14, 36), (6, 32)]
WING_U = [(42, 29), (52, 4), (60, 4), (60, 29)]
WING_L = [(42, 35), (52, 60), (60, 60), (60, 35)]
HS_U = [(106, 30), (112, 18), (120, 18), (120, 30)]
HS_L = [(106, 34), (112, 46), (120, 46), (120, 34)]
TOP = j('h66', seg('L', FUS_T), seg('L', WING_U), seg('L', WING_L), seg('L', HS_U), seg('L', HS_L), 'L106,32,122,32',
        'l56,5,56,13;l56,13,60,13;l56,51,56,59;l56,51,60,51',  # ailerons
        'l56,15,56,27;l56,15,60,15;l56,37,56,49;l56,49,60,49',  # flaps
        'l117,19,117,30;l117,34,117,45',  # elevator hinge
        'b36,15,18,4;b36,45,18,4;L35,11,35,23;L35,41,35,53',  # nacelles, propellers
        'l18,29,28,29;l18,35,28,35;l28,29,28,35', 't126,40,top view')
D['DG_TOP'] = TOP
# side view, h46
SIDE = j('h46', seg('L', [(4, 24), (16, 17), (104, 18), (124, 17), (124, 21), (96, 29), (10, 30), (4, 24)]),
         'l18,17,26,11;l26,11,40,11;l40,11,44,17', 'L36,27,62,27', seg('L', [(104, 17), (114, 3), (122, 3), (124, 17)]),
         'l119,3,120,17', 'L106,19,128,19', 'b34,23,16,4;L33,17,33,31', 'l14,30,14,37;d14,39;l46,29,48,37;d48,39',
         't126,40,side view')
D['DG_SIDE'] = SIDE
# highlights (red), drawn over a view
HL = {
    'FUS': ('T', seg('X', FUS_T)),
    'WING': ('T', j(seg('X', WING_U), seg('X', WING_L))),
    'EMP': ('S', j(seg('X', [(104, 17), (114, 3), (122, 3), (124, 17)]), 'X106,19,128,19')),
    'POW': ('T', 'X36,15,54,15;X36,19,54,19;X36,45,54,45;X36,49,54,49;X35,11,35,23;X35,41,35,53'),
    'GEAR': ('S', 'X14,30,14,37;X46,29,48,37;Y14,39;Y48,39'),
    'COCK': ('S', 'X18,17,26,11;X26,11,40,11;X40,11,44,17'),
    'HSTAB': ('T', j(seg('X', HS_U), seg('X', HS_L))),
    'VSTAB': ('S', seg('X', [(104, 17), (114, 3), (119, 3), (120, 17)])),
    'ELEV': ('T', 'X117,19,117,30;X120,18,120,30;X117,34,117,45;X120,34,120,46'),
    'RUD': ('S', 'X119,3,120,17;X122,3,124,17;X119,3,122,3'),
    'AIL': ('T', 'X56,5,56,13;X60,5,60,13;X56,51,56,59;X60,51,60,59'),
    'FLAP': ('T', 'X56,15,56,27;X60,15,60,27;X56,37,56,49;X60,37,60,49'),
    'SLAT': ('T', 'X45,22,50,9;X45,42,50,55'),
    'SPOIL': ('T', 'X51,16,54,16;X51,22,54,22;X51,16,51,22;X54,16,54,22;X51,42,54,42;X51,48,54,48;X51,42,51,48;X54,42,54,48'),
    'WLET': ('T', 'X52,4,60,4;X52,2,60,2;X52,60,60,60;X52,62,60,62'),
    'PROP': ('T', 'X35,10,35,24;X35,40,35,54'),
    'NAC': ('T', 'X36,15,54,15;X36,19,54,19;X54,15,54,19;X36,45,54,45;X36,49,54,49;X54,45,54,49'),
}
for k, (v, h) in HL.items():
    D['DG_' + k] = (TOP if v == 'T' else SIDE) + ';' + h
# the quiz: numbers on the views
D['DG_QUIZ_T'] = TOP + ';Z64,30,1;Z54,0,2;Z62,10,3;Z62,22,4;Z122,22,5;Z110,26,6;Z28,14,7;Z38,10,8;Z4,30,9;Z98,38,10'
D['DG_QUIZ_S'] = SIDE + ';Z30,8,11;Z112,1,12;Z126,10,13;Z16,44,14;Z60,24,15'
# three axes on the top view
D['DG_AXES'] = j('h66', seg('L', FUS_T), seg('L', WING_U), seg('L', WING_L), seg('L', HS_U), seg('L', HS_L),
                 'k0,32,142,32;t126,29,long.;k54,0,54,64;t57,64,lateral;O54,32,3;d54,32;t60,40,vertical (out of page)',
                 'r130,32,6,120,240;t130,22,roll', 'r54,8,6,-30,90;t60,10,pitch', 'r54,32,12,200,330;t30,50,yaw')
# four forces, side view
D['DG_FORCES'] = j(SIDE.replace('h46', 'h70').replace(';t126,40,side view', ''), 'f50,22,50,2,Lift (up)', 'f50,24,50,44,Weight (down)',
                   'f30,24,8,24,Thrust', 'f74,24,96,24,Drag')
D['DG_FORCES'] = 'h50;' + ';'.join(c for c in D['DG_FORCES'].split(';')[1:])
# climb: thrust along the path, lift perpendicular, weight split
D['DG_CLIMB'] = 'h60;L20,50,120,20;t120,16,flight path;d70,35;f70,35,64,15,L;f70,35,70,58,W;c70,35,76,57,W cos;c70,35,60,38,W sin;f70,35,96,27,T;f70,35,50,41,D'
# turn: bank angle, lift tilted
D['DG_TURN'] = 'h50;L40,30,106,18;O73,24,4;f73,24,64,4,L;c73,24,73,4,L cos(bank);c73,24,64,24,L sin(bank);f73,24,73,46,W;a110,28,90,28,to center;t80,40,bank'
# atmosphere layers (not to scale)
D['DG_ATM'] = ('h84;L2,82,144,82;t4,80,ground;k2,68,100,68;t4,74,TROPOSPHERE 0-12 km;t104,69,tropopause;'
               'k2,50,100,50;t4,60,STRATOSPHERE 12-50 km (ozone);t104,51,stratopause;'
               'k2,34,100,34;t4,44,MESOSPHERE 50-85 km;t104,35,mesopause;'
               'k2,12,100,12;t4,26,THERMOSPHERE 85-600 km;t4,8,EXOSPHERE 600+ km;'
               'v90,82,82,68;v82,68,82,64;v82,64,96,50;v96,50,80,34;v80,34,98,14;t134,80,T')
# stability mini-graphs: six cells
def cell(x0, y0, name, pts):
    return j(f'l{x0},{y0},{x0+40},{y0}', pts.replace('{', ''), f't{x0},{y0+12},{name}')
def shift(s, dx, dy):
    out = []
    for c in s.split(';'):
        n = [int(v) for v in c[1:].split(',')]
        out.append(c[0] + ','.join(str(v + (dx if i % 2 == 0 else dy)) for i, v in enumerate(n)))
    return ';'.join(out)
CUR = {
    'RET': 'l0,-7,5,-4;l5,-4,10,-3;l10,-3,15,-2;l15,-2,20,-1;l20,-1,25,-1;l25,-1,30,0;l30,0,35,0;l35,0,40,0',
    'NEU': 'l0,-7,40,-7',
    'DIV': 'l0,-1,5,-1;l5,-1,10,-2;l10,-2,15,-2;l15,-2,20,-3;l20,-3,25,-3;l25,-3,30,-4;l30,-4,35,-5;l35,-5,40,-7',
    'DAMP': 'l0,-7,2,-5;l2,-5,4,-2;l4,-2,6,1;l6,1,8,3;l8,3,12,3;l12,3,14,1;l14,1,16,0;l16,0,18,-1;l18,-1,24,-1;l24,-1,28,0;l28,0,30,1;l30,1,32,1;l32,1,40,0',
    'CONST': 'l0,-6,2,-5;l2,-5,4,-2;l4,-2,6,1;l6,1,8,4;l8,4,10,6;l10,6,12,5;l12,5,14,3;l14,3,16,0;l16,0,18,-4;l18,-4,22,-5;l22,-5,24,-3;l24,-3,26,0;l26,0,28,3;l28,3,32,6;l32,6,34,4;l34,4,36,1;l36,1,38,-2;l38,-2,40,-5',
    'GROW': 'l0,-1,4,0;l4,0,8,1;l8,1,12,2;l12,2,16,0;l16,0,20,-2;l20,-2,22,-3;l22,-3,26,0;l26,0,30,4;l30,4,32,5;l32,5,36,1;l36,1,38,-2;l38,-2,40,-6',
}
cells = [('RET', 2, 12, 'returns: + static'), ('NEU', 50, 12, 'stays: neutral'), ('DIV', 98, 12, 'grows: - static'),
         ('DAMP', 2, 42, 'damped: + dynamic'), ('CONST', 50, 42, 'constant: neutral'), ('GROW', 98, 42, 'growing: - dynamic')]
D['DG_STAB'] = 'h58;' + ';'.join(j(f'k{x},{y},{x+40},{y}', shift(CUR[k], x, y), f't{x},{y+12},{lab}') for k, x, y, lab in cells)
# dihedral, anhedral (front view)
D['DG_DIHED'] = 'h30;O36,16,4;L32,16,4,8;L40,16,68,8;t20,28,dihedral (tips up);O110,12,4;L106,12,78,20;L114,12,142,20;t94,28,anhedral'
# chart symbols
D['DG_VOR'] = j('h34', hexa(73, 17, 8), 'd73,17', 't90,20,VOR: hexagon, center dot')
D['DG_VORDME'] = j('h34', hexa(73, 17, 8), 'd73,17', 'b63,8,20,18', 't90,20,VOR/DME: hexagon in a square')
D['DG_VORTAC'] = j('h34', hexa(73, 17, 8), 'd73,17', 'b79,7,5,5;b79,22,5,5;b62,15,4,5', 't90,20,VORTAC: hexagon, 3 tabs')
D['DG_NDB'] = 'h34;o73,17,4;o73,17,8;o73,17,12;d73,17;t92,20,NDB: dotted circles (magenta)'
D['DG_APT'] = 'h34;O40,17,9;L34,23,46,11;L35,13,45,21;t54,14,hard runway in a circle;O110,17,4;d110,17;t118,28,soft/other'
D['DG_ROSE'] = 'h62;O73,31,28;' + ';'.join(
    f"l{round(73+28*math.sin(math.radians(a)))},{round(31-28*math.cos(math.radians(a)))},{round(73+(24 if a % 30 == 0 else 26)*math.sin(math.radians(a)))},{round(31-(24 if a % 30 == 0 else 26)*math.cos(math.radians(a)))}"
    for a in range(0, 360, 10)) + ';a73,31,73,6,MN;T71,22,0;T85,34,9;T69,46,18;T55,34,27;' + hexa(73, 31, 4) + ';t2,60,points to magnetic north'
D['DG_FREQ'] = 'h30;b20,4,74,22;T24,14,OAKLAND;T24,24,116.8 OAK Ch 115;t100,14,name, frequency,;t100,24,ID, TACAN channel'
D['DG_VAIR'] = j('h30', hexa(20, 15, 5), 'd20,15', 'L25,15,142,15;T70,12,V25;t70,26,Victor airway (radial to radial)', hexa(130, 15, 5))
# GPS: satellites, spheres of range, receiver
D['DG_GPS'] = 'h56;d20,8;d60,4;d104,6;d136,14;k20,8,73,50;k60,4,73,50;k104,6,73,50;k136,14,73,50;u20,8,56,290,330;u104,6,44,210,250;L50,52,96,52;d73,50;t62,46,you;t2,16,4 satellites: x, y, z, clock'
# centroid shapes
D['DG_SHAPES'] = ('h48;b2,10,26,16;p15,18;t4,34,rect: b/2,h/2;O52,18,10;p52,18;t44,34,circle: center;'
                  'L70,28,96,28;L96,28,84,6;L84,6,70,28;k70,28,90,17;k96,28,77,17;p83,21;t68,40,triangle: medians;'
                  'u124,28,14,0,180;L110,28,138,28;p124,22;t106,40,semicircle 4r/3pi')
D['DG_WB'] = j(SIDE.replace('h46', 'h56').replace(';t126,40,side view', ''), 'k4,2,4,46;t2,52,datum', 'd30,24;t26,32,1', 'd60,24;t56,32,2', 'd84,24;t80,32,3', 'a52,2,52,20,CG', 'l4,44,52,44;t20,42,arm')

lines = ['// steps_ae_dg.h - GENERATED by tools/personal/ae_gen.py: the Aerospace edition\'s diagrams. Do not edit.']
for k, v in D.items():
    lines.append(f'#define {k} "%{v}"')
OUT.write_text('\n'.join(lines) + '\n', newline='\n')
print(f'{len(D)} diagrams -> {OUT}')
