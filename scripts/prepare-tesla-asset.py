from pathlib import Path
import base64
from io import BytesIO
from PIL import Image, ImageOps

root = Path(__file__).resolve().parents[1]
out = root / "src/smarthus/tesla_asset_generated.h"
out.write_text("#pragma once\n#include <lvgl.h>\n")

# Supersampled alpha masks; native LVGL recolors them for each state.
from PIL import ImageDraw
S=8
def icon(name, painter):
    im=Image.new("L",(64*S,48*S))
    d=ImageDraw.Draw(im)
    def pts(p): return [(round(x*S),round(y*S)) for x,y in p]
    def stroke(p):
        d.line(pts(p),fill=255,width=round(2.5*S),joint="curve")
        for x,y in (p[0],p[-1]):
            d.ellipse(tuple(round(v*S) for v in (x-1.25,y-1.25,x+1.25,y+1.25)),fill=255)
    def ellipse(b): d.ellipse(tuple(round(v*S) for v in b),outline=255,width=round(2.5*S))
    def arc(b,a,z): d.arc(tuple(round(v*S) for v in b),a,z,fill=255,width=round(2.5*S))
    def rect(b): d.rounded_rectangle(tuple(round(v*S) for v in b),radius=4*S,outline=255,width=round(2.5*S))
    painter(stroke,ellipse,arc,rect)
    im=im.resize((96,72),Image.Resampling.LANCZOS)
    with out.open("a") as f:
        f.write("alignas(4) static const uint8_t "+name+"[] = {"+",".join(map(str,im.tobytes()))+"};\n")
def lock(closed):
    def draw(s,e,a,r):
        r((19,22,45,43))
        a((25,5,45,27),180,360)
        s([(25,16),(25,22)])
        if closed:s([(44,16),(44,22)])
    return draw
def heat(s,e,a,r):
    s([(13,35),(7,15),(17,6),(47,6),(57,15),(51,35)])
    for x in (22,32,42):s([(x,36),(x+4,29),(x-2,21),(x+2,14)])
def hood(s,e,a,r):
    s([(7,7),(17,10),(27,16),(35,24),(46,20),(56,19)])
    s([(35,24),(19,27),(9,32),(7,37),(7,40),(15,40)])
    e((15,29,35,46))
    s([(35,40),(57,40)])
def trunk(s,e,a,r):
    s([(7,19),(25,19),(43,27),(53,32),(55,37),(53,40),(45,40)])
    s([(25,19),(45,5),(51,5),(58,9)])
    e((25,29,45,46))
    s([(7,40),(25,40)])
for name,painter in [("lockClosed",lock(True)),("lockOpen",lock(False)),("heatIcon",heat),("hoodIcon",hood),("trunkIcon",trunk)]:
    icon(name,painter)

# Compact Tesla emblem, supersampled at native display size.
im=Image.new("L",(64*S,64*S))
d=ImageDraw.Draw(im)
def poly(p): d.polygon([(round(x*S),round(y*S)) for x,y in p],fill=255)
import math
xs=list(range(3,62))
poly([(x,7+0.010*(x-32)**2) for x in xs]+[(x,10+0.010*(x-32)**2) for x in reversed(xs)])
poly([(6,16),(15,12),(25,11),(32,19),(39,11),(49,12),(58,16),(53,21),(46,24),(45,20),(39,19),(32,59),(25,19),(19,20),(18,24),(11,21)])
im=im.resize((64,64),Image.Resampling.LANCZOS)
with out.open("a") as f:
    f.write("alignas(4) static const uint8_t teslaLogo[] = {"+",".join(map(str,im.tobytes()))+"};\n")

# Original dashboard car, composited on black at native display resolution.
car=Image.open(BytesIO(base64.b64decode((root/"assets/tesla-retro-dashboard.webp.b64").read_text()))).convert("RGBA")
car=car.crop(car.getbbox())
car.thumbnail((270,126),Image.Resampling.LANCZOS)
bg=Image.new("RGBA",(270,126),(0,0,0,255))
bg.alpha_composite(car,((270-car.width)//2,(126-car.height)//2))
raw=bytearray()
for r,g,b in bg.convert("RGB").getdata():
    v=((r>>3)<<11)|((g>>2)<<5)|(b>>3)
    raw.extend((v&255,v>>8))
with out.open("a") as f:
    f.write("alignas(4) static const uint8_t retroCar[] = {"+",".join(map(str,raw))+"};\n")
