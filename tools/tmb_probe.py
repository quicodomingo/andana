"""Probe the TMB API with the keys in ./secrets (never printed).
Usage, from the repo root:
  python3 tools/tmb_probe.py OUT_DIR                       # metro lines + stations
  python3 tools/tmb_probe.py OUT_DIR 'PATH|NAME|key=value'  # any endpoint, e.g.
  python3 tools/tmb_probe.py /tmp/tmb 'itransit/metro/estacions|parallel|estacions=323'
Responses are saved as OUT_DIR/NAME.json. Station codes: transit/linies/metro/<n>/estacions (CODI_ESTACIO).
"""
import json, sys, urllib.request, urllib.parse, os
env = {}
for line in open('secrets'):
    line = line.strip()
    if '=' in line and not line.startswith('#'):
        k, v = line.split('=', 1); env[k.strip()] = v.strip().strip('"').strip("'")
aid, akey = env.get('TMB_APP_ID', ''), env.get('TMB_APP_KEY', '')
print('app_id present:', bool(aid), '| app_key present:', bool(akey))
out = sys.argv[1]
def get(path, name, **q):
    q.update(app_id=aid, app_key=akey)
    url = 'https://api.tmb.cat/v1/' + path + '?' + urllib.parse.urlencode(q)
    try:
        with urllib.request.urlopen(urllib.request.Request(url, headers={'Accept': 'application/json'}), timeout=20) as r:
            body = r.read(); status = r.status
    except urllib.error.HTTPError as e:
        body = e.read(); status = e.code
    open(os.path.join(out, name + '.json'), 'wb').write(body)
    print(f'{path:45s} -> HTTP {status}, {len(body)} bytes')
if len(sys.argv) == 2:
    get('transit/linies/metro', 'lines')
    get('transit/estacions', 'stations')
if len(sys.argv) > 2:
    for spec in sys.argv[2:]:
        path, name, *qs = spec.split('|')
        get(path, name, **dict(x.split('=', 1) for x in qs))
