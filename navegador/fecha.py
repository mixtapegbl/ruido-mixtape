# Junta os dois programas, o cartao, as musicas, as letras e a pagina em um arquivo so: ../ruido.html
import base64, gzip, json, hashlib, struct, wave, io, os
R='../../cartao_sd'; b64=lambda b: base64.b64encode(b).decode(); le=lambda p: open(p,'rb').read(); gz=lambda b: gzip.compress(b,9,mtime=0)
arq=[]
for d in ('mapas','sprites'):
    for f in sorted(os.listdir(f'{R}/{d}')):
        if not f.endswith('.md'): arq.append((f'/{d}/{f}', le(f'{R}/{d}/{f}')))
m=io.BytesIO(); w=wave.open(m,'wb'); w.setnchannels(1); w.setsampwidth(2); w.setframerate(22050); w.writeframes(bytes(22050*2)); w.close()   # o AMP so precisa achar o arquivo: quem toca e a pagina
arq+=[('/som/fabrica.wav',m.getvalue()),('/som/chefe.wav',m.getvalue())]
ind=json.dumps([[n,len(b)] for n,b in arq]).encode(); pac=struct.pack('<I',len(ind))+ind+b''.join(b for _,b in arq)
F='../letras/'
s=open('../pagina.html',encoding='utf8').read()
amp,ped=le('amp.wasm'),le('pedal.wasm')
app=open('../app.js',encoding='utf8').read().replace('%%VERSAO%%',hashlib.md5(amp+ped+ind).hexdigest()[:10])
for k,v in {'MARCADOR':b64(le(F+'permanent-marker-latin-400-normal.woff2')),'TEXTO5':b64(le(F+'barlow-condensed-latin-500-normal.woff2')),'TEXTO6':b64(le(F+'barlow-condensed-latin-600-normal.woff2')),
  'AMP':b64(gz(amp)),'PEDAL':b64(gz(ped)),'CARTAO':b64(gz(pac)),'FABRICA':b64(le('../som/fabrica.mp3')),'CHEFE':b64(le('../som/chefe.mp3')),'MUNDO':open('../mundo.js',encoding='utf8').read(),'APP':app}.items():
    assert f'%%{k}%%' in s,k; s=s.replace(f'%%{k}%%',v)
open('../ruido.html','w',encoding='utf8').write(s); print('ruido.html:',round(len(s)/1e6,1),'MB')
