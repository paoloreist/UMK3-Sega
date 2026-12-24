"""Follow up to four authenticated protocol redirects; no existing user credentials."""
from pathlib import Path
import argparse,json,secrets,subprocess,sys,time
HERE=Path(__file__).resolve().parent
def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--host',required=True);ap.add_argument('--port',type=int,required=True)
    ap.add_argument('--identity',type=Path)
    ap.add_argument('--create-test-network',action='store_true')
    ap.add_argument('--join-test-network',type=Path)
    a=ap.parse_args();host,port=a.host,a.port
    bootstrap=secrets.randbelow(1000)+1
    run=HERE/('bootstrap_'+str(time.time_ns()));run.mkdir()
    hops=[];seen=set()
    for index in range(4):
        if (host,port) in seen:raise RuntimeError('Redirect loop')
        seen.add((host,port));out=run/f'hop_{index}.json'
        command=[sys.executable,'-B',str(HERE/'portable_session.py'),'--host',host,'--port',str(port),'--login','--output',str(out)]
        command+=['--identity',str(a.identity)] if a.identity else ['--bootstrap-id',str(bootstrap)]
        if a.create_test_network:command+=['--create-test-network']
        if a.join_test_network:command+=['--join-test-network',str(a.join_test_network)]
        proc=subprocess.run(command,stdin=subprocess.DEVNULL,capture_output=True,text=True,timeout=40,creationflags=subprocess.CREATE_NO_WINDOW)
        if proc.returncode or not out.is_file():raise RuntimeError('Child failed: '+proc.stderr)
        result=json.loads(out.read_text());hops.append(result)
        target=result.get('redirect')
        if not target:break
        host=target['host']
        time.sleep(target['delay_ms']/1000)
    summary={'hops':hops,'run':str(run),'last_opcode':hops[-1].get('login_reply_opcode'),
             'registered':hops[-1].get('registered',False),'joined_network':hops[-1].get('joined_network',False),'vendor_crypto_required':True}
    (run/'SUMMARY.json').write_text(json.dumps(summary,indent=2),encoding='utf-8')
    print(json.dumps(summary),flush=True)
if __name__=='__main__':main()
