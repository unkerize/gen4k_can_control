import re,zlib,sys
d=open(sys.argv[1],'rb').read()
pages=[]
BS=chr(92)
pat=re.compile(rb'\(((?:[^()' + BS.encode()*2 + rb']|' + BS.encode()*2 + rb'.)*)\)|(-?[0-9]+[.]?[0-9]*)')
for m in re.finditer(rb'stream\r?\n(.*?)endstream',d,re.S):
    try: s=zlib.decompress(m.group(1))
    except Exception: continue
    if b'TJ' not in s: continue
    out=[]
    for tj in re.finditer(rb'\[(.*?)\]\s*TJ|(T[*]|TD|Td|Tm)',s,re.S):
        if tj.group(2): out.append('\n'); continue
        o=''
        for p,k in pat.findall(tj.group(1)):
            if p: o+=p.decode('latin1')
            elif k and float(k)<-200: o+=' '
        out.append(o)
    pages.append(''.join(out))
open(sys.argv[2],'w',encoding='utf8').write('\n=====\n'.join(pages))
