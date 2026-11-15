"""Shared repetition count, alternating order, medians and IQR from real runs."""
from pathlib import Path
import argparse,subprocess,csv,io,json,platform,statistics,time
p=argparse.ArgumentParser();p.add_argument('--batches',type=int,default=20);p.add_argument('--target-ms',type=int,default=5);args=p.parse_args();root=Path(__file__).resolve().parent
rows=[];setup=[]
for size in [1024,8192,65536,262144,1048576]:
 for layout in ['ordered','shuffled']:
  print('Running',size,layout,flush=True)
  r=subprocess.run([str(root/'benchmark'),str(size),layout,str(args.batches),str(args.target_ms)],text=True,capture_output=True,check=True)
  batch=list(csv.DictReader(io.StringIO(r.stdout)));rows.extend(batch);setup.append(r.stderr.strip())
  with (root/'results/raw_batches.csv').open('w') as f:
   w=csv.DictWriter(f,fieldnames=rows[0]);w.writeheader();w.writerows(rows)
(root/'results/setup_cleanup.csv').write_text('kind,n,layout,baseline_build_s,optimized_build_s,baseline_free_s,optimized_free_s,node_bytes,hot_bytes\n'+'\n'.join(setup)+'\n')
summary=[]
for size in [1024,8192,65536,262144,1048576]:
 for layout in ['ordered','shuffled']:
  g=[r for r in rows if int(r['n'])==size and r['layout']==layout];b=[float(r['baseline_s'])/int(r['k'])/size*1e9 for r in g];o=[float(r['optimized_s'])/int(r['k'])/size*1e9 for r in g]
  qb=statistics.quantiles(b,n=4,method='inclusive');qo=statistics.quantiles(o,n=4,method='inclusive')
  summary.append({'n':size,'layout':layout,'repetitions':int(g[0]['k']),'batches':len(g),'baseline_ns_per_record':statistics.median(b),'optimized_ns_per_record':statistics.median(o),'baseline_iqr_ns':qb[2]-qb[0],'optimized_iqr_ns':qo[2]-qo[0],'speedup':statistics.median(b)/statistics.median(o),'baseline_scan_ms':statistics.median(b)*size/1e6,'optimized_scan_ms':statistics.median(o)*size/1e6})
with (root/'results/summary.csv').open('w') as f:
 w=csv.DictWriter(f,fieldnames=summary[0]);w.writeheader();w.writerows(summary)
metadata={'architecture':platform.machine(),'platform':platform.platform(),'compiler':subprocess.check_output(['gcc','--version'],text=True).splitlines()[0],'flags':'-std=c11 -Wall -Wextra -Wpedantic -Werror -O2 -fno-lto','warmups':3,'batches':args.batches,'minimum_faster_batch_ms':args.target_ms,'order':'alternate baseline-first and optimized-first','setup_timing':'single build/free samples, separate from repeated scan medians','cache_sizes':'not exposed by host; no cache-boundary or hardware miss-counter claim','environment':'shared Linux container; no fixed CPU affinity or controlled power/frequency; not the proposed Mac benchmark'}
(root/'results/environment.json').write_text(json.dumps(metadata,indent=2));print('Completed',len(rows),'batches',flush=True)
