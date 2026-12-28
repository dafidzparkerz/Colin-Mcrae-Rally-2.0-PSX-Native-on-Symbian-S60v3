"""vartop.py FILE [N]: the functions of one result of var.sh, with their misses in the code cache counted in"""
import re,sys
r=[]
for l in open(sys.argv[1]):
    m=re.match(r'\s+([\d.]+) ms\s+(\d+) ins\s+(\d+) miss\s+(\d+) code\s+(\d+) wr\s+(\S+)',l)
    if m: r.append((float(m[1])+int(m[4])*.000167,m[6],int(m[2])//1000,int(m[3]),int(m[4])))
r.sort(reverse=True);n=int(sys.argv[2]) if len(sys.argv)>2 else 60
for i in range(0,n,3): print('   '.join('%-14s %.2f (%dk %dd %dc)'%x[1:2]+() if 0 else '%-14s %.2f %4dk %4dd %4dc'%(x[1],x[0],x[2],x[3],x[4]) for x in r[i:i+3]))
print('listed',round(sum(x[0] for x in r),1))
