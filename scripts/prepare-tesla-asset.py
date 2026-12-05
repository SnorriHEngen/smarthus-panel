from pathlib import Path
import base64
from io import BytesIO
from PIL import Image, ImageOps

root = Path(__file__).resolve().parents[1]
im = Image.open(BytesIO(base64.b64decode((root / "assets/tesla-car.webp.b64").read_text()))).convert("RGBA")
bbox = im.getchannel("A").getbbox()
if bbox:
    im = im.crop(bbox)
im = ImageOps.contain(im, (424, 174), Image.Resampling.LANCZOS)
bg = Image.new("RGBA", (424, 174), (0, 0, 0, 255))
bg.alpha_composite(im, ((424-im.width)//2, (174-im.height)//2))
data = bytearray()
for r,g,b in bg.convert("RGB").getdata():
    v = ((r>>3)<<11)|((g>>2)<<5)|(b>>3)
    data.extend((v&255,v>>8))
out = root / "src/smarthus/tesla_asset_generated.h"
with out.open("w") as f:
    f.write("#pragma once\n#include <lvgl.h>\n")
    f.write("alignas(4) static const uint8_t teslaPixels[] = {\n")
    for i in range(0,len(data),32):
        f.write(",".join(str(v) for v in data[i:i+32])+",\n")
    f.write("};\n")
