"""Adapted from the R44 compressed sprite packer. All blocks are 4096 bytes."""
import struct
CHUNKS=(4096,)
def decompress(src,pos=0):
    n=struct.unpack_from('<I',src,pos)[0]>>8
    assert src[pos]==16 and n in CHUNKS
    pos+=4
    out=bytearray()
    while len(out)<n:
        flags=src[pos]
        pos+=1
        for bit in range(7,-1,-1):
            if flags&(1<<bit):
                code=src[pos]<<8|src[pos+1]
                pos+=2
                distance=(code&4095)+1
                assert distance<=len(out)
                for j in range((code>>12)+3):
                    out.append(out[-distance])
            else:
                out.append(src[pos])
                pos+=1
            if len(out)>=n:break
    assert len(out)==n
    return out
def compress(data):
    """Minimum-byte BIOS LZ77 coding, using all 8 flag states and overlapping copies."""
    data=bytes(data)
    n=len(data)
    assert n in CHUNKS
    dp=[[0]*8 for _ in range(n+1)]
    choice=[[None]*8 for _ in range(n)]
    for p in range(n-1,-1,-1):
        options=[(1,1,0)]
        for length in range(3,min(18,n-p)+1):
            # Last legal start is p - 1. LZ77 permits overlapping copies.
            q=data.rfind(data[p:p+length],max(0,p-4096),p+length-1)
            if q<0:break
            options.append((2,length,p-q))
        for bit in range(8):
            nxt=(bit+1)&7
            best,ln,dist=min((cost+dp[p+length][nxt],length,d) for cost,length,d in options)
            dp[p][bit]=best+(bit==0)
            choice[p][bit]=(ln,dist)
    out=bytearray(struct.pack('<I',n<<8|16))
    p=0
    while p<n:
        flags=len(out)
        out.append(0)
        for bit in range(8):
            ln,dist=choice[p][bit]
            if dist:
                out[flags]|=128>>bit
                out.extend(struct.pack('>H',(ln-3)<<12|(dist-1)))
            else:
                out.append(data[p])
            p+=ln
            if p>=n:break
    assert len(out)==dp[0][0]+4
    out.extend(bytes(-len(out)%4))
    assert decompress(out)==data
    return out
