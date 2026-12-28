"""var.sh's results, a line each: ms, with 0.167 us for every miss in the code cache, which the emulator's ms leave out"""
import re,sys
for n in sys.argv[2:]:
    try: t=open(f'{sys.argv[1]}/{n}.txt').read()
    except OSError: t=''
    m=re.search(r'-> ([\d.]+) ms',t);k=re.search(r'code misses (\d+)',t);d=re.search(r'page misses: data (\d+) code (\d+)',t)
    if not m: print(n,'NO RESULT',t[-200:]);continue
    g=re.findall(r'(\w+) ([\d.]+) ms \(',t[t.index('groups'):t.index('groups')+700]);c=int(k[1])
    print('%-10s %5.1f ms + %5.1fk code misses = %5.1f | %s | pages %s %s'%(n,float(m[1]),c/1000,float(m[1])+c*.000167,' '.join('%s %s'%x for x in g),*d.groups()))
