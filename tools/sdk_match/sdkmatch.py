"""
Byte-for-byte identification of firmware functions against the prebuilt NitroSDK libraries.
For every .a / crt0.o under the SDK directory, every ELF function is extracted, the bytes covered by a
relocation are masked, and the pattern is searched in the four firmware parts (Ghidra bases).
Outputs sdkmatch_details.json (all hits) and prints a per-library score. See copy_sources.py.
"""
import struct,re,glob,os,sys,collections
SDK=os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))
FW=os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped'))
parts={'arm9boot':(0x02320000,'arm9boot.bin'),'arm7boot':(0x037FA800,'arm7boot_rebased.bin'),'arm9gui':(0x02358B20,'arm9gui.bin'),'arm7gui':(0x02300200,'arm7gui.bin')}
fwdata={k:open(os.path.join(FW,v[1]),'rb').read() for k,v in parts.items()}

def ar_members(data):
    off=8
    while off+60<=len(data):
        hdr=data[off:off+60]; name=hdr[:16].decode('latin1').strip().rstrip('/'); size=int(hdr[48:58])
        body=data[off+60:off+60+size]; off+=60+size+(size&1)
        if name.startswith('/') or name=='': continue
        yield name,body

def elf_funcs(obj):
    if obj[:4]!=b'\x7fELF': return []
    e_shoff,=struct.unpack_from('<I',obj,0x20); e_shentsize,e_shnum,e_shstrndx=struct.unpack_from('<HHH',obj,0x2e)
    sh=[struct.unpack_from('<IIIIIIIIII',obj,e_shoff+i*e_shentsize) for i in range(e_shnum)]
    shstr=sh[e_shstrndx]; 
    def nm(o,base): e=obj.index(b'\0',base+o); return obj[base+o:e].decode('latin1')
    names=[nm(s[0],shstr[4]) for s in sh]
    syms=[];strtab=None
    for i,s in enumerate(sh):
        if s[1]==2: symtab=s; strtab=sh[s[6]]
    if strtab is None: return []
    for j in range(symtab[5]//16):
        st_name,st_value,st_size,st_info,st_other,st_shndx=struct.unpack_from('<IIIBBH',obj,symtab[4]+j*16)
        syms.append((st_shndx,st_value,st_size,st_info&0xf,(st_info>>4),nm(st_name,strtab[4])))
    # relocs per section
    relocs=collections.defaultdict(list)
    for i,s in enumerate(sh):
        if s[1]==9: # REL
            for k in range(s[5]//8):
                r_off,r_info=struct.unpack_from('<II',obj,s[4]+k*8); relocs[s[7]].append((r_off,r_info&0xff))
        elif s[1]==4:
            for k in range(s[5]//12):
                r_off,r_info,_=struct.unpack_from('<III',obj,s[4]+k*12); relocs[s[7]].append((r_off,r_info&0xff))
    out=[]
    for shndx in set(x[0] for x in syms if 0<x[0]<e_shnum):
        s=sh[shndx]
        if not (s[2]&4) : continue # SHF_EXECINSTR
        sec=obj[s[4]:s[4]+s[5]] if s[1]!=8 else b''
        mask=bytearray(b'\xff'*len(sec))
        for r_off,rt in relocs[shndx]:
            if r_off+4>len(sec): continue
            if rt in (1,28,29,27,10,7): # PC24/CALL/JUMP24/THM_CALL: mask low 3 bytes (bl imm) ; thumb: 4
                n=3 if rt in (1,28,29,27) else 4
                for b in range(n): mask[r_off+b]=0
                if rt in (1,28,29,27): mask[r_off+3]&=0x0f  # keep cond/opcode? no: opcode byte 0xEB => keep high nibble
            else:
                for b in range(4): mask[r_off+b]=0
        fsyms=sorted([x for x in syms if x[0]==shndx and x[3] in (2,0) and x[5] and not x[5].startswith('$') and not x[5].startswith('.')],key=lambda x:x[1])
        for idx,(_,val,size,typ,bind,name) in enumerate(fsyms):
            val&=~1
            if size==0:
                nxt=[y[1]&~1 for y in fsyms[idx+1:] if (y[1]&~1)>val]; end=nxt[0] if nxt else len(sec)
            else: end=val+size
            if end-val<12 or end>len(sec): continue
            out.append((name,sec[val:end],bytes(mask[val:end])))
    return out

def to_regex(b,m):
    r=[];i=0
    while i<len(b):
        if m[i]==0xff: r.append(re.escape(b[i:i+1]))
        elif m[i]==0: r.append(b'.')
        else: r.append(b'.')  # partial-mask byte: treat as wildcard
        i+=1
    return re.compile(b''.join(r),re.DOTALL)

libs=sorted(glob.glob(SDK+'/**/*.a',recursive=True))+sorted(glob.glob(SDK+'/**/crt0.o',recursive=True))
libs=[l for l in libs if '__MACOSX' not in l and 'IrisSDK' not in l and 'TwlSDK' not in l]
summary=collections.defaultdict(lambda: collections.Counter())
details=collections.defaultdict(list)
seen=set()
for lib in libs:
    rel=os.path.relpath(lib,SDK).replace(chr(92),'/')
    data=open(lib,'rb').read()
    members=list(ar_members(data)) if data[:8]==b'!<arch>\n' else [(os.path.basename(lib),data)]
    tot=0
    for mname,obj in members:
        try: fl=elf_funcs(obj)
        except Exception as ex: print('ERR',rel,mname,ex); fl=[]
        for name,b,m in fl:
            unm=sum(1 for x in m if x==0xff)
            if unm<12: continue
            tot+=1
            rx=to_regex(b,m)
            for pk,d in fwdata.items():
                mm=rx.search(d)
                if mm:
                    summary[rel][pk]+=1
                    details[rel].append((pk,parts[pk][0]+mm.start(),name,len(b)))
    summary[rel]['total']=tot
out=[]
for rel,c in sorted(summary.items(), key=lambda kv:-sum(v for k,v in kv[1].items() if k!='total')):
    hits=sum(v for k,v in c.items() if k!='total')
    if hits: out.append(f"{hits:4d}/{c['total']:<4d} {rel}  {dict((k,v) for k,v in c.items() if k!='total')}")
print("\n".join(out))
import json
json.dump({k:v for k,v in details.items()},open(os.path.dirname(os.path.abspath(sys.argv[0]))+'/sdkmatch_details.json','w'),indent=0)
