from PIL import Image
import sys

def read():
    buf=sys.stdin.buffer.read(1024)
    assert len(buf)==1024
    tile=Image.new('RGB',(128,64),'#020611')
    for y in range(64):
        for x in range(128):
            if buf[x+128*(y//8)] & (1<<(y%8)):
                tile.putpixel((x,y),(255,209,65) if y<16 else (101,216,255))
    return tile

def sheet(frames,n,path,scale):
    w,h=frames[0].size
    out=Image.new('RGB',((w+5)*n+5,(h+5)*(len(frames)//n)+5),'#151624')
    for i,tile in enumerate(frames):
        out.paste(tile,(5+(w+5)*(i%n),5+(h+5)*(i//n)))
    out.resize((out.width*scale,out.height*scale),Image.Resampling.NEAREST).save(path)

sheet([read() for _ in range(18)],3,'docs/telas.png',3)
deck=[read().crop((6,18,40,62)) for _ in range(78)]
assert len(set(tile.tobytes() for tile in deck))==78
sheet(deck,13,'docs/cartas.png',2)
frames=[read().resize((512,256),Image.Resampling.NEAREST) for _ in range(130)]
frames[0].save('docs/tarot.gif',save_all=True,append_images=frames[1:],duration=60,loop=0)
room=[read().resize((512,256),Image.Resampling.NEAREST) for _ in range(160)]
room[0].save('docs/casinha.gif',save_all=True,append_images=room[1:],duration=80,loop=0)
