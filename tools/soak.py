"""soak.py SEED END [race]: a script of random keys, as a person who tries everything (from the language menu on). race: the menus of e.txt, then driving with changes of view, pauses and crashes"""
import sys,random
s,end=int(sys.argv[1]),int(sys.argv[2]); r=random.Random(s); t=400; o=['%d START 6'%t]; t=520
if len(sys.argv)>3:
    o=[l.strip() for l in open('games/rally/test/e.txt') if 'shots' not in l and 'end' not in l and int(l.split()[0])<3300]; t=3400
    while t<end:
        n=r.randrange(20,110); k=r.random(); o.append('%d X%s %d'%(t,r.choice(['','','','+LEFT','+RIGHT']),n))
        if k<.1: o.append('%d SQR 40'%(t+n+2)); t+=44
        elif k<.16: o.append('%d %s 5'%(t+n+2,r.choice(['TRI','L1','R1','L2','R2','CIR','SELECT']))); t+=8
        elif k<.18: o.append('%d START 5'%(t+n+2)); o.append('%d START 5'%(t+n+60)); t+=70
        t+=n+3
else:
    while t<end:
        k=r.choices(['X','DOWN','UP','LEFT','RIGHT','TRI','START','SQR','CIR'],[34,14,10,12,18,3,4,2,1])[0]; o.append('%d %s 5'%(t,k)); t+=r.choice([25,35,50,80])
o+=['600 shots %d %d'%((end-620)//39,39),'%d end'%end]; print('\n'.join(sorted(o,key=lambda l:int(l.split()[0]))))
