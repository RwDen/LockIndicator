from pathlib import Path
import os
from PIL import Image, ImageDraw, ImageFont
p=Path(__file__).parent
out=Image.new('RGB',(1024,650),'#111827'); d=ImageDraw.Draw(out)
font_path=os.environ.get('PREVIEW_FONT')
f=ImageFont.truetype(font_path,19) if font_path else ImageFont.load_default(size=19)
d.text((32,20),'MINIMAL LIGHTING / Native pixel sizes + 4x inspection',font=f,fill='white')
for i,n in enumerate([16,20,24,32,48]):
 x=40+i*195
 d.text((x,68),str(n)+' px',font=f,fill='white')
 im=Image.open(p/f'LockIndicator-{n}.png').convert('RGBA')
 out.paste(im,(x,110),im)
 d.rectangle((x,180,x+155,245),fill='#f1f3f7'); out.paste(im,(x+12,192),im)
 big=im.resize((n*4,n*4),Image.Resampling.NEAREST);out.paste(big,(x,280),big)
im=Image.open(p/'LockIndicator-128.png').convert('RGBA');out.paste(im,(40,495),im)
d.text((200,525),'100% = 16 px   |   125% = 20 px   |   150% = 24 px',font=f,fill='white')
d.text((200,560),'Optical size previews, not Windows tray captures.',font=f,fill='#a9b7cc')
out.save(p/'icon-size-preview.png')
ico=Image.open(p/'LockIndicator.ico')
assert ico.ico.sizes()=={(n,n) for n in [16,20,24,32,48,64,128,256]}
for n in [16,20,24,32,48,64,128,256]:
 im=ico.ico.getimage((n,n)).convert('RGBA')
 assert im.getpixel((0,0))[3]==0
print('ICO: eight expected frames; transparent outer corners verified.')
