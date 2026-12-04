import sys,struct
def dec(src, pos=0, outlen=None):
    out=bytearray(); n=len(src); ip=pos
    def lit(k):
        nonlocal ip
        out.extend(src[ip:ip+k]); ip+=k
    t=src[ip]; ip+=1
    state=0
    if t>17:
        t-=17; lit(t); state=min(t,4)
        t=src[ip]; ip+=1
        first=True
        if state<4: pass
    else:
        ip-=1; t=None
    first_lit = t is not None and state>0
    while True:
        if t is None:
            t=src[ip]; ip+=1
        if t>=64:
            m_pos=len(out)-1-((t>>2)&7)-(src[ip]<<3); ip+=1
            ln=(t>>5)-1+2; s=t&3
            ln=(t>>5)+1
            for i in range(ln): out.append(out[m_pos+i])
            lit(s); t=None; state=s; continue
        elif t>=32:
            l=t&31
            if l==0:
                while src[ip]==0: l+=255; ip+=1
                l+=31+src[ip]; ip+=1
            ln=l+2
            d=src[ip]|(src[ip+1]<<8); ip+=2
            m_pos=len(out)-1-(d>>2); s=d&3
            for i in range(ln): out.append(out[m_pos+i])
            lit(s); t=None; state=s; continue
        elif t>=16:
            l=t&7
            if l==0:
                while src[ip]==0: l+=255; ip+=1
                l+=7+src[ip]; ip+=1
            ln=l+2
            d=src[ip]|(src[ip+1]<<8); ip+=2
            m_pos=len(out)-((t&8)<<11)-(d>>2)
            s=d&3
            if m_pos==len(out): return bytes(out), ip
            m_pos-=0x4000-0x4000
            m_pos=len(out)-(((t&8)<<11)+(d>>2)+0x4000)
            for i in range(ln): out.append(out[m_pos+i])
            lit(s); t=None; state=s; continue
        else:
            if state==0:
                l=t
                if l==0:
                    while src[ip]==0: l+=255; ip+=1
                    l+=15+src[ip]; ip+=1
                lit(l+3); state=4; t=None
                # after long literal run, next must be match with state 4
                t=src[ip]; ip+=1
                if t<16:
                    d=src[ip]|0; ip+=1
                    m_pos=len(out)-(1+0x800)-(t>>2)-(d<<2)
                    for i in range(3): out.append(out[m_pos+i])
                    s=t&3; lit(s); t=None; state=s; continue
                continue
            elif state<4:
                d=src[ip]; ip+=1
                m_pos=len(out)-1-(t>>2)-(d<<2)
                for i in range(2): out.append(out[m_pos+i])
                s=t&3; lit(s); t=None; state=s; continue
            else:
                d=src[ip]; ip+=1
                m_pos=len(out)-(1+0x800)-(t>>2)-(d<<2)
                for i in range(3): out.append(out[m_pos+i])
                s=t&3; lit(s); t=None; state=s; continue
if __name__=="__main__":
    d=open(sys.argv[1],'rb').read()
    out,ip=dec(d,0x8c)
    print(len(out),hex(ip),len(d))
    open(sys.argv[2],'wb').write(out)
