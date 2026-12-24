# scratch: turns the SN compiler's .s into what retail's assembler gives with the decompals assembler
import re,struct
def isins(l):
    t=l.split('#')[0].strip()
    return bool(t) and not t.startswith('.') and not t.endswith(':') and not t.startswith('$L')
def fix(t):
    out=[]; reorder=True; prev=last=''
    for l in t.split('\n'):
        l=l.rstrip('\r')
        if last: prev=last
        last=l.strip()
        s=l.split('#')[0].strip()
        if re.match(r'\.set\s+noreorder',s): reorder=False
        if re.match(r'\.set\s+reorder',s): reorder=True
        if reorder and prev.startswith('#.set\tnovolatile') and re.match(r'(jal|jalr|j|b\w*)\s',s) and not s.startswith('break'):
            out+=['\t.set\tnoreorder',l,'\tnop','\t.set\treorder']; continue
        m=re.match(r'move\s+(\S+),\s*(\S+)$',s)
        if m: out.append('\tdaddu\t%s,%s,$0'%m.groups()); continue
        if re.match(r'break\s+\d+$',s): out.append('\tbreak\t0,'+s.split()[1]); continue
        m=re.match(r'cvt\.w\.s\s+\$f(\d+),\s*\$f(\d+)$',s)
        if m: out.append('\t.word 0x%08X # cvt.w.s $f%s,$f%s'%(0x46000024|int(m[2])<<11|int(m[1])<<6,m[1],m[2])); continue
        m=re.match(r'li\.s\s+\$f(\d+),\s*(\S+)$',s)
        if m:
            b=struct.unpack('<I',struct.pack('<f',float(m[2])))[0]
            if b==0: out.append('\tmtc1\t$0,$f%s'%m[1]); continue
            out.append('\t.set\tnoat'); 
            if b>>16: out.append('\tlui\t$1,0x%X'%(b>>16))
            if b&0xffff: out.append('\tori\t$1,$%d,0x%X'%(1 if b>>16 else 0,b&0xffff))
            out.append('\tmtc1\t$1,$f%s'%m[1]); out.append('\t.set\tat'); continue
        l=re.sub(r'(vadda\w*\.xyzw\s+)ACC,',r'\1$ACC,',l)
        m=re.match(r'li\.d\s+\$(\d+),\s*(\S+)$',s)
        if m:
            b=struct.unpack('<Q',struct.pack('<d',float(m[2])))[0]
            if b&0xffffffffffff==0: out+=['\tori\t$%s,$0,0x%X'%(m[1],b>>48),'\tdsll32\t$%s,$%s,16'%(m[1],m[1])]; continue
        out.append(l)
    # hazard nops
    res=[]
    for i,l in enumerate(out):
        res.append(l)
        s=l.split('#')[0].strip()
        m=re.match(r'(mtc1|mfc1)\s+(\S+),\s*(\S+)$',s)
        if m:
            reg=m[3] if m[1]=='mtc1' else m[2]
            j=i+1
            while j<len(out):
                n=out[j].strip()
                if not n or n.startswith('#') or (n.startswith('.') and not n.startswith('.word')): j+=1; continue
                if n.endswith(':') or n.startswith('$L'): j+=1; continue
                break
            if j<len(out):
                n=out[j].strip().replace('# cvt','cvt')
                op=re.sub(r'^\S+\s+','',n.split(' cvt.w.s ')[-1] if '.word' in n else n)
                args=re.split(r'[,()\s]+',op) 
                mn='cvt.w.s' if '.word' in n else n.split()[0]
                stores=mn in('sw','sb','sh','sd','swc1','s.s','beq','bne','bnel','beql','bgez','bltz','blez','bgtz','c.lt.s','c.le.s','c.eq.s','mtc1','sq','bltzl','bgezl','mult','multu','div','divu')
                if '.word' in n: args=re.findall(r'\$f\d+',n)
                reads=args if stores else args[1:]
                if len(args)==2 and mn in('addu','subu','addiu','sll','and','or'): reads=args
                if reg in reads: res.append('\tnop')
    res=rawmtc1(nopjump(res))
    import os
    return '\n'.join(shortloops(res) if os.environ.get('SL') else res)

# R5900 short loops: retail pads a loop so that at least 5 instructions come before its backward branch
def shortloops(L):
    lab={}; pos=[]; n=0; ins=[]
    for i,l in enumerate(L):
        t=l.split('#')[0].strip()
        m=re.match(r'(\$?\w+):',t)
        if m: lab[m[1]]=len(ins); continue
        if l.strip().startswith('.word'): ins.append(i); continue
        if isins(l): ins.append(i)
    add={}
    for k,i in enumerate(ins):
        t=L[i].split('#')[0].strip()
        m=re.match(r'(b\w*|j)\s+(?:.*,)?\s*(\$L\w+)$',t)
        if not m or m[2] not in lab or lab[m[2]]>k: continue
        body=ins[lab[m[2]]:k]
        if len(body)>=5 or any(re.match(r'\s*(b(?!reak)|j)',L[x]) for x in body): continue
        j=i
        while j>0 and re.match(r'\s*\.set\s+no(reorder|macro)',L[j-1]): j-=1
        add[j]=5-len(body)
    out=[]
    for i,l in enumerate(L):
        out+=['\tnop']*add.get(i,0); out.append(l)
    return out

# gas doesn't fill a delay slot from the instruction that follows a hazard nop it put in itself
# decompals as ends a frag after mtc1 with a nop of its own; retail doesn't
def rawmtc1(L):
    out=[]; hold=False
    for i,l in enumerate(L):
        if re.match(r'\s*mtc1\s+\$1,',l) and any(x.strip().startswith('.p2align') for x in L[i+1:i+3]):
            out+=['\t.set\tnoreorder',l]; hold=True; continue
        if hold and isins(l): out.append('\t.set\treorder'); hold=False
        out.append(l)
    return out
def nopjump(L):
    out=[]; reorder=True; hist=[]
    for l in L:
        s=l.split('#')[0].strip()
        if re.match(r'\.set\s+noreorder',s): reorder=False
        if re.match(r'\.set\s+reorder',s): reorder=True
        if reorder and re.match(r'(jal|jalr|j|b(?!reak)\w*)\s',s) and len(hist)>1 and hist[-2]=='nop':
            out+=['\t.set\tnoreorder',l,'\tnop','\t.set\treorder']; hist=[]; continue
        if s.endswith(':') or s.startswith('.p2align'): hist=[]
        elif isins(l) or l.strip().startswith('.word'): hist.append(s)
        out.append(l)
    return out
