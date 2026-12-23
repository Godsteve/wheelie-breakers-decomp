"""What is known about the functions of a range: name, how sure it is, on which screens it ran, how often, from where, with which arguments.
usage: python tools/wb/dolphin/seen.py LIVEDIR START END [all|open|unrun]     open = not 'proven' (default), unrun = never seen running"""
import sys,csv,json,glob,os,collections
root,s,e=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16);w=(sys.argv[4:] or ['open'])[0];H=collections.defaultdict(list)
for f in sorted(glob.glob(root+'/*/marks/*.json')):
    for a,x in json.load(open(f)).items(): H[a].append((os.path.basename(os.path.dirname(os.path.dirname(f)))+'/'+os.path.basename(f)[:-5],x))
R=[r for r in csv.DictReader(open('docs/functions.csv',encoding='utf8')) if s<=int(r['address'],16)<e];n=0
for r in R:
    h=H.get(r['address'])
    if w=='open' and r['confidence']=='proven' or w=='unrun' and h: continue
    n+=1;t=''
    if h: x=h[0][1];t=f" RAN {sum(y['calls'] for _,y in h)}x in {', '.join(k for k,_ in h[:4])}{' +%d'%(len(h)-4) if len(h)>4 else ''}; from {x['from']} ({' '.join(x['args'][:4])})"
    print(r['address'],r['name'],f"[{r['confidence']}] {r['evidence'][:150]}{t}")
print(n,'listed of',len(R),'| seen running',sum(r['address'] in H for r in R))
