"""Run actual USB wait and audio start/stop code against mocked registers.
The unrelated Keil-only DMA descriptor builder is excluded from the GCC copy.
No hardware, enumeration, DMA transfers, or audio output are emulated.
"""
from pathlib import Path
import shutil,subprocess,tempfile
root=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory(prefix='coe718-usb-test-') as td:
 p=Path(td);shutil.copytree(root/'audio',p/'audio');shutil.copytree(root/'tests/hardware',p/'tests/hardware')
 file=p/'audio/usbhw.c';s=file.read_text();start=s.index('uint32_t USB_DMA_Setup(');brace=s.index('{',start);level=1;end=brace+1
 while level:
  if s[end]=='{':level+=1
  elif s[end]=='}':level-=1
  end+=1
 s=s[:start]+'#if 0 /* Unrelated Keil-only cast-lvalue syntax, not tested. */\n'+s[start:end]+'\n#endif\n'+s[end:];file.write_text(s)
 exe=p/'test.exe'
 subprocess.run(['gcc','-std=c99','-O1','-I'+str(p/'tests/hardware'),'-I'+str(p/'audio'),'-ffunction-sections','-fdata-sections','-Wno-int-to-pointer-cast','-Wno-pointer-to-int-cast',str(p/'tests/hardware/usb_timeout_test.c'),'-Wl,--gc-sections','-o',str(exe)],check=True,timeout=45)
 subprocess.run([str(exe)],check=True,timeout=5)
