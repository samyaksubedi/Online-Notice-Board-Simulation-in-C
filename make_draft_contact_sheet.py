from PIL import Image, ImageDraw
from pathlib import Path
files=sorted(Path('draft_render').glob('page-*.png'))
thumbs=[]
for f in files:
    im=Image.open(f).convert('RGB'); im.thumbnail((210,300)); thumbs.append((f.name,im.copy()))
sheet=Image.new('RGB',(900,((len(thumbs)+3)//4)*340),'white'); d=ImageDraw.Draw(sheet)
for i,(name,im) in enumerate(thumbs):
    x=(i%4)*225+7; y=(i//4)*340+20
    sheet.paste(im,(x,y)); d.text((x,y-16),name,fill='black')
sheet.save('draft_render/contact_sheet.png')
