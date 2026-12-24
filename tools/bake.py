"""Paint the static pictures: sky x3, room plate x2, desk x2. Usage: python3 bake.py"""
import asyncio,io,os
from PIL import Image
from playwright.async_api import async_playwright
here=os.path.dirname(os.path.abspath(__file__)); out=os.path.join(here,'..','art'); os.makedirs(out,exist_ok=True)
V={'land':(2600,1400,1.1),'port':(1200,2060,1.3)}
async def main():
    async with async_playwright() as p:
        b=await p.chromium.launch(executable_path=os.environ.get('CHROME','/usr/bin/google-chrome'),args=['--no-sandbox','--allow-file-access-from-files'])
        async def snap(url,w,h,name,q,alpha):
            pg=await b.new_page(viewport={'width':int(w),'height':int(h)}); pg.on('pageerror',lambda e:print('ERR',e))
            await pg.goto('file://'+here+'/'+url); await pg.wait_for_timeout(400)
            im=Image.open(io.BytesIO(await pg.screenshot(omit_background=alpha,timeout=180000)))
            im=im if alpha else im.convert('RGB'); im.save(os.path.join(out,name),quality=q,method=6); print(name,im.size,os.path.getsize(os.path.join(out,name))//1024,'KB'); await pg.close()
        for t in ('day','golden','night'): await snap('sky.html?t='+t,1100,900,f'sky-{t}.webp',84,False)
        for k,(w,h,z) in V.items():
            await snap(f'plate.html?l={k}&z={z}',w*z,h*z,f'room-{k}.webp',82,True)
            await snap(f'plate.html?l={k}&z={z}&w=desk',w*z,h*z,f'desk-{k}.webp',84,True)
        await b.close()
asyncio.run(main())
