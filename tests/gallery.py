from PIL import Image
import sys

out = Image.new('RGB',(404,280),'#151624')
for i in range(12):
    buf = sys.stdin.buffer.read(1024)
    tile = Image.new('RGB',(128,64),'#020611')
    for y in range(64):
        for x in range(128):
            if buf[x+128*(y//8)] & (1<<(y%8)):
                tile.putpixel((x,y),(255,209,65) if y<16 else (101,216,255))
    out.paste(tile,(5+133*(i%3),5+69*(i//3)))
out.resize((1212,840),Image.Resampling.NEAREST).save('docs/telas.png')
