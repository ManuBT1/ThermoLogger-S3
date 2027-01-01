"""Source integration and privacy guard (not an ESP32 hardware/network test)."""
from pathlib import Path
src = Path('include/diag184.h').read_text()
feeds = Path('include/feed_runtime.h').read_text()
main = Path('src/main.cpp').read_text()
assert 'if(!auth())return;' in src[src.index('static void serve(bool report)'):]
assert 'const bool extended=report?web.arg("extended")=="1":true;' in src
assert 'wifiTrial::append(j,extended)' in src and 'network184::append(j,extended)' in src
assert 'Summary s=summarize(e.msg)' in src and 'row["message"]=s.text' in src
assert 'row["message"]=e.msg' not in src
assert 'CONTENT_LENGTH_UNKNOWN' in src and 'Content-Disposition' in src and 'web.sendContent("");' in src
assert 'static HeapSample heapHistory[HEAP_HISTORY]' in src
assert 'esp_timer_get_time()' in src
for sensitive in ('wifiPass','adminPass','apPass','mqttPass','configJson','getEfuseMac','BSSID','ssid','Authorization','Cookie','sessionToken'):
    assert sensitive not in src, sensitive
assert 'network184::claimWorker()' in feeds and 'network184::releaseWorker()' in feeds
assert 'esp_tls_get_and_clear_last_error' in feeds and 'esp_http_client_cleanup(client)' in feeds
wifi = Path('include/wifi_trial.h').read_text()
net_append = wifi[wifi.index('static void append(JsonObject d,bool extended)'):wifi.index('static void get()',wifi.index('static void append(JsonObject d,bool extended)'))]
for name in ('apIP','staIP','staGateway','staMask','staDns1','staDns2'):
    assert f'if(extended){{' in net_append and f'd["{name}"]' in net_append.split('if(extended){',1)[1]
for secret in ('ssid','wifiPass','BSSID','adminPass','mqttPass'):
    assert f'd["{secret}"]' not in net_append
assert 'if(networkPaused())return;' in Path('include/hardware_runtime.h').read_text()
assert 'diag184::routes()' in main and 'diag184::service()' in main
print("diag184: admin guard, report source whitelist, streaming, worker integration checks passed")
