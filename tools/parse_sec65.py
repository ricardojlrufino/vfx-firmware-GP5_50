import struct,sys
d=open('sec_65.bin','rb').read()
def isparam(o):
    if d[o:o+2]!=b'\xff\xff': return False
    try: f=struct.unpack_from('<4f',d,o+4)
    except: return False
    return all(abs(x)<1e7 and x==x for x in f) and f[1]>=f[0] and d[o+23] in range(0,0x40) 
o=0x10200-0x100
out=[]
end=0x10000+0x3df4+0x100
pos=0x101f0
# scan: params then strings
effects=[]
while pos<0x2c000:
    # find next param block start
    while pos<0x2c000 and not isparam(pos): pos+=1
    if pos>=0x2c000: break
    ps=[]
    start=pos
    while isparam(pos):
        ps.append(pos); pos+=24
    # strings
    strs=[];p=pos
    while True:
        e=d.find(b'\0',p)
        t=d[p:e]
        if e==p or not t or not all(32<=c<127 for c in t): break
        strs.append(t.decode()); p=e+1
    effects.append((start,ps,strs,pos,p))
    pos=max(pos,p)
print(len(effects))
bad=0
for s,ps,st,a,b in effects[:60]:
    n=len(ps)
    flag='' if len(st)==n+2 else ('  <-- strings=%d'%len(st))
    if flag: bad+=1
    print(hex(s),n,st[:3],'...' if len(st)>3 else '',flag)
print('mismatch',bad,'of',len(effects))
print('---- gaps')
for i in range(min(14,len(effects)-1)):
    s,ps,st,a,b=effects[i]; ns=effects[i+1][0]
    print(st[0] if st else '?', 'n=%d'%len(ps), 'gap', d[b:ns].hex(' '), '| lastparams', [d[p+20:p+24].hex() for p in ps])
