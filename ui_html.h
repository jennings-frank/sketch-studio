#pragma once
#include <pgmspace.h>
#include <ESPAsyncWebServer.h>

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
<meta name="color-scheme" content="dark">
<meta name="theme-color" content="#0b0f14">
<title>SHRIKE-FI SKETCH STUDIO // Maker Edge Agent</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='%2358a6ff' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'%3E%3Crect x='4' y='4' width='16' height='16' rx='3'/%3E%3Crect x='9' y='9' width='6' height='6'/%3E%3Cpath d='M9 1v3M15 1v3M9 20v3M15 20v3M20 9h3M20 14h3M1 9h3M1 14h3'/%3E%3C/svg%3E">
<style>:root{--bg:#0b0f14;--bg-elev:#0f141b;--panel:#141a22;--panel2:#1b222c;--panel3:#232c38;--border:#28313d;--border-strong:#3a4656;--fg:#e6edf3;--fg-dim:#b4bfcb;--muted:#8793a1;--accent:#58a6ff;--accent-strong:#388bfd;--accent2:#3fb950;--warn:#d29922;--danger:#f85149;--line-hl:rgba(88,166,255,0.07);--err-bg:rgba(248,81,73,0.22);--kw:#ff7b72;--bi:#79c0ff;--hw:#d2a8ff;--str:#a5d6ff;--num:#79c0ff;--com:#7d8896;--radius:8px;--radius-sm:6px;--shadow-1:0 1px 2px rgba(0,0,0,.35);--shadow-2:0 6px 18px rgba(0,0,0,.45);--ring:0 0 0 3px rgba(88,166,255,.28);--font-ui:Inter,"Inter var","SF Pro Text",-apple-system,BlinkMacSystemFont,"Segoe UI Variable","Segoe UI",system-ui,Roboto,"Helvetica Neue",Arial,"Noto Sans",sans-serif;--font-code:"JetBrains Mono","Cascadia Code","Cascadia Mono","SF Mono",ui-monospace,SFMono-Regular,Menlo,Monaco,Consolas,"Liberation Mono","DejaVu Sans Mono",monospace;}*{box-sizing:border-box;}html{color-scheme:dark;}body{margin:0;height:100dvh;background:radial-gradient(1200px 400px at 10% -10%,rgba(88,166,255,.07),transparent 60%),var(--bg);color:var(--fg);font-family:var(--font-ui);font-size:12.5px;line-height:1.4;-webkit-font-smoothing:antialiased;-moz-osx-font-smoothing:grayscale;text-rendering:optimizeLegibility;display:flex;flex-direction:column;overflow:hidden;}::selection{background:rgba(88,166,255,.35);}*{scrollbar-width:thin;scrollbar-color:var(--border-strong) transparent;}::-webkit-scrollbar{width:10px;height:10px;}::-webkit-scrollbar-thumb{background:var(--border-strong);border-radius:999px;border:2px solid transparent;background-clip:padding-box;}::-webkit-scrollbar-thumb:hover{background:#4b5a6e;background-clip:padding-box;border:2px solid transparent;}::-webkit-scrollbar-track{background:transparent;}::-webkit-scrollbar-corner{background:transparent;}.ic{width:14px;height:14px;flex:none;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round;vertical-align:-2px;}.ic-lg{width:18px;height:18px;}#toolbar{flex-shrink:0;background:linear-gradient(180deg,var(--panel) 0%,var(--bg-elev) 100%);border-bottom:1px solid var(--border);padding:8px 12px;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;box-shadow:var(--shadow-1);}.tb-left{display:flex;gap:6px;align-items:center;flex-wrap:wrap;}.tb-sep{width:1px;height:20px;background:var(--border);margin:0 4px;}.brand{display:flex;align-items:center;gap:8px;font-size:13.5px;font-weight:800;letter-spacing:0.08em;color:#f0f6fc;padding-right:4px;}.brand-logo{width:26px;height:26px;border-radius:7px;display:inline-flex;align-items:center;justify-content:center;color:#fff;background:linear-gradient(135deg,#388bfd 0%,#8957e5 100%);box-shadow:0 2px 8px rgba(56,139,253,.35),inset 0 1px 0 rgba(255,255,255,.25);}.badge{font-family:var(--font-code);font-size:9.5px;padding:2px 8px;border-radius:999px;background:rgba(88,166,255,.1);color:var(--accent);border:1px solid rgba(88,166,255,.35);font-weight:700;letter-spacing:.06em;}.btn{font-family:var(--font-ui);display:inline-flex;align-items:center;gap:6px;background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 10px;font-size:11.5px;font-weight:600;letter-spacing:0.01em;cursor:pointer;line-height:1.2;white-space:nowrap;transition:background .15s,border-color .15s,transform .05s,box-shadow .15s;box-shadow:var(--shadow-1);}.btn:hover{border-color:var(--border-strong);background:var(--panel3);}.btn:active{transform:translateY(1px);}.btn:focus-visible,select:focus-visible,input:focus-visible,.tab:focus-visible,.sym-btn:focus-visible{outline:none;box-shadow:var(--ring);border-color:var(--accent);}.btn.active-tog{border-color:var(--accent2);color:var(--accent2);background:rgba(63,185,80,.1);}.btn-run{background:linear-gradient(180deg,#2ea043,#238636);color:#fff;border-color:#2ea043;font-weight:700;}.btn-run:hover{background:linear-gradient(180deg,#3fb950,#2ea043);border-color:#3fb950;}.btn-agent{background:linear-gradient(180deg,#388bfd,#1f6feb);color:#fff;border-color:#388bfd;font-weight:700;}.btn-agent:hover{background:linear-gradient(180deg,#58a6ff,#388bfd);border-color:#58a6ff;}.btn-stop{background:linear-gradient(180deg,#e5484d,#da3633);color:#fff;border-color:#f85149;font-weight:700;}.btn-stop:hover{background:linear-gradient(180deg,#f85149,#e5484d);}select{font-family:var(--font-ui);background:var(--bg-elev);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 8px;font-size:11.5px;font-weight:600;max-width:290px;cursor:pointer;}select:hover{border-color:var(--border-strong);}.status-cluster{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:11px;color:var(--muted);font-weight:600;font-variant-numeric:tabular-nums;}.status-pill{display:inline-flex;align-items:center;gap:6px;padding:3px 9px;border-radius:999px;background:var(--bg-elev);border:1px solid var(--border);}.status-pill .ic{width:12px;height:12px;}#ws-status{font-weight:700;letter-spacing:.04em;}#tabbar{flex-shrink:0;background:var(--bg-elev);border-bottom:1px solid var(--border);padding:5px 12px 0;display:flex;align-items:flex-end;gap:3px;overflow-x:auto;}.tab{font-family:var(--font-code);background:transparent;color:var(--muted);border:1px solid transparent;border-bottom:none;border-radius:var(--radius-sm) var(--radius-sm) 0 0;padding:5px 12px;font-size:11px;font-weight:600;cursor:pointer;display:inline-flex;align-items:center;gap:6px;white-space:nowrap;transition:color .15s,background .15s;}.tab:hover{color:var(--fg);background:rgba(255,255,255,.03);}.tab.active{background:var(--bg);color:#f0f6fc;font-weight:700;border-color:var(--border);box-shadow:inset 0 2px 0 var(--accent);}.tab-x{color:var(--muted);font-weight:700;padding:0 2px;border-radius:4px;}.tab-x:hover{color:var(--danger);background:rgba(248,81,73,.12);}#agent-bar{flex-shrink:0;background:linear-gradient(180deg,#101722,#0e141d);border-bottom:1px solid var(--border);padding:8px 12px;display:flex;flex-direction:column;gap:7px;}.agent-top{display:flex;align-items:center;gap:7px;flex-wrap:wrap;}.agent-tag{display:inline-flex;align-items:center;gap:5px;font-family:var(--font-ui);font-size:10px;font-weight:800;letter-spacing:0.08em;padding:3px 8px;border-radius:5px;background:rgba(88,166,255,.12);color:var(--accent);border:1px solid rgba(88,166,255,.35);}.agent-tag .ic{width:12px;height:12px;}#agent-prompt{flex:1;min-width:220px;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:6px 10px;font-family:var(--font-ui);font-size:12px;font-weight:500;outline:none;transition:border-color .15s,box-shadow .15s;}#agent-prompt::placeholder{color:#5f6b7a;}#agent-prompt:focus{border-color:var(--accent);box-shadow:var(--ring);}.intent-cats-row{display:flex;align-items:center;gap:6px;flex-wrap:wrap;}.cat-select{background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:4px 7px;font-family:var(--font-ui);font-size:10.5px;font-weight:600;max-width:225px;}.cat-select:focus{border-color:var(--accent);outline:none;}.agent-slots{display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-size:10px;color:var(--muted);font-weight:700;letter-spacing:.05em;}.slot-item{display:inline-flex;align-items:center;gap:4px;}.slot-item input{width:58px;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:5px;padding:3px 6px;font-family:var(--font-code);font-size:11px;font-weight:500;font-variant-numeric:tabular-nums;}#agent-status{font-family:var(--font-ui);font-size:10.5px;color:var(--accent);font-weight:600;}#workspace{flex:1;min-height:0;display:flex;flex-direction:column;gap:4px;padding:8px 10px 10px;}#editor-card{height:52%;min-height:110px;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-2);}#split-resizer{flex-shrink:0;height:9px;cursor:row-resize;display:flex;align-items:center;justify-content:center;background:transparent;touch-action:none;user-select:none;}#split-resizer::before{content:"";width:56px;height:3px;border-radius:999px;background:var(--border-strong);transition:background .15s,width .15s;}#split-resizer:hover::before,#split-resizer.dragging::before{background:var(--accent);width:80px;}#subbar{flex-shrink:0;background:var(--panel);border-bottom:1px solid var(--border);padding:5px 12px;font-size:11px;color:var(--muted);font-weight:600;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;}#active-file-label{display:inline-flex;align-items:center;gap:6px;color:var(--fg-dim);font-family:var(--font-code);font-weight:600;}.subbar-right{display:flex;align-items:center;gap:10px;}#cursor-info{font-family:var(--font-code);font-variant-numeric:tabular-nums;font-size:10.5px;}#symbar{flex-shrink:0;background:var(--bg-elev);border-bottom:1px solid var(--border);padding:4px 10px;display:flex;gap:5px;overflow-x:auto;align-items:center;}.sym-btn{background:var(--panel2);color:var(--fg-dim);border:1px solid var(--border);border-radius:5px;padding:2px 8px;font-family:var(--font-code);font-size:11px;font-weight:600;cursor:pointer;transition:border-color .15s,color .15s,background .15s;white-space:nowrap;}.sym-btn:hover{border-color:var(--accent);color:#fff;background:var(--panel3);}#editor-pane{flex:1;min-height:0;display:flex;position:relative;overflow:hidden;}#gutter{width:50px;background:var(--bg-elev);color:#566273;border-right:1px solid var(--border);padding:10px 8px 10px 2px;text-align:right;font-family:var(--font-code);font-size:13px;font-weight:400;line-height:1.6;overflow:hidden;white-space:pre;user-select:none;font-variant-numeric:tabular-nums;}#code-stack{flex:1;position:relative;overflow:hidden;background:var(--bg);}#py-highlight,#py-code{position:absolute;inset:0;margin:0;padding:10px 14px;font-family:var(--font-code);font-size:13px;font-weight:400;line-height:1.6;letter-spacing:0;font-variant-ligatures:none;white-space:pre;overflow:auto;border:none;outline:none;tab-size:4;-webkit-font-smoothing:antialiased;-moz-osx-font-smoothing:grayscale;}#py-highlight{color:var(--fg);pointer-events:none;z-index:1;background:var(--bg);}#py-code{background:transparent;color:transparent;caret-color:var(--accent);resize:none;z-index:2;user-select:text;}.line-box{display:inline-block;width:100%;min-height:1.6em;}.cur-line{background:var(--line-hl);}.lint-line{background:rgba(210,153,34,0.14);box-shadow:inset 2px 0 0 var(--warn);}.err-line{background:var(--err-bg);box-shadow:inset 2px 0 0 var(--danger);}.tok-kw{color:var(--kw);}.tok-bi{color:var(--bi);}.tok-hw{color:var(--hw);}.tok-str{color:var(--str);}.tok-num{color:var(--num);}.tok-com{color:var(--com);font-style:italic;}#lint-bar{flex-shrink:0;background:var(--panel);border-top:1px solid var(--border);padding:4px 12px;font-family:var(--font-ui);font-size:11px;font-weight:600;color:var(--accent2);max-height:54px;overflow-y:auto;white-space:pre-wrap;}#lint-bar.has-issues{background:rgba(210,153,34,0.1);color:#e3b341;border-top-color:var(--warn);}#lower-pane{flex:1;min-height:110px;display:flex;flex-direction:column;gap:6px;overflow:hidden;}#fpga-strip{flex-shrink:0;background:var(--panel);border:1px solid var(--border);border-radius:var(--radius);padding:7px 12px;font-size:11px;font-weight:600;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;box-shadow:var(--shadow-1);}.reg-grid{display:flex;gap:6px;flex-wrap:wrap;align-items:center;}.reg-grid strong{display:inline-flex;align-items:center;gap:5px;letter-spacing:.06em;}.reg-chip{font-family:var(--font-code);background:var(--bg);border:1px solid var(--border);border-radius:5px;padding:2px 7px;font-size:11px;font-weight:500;cursor:pointer;font-variant-numeric:tabular-nums;transition:border-color .15s,color .15s;}.reg-chip:hover{border-color:var(--accent);color:#fff;}.poke-mini{display:inline-flex;align-items:center;gap:5px;}.poke-mini input{width:62px;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:5px;padding:3px 6px;font-family:var(--font-code);font-size:11px;font-weight:500;}.fpga-help-line{width:100%;font-size:10.5px;color:var(--muted);font-weight:400;margin-top:2px;line-height:1.5;}.fpga-help-line code,#modal-content code{font-family:var(--font-code);font-size:10.5px;color:var(--hw);background:rgba(210,168,255,.08);padding:1px 5px;border-radius:4px;}#bottom-split{flex:1;min-height:90px;display:flex;gap:8px;overflow:hidden;}#console-card{flex:1.6;min-width:0;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-1);}#vars-card{flex:0.85;min-width:170px;max-width:340px;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-1);}.pane-hdr{flex-shrink:0;background:var(--panel);border-bottom:1px solid var(--border);padding:5px 12px;font-family:var(--font-ui);font-size:10.5px;font-weight:800;letter-spacing:0.1em;color:var(--fg-dim);display:flex;justify-content:space-between;align-items:center;gap:6px;}.pane-hdr>span:first-child{display:inline-flex;align-items:center;gap:6px;}.pane-hdr-actions{display:flex;align-items:center;gap:8px;}#run-state{font-weight:700;letter-spacing:.06em;font-variant-numeric:tabular-nums;}#py-out,#vars-body{flex:1;min-height:0;overflow-y:auto;padding:9px 12px;font-family:var(--font-code);font-size:12.5px;font-weight:400;line-height:1.55;white-space:pre-wrap;word-break:break-word;-webkit-font-smoothing:antialiased;}#vars-body{color:var(--fg-dim);font-size:12px;}#input-row{display:none;align-items:center;gap:6px;border-top:1px solid var(--border);padding:6px 10px;background:var(--panel);}#py-stdin{flex:1;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 9px;font-family:var(--font-code);font-size:12px;font-weight:400;outline:none;}#py-stdin:focus{border-color:var(--accent);box-shadow:var(--ring);}#modal-bg{display:none;position:fixed;inset:0;background:rgba(5,8,12,0.72);-webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px);z-index:500;justify-content:center;align-items:center;padding:12px;}#modal-box{background:var(--panel);color:var(--fg);border:1px solid var(--border-strong);border-radius:12px;max-width:700px;width:100%;padding:16px;box-shadow:0 20px 50px rgba(0,0,0,0.65);max-height:85dvh;overflow-y:auto;font-family:var(--font-ui);}#modal-title{font-size:14px;font-weight:800;letter-spacing:.02em;display:inline-flex;align-items:center;gap:8px;}.help-sec{border:1px solid var(--border);border-radius:var(--radius);padding:11px 14px;margin-bottom:10px;background:var(--bg);}.help-sec h4{margin:0 0 6px 0;font-size:12px;color:var(--accent);font-weight:800;letter-spacing:.02em;}.help-sec ul{margin:4px 0 0 0;padding-left:18px;}.help-sec li{margin-bottom:4px;color:var(--fg-dim);line-height:1.5;}.api-table{width:100%;border-collapse:collapse;margin-top:6px;font-size:11px;}.api-table th,.api-table td{border:1px solid var(--border);padding:6px 8px;text-align:left;vertical-align:top;}.api-table th{background:var(--panel2);color:var(--accent);font-weight:800;}.api-table code{font-family:var(--font-code);color:var(--hw);font-weight:500;}#fpga-strip{flex-direction:column;align-items:stretch;justify-content:flex-start;gap:8px;max-height:50%;overflow-y:auto;padding:8px 12px 10px;}.fpga-head{display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap;}.fpga-title{display:inline-flex;align-items:center;gap:8px;color:var(--accent);font-weight:800;letter-spacing:.08em;font-size:11px;}.fpga-sub{color:var(--muted);font-weight:500;letter-spacing:0;font-size:10.5px;}.fpga-actions{display:flex;gap:6px;align-items:center;flex-wrap:wrap;}.live{display:inline-flex;align-items:center;gap:6px;font-size:10px;font-weight:700;letter-spacing:.06em;color:var(--muted);padding:3px 9px;border-radius:999px;border:1px solid var(--border);background:var(--bg);}.live i{width:7px;height:7px;border-radius:50%;background:#566273;}.live.on{color:var(--accent2);border-color:rgba(63,185,80,.4);}.live.on i{background:var(--accent2);animation:livepulse 1.4s infinite;}@keyframes livepulse{0%{box-shadow:0 0 0 0 rgba(63,185,80,.6);}70%{box-shadow:0 0 0 7px rgba(63,185,80,0);}100%{box-shadow:0 0 0 0 rgba(63,185,80,0);}}#fpga-body{display:flex;flex-direction:column;gap:8px;}#fpga-strip.collapsed #fpga-body{display:none;}.chev{transition:transform .2s;}#fpga-strip.collapsed .chev{transform:rotate(180deg);}.reg-cards{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:8px;}.reg-card{background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);padding:7px 8px 6px;cursor:pointer;outline:none;transition:border-color .15s,transform .12s,box-shadow .15s,background .15s;}.reg-card:hover{border-color:var(--accent);transform:translateY(-1px);box-shadow:0 4px 14px rgba(0,0,0,.4);background:#0e141c;}.reg-card:focus-visible{box-shadow:var(--ring);border-color:var(--accent);}.reg-card.selected{border-color:var(--accent);box-shadow:0 0 0 1px var(--accent) inset,0 4px 14px rgba(88,166,255,.15);background:rgba(88,166,255,.06);}.reg-card.flash{animation:regflash .8s ease-out;}@keyframes regflash{0%{background:rgba(210,153,34,.38);}100%{background:var(--bg);}}.reg-top{display:flex;align-items:baseline;justify-content:space-between;}.reg-name{font-size:10px;font-weight:800;letter-spacing:.08em;color:var(--muted);}.reg-card.selected .reg-name{color:var(--accent);}.reg-hex{font-family:var(--font-code);font-size:15px;font-weight:700;color:#f0f6fc;font-variant-numeric:tabular-nums;}.reg-bits{display:grid;grid-template-columns:repeat(8,1fr);gap:3px;margin:6px 0 5px;}.bit{display:flex;flex-direction:column;align-items:center;justify-content:center;padding:3px 0 2px;min-width:0;background:var(--panel2);border:1px solid var(--border);border-radius:5px;color:var(--muted);cursor:pointer;font-family:var(--font-code);line-height:1.1;transition:transform .1s,border-color .15s,background .15s,box-shadow .15s;}.bit .bd{font-size:12px;font-weight:700;}.bit .bi{font-size:8px;opacity:.7;}.bit:hover{border-color:var(--accent);color:#fff;transform:scale(1.14);z-index:1;}.bit.on{background:rgba(63,185,80,.18);border-color:rgba(63,185,80,.65);color:#56d364;box-shadow:0 0 8px rgba(63,185,80,.35);}.reg-foot{display:flex;justify-content:space-between;font-size:10px;color:var(--muted);font-family:var(--font-code);}.reg-sel{display:none;color:var(--accent);font-weight:700;letter-spacing:.06em;font-family:var(--font-ui);}.reg-card.selected .reg-sel{display:inline;}#reg-editor{display:flex;align-items:center;gap:6px;flex-wrap:wrap;padding:7px 9px;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);}.ed-label{font-size:11px;font-weight:700;color:var(--fg-dim);}#poke-reg{max-width:none;}#poke-val{width:150px;background:var(--bg-elev);color:var(--fg);border:1px solid var(--border);border-radius:5px;padding:4px 7px;font-family:var(--font-code);font-size:11.5px;font-weight:500;}#poke-preview{font-family:var(--font-code);font-size:11px;color:var(--muted);min-width:130px;font-variant-numeric:tabular-nums;}#poke-preview.bad{color:var(--danger);}.ed-sep{width:1px;height:18px;background:var(--border);margin:0 4px;}#reg-quick{display:inline-flex;gap:4px;flex-wrap:wrap;}.chip-btn{background:var(--panel2);color:var(--fg-dim);border:1px solid var(--border);border-radius:5px;padding:3px 8px;font-family:var(--font-code);font-size:11px;font-weight:600;cursor:pointer;transition:border-color .15s,color .15s,background .15s;}.chip-btn:hover{border-color:var(--accent);color:#fff;background:var(--panel3);}#fpga-tip{display:flex;gap:8px;align-items:flex-start;font-size:11px;color:var(--fg-dim);line-height:1.5;padding:6px 10px;border-radius:var(--radius-sm);background:rgba(88,166,255,.06);border:1px solid rgba(88,166,255,.18);min-height:32px;}#fpga-tip .ic{margin-top:2px;color:var(--accent);}#fpga-tip.warn{background:rgba(210,153,34,.1);border-color:rgba(210,153,34,.4);color:#e3b341;}#fpga-tip.warn .ic{color:#e3b341;}#fpga-tip code,#fpga-tip b{font-family:var(--font-code);color:var(--fg);}.bits-legend{display:flex;gap:4px;font-family:var(--font-code);font-size:11px;margin:6px 0;}.bits-legend span{flex:1;text-align:center;padding:3px 0;border:1px solid var(--border);border-radius:4px;background:var(--bg-elev);}#main-tabs{flex-shrink:0;display:flex;gap:2px;padding:0 12px;background:var(--bg-elev);border-bottom:1px solid var(--border);overflow-x:auto;}.mtab{position:relative;display:inline-flex;align-items:center;gap:8px;padding:10px 18px 9px;background:transparent;border:none;border-bottom:2px solid transparent;color:var(--muted);font-family:var(--font-ui);font-size:11.5px;font-weight:800;letter-spacing:.1em;cursor:pointer;white-space:nowrap;transition:color .15s,background .15s,border-color .15s;}.mtab:hover{color:var(--fg);background:rgba(255,255,255,.03);}.mtab:focus-visible{outline:none;box-shadow:inset 0 0 0 2px rgba(88,166,255,.5);}.mtab.active{color:#f0f6fc;border-bottom-color:var(--accent);background:linear-gradient(180deg,transparent,rgba(88,166,255,.07));}.mtab.active .ic{color:var(--accent);}.mt-dot{display:none;width:7px;height:7px;border-radius:50%;}.mtab.running .mt-dot{display:inline-block;background:var(--warn);--dot-glow:rgba(210,153,34,.6);animation:dotpulse 1.2s infinite;}.mtab.live .mt-dot{display:inline-block;background:var(--accent2);--dot-glow:rgba(63,185,80,.6);animation:dotpulse 1.4s infinite;}@keyframes dotpulse{0%{box-shadow:0 0 0 0 var(--dot-glow);}70%{box-shadow:0 0 0 7px transparent;}100%{box-shadow:0 0 0 0 transparent;}}#panes{flex:1;min-height:0;display:flex;flex-direction:column;}.pane{display:none;flex:1;min-height:0;flex-direction:column;gap:8px;padding:8px 10px 10px;animation:paneIn .18s ease-out;}.pane.active{display:flex;}@keyframes paneIn{from{opacity:0;transform:translateY(3px);}to{opacity:1;transform:none;}}#pane-build{gap:8px;}#pane-build #agent-bar{border:1px solid var(--border);border-radius:var(--radius);margin-bottom:8px;flex-shrink:0;}#pane-build #tabbar{background:transparent;border-bottom:none;padding:0 4px;}#pane-build #editor-card{flex:1.25;height:auto;min-height:130px;}#pane-build #bottom-split{flex:1;min-height:100px;}#build-help{flex:0 0 auto;max-height:34%;overflow:auto;border:1px solid var(--border);border-radius:var(--radius);background:var(--panel);}#build-help summary{cursor:pointer;padding:7px 11px;color:var(--fg-dim);font-weight:800;letter-spacing:.06em;}#build-help[open]{flex:1 1 auto;min-height:0;}#build-help .help-wrap{padding:0 10px 12px;}#agent-bar.collapsed .intent-cats-row,#agent-bar.collapsed .agent-slots{display:none;}#agent-bar.collapsed .chev{transform:rotate(180deg);}#pane-fpga #fpga-strip{max-height:none;flex:1;overflow-y:auto;padding:12px 14px 14px;gap:12px;}#pane-fpga .reg-cards{grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:10px;}#pane-fpga .reg-card{padding:10px 11px 9px;}#pane-fpga .reg-hex{font-size:19px;}#pane-fpga .reg-bits{gap:4px;margin:9px 0 7px;}#pane-fpga .bit{padding:6px 0 4px;}#pane-fpga .bit .bd{font-size:14px;}#pane-fpga .bit .bi{font-size:9px;}.help-wrap{flex:1;min-height:0;overflow-y:auto;padding:0 6px 24px;scroll-behavior:smooth;}.help-inner{max-width:940px;margin:0 auto;}.help-nav{position:sticky;top:0;z-index:3;display:flex;gap:6px;flex-wrap:wrap;padding:8px 0 10px;margin-bottom:4px;background:linear-gradient(180deg,var(--bg) 70%,transparent);}.help-nav a{cursor:pointer;font-size:11px;font-weight:700;color:var(--fg-dim);padding:4px 11px;border-radius:999px;border:1px solid var(--border);background:var(--panel);transition:border-color .15s,color .15s;}.help-nav a:hover{border-color:var(--accent);color:#fff;}.help-inner .help-sec{padding:14px 16px;scroll-margin-top:54px;}.help-inner .help-sec h4{font-size:13px;margin-bottom:8px;}.help-inner .help-sec p{margin:0 0 8px;color:var(--fg-dim);line-height:1.6;}.help-inner .help-sec code,.kbd{font-family:var(--font-code);font-size:11px;color:var(--hw);background:rgba(210,153,34,0);background:rgba(210,168,255,.08);padding:1px 6px;border-radius:4px;}.kbd{color:var(--fg);background:var(--panel3);border:1px solid var(--border-strong);border-bottom-width:2px;}.help-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:10px;margin-top:8px;}.help-card{border:1px solid var(--border);border-radius:var(--radius);padding:10px 12px;background:var(--bg-elev);cursor:pointer;transition:border-color .15s,transform .12s;}.help-card:hover{border-color:var(--accent);transform:translateY(-1px);}.help-card b{display:flex;align-items:center;gap:7px;color:var(--fg);font-size:12px;margin-bottom:4px;letter-spacing:.04em;}.help-card span{color:var(--muted);font-size:11.5px;line-height:1.5;}.tbl-scroll{overflow-x:auto;}.err-goto{margin:4px 0 6px;}#toast{position:fixed;left:50%;bottom:22px;transform:translate(-50%,14px);background:var(--panel3);color:var(--fg);border:1px solid var(--border-strong);border-radius:999px;padding:7px 16px;font-size:12px;font-weight:600;box-shadow:var(--shadow-2);opacity:0;pointer-events:none;transition:opacity .2s,transform .2s;z-index:600;}#toast.show{opacity:1;transform:translate(-50%,0);}#toast.bad{border-color:var(--danger);color:#ff9b95;}@media (max-width:720px){.btn span.lbl{display:none;}#bottom-split{flex-direction:column;}#vars-card{max-width:none;min-width:0;flex:0.7;}}</style>
</head>
<body>

<svg xmlns="http://www.w3.org/2000/svg" width="0" height="0" style="position:absolute" aria-hidden="true" focusable="false">
<defs>
<symbol id="i-cpu" viewBox="0 0 24 24"><rect x="4" y="4" width="16" height="16" rx="2"/><rect x="9" y="9" width="6" height="6"/><path d="M9 1v3M15 1v3M9 20v3M15 20v3M20 9h3M20 14h3M1 9h3M1 14h3"/></symbol>
<symbol id="i-play" viewBox="0 0 24 24"><polygon points="6 3 20 12 6 21 6 3"/></symbol>
<symbol id="i-square" viewBox="0 0 24 24"><rect x="5" y="5" width="14" height="14" rx="2"/></symbol>
<symbol id="i-save" viewBox="0 0 24 24"><path d="M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z"/><polyline points="17 21 17 13 7 13 7 21"/><polyline points="7 3 7 8 15 8"/></symbol>
<symbol id="i-folder" viewBox="0 0 24 24"><path d="M20 20a2 2 0 0 0 2-2V8a2 2 0 0 0-2-2h-7.9a2 2 0 0 1-1.69-.9L9.6 3.9A2 2 0 0 0 7.93 3H4a2 2 0 0 0-2 2v13a2 2 0 0 0 2 2Z"/></symbol>
<symbol id="i-download" viewBox="0 0 24 24"><path d="M21 15v4a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2v-4"/><polyline points="7 10 12 15 17 10"/><line x1="12" x2="12" y1="15" y2="3"/></symbol>
<symbol id="i-trash" viewBox="0 0 24 24"><path d="M3 6h18"/><path d="M19 6v14a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2V6"/><path d="M8 6V4a2 2 0 0 1 2-2h4a2 2 0 0 1 2 2v2"/></symbol>
<symbol id="i-help" viewBox="0 0 24 24"><circle cx="12" cy="12" r="10"/><path d="M9.09 9a3 3 0 0 1 5.83 1c0 2-3 3-3 3"/><line x1="12" x2="12.01" y1="17" y2="17"/></symbol>
<symbol id="i-copy" viewBox="0 0 24 24"><rect width="14" height="14" x="8" y="8" rx="2"/><path d="M4 16c-1.1 0-2-.9-2-2V4c0-1.1.9-2 2-2h10c1.1 0 2 .9 2 2"/></symbol>
<symbol id="i-zap" viewBox="0 0 24 24"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></symbol>
<symbol id="i-refresh" viewBox="0 0 24 24"><path d="M3 12a9 9 0 0 1 9-9 9.75 9.75 0 0 1 6.74 2.74L21 8"/><path d="M21 3v5h-5"/><path d="M21 12a9 9 0 0 1-9 9 9.75 9.75 0 0 1-6.74-2.74L3 16"/><path d="M8 16H3v5"/></symbol>
<symbol id="i-activity" viewBox="0 0 24 24"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></symbol>
<symbol id="i-pencil" viewBox="0 0 24 24"><path d="M12 20h9"/><path d="M16.5 3.5a2.12 2.12 0 0 1 3 3L7 19l-4 1 1-4Z"/></symbol>
<symbol id="i-terminal" viewBox="0 0 24 24"><polyline points="4 17 10 11 4 5"/><line x1="12" x2="20" y1="19" y2="19"/></symbol>
<symbol id="i-wifi" viewBox="0 0 24 24"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><path d="M1.42 9a16 16 0 0 1 21.16 0"/><path d="M8.53 16.11a6 6 0 0 1 6.95 0"/><line x1="12" x2="12.01" y1="20" y2="20"/></symbol>
<symbol id="i-send" viewBox="0 0 24 24"><line x1="22" x2="11" y1="2" y2="13"/><polygon points="22 2 15 22 11 13 2 9 22 2"/></symbol>
<symbol id="i-file" viewBox="0 0 24 24"><path d="M14.5 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V7.5L14.5 2z"/><polyline points="14 2 14 8 20 8"/></symbol>
<symbol id="i-variable" viewBox="0 0 24 24"><path d="M8 21s-4-3-4-9 4-9 4-9"/><path d="M16 3s4 3 4 9-4 9-4 9"/><line x1="15" x2="9" y1="9" y2="15"/><line x1="9" x2="15" y1="9" y2="15"/></symbol>
<symbol id="i-info" viewBox="0 0 24 24"><circle cx="12" cy="12" r="10"/><line x1="12" x2="12" y1="16" y2="12"/><line x1="12" x2="12.01" y1="8" y2="8"/></symbol>
<symbol id="i-chevron" viewBox="0 0 24 24"><polyline points="6 9 12 15 18 9"/></symbol>
<symbol id="i-code" viewBox="0 0 24 24"><polyline points="16 18 22 12 16 6"/><polyline points="8 6 2 12 8 18"/></symbol>
<symbol id="i-book" viewBox="0 0 24 24"><path d="M4 19.5v-15A2.5 2.5 0 0 1 6.5 2H20v20H6.5a2.5 2.5 0 0 1 0-5H20"/></symbol>
<symbol id="i-plus" viewBox="0 0 24 24"><line x1="12" x2="12" y1="5" y2="19"/><line x1="5" x2="19" y1="12" y2="12"/></symbol>
</defs>
</svg>

<div id="toolbar">
<div class="tb-left">
<div class="brand">
<span class="brand-logo"><svg class="ic ic-lg" aria-hidden="true"><use href="#i-cpu"/></svg></span>
<span>SKETCH STUDIO</span>
<span class="badge">SHRIKE-FI</span>
</div>
<span class="tb-sep"></span>
<button id="btn-run" class="btn btn-run" type="button" title="Execute active sketch on Shrike-Fi ESP32-S3 (Ctrl+Enter)"><svg class="ic" aria-hidden="true"><use href="#i-play"/></svg><span class="lbl">Run Sketch</span></button>
<button id="btn-stop" class="btn btn-stop" type="button" title="Interrupt and stop a running sketch immediately"><svg class="ic" aria-hidden="true"><use href="#i-square"/></svg><span class="lbl">Stop</span></button>
<span class="tb-sep"></span>
<button id="btn-save" class="btn" type="button" title="Save active sketch to Shrike-Fi LittleFS flash (Ctrl+S)"><svg class="ic" aria-hidden="true"><use href="#i-save"/></svg><span class="lbl">Save</span></button>
<button id="btn-load" class="btn" type="button" title="List and load .py sketches stored on LittleFS"><svg class="ic" aria-hidden="true"><use href="#i-folder"/></svg><span class="lbl">Load FS</span></button>
<button id="btn-export" class="btn" type="button" title="Download active sketch as a .py file to your device"><svg class="ic" aria-hidden="true"><use href="#i-download"/></svg><span class="lbl">Export Sketch</span></button>
<button id="btn-clear" class="btn" type="button" title="Clear the Sketch Console output and line error highlight"><svg class="ic" aria-hidden="true"><use href="#i-trash"/></svg><span class="lbl">Clear</span></button>
<select id="samples" title="Load a real hardware/network example sketch into the editor">
<option value="">-- Shrike-Fi Sketch Library --</option>
<optgroup label="Wi-Fi, Real HTTP GET / POST &amp; JSON">
<option value="wifi_connect_sta">Wi-Fi STA Connect, IP &amp; SSID Scan</option>
<option value="wifi_http_get_live">Real HTTP GET (httpbin) + JSON Extract</option>
<option value="wifi_http_post_live">Real HTTP POST Sensor/FPGA + JSON Extract</option>
<option value="wifi_net_check">AP/STA Status, Clients &amp; Scan</option>
</optgroup>
<optgroup label="IR Blaster: Atomberg Fan &amp; AC">
<option value="ir_atomberg_fan">IR Blaster: Atomberg Fan (38kHz Frame)</option>
<option value="ir_ac_controller">IR Blaster: Split AC + FPGA Reg Log</option>
</optgroup>
<optgroup label="GPIO, PWM &amp; Actuators">
<option value="gpio_control_all">GPIO, Pull-Up &amp; Soft PWM Sketch</option>
<option value="led_blink">LED Blink Sketch (Custom Pin)</option>
<option value="led_sos">Morse SOS Beacon Sketch</option>
<option value="pwm_led_dimmer">Hardware PWM LED / Motor Sketch</option>
<option value="buzzer_active">Active Buzzer Alert Sketch</option>
<option value="buzzer_tone">Passive Buzzer Tone Sketch</option>
<option value="led_bar_chaser">Multi-Pin LED Bar Chaser Sketch</option>
</optgroup>
<optgroup label="Sensors, I2C &amp; OLED">
<option value="oled_hello">OLED Telemetry (SDA=7, SCL=6)</option>
<option value="temp_oled">Temp &amp; Pin Poll -&gt; OLED Sketch</option>
<option value="sensor_alert">Sensor Trigger -&gt; LED &amp; Buzzer</option>
<option value="btn_oled">Pull-Up Button -&gt; OLED Status</option>
<option value="dual_button_counter">Two-Button Up/Down Counter</option>
<option value="oled_bar_graph">OLED Live Bar Graph (ADC / Pin)</option>
<option value="oled_radar_ping">OLED Sensor Sweep &amp; Pulse Logger</option>
<option value="adc_i2c_probe">ADC Analog &amp; I2C Bus Scanner</option>
</optgroup>
<optgroup label="FPGA &amp; Algorithms">
<option value="fpga_sweep">FPGA Register Sweep Sketch</option>
<option value="fpga_bits">FPGA Bitmask &amp; Block Write</option>
<option value="fpga_gpio_bridge">Pin Input -&gt; FPGA Bits &amp; OLED</option>
<option value="fpga_pattern_seq">FPGA Step Sequencer &amp; OLED</option>
<option value="fpga_pwm_servo_gen">FPGA Register Duty Sweep &amp; OLED</option>
<option value="fib">Fibonacci Recursion Sketch</option>
<option value="fizz">FizzBuzz &amp; Lists Sketch</option>
<option value="dict">Dicts &amp; Strings Sketch</option>
</optgroup>
</select>
</div>
<div class="status-cluster">
<span class="status-pill"><svg class="ic" aria-hidden="true"><use href="#i-wifi"/></svg><span id="net-info">IP: --</span></span>
<span class="status-pill"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg><span id="run-stats">0ms</span></span>
<strong id="ws-status" style="color:#f85149;">LINK: DOWN</strong>
</div>
</div>

<nav id="main-tabs" role="tablist" aria-label="Studio sections">
<button id="mtab-build" class="mtab active" type="button" role="tab" aria-selected="true" aria-controls="pane-build" data-tab="build"><svg class="ic" aria-hidden="true"><use href="#i-code"/></svg>BUILD<i class="mt-dot"></i></button>
<button id="mtab-fpga" class="mtab" type="button" role="tab" aria-selected="false" aria-controls="pane-fpga" data-tab="fpga"><svg class="ic" aria-hidden="true"><use href="#i-cpu"/></svg>FPGA<i class="mt-dot"></i></button>
</nav>

<main id="panes">
<section id="pane-build" class="pane active" role="tabpanel" aria-labelledby="mtab-build">
<div id="agent-bar">
<div class="agent-top">
<span class="agent-tag"><svg class="ic" aria-hidden="true"><use href="#i-zap"/></svg>MAKER AGENT</span>
<input id="agent-prompt" type="text" placeholder="Chain real steps with 'then', e.g. 'connect ssid Airtel_fran_9544 pass secret then http get then show temp and fpga reg 0 on oled sda 7 scl 6'">
<button id="btn-agent-build" class="btn btn-agent" type="button" title="Build Python sketch from prompt or selected intent"><svg class="ic" aria-hidden="true"><use href="#i-zap"/></svg><span class="lbl">Build Sketch</span></button>
<button id="btn-agent-run" class="btn btn-run" type="button" title="Build Python sketch and run immediately"><svg class="ic" aria-hidden="true"><use href="#i-play"/></svg><span class="lbl">Build &amp; Run</span></button>
<span id="agent-status">Mode: Real Hardware &amp; HTTP Agent</span>
<button id="btn-agent-collapse" class="btn" type="button" title="Show or hide the preset menus and pin slots"><svg class="ic chev" aria-hidden="true"><use href="#i-chevron"/></svg></button>
</div>

<div class="intent-cats-row" id="intent-cats-row">
<select id="cat-gpio" class="cat-select" title="GPIO, Relay, Buzzer, LED & PWM control">
<option value="">[1. GPIO &amp; Actuators]</option>
<option value="gpio_blink">Blink LED / Relay on OUT PIN</option>
<option value="gpio_pulse_pattern">Pulse Actuator on OUT PIN</option>
<option value="pwm_servo_led">PWM Output on OUT PIN</option>
<option value="buzzer_square">Passive Buzzer Tone on OUT PIN</option>
</select>

<select id="cat-sensors" class="cat-select" title="Ultrasonic, IR obstacle/beam, PIR motion, ADC & Temp sensors">
<option value="">[2. Sensors: US / IR / PIR / ADC]</option>
<option value="ultrasonic_ping">Ultrasonic Echo Ping (AUX TRIG / IN ECHO)</option>
<option value="ir_obstacle">IR Obstacle Sensor Read (IN PIN)</option>
<option value="pir_motion">PIR Motion Detector Poll (IN PIN)</option>
<option value="adc_analog_read">ADC Analog Read (IN PIN)</option>
<option value="chip_temp_read">Read ESP32-S3 Chip Temp</option>
</select>

<select id="cat-ext" class="cat-select" title="OLED display, I2C bus scan & external camera/trigger pins">
<option value="">[3. OLED, I2C &amp; Trigger]</option>
<option value="oled_telemetry">OLED Status Card (Temp + FPGA Reg)</option>
<option value="oled_bar">OLED Bar Graph from ADC (IN PIN)</option>
<option value="i2c_bus_scan">Scan I2C Bus on SDA / SCL</option>
<option value="ext_pin_trigger">Pulse External Trigger Pin (OUT PIN)</option>
</select>

<select id="cat-fpga" class="cat-select" title="FPGA SPI registers, bitmasks, block writes & sequencers">
<option value="">[4. FPGA Regs &amp; Logic]</option>
<option value="fpga_poke_reg">Poke Byte to FPGA Register</option>
<option value="fpga_bitmask">Set &amp; Clear Bitmask on FPGA Reg</option>
<option value="fpga_seq_sweep">FPGA Byte Sequencer &amp; Readback</option>
</select>

<select id="cat-net" class="cat-select" title="Wi-Fi STA connect, real HTTP GET/POST & json.get">
<option value="">[5. Wi-Fi &amp; Real HTTP]</option>
<option value="wifi_status_scan">Wi-Fi IP, Clients &amp; SSID Scan</option>
<option value="wifi_connect_sta">Wi-Fi STA Connect (SSID / Pass)</option>
<option value="http_get_live">Real HTTP GET + json.get</option>
<option value="http_post_live">Real HTTP POST Telemetry + json.get</option>
</select>

<select id="cat-ir" class="cat-select" title="IR blaster control for Atomberg fans and ACs">
<option value="">[6. IR Blaster: Fan &amp; AC]</option>
<option value="ir_atomberg_fan_cmd">Atomberg Fan IR Frame (OUT PIN)</option>
<option value="ir_ac_cmd">AC IR Frame + FPGA Log (OUT PIN)</option>
</select>

<select id="cat-auto" class="cat-select" title="Chained real hardware & network workflows">
<option value="">[7. Automation Chains]</option>
<option value="chain_ir_alarm_oled">IR Sensor -&gt; Buzzer Pulse -&gt; OLED</option>
<option value="chain_us_fpga_oled">Ultrasonic Ping -&gt; FPGA Reg -&gt; OLED</option>
<option value="chain_wifi_post_oled">Wi-Fi Connect -&gt; HTTP POST -&gt; OLED</option>
<option value="chain_temp_ac_fpga">Chip Temp -&gt; AC IR Frame -&gt; FPGA</option>
</select>
</div>

<div class="agent-slots">
<span class="slot-item" title="Primary output GPIO (LED / buzzer / PWM / relay / IR LED)">OUT<input id="slot-pin" type="text" value="21"></span>
<span class="slot-item" title="Primary input GPIO (button / IR / PIR / ADC / ultrasonic echo)">IN<input id="slot-inpin" type="text" value="4"></span>
<span class="slot-item" title="Secondary pin (ultrasonic TRIG or second GPIO)">AUX<input id="slot-auxpin" type="text" value="5"></span>
<span class="slot-item" title="I2C / OLED SDA GPIO">SDA<input id="slot-sda" type="text" value="7"></span>
<span class="slot-item" title="I2C / OLED SCL GPIO">SCL<input id="slot-scl" type="text" value="6"></span>
<span class="slot-item" title="FPGA register (0..7)">REG<input id="slot-reg" type="text" value="0"></span>
<span class="slot-item" title="Byte value, PWM duty, or bitmask">VAL<input id="slot-val" type="text" value="0xA5"></span>
<span class="slot-item" title="Loop count / repeats">CNT<input id="slot-cnt" type="text" value="4"></span>
</div>
</div>
<div id="tabbar"></div>
<div id="editor-card">
<div id="subbar">
<span id="active-file-label">main.py</span>
<div class="subbar-right">
<button id="btn-copy-code" class="btn" type="button" title="Copy current Python sketch to clipboard"><svg class="ic" aria-hidden="true"><use href="#i-copy"/></svg>Copy Code</button>
<span id="cursor-info">Ln 1, Col 1</span>
</div>
</div>
<div id="symbar">
<button class="sym-btn" type="button" data-ins="    ">+Indent</button>
<button class="sym-btn" type="button" id="btn-outdent">-Indent</button>
<button class="sym-btn" type="button" data-ins=":">:</button>
<button class="sym-btn" type="button" data-ins=" = ">=</button>
<button class="sym-btn" type="button" data-ins="[]">[]</button>
<button class="sym-btn" type="button" data-ins="()">()</button>
<button class="sym-btn" type="button" data-ins="{}">{}</button>
<button class="sym-btn" type="button" data-ins='""'>""</button>
</div>
<div id="editor-pane">
<div id="gutter">1</div>
<div id="code-stack">
<pre id="py-highlight" aria-hidden="true"></pre>
<textarea id="py-code" spellcheck="false" autocomplete="off" autocapitalize="off"></textarea>
</div>
</div>
<div id="lint-bar">Lint: OK (0 issues)</div>
</div>
<div id="bottom-split">
<div id="console-card">
<div class="pane-hdr">
<span><svg class="ic" aria-hidden="true"><use href="#i-terminal"/></svg>SKETCH CONSOLE / OUTPUT</span>
<div class="pane-hdr-actions">
<button id="btn-copy-out" class="btn" type="button" title="Copy console output to clipboard"><svg class="ic" aria-hidden="true"><use href="#i-copy"/></svg>Copy Output</button>
<span id="run-state" style="color:#3fb950;">READY</span>
</div>
</div>
<div id="py-out"></div>
<div id="input-row">
<span id="prompt-txt" style="font-weight:700; color:var(--accent);">&gt;</span>
<input id="py-stdin" type="text" autocomplete="off">
<button id="btn-send" class="btn btn-run" type="button"><svg class="ic" aria-hidden="true"><use href="#i-send"/></svg>Send</button>
</div>
</div>

<div id="vars-card">
<div class="pane-hdr">
<span><svg class="ic" aria-hidden="true"><use href="#i-variable"/></svg>VARIABLES</span>
<span style="color:#8b949e;">STATE</span>
</div>
<div id="vars-body">(run a sketch to inspect variables)</div>
</div>
</div>

<details id="build-help">
<summary>Help &amp; Reference</summary>
<div class="help-wrap" id="help-wrap">
<div class="help-inner">
<div class="help-nav">
<a data-jump="help-start">Quick start</a>
<a data-jump="help-tabs">Studio tabs</a>
<a data-jump="help-agent">Maker Agent</a>
<a data-jump="help-python">Python reference</a>
<a data-jump="help-api">Board API</a>
<a data-jump="help-fpga">FPGA guide</a>
<a data-jump="help-keys">Shortcuts</a>
<a data-jump="help-trouble">Troubleshooting</a>
</div>

<div class="help-sec" id="help-start">
<h4>Quick start</h4>
<ul>
<li>Join the Wi-Fi network <code>PYTHON-BOX</code> and open <code>http://192.168.4.1</code>. The <b>LINK</b> indicator at the top right should say <b>UP</b>.</li>
<li>Pick an example from <b>Sketch Library</b> (top bar), or type your own Python in the <b>BUILD</b> tab.</li>
<li>Press <b>Run Sketch</b>. The Studio shows output in the console below the editor; press <b>Stop</b> to interrupt.</li>
<li>Press <b>Save</b> to keep the sketch on the board (LittleFS) and <b>Load FS</b> to bring it back later.</li>
</ul>
</div>

<div class="help-sec" id="help-tabs">
<h4>Studio tabs</h4>
<div class="help-grid">
<div class="help-card" data-tab-go="build"><b><svg class="ic" aria-hidden="true"><use href="#i-code"/></svg>BUILD</b><span>Edit sketches, use the Maker Agent, and view console output and variables together.</span></div>
<div class="help-card" data-tab-go="fpga"><b><svg class="ic" aria-hidden="true"><use href="#i-cpu"/></svg>FPGA</b><span>Live view of the 8 FPGA registers. Flip bits, write bytes and watch the FPGA respond.</span></div>

</div>
<p style="margin-top:10px;">The Build tab combines the editor, console and variables. The FPGA tab provides live register inspection and control.</p>
</div>

<div class="help-sec" id="help-agent">
<h4>Maker Agent (top of the Build tab)</h4>
<p>Describe what you want and press <b>Build Sketch</b> (or <b>Build &amp; Run</b>). Chain steps with <code>then</code>:</p>
<p><code>connect ssid MyWifi pass secret then http get then show temp and fpga reg 0 on oled sda 7 scl 6</code></p>
<ul>
<li>The seven preset menus fill in a ready-made prompt for you.</li>
<li>The <b>OUT / IN / AUX / SDA / SCL / REG / VAL / CNT</b> boxes set the pins, register, value and repeat count used by generated code. Phrases such as <code>pin 21</code> or <code>sda 7</code> in your prompt update them automatically.</li>
<li>Use the arrow at the end of the agent row to hide the menus when you want more room for code.</li>
</ul>
</div>

<div class="help-sec" id="help-python">
<h4>Python subset supported</h4>
<p>Sketches run on a small Python interpreter on the ESP32-S3, so not everything from desktop Python is available.</p>
<ul>
<li><b>Statements:</b> assignment, <code>+=</code> and <code>-=</code>, <code>if / elif / else</code>, <code>for</code> (over <code>range()</code>, lists, dicts and strings), <code>while</code>, <code>break</code>, <code>continue</code>, <code>pass</code>, <code>def</code> and <code>return</code>. One-liners like <code>if x: y</code> and <code>;</code> separators work.</li>
<li><b>Values:</b> int, float, str, bool, <code>None</code>, lists, tuples, dicts, f-strings such as <code>f"T={t}"</code>, hex (<code>0xA5</code>) and binary (<code>0b1010</code>) literals.</li>
<li><b>Operators:</b> <code>+ - * / // %</code>, <code>&amp; | ^</code>, comparisons, <code>and or not</code>, <code>in</code>, and <code>a if cond else b</code>.</li>
<li><b>Built-ins:</b> <code>print input len int float str bool abs round hex bin range</code>.</li>
<li><b>String methods:</b> <code>upper lower strip replace startswith endswith find split join</code>. <b>List:</b> <code>append pop clear</code>. <b>Dict:</b> <code>keys values get</code>.</li>
<li><b>Not supported:</b> <code>import</code>, classes, <code>try/except</code>, lambdas, comprehensions, slicing, and HTTPS.</li>
</ul>
<p><b>Limits:</b> 160 lines per sketch, 36 variables, 8 functions with up to 5 parameters, 12 lists of up to 24 items, and 6 dicts of up to 16 entries per run. Hitting one prints a clear <code>MemoryError</code> or <code>SyntaxError</code> in OUTPUT.</p>
</div>

<div class="help-sec" id="help-api">
<h4>Board API reference</h4>
<div class="tbl-scroll"><table class="api-table">
<thead><tr><th>Call</th><th>What it does</th></tr></thead>
<tbody>
<tr><td><code>gpio.read(pin, pullup=0)</code> / <code>gpio.write(pin, val)</code></td><td>Read a digital pin (optionally with the internal pull-up) or drive it <code>0</code> / <code>1</code>.</td></tr>
<tr><td><code>pwm.write(pin, duty, freq=1000)</code></td><td>Hardware PWM. Duty is 0 to 255, frequency in Hz.</td></tr>
<tr><td><code>adc.read(pin)</code></td><td>Raw analog reading (0 to 4095) from an ADC-capable pin.</td></tr>
<tr><td><code>i2c.scan(sda, scl)</code></td><td>Returns a list of I2C addresses (decimal) found on the bus.</td></tr>
<tr><td><code>oled.init(addr, sda, scl)</code></td><td>Start the 128x64 OLED. Default address <code>0x3C</code>, SDA 7, SCL 6.</td></tr>
<tr><td><code>oled.clear()</code> / <code>oled.text(t, x, y)</code> / <code>oled.pixel(x, y, on)</code> / <code>oled.rect(x, y, w, h, on)</code></td><td>Draw into the OLED buffer.</td></tr>
<tr><td><code>oled.show()</code></td><td>Send the buffer to the display.</td></tr>
<tr><td><code>fpga.poke(r, v)</code> / <code>fpga.peek(r)</code></td><td>Write or read one 8-bit FPGA register (0 to 7).</td></tr>
<tr><td><code>fpga.set_bits(r, mask)</code> / <code>fpga.clear_bits(r, mask)</code></td><td>Turn selected bits ON or OFF without touching the others. Returns the new value.</td></tr>
<tr><td><code>fpga.write_regs(list, start=0)</code> / <code>fpga.sweep()</code></td><td>Write a list of bytes into consecutive registers, or fill all 8 with a test pattern.</td></tr>
<tr><td><code>wifi.connect(ssid, pass, timeout_ms)</code></td><td>Join a router as a station. Returns <code>True</code> or <code>False</code>.</td></tr>
<tr><td><code>wifi.ip()</code> / <code>wifi.sta_ip()</code> / <code>wifi.clients()</code> / <code>wifi.scan()</code></td><td>Access-point IP, station IP, number of connected clients, nearby SSIDs.</td></tr>
<tr><td><code>http.get(url)</code> / <code>http.post(url, body)</code></td><td>Plain <code>http://</code> requests (no HTTPS, no redirects). Returns the response body.</td></tr>
<tr><td><code>json.get(text, key)</code></td><td>Pull a top-level field out of a JSON string.</td></tr>
<tr><td><code>sensor.temp_c()</code></td><td>Internal chip temperature in degrees C.</td></tr>
<tr><td><code>time.sleep(s)</code> / <code>time.sleep_ms(ms)</code> / <code>time.ticks_ms()</code></td><td>Delays (interruptible with Stop) and a millisecond clock.</td></tr>
</tbody>
</table></div>
</div>

<div class="help-sec" id="help-fpga">
<h4>FPGA registers: a beginner guide</h4>
<p>Think of a register as a small mailbox holding <b>8 on/off switches</b> (called bits). The FPGA has 8 of them, <code>REG 0</code> to <code>REG 7</code>. The ESP32 flips switches over SPI, and the logic you built into the FPGA reads them to decide what to do, for example light LEDs, set a PWM duty or start a counter. The FPGA can also change them itself, which is how it reports things back to you. What each bit actually controls depends on the bitstream you flashed.</p>
<p><b>How to read a card on the FPGA tab</b></p>
<ul>
<li>The big number (<code>0xA5</code>) is the whole register in <b>hex</b>, with the decimal value below it.</li>
<li>The 8 squares are the bits, <b>bit 7 on the left</b> down to <b>bit 0 on the right</b>. Green <code>1</code> means ON, grey <code>0</code> means OFF.</li>
<li>A card flashes amber when its value changes, whether you wrote it or the FPGA did.</li>
</ul>
<p><b>Try it in 30 seconds</b></p>
<ul>
<li>Open the <b>FPGA</b> tab (it reads the registers for you), then <b>click any bit</b> to flip it. The byte is written immediately.</li>
<li>Click a <b>card</b> to select it, type a value and press <b>Write</b>, or use the <b>Quick</b> buttons.</li>
<li>Turn on <b>Auto Poll</b> to watch registers the FPGA updates by itself.</li>
<li>From Python: <code>fpga.poke(0, 0xA5)</code>, <code>fpga.peek(0)</code>, <code>fpga.set_bits(0, 0x80)</code>.</li>
</ul>
<p><b>Binary and hex cheat sheet</b></p>
<div class="bits-legend"><span>128</span><span>64</span><span>32</span><span>16</span><span>8</span><span>4</span><span>2</span><span>1</span></div>
<div class="bits-legend"><span>1</span><span>0</span><span>1</span><span>0</span><span>0</span><span>1</span><span>0</span><span>1</span></div>
<p>Each bit is worth a power of two. Add up the ones that are ON: 128 + 32 + 4 + 1 = <b>165</b> = <code>0xA5</code>. One hex digit is exactly 4 bits: <code>A</code> = 1010 and <code>5</code> = 0101.</p>
<p><b>If something looks off</b></p>
<ul>
<li>Every register reads <code>0x00</code> or <code>0xFF</code> and nothing sticks: the FPGA bitstream may not be loaded (the board looks for <code>/bitstream.bin</code> on LittleFS at boot).</li>
<li>You write a value but the card jumps back: that register is probably driven by the FPGA design, so it is read-only from your side.</li>
</ul>
<p><a class="help-nav-link" data-tab-go="fpga" style="color:var(--accent);cursor:pointer;font-weight:700;">Open the FPGA tab &rarr;</a></p>
</div>

<div class="help-sec" id="help-keys">
<h4>Keyboard shortcuts</h4>
<ul>
<li><span class="kbd">Ctrl</span> + <span class="kbd">Enter</span> run the sketch &nbsp; <span class="kbd">Ctrl</span> + <span class="kbd">S</span> save to the board</li>
<li><span class="kbd">Tab</span> indent (4 spaces) &nbsp; <span class="kbd">Shift</span> + <span class="kbd">Tab</span> outdent</li>
<li>On the tab bar, <span class="kbd">&larr;</span> and <span class="kbd">&rarr;</span> move between BUILD and FPGA.</li>
</ul>
</div>

<div class="help-sec" id="help-trouble">
<h4>Troubleshooting</h4>
<ul>
<li><b>LINK: DOWN</b>: check that your device is on the <code>PYTHON-BOX</code> network (mobile data can hijack the page; turn it off) and reload.</li>
<li><b>Errors:</b> the Build tab shows <code>Line N: message</code> and a button that jumps to that line in the editor. Lint hints (amber lines) appear on the Build tab as you type.</li>
<li><b>wifi.connect returns False:</b> check the SSID and password, use a 2.4 GHz network, and raise the timeout (for example <code>wifi.connect(s, p, 15000)</code>).</li>
<li><b>http.get returns empty text:</b> the board must be connected to a router, and only <code>http://</code> URLs work.</li>
<li><b>Sketch will not stop:</b> press Stop; long sleeps and input prompts are interrupted immediately.</li>
</ul>
</div>
</div>
</div>
</details>
</section>

<section id="pane-fpga" class="pane" role="tabpanel" aria-labelledby="mtab-fpga">
<div id="fpga-strip">
<div class="fpga-head">
<span class="fpga-title"><svg class="ic" aria-hidden="true"><use href="#i-cpu"/></svg>FPGA REGISTERS <span class="fpga-sub">8 mailboxes of 8 on/off switches, shared between the ESP32 and the FPGA</span></span>
<div class="fpga-actions">
<span id="fpga-live" class="live"><i></i><span id="fpga-live-txt">MANUAL</span></span>
<button id="btn-fpga-read" class="btn" type="button" title="Read all 8 registers from the FPGA once"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg>Read FPGA</button>
<button id="btn-fpga-poll" class="btn" type="button" title="Keep refreshing the registers every 600 ms so you can watch the FPGA change them"><svg class="ic" aria-hidden="true"><use href="#i-refresh"/></svg>Auto Poll</button>
<button id="btn-fpga-help" class="btn" type="button" title="New to FPGAs? Read a 1-minute explanation"><svg class="ic" aria-hidden="true"><use href="#i-help"/></svg>What is this?</button>
</div>
</div>
<div id="fpga-body">
<div class="reg-cards" id="fpga-regs"></div>
<div id="reg-editor">
<span class="ed-label">Write value to</span>
<select id="poke-reg" title="Which register to write (0 to 7)"><option value="0">REG 0</option><option value="1">REG 1</option><option value="2">REG 2</option><option value="3">REG 3</option><option value="4">REG 4</option><option value="5">REG 5</option><option value="6">REG 6</option><option value="7">REG 7</option></select>
<input id="poke-val" type="text" value="0xA5" spellcheck="false" placeholder="0xA5, 165 or 0b10100101" title="Byte to write: hex (0xA5), decimal (165) or binary (0b10100101), range 0 to 255">
<span id="poke-preview">= 165 = 10100101</span>
<button id="btn-fpga-poke" class="btn btn-agent" type="button" title="Send this byte to the selected register over SPI"><svg class="ic" aria-hidden="true"><use href="#i-pencil"/></svg>Write</button>
<span class="ed-sep"></span>
<span class="ed-label">Quick:</span>
<span id="reg-quick">
<button class="chip-btn" type="button" data-q="0x00" title="Turn every bit OFF">0x00</button>
<button class="chip-btn" type="button" data-q="0xFF" title="Turn every bit ON">0xFF</button>
<button class="chip-btn" type="button" data-q="0xAA" title="Alternating bits 10101010">0xAA</button>
<button class="chip-btn" type="button" data-q="0x55" title="Alternating bits 01010101">0x55</button>
<button class="chip-btn" type="button" data-q="inv" title="Flip every bit of the selected register">Invert</button>
<button class="chip-btn" type="button" data-q="shl" title="Shift bits one place left">&lt;&lt; Shift</button>
<button class="chip-btn" type="button" data-q="shr" title="Shift bits one place right">Shift &gt;&gt;</button>
</span>
</div>
<div id="fpga-tip"></div>
</div>
</div>
</section>
</main>

<div id="toast" role="status" aria-live="polite"></div>

<div id="modal-bg">
<div id="modal-box">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:10px;">
<strong id="modal-title">LittleFS Saved Sketches</strong>
<button id="btn-modal-close" class="btn" type="button">Close</button>
</div>
<div id="modal-content" style="font-size:12px; line-height:1.5;"></div>
</div>
</div>

<script>
    (function() {
      const codeEl = document.getElementById('py-code');
      const hlEl = document.getElementById('py-highlight');
      const gutterEl = document.getElementById('gutter');
      const cursorEl = document.getElementById('cursor-info');
      const outEl = document.getElementById('py-out');
      const varsEl = document.getElementById('vars-body');
      const lintEl = document.getElementById('lint-bar');
      const fpgaRegsEl = document.getElementById('fpga-regs');
      const pokeRegEl = document.getElementById('poke-reg');
      const pokeValEl = document.getElementById('poke-val');
      const pollBtnEl = document.getElementById('btn-fpga-poll');
      const copyCodeBtnEl = document.getElementById('btn-copy-code');
      const copyOutBtnEl = document.getElementById('btn-copy-out');
      const inRow = document.getElementById('input-row');
      const stdinEl = document.getElementById('py-stdin');
      const promptTxt = document.getElementById('prompt-txt');
      const stateEl = document.getElementById('run-state');
      const statsEl = document.getElementById('run-stats');
      const netEl = document.getElementById('net-info');
      const linkEl = document.getElementById('ws-status');
      const tabbarEl = document.getElementById('tabbar');
      const activeLbl = document.getElementById('active-file-label');
      const sampleSel = document.getElementById('samples');
      const modalBg = document.getElementById('modal-bg');
      const modalTitle = document.getElementById('modal-title');
      const modalContent = document.getElementById('modal-content');

      const agentPromptEl = document.getElementById('agent-prompt');
      const agentStatusEl = document.getElementById('agent-status');
      const slotPinEl = document.getElementById('slot-pin');
      const slotInPinEl = document.getElementById('slot-inpin');
      const slotAuxPinEl = document.getElementById('slot-auxpin');
      const slotSdaEl = document.getElementById('slot-sda');
      const slotSclEl = document.getElementById('slot-scl');
      const slotRegEl = document.getElementById('slot-reg');
      const slotValEl = document.getElementById('slot-val');
      const slotCntEl = document.getElementById('slot-cnt');
      const catSelectIds = ['cat-gpio', 'cat-sensors', 'cat-ext', 'cat-fpga', 'cat-net', 'cat-ir', 'cat-auto'];

      let ws = null;
      let reconnectTimer = null;
      let pollTimer = null;
      let runStartMs = 0;
      let outLineCount = 0;
      let errorLine = 0;
      let lintLines = new Set();
      let activeTab = 'main.py';
      let lastSelectedIntent = '';

      
      const TAB_NAMES = ['build', 'fpga'];
      const toastEl = document.getElementById('toast');
      let toastTimer = null;
      const toast = (msg, bad) => {
        toastEl.textContent = msg;
        toastEl.className = 'show' + (bad ? ' bad' : '');
        if (toastTimer) clearTimeout(toastTimer);
        toastTimer = setTimeout(() => { toastEl.className = ''; }, 2000);
      };
      const switchTab = (name, anchorId) => {
        if (TAB_NAMES.indexOf(name) < 0) return;
        TAB_NAMES.forEach((n) => {
          const on = (n === name);
          document.getElementById('pane-' + n).classList.toggle('active', on);
          const t = document.getElementById('mtab-' + n);
          t.classList.toggle('active', on);
          t.setAttribute('aria-selected', on ? 'true' : 'false');
          t.tabIndex = on ? 0 : -1;
        });
        if (name === 'build') { renderEditor(); syncScroll(); outEl.scrollTop = outEl.scrollHeight; }
        
        if (name === 'fpga' && ws && ws.readyState === WebSocket.OPEN) { ws.send('FPGA::'); }

      };

      const copyTextToClipboard = (text, btn, defaultLabel) => {
        const origHtml = btn ? btn.innerHTML : '';
        const markCopied = () => {
          if (!btn) return;
          btn.textContent = 'Copied!';
          btn.classList.add('active-tog');
          setTimeout(() => {
            btn.innerHTML = origHtml;
            btn.classList.remove('active-tog');
          }, 1200);
        };
        if (navigator.clipboard && navigator.clipboard.writeText) {
          navigator.clipboard.writeText(text).then(markCopied).catch(() => {
            const ta = document.createElement('textarea');
            ta.value = text;
            document.body.appendChild(ta);
            ta.select();
            try { document.execCommand('copy'); } catch (_) {}
            ta.remove();
            markCopied();
          });
        } else {
          const ta = document.createElement('textarea');
          ta.value = text;
          document.body.appendChild(ta);
          ta.select();
          try { document.execCommand('copy'); } catch (_) {}
          ta.remove();
          markCopied();
        }
      };

      copyCodeBtnEl.addEventListener('click', () => {
        copyTextToClipboard(codeEl.value, copyCodeBtnEl, 'Copy Code');
      });
      copyOutBtnEl.addEventListener('click', () => {
        copyTextToClipboard(outEl.textContent || '', copyOutBtnEl, 'Copy Output');
      });

      const tabs = {
        'main.py': [
          '# Shrike-Fi OLED + FPGA telemetry sketch with explicit SDA/SCL pins',
          'i2c_addr = 0x3C       # CHANGE THIS to your OLED I2C address (0x3C or 0x3D)',
          'sda_pin = 7         # CHANGE THIS to GPIO connected to OLED SDA',
          'scl_pin = 6         # CHANGE THIS to GPIO connected to OLED SCL',
          'ok = oled.init(i2c_addr, sda_pin, scl_pin)',
          'oled.clear()',
          'oled.rect(0, 0, 128, 64, 1)',
          'oled.text("SHRIKE-FI FPGA", 8, 8)',
          'oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 8, 24)',
          'oled.text(f"REG0: {hex(fpga.peek(0))}", 8, 40)',
          'oled.show()',
          'print("OLED ready:", ok, "SDA:", sda_pin, "SCL:", scl_pin, "Temp C:", sensor.temp_c())'
        ].join('\n'),
        'sensors_oled.py': [
          '# Poll temperature & digital sensor pin and update OLED continuously',
          'dig_pin = 4         # CHANGE THIS to your digital sensor/switch GPIO',
          'use_pullup = 0      # 1 for internal pull-up, 0 for plain input',
          'poll_count = 5      # CHANGE THIS to number of loop iterations',
          'poll_ms = 600       # CHANGE THIS to delay between readings (ms)',
          'oled_addr = 0x3C    # CHANGE THIS if OLED address is 0x3D',
          'sda_pin = 7         # CHANGE THIS to OLED SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to OLED SCL GPIO',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for i in range(poll_count):',
          '    t = sensor.temp_c()',
          '    pin_val = gpio.read(dig_pin, use_pullup)',
          '    oled.clear()',
          '    oled.text(f"SAMPLE #{i}", 2, 4)',
          '    oled.text(f"TEMP: {t} C", 2, 20)',
          '    oled.text(f"PIN{dig_pin}: {pin_val}", 2, 36)',
          '    oled.show()',
          '    print("Iter", i, "Temp:", t, "Pin", dig_pin, ":", pin_val)',
          '    time.sleep_ms(poll_ms)'
        ].join('\n'),
        'algos.py': [
          '# Recursive Fibonacci sketch running on ESP32-S3',
          'max_n = 10          # CHANGE THIS to compute more or fewer Fibonacci terms',
          'def fib(n):',
          '    if n <= 1:',
          '        return n',
          '    return fib(n - 1) + fib(n - 2)',
          'for i in range(max_n):',
          '    print(f"fib({i}) = {fib(i)}")'
        ].join('\n')
      };

      const SAMPLES = {
        wifi_connect_sta: [
          '# Connect Shrike-Fi STA to Wi-Fi AP, inspect IPs & scan nearby SSIDs',
          'ssid = "YOUR_WIFI_SSID"      # CHANGE THIS to your Wi-Fi SSID',
          'password = "YOUR_WIFI_PASS"  # CHANGE THIS to your Wi-Fi password',
          'ok = wifi.connect(ssid, password, 15000)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip(), "AP IP:", wifi.ip())',
          'aps = wifi.scan()',
          'print("Nearby Wi-Fi SSIDs:", aps)'
        ].join('\n'),
        wifi_http_get_live: [
          '# Connect STA to Wi-Fi, perform real HTTP GET with query params & extract JSON fields',
          'ssid = "YOUR_WIFI_SSID"      # CHANGE THIS to your Wi-Fi SSID',
          'password = "YOUR_WIFI_PASS"  # CHANGE THIS to your Wi-Fi password',
          'device_id = "shrike-fi-01"',
          'ok = wifi.connect(ssid, password, 15000)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip())',
          'if ok:',
          '    temp_val = round(sensor.temp_c(), 1)',
          '    url = f"http://httpbin.org/get?device={device_id}&temp={temp_val}"',
          '    body = http.get(url)',
          '    print("GET bytes:", len(body))',
          '    print("Origin IP:", json.get(body, "origin"))',
          '    print("URL echoed:", json.get(body, "url"))'
        ].join('\n'),
        wifi_http_post_live: [
          '# Connect STA to Wi-Fi, POST live sensor/FPGA telemetry over HTTP & inspect response',
          'ssid = "YOUR_WIFI_SSID"      # CHANGE THIS to your Wi-Fi SSID',
          'password = "YOUR_WIFI_PASS"  # CHANGE THIS to your Wi-Fi password',
          'ok = wifi.connect(ssid, password)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip())',
          'if ok:',
          '    temp_c = round(sensor.temp_c(), 1)',
          '    reg0 = fpga.peek(0)',
          '    payload = "device=shrike-fi&ip=" + wifi.sta_ip() + "&temp_c=" + str(temp_c) + "&reg0=" + str(reg0)',
          '    resp = http.post("http://httpbin.org/post", payload)',
          '    print("POST bytes:", len(resp))',
          '    print("Form data echoed:", json.get(resp, "form"))',
          '    print("Origin IP:", json.get(resp, "origin"))'
        ].join('\n'),
        wifi_net_check: [
          '# Print AP IP, STA IP, connected AP client count & scanned Wi-Fi networks',
          'print("AP IP:", wifi.ip(), "STA IP:", wifi.sta_ip(), "AP Clients:", wifi.clients())',
          'ssids = wifi.scan()',
          'print("Scanned SSIDs:", ssids)'
        ].join('\n'),
        ir_atomberg_fan: [
          '# IR Blaster for Atomberg BLDC Fan (38 kHz modulated bursts on ir_pin)',
          'ir_pin = 21         # CHANGE THIS to GPIO driving IR LED via NPN/MOSFET + resistor',
          'cmd = "SPEED_3"     # Options: POWER, SPEED_1, SPEED_2, SPEED_3, SPEED_4, SPEED_5, BOOST, SLEEP',
          'fan_codes = {',
          '    "POWER":   0xE31C0001,',
          '    "SPEED_1": 0xE31C0011,',
          '    "SPEED_2": 0xE31C0012,',
          '    "SPEED_3": 0xE31C0013,',
          '    "SPEED_4": 0xE31C0014,',
          '    "SPEED_5": 0xE31C0015,',
          '    "BOOST":   0xE31C0021,',
          '    "SLEEP":   0xE31C0031',
          '}',
          'def burst_38k(pin, cycles):',
          '    pwm.write(pin, 128, 38000)',
          '    ms = cycles // 38',
          '    if ms < 1:',
          '        ms = 1',
          '    time.sleep_ms(ms)',
          '    pwm.write(pin, 0, 38000)',
          'def send_ir_frame(pin, code_word):',
          '    burst_38k(pin, 340)',
          '    time.sleep_ms(4)',
          '    for bit_idx in range(32):',
          '        bit = (code_word >> (31 - bit_idx)) & 1',
          '        burst_38k(pin, 22)',
          '        if bit == 1:',
          '            time.sleep_ms(2)',
          '        else:',
          '            time.sleep_ms(1)',
          '    burst_38k(pin, 22)',
          '    gpio.write(pin, 0)',
          'code_val = fan_codes[cmd] if cmd in fan_codes else 0xE31C0001',
          'print(f"Sending Atomberg IR cmd={cmd} hex={hex(code_val)} on pin {ir_pin}")',
          'send_ir_frame(ir_pin, code_val)',
          'time.sleep_ms(80)',
          'send_ir_frame(ir_pin, code_val)',
          'print("Atomberg IR transmission complete")'
        ].join('\n'),
        ir_ac_controller: [
          '# IR Blaster for Split AC (38 kHz bursts + mirror command byte to FPGA reg 2)',
          'ir_pin = 21         # CHANGE THIS to IR emitter GPIO pin',
          'ac_power = 1        # 1 = ON, 0 = OFF',
          'temp_c = 24         # Target AC temperature (16..30 C)',
          'swing_on = 1        # 1 = Swing ON, 0 = Swing OFF',
          'ac_byte = ((ac_power & 1) << 7) | ((swing_on & 1) << 6) | (temp_c & 0x3F)',
          'def send_ac_pulse(pin, mark_ms, space_ms):',
          '    pwm.write(pin, 128, 38000)',
          '    time.sleep_ms(mark_ms)',
          '    pwm.write(pin, 0, 38000)',
          '    time.sleep_ms(space_ms)',
          'print(f"AC power={ac_power} temp={temp_c}C swing={swing_on} byte={hex(ac_byte)}")',
          'send_ac_pulse(ir_pin, 9, 4)',
          'for b in range(8):',
          '    bit = (ac_byte >> (7 - b)) & 1',
          '    if bit == 1:',
          '        send_ac_pulse(ir_pin, 1, 2)',
          '    else:',
          '        send_ac_pulse(ir_pin, 1, 1)',
          'send_ac_pulse(ir_pin, 1, 20)',
          'gpio.write(ir_pin, 0)',
          'fpga.poke(2, ac_byte)',
          'print("AC IR frame sent & mirrored to FPGA reg 2:", hex(fpga.peek(2)))'
        ].join('\n'),
        oled_radar_ping: [
          '# Ultrasonic/pulse sweep bar & status logger on OLED (SDA=7, SCL=6)',
          'trig_pin = 5',
          'echo_pin = 4',
          'sda_pin = 7',
          'scl_pin = 6',
          'steps = 10',
          'oled.init(0x3C, sda_pin, scl_pin)',
          'for s in range(steps):',
          '    gpio.write(trig_pin, 0)',
          '    time.sleep_ms(2)',
          '    gpio.write(trig_pin, 1)',
          '    time.sleep_ms(5)',
          '    gpio.write(trig_pin, 0)',
          '    t0 = time.ticks_ms()',
          '    state = gpio.read(echo_pin, 0)',
          '    dt = time.ticks_ms() - t0',
          '    bar_w = ((s + 1) * 110) // steps',
          '    oled.clear()',
          '    oled.text(f"PING #{s+1}/{steps} E:{state}", 4, 4)',
          '    oled.text(f"DT:{dt}ms T:{round(sensor.temp_c(),1)}C", 4, 18)',
          '    oled.rect(4, 34, 120, 14, 1)',
          '    for x in range(bar_w):',
          '        for y in range(37, 45):',
          '            oled.pixel(8 + x, y, 1)',
          '    oled.show()',
          '    print(f"Ping #{s+1}: echo={state} dt={dt}ms")',
          '    time.sleep_ms(160)'
        ].join('\n'),
        fpga_pwm_servo_gen: [
          '# Drive FPGA register 1 with duty values, read back bits & show on OLED',
          'reg_idx = 1',
          'sda_pin = 7',
          'scl_pin = 6',
          'duties = [0x10, 0x40, 0x80, 0xC0, 0xFF, 0x40, 0x00]',
          'oled.init(0x3C, sda_pin, scl_pin)',
          'for d in duties:',
          '    rb = fpga.poke(reg_idx, d)',
          '    oled.clear()',
          '    oled.text(f"FPGA REG {reg_idx} PWM", 4, 6)',
          '    oled.text(f"HEX: {hex(rb)}", 4, 22)',
          '    oled.text(f"BIN: {bin(rb)}", 4, 38)',
          '    oled.show()',
          '    print(f"Duty reg {reg_idx}: {hex(rb)} ({bin(rb)})")',
          '    time.sleep_ms(180)'
        ].join('\n'),
        gpio_control_all: [
          '# Pin-aware GPIO, pull-up & FPGA control sketch',
          'led_pin = 21        # CHANGE THIS to your LED output GPIO',
          'aux_out_pin = 5     # CHANGE THIS to your secondary output GPIO (LED/relay/buzzer)',
          'ctrl_in_pin = 4     # CHANGE THIS to your control input GPIO (button/sensor)',
          'use_pullup = 1      # 1 for internal pull-up (button to GND), 0 for plain input',
          'active_low = 1      # 1 when active reads 0, 0 when active reads 1',
          'def is_active(pin):',
          '    raw = gpio.read(pin, use_pullup)',
          '    if active_low == 1:',
          '        return raw == 0',
          '    return raw == 1',
          'def soft_pwm(pin, duty_0_to_10, cycles):',
          '    if duty_0_to_10 < 0: duty_0_to_10 = 0',
          '    if duty_0_to_10 > 10: duty_0_to_10 = 10',
          '    for _ in range(cycles):',
          '        if duty_0_to_10 > 0:',
          '            gpio.write(pin, 1)',
          '            time.sleep_ms(duty_0_to_10)',
          '        if duty_0_to_10 < 10:',
          '            gpio.write(pin, 0)',
          '            time.sleep_ms(10 - duty_0_to_10)',
          'for step in range(6):',
          '    active = is_active(ctrl_in_pin)',
          '    if active:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(aux_out_pin, 1)',
          '        fpga.poke(0, 0xFF)',
          '        print(f"Step {step} -> ACTIVE on pin {ctrl_in_pin}")',
          '    else:',
          '        soft_pwm(led_pin, 4, 8)',
          '        gpio.write(aux_out_pin, 0)',
          '        fpga.poke(0, step)',
          '        print(f"Step {step} -> IDLE reg0={step}")',
          '    time.sleep_ms(150)',
          'gpio.write(led_pin, 0)',
          'gpio.write(aux_out_pin, 0)',
          'print("Done. Chip temp C:", sensor.temp_c())'
        ].join('\n'),
        pwm_led_dimmer: [
          '# Hardware PWM (LEDC) sweep on a configurable GPIO pin',
          'pwm_pin = 21        # CHANGE THIS to your PWM-capable output GPIO',
          'freq_hz = 1000      # CHANGE THIS to PWM frequency in Hz (e.g. 50 for servo, 1000 for LED)',
          'step_ms = 80        # CHANGE THIS to delay between duty steps (ms)',
          'for duty in [0, 64, 128, 192, 255, 64, 0]:',
          '    pwm.write(pwm_pin, duty, freq_hz)',
          '    print(f"Pin {pwm_pin} PWM duty={duty} @ {freq_hz}Hz")',
          '    time.sleep_ms(step_ms)',
          'pwm.write(pwm_pin, 0, freq_hz)'
        ].join('\n'),
        adc_i2c_probe: [
          '# Probe an ADC pin and scan I2C addresses on explicit SDA/SCL pins',
          'adc_pin = 1         # CHANGE THIS to an ADC-capable GPIO pin',
          'sda_pin = 7         # CHANGE THIS to your I2C SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to your I2C SCL GPIO',
          'raw_adc = adc.read(adc_pin)',
          'found = i2c.scan(sda_pin, scl_pin)',
          'print(f"ADC pin {adc_pin} reading: {raw_adc}")',
          'print("I2C devices found (dec):", found)'
        ].join('\n'),
        oled_hello: tabs['main.py'],
        temp_oled: tabs['sensors_oled.py'],
        sensor_alert: [
          '# Pin-aware sensor alert driving an indicator LED and alarm output pin',
          'sensor_pin = 6      # CHANGE THIS to your sensor/switch input GPIO',
          'use_pullup = 0      # 1 for internal pull-up, 0 for plain input',
          'trigger_val = 1     # CHANGE THIS to 0 if sensor triggers by pulling LOW',
          'alert_pin = 5       # CHANGE THIS to your buzzer/alarm output GPIO',
          'led_pin = 21        # CHANGE THIS to your status LED GPIO',
          'ticks = 12',
          'alert_ms = 150',
          'step_ms = 200',
          'for tick in range(ticks):',
          '    trig = gpio.read(sensor_pin, use_pullup)',
          '    if trig == trigger_val:',
          '        gpio.write(led_pin, 1)',
          '        gpio.write(alert_pin, 1)',
          '        print("ALARM at tick", tick, "on pin", sensor_pin)',
          '        time.sleep_ms(alert_ms)',
          '        gpio.write(alert_pin, 0)',
          '    else:',
          '        gpio.write(led_pin, 0)',
          '        gpio.write(alert_pin, 0)',
          '        print("Normal at tick", tick)',
          '    time.sleep_ms(step_ms)',
          'gpio.write(led_pin, 0)',
          'gpio.write(alert_pin, 0)'
        ].join('\n'),
        btn_oled: [
          '# Pin-aware button reader showing live state on OLED (SDA/SCL configurable)',
          'btn_pin = 4         # CHANGE THIS to your button input GPIO',
          'use_pullup = 1      # 1 for button-to-GND, 0 for external pull-up/down',
          'pressed_val = 0     # CHANGE THIS to 1 if button reads HIGH when pressed',
          'oled_addr = 0x3C',
          'sda_pin = 7',
          'scl_pin = 6',
          'samples = 15',
          'wait_ms = 150',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for step in range(samples):',
          '    b = gpio.read(btn_pin, use_pullup)',
          '    oled.clear()',
          '    oled.text(f"BTN PIN {btn_pin}", 4, 6)',
          '    if b == pressed_val:',
          '        oled.text("STATE: PRESSED", 4, 26)',
          '    else:',
          '        oled.text("STATE: RELEASED", 4, 26)',
          '    oled.show()',
          '    time.sleep_ms(wait_ms)'
        ].join('\n'),
        led_blink: [
          '# Blink a single LED on any pin you specify',
          'led_pin = 21',
          'blinks = 6',
          'on_ms = 140',
          'off_ms = 140',
          'for step in range(blinks):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(off_ms)',
          '    print("Blink step:", step, "on pin", led_pin)'
        ].join('\n'),
        led_sos: [
          '# Send Morse code SOS (... --- ...) on a configurable LED pin',
          'led_pin = 21',
          'dot_ms = 120',
          'dash_ms = 360',
          'gap_ms = 120',
          'word_gap_ms = 240',
          'def pulse(ms):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(gap_ms)',
          'for _ in range(3): pulse(dot_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dash_ms)',
          'time.sleep_ms(word_gap_ms)',
          'for _ in range(3): pulse(dot_ms)',
          'print("SOS sent on pin", led_pin)'
        ].join('\n'),
        buzzer_active: [
          '# Active buzzer beep pattern on a configurable GPIO pin',
          'buzz_pin = 5',
          'beeps = 4',
          'on_ms = 100',
          'pause_ms = 150',
          'for i in range(beeps):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(on_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(pause_ms)',
          '    print("Beep", i + 1, "on pin", buzz_pin)'
        ].join('\n'),
        buzzer_tone: [
          '# Passive buzzer square-wave tone on a configurable GPIO pin',
          'buzz_pin = 5',
          'half_period_ms = 2',
          'cycles = 80',
          'for _ in range(cycles):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(half_period_ms)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(half_period_ms)',
          'print("Tone finished on pin", buzz_pin)'
        ].join('\n'),
        led_bar_chaser: [
          '# Chase across a list of custom LED pins defined in Python',
          'led_pins = [21, 5, 4]',
          'step_ms = 160',
          'rounds = 3',
          'for r in range(rounds):',
          '    for p in led_pins:',
          '        gpio.write(p, 1)',
          '        time.sleep_ms(step_ms)',
          '        gpio.write(p, 0)',
          '    print("Completed chase round", r + 1)'
        ].join('\n'),
        dual_button_counter: [
          '# Two-button counter (Up pin & Down pin) displayed on OLED',
          'up_pin = 4',
          'down_pin = 5',
          'use_pullup = 1',
          'active_state = 0',
          'oled_addr = 0x3C',
          'sda_pin = 7',
          'scl_pin = 6',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'count = 0',
          'for _ in range(25):',
          '    if gpio.read(up_pin, use_pullup) == active_state:',
          '        count += 1',
          '    if gpio.read(down_pin, use_pullup) == active_state:',
          '        count -= 1',
          '    oled.clear()',
          '    oled.text(f"UP:{up_pin} DN:{down_pin}", 2, 6)',
          '    oled.text(f"COUNT: {count}", 2, 26)',
          '    oled.show()',
          '    time.sleep_ms(140)'
        ].join('\n'),
        fpga_sweep: [
          '# Sweep test values across FPGA registers 0..7 over SPI and print hex + binary',
          'reg_count = 8',
          'fpga.sweep()',
          'for reg in range(reg_count):',
          '    val = fpga.peek(reg)',
          '    print(f"REG {reg}: {hex(val)} ({bin(val)})")'
        ].join('\n'),
        fpga_bits: [
          '# Bulk-write FPGA registers and toggle individual bitmasks',
          'start_reg = 0',
          'vals = [0x01, 0x02, 0x04, 0x08]',
          'fpga.write_regs(vals, start_reg)',
          'v = fpga.set_bits(start_reg, 0x80)',
          'print("After set_bits 0x80:", hex(v), bin(v))',
          'v = fpga.clear_bits(start_reg, 0x01)',
          'print("After clear_bits 0x01:", hex(v), bin(v))'
        ].join('\n'),
        fpga_gpio_bridge: [
          '# Bridge a physical input pin into FPGA register bit 0 and display on OLED',
          'in_pin = 4',
          'use_pullup = 1',
          'fpga_reg = 1',
          'oled_addr = 0x3C',
          'sda_pin = 7',
          'scl_pin = 6',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for i in range(10):',
          '    bit = gpio.read(in_pin, use_pullup) & 1',
          '    if bit == 1:',
          '        reg_val = fpga.set_bits(fpga_reg, 0x01)',
          '    else:',
          '        reg_val = fpga.clear_bits(fpga_reg, 0x01)',
          '    oled.clear()',
          '    oled.text(f"PIN {in_pin} -> REG {fpga_reg}", 2, 8)',
          '    oled.text(f"VAL: {hex(reg_val)}", 2, 26)',
          '    oled.show()',
          '    time.sleep_ms(180)'
        ].join('\n'),
        fib: tabs['algos.py'],
        fizz: [
          '# FizzBuzz & list mutation sketch',
          'limit = 21',
          'nums = []',
          'for n in range(1, limit):',
          '    if n % 15 == 0: nums.append("FizzBuzz")',
          '    elif n % 3 == 0: nums.append("Fizz")',
          '    elif n % 5 == 0: nums.append("Buzz")',
          '    else: nums.append(n)',
          'print(nums)'
        ].join('\n'),
        dict: [
          '# Dictionary lookup & string methods sketch',
          'scores = {"alice": 92, "bob": 85}',
          'scores["dana"] = 90',
          'for name in scores:',
          '    print(name.upper(), "->", scores[name])'
        ].join('\n'),
        oled_bar_graph: [
          '# Draw a live bar graph on OLED from an ADC pin (pin-explicit)',
          'adc_pin = 1',
          'oled_addr = 0x3C',
          'sda_pin = 7',
          'scl_pin = 6',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for step in range(12):',
          '    raw = adc.read(adc_pin)',
          '    bar_w = (raw * 112) // 4095',
          '    oled.clear()',
          '    oled.text(f"ADC PIN {adc_pin}: {raw}", 4, 6)',
          '    oled.rect(4, 22, 120, 18, 1)',
          '    for x in range(bar_w):',
          '        for y in range(25, 37):',
          '            oled.pixel(8 + x, y, 1)',
          '    oled.text(f"STEP {step + 1}/12", 4, 48)',
          '    oled.show()',
          '    time.sleep_ms(150)'
        ].join('\n'),
        fpga_pattern_seq: [
          '# Step through a byte pattern list into FPGA reg 0 & mirror on OLED',
          'fpga_reg = 0',
          'pattern = [0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF]',
          'oled_addr = 0x3C',
          'sda_pin = 7',
          'scl_pin = 6',
          'oled.init(oled_addr, sda_pin, scl_pin)',
          'for b in pattern:',
          '    fpga.poke(fpga_reg, b)',
          '    rb = fpga.peek(fpga_reg)',
          '    oled.clear()',
          '    oled.text(f"FPGA REG {fpga_reg}", 4, 8)',
          '    oled.text(f"HEX: {hex(rb)}", 4, 24)',
          '    oled.text(f"BIN: {bin(rb)}", 4, 40)',
          '    oled.show()',
          '    print(f"Wrote {hex(b)} -> Read {hex(rb)} ({bin(rb)})")',
          '    time.sleep_ms(220)'
        ].join('\n')
      };

      const INTENT_TRAINING_PROMPTS = {
        gpio_blink: 'blink led on out pin 21 5 times',
        gpio_pulse_pattern: 'pulse actuator on out pin 5 4 times',
        pwm_servo_led: 'set pwm on out pin 21 duty 160',
        buzzer_square: 'play passive buzzer tone on out pin 5 for 60 cycles',
        ultrasonic_ping: 'read ultrasonic trig pin 5 echo pin 4 for 5 samples',
        ir_obstacle: 'read ir obstacle sensor on in pin 4 for 8 samples',
        pir_motion: 'read pir motion sensor on in pin 6 for 10 samples',
        adc_analog_read: 'read adc sensor on in pin 1 for 6 samples',
        chip_temp_read: 'read esp32 chip temperature',
        oled_telemetry: 'show temp and fpga reg 0 on oled sda 7 scl 6',
        oled_bar: 'draw adc bar on oled from in pin 1 sda 7 scl 6',
        i2c_bus_scan: 'scan i2c bus on sda 7 scl 6',
        ext_pin_trigger: 'pulse trigger pin 21 for 3 shots',
        fpga_poke_reg: 'poke 0xA5 to fpga reg 0',
        fpga_bitmask: 'set and clear bitmask 0x80 on fpga reg 0',
        fpga_seq_sweep: 'run byte sequencer on fpga reg 1',
        wifi_status_scan: 'scan wifi ssids and print ip',
        wifi_connect_sta: 'connect ssid YOUR_WIFI_SSID pass YOUR_WIFI_PASS',
        http_get_live: 'http get http://httpbin.org/get',
        http_post_live: 'http post http://httpbin.org/post',
        ir_atomberg_fan_cmd: 'send ir atomberg fan speed 3 on out pin 21',
        ir_ac_cmd: 'send ir ac cool 24c on out pin 21',
        chain_ir_alarm_oled: 'read ir obstacle sensor on in pin 4 then pulse actuator on out pin 5 then show temp and fpga reg 0 on oled sda 7 scl 6',
        chain_us_fpga_oled: 'read ultrasonic trig pin 5 echo pin 4 then poke 0x55 to fpga reg 1 then show temp and fpga reg 1 on oled sda 7 scl 6',
        chain_wifi_post_oled: 'connect ssid YOUR_WIFI_SSID pass YOUR_WIFI_PASS then http post http://httpbin.org/post then show temp and fpga reg 0 on oled sda 7 scl 6',
        chain_temp_ac_fpga: 'read esp32 chip temperature then send ir ac cool 24c on out pin 21 then poke 0x98 to fpga reg 2'
      };

      const parsePromptOverrides = (rawPrompt) => {
        const p = String(rawPrompt || '').toLowerCase();
        const trigM   = p.match(/\btrig(?:ger)?\s*pin\s+(\d+)\b/);
        const echoM   = p.match(/\becho\s*pin\s+(\d+)\b/);
        const outPinM = p.match(/\b(?:led|pwm|out|output|buzz|buzzer|relay|ir)?\s*pin\s+(\d+)\b/);
        const inPinM  = p.match(/\b(?:in|input|btn|button|sensor|adc|ir|pir)\s*pin\s+(\d+)\b/);
        const sdaM    = p.match(/\bsda\s+(\d+)\b/);
        const sclM    = p.match(/\bscl\s+(\d+)\b/);
        const regM    = p.match(/\breg(?:ister)?\s+(0x[0-9a-f]+|\d+)\b/);
        const hexM    = p.match(/\b(0x[0-9a-f]+)\b/);
        const valM    = p.match(/\b(?:val|value|poke|write|mask|duty|speed)\s+(0x[0-9a-f]+|\d+)\b/);
        const cntM    = p.match(/\b(\d+)\s*(?:times|blinks|steps|samples|loops|cycles|shots)\b/);

        if (trigM)   slotAuxPinEl.value = trigM[1];
        if (echoM)   slotInPinEl.value = echoM[1];
        if (outPinM) slotPinEl.value = outPinM[1];
        if (inPinM)  slotInPinEl.value = inPinM[1];
        if (sdaM)    slotSdaEl.value = sdaM[1];
        if (sclM)    slotSclEl.value = sclM[1];
        if (regM)    slotRegEl.value = regM[1];
        if (valM)    slotValEl.value = valM[1];
        else if (hexM) slotValEl.value = hexM[1];
        if (cntM)    slotCntEl.value = cntM[1];
      };

      const detectStepIntent = (stepText) => {
        const p = String(stepText || '').toLowerCase();
        if (p.includes('atomberg') || (p.includes('ir') && p.includes('fan'))) return 'ir_atomberg_fan_cmd';
        if (p.includes('ac') && (p.includes('ir') || p.includes('cool') || p.includes('24c') || p.includes('swing'))) return 'ir_ac_cmd';
        if (p.includes('ultrasonic') || p.includes('echo') || p.includes('trig')) return 'ultrasonic_ping';
        if (p.includes('pir') || p.includes('motion')) return 'pir_motion';
        if (p.includes('ir') || p.includes('obstacle') || p.includes('line')) return 'ir_obstacle';
        if (p.includes('trigger') || p.includes('shot')) return 'ext_pin_trigger';
        if (p.includes('post')) return 'http_post_live';
        if (p.includes('get') || p.includes('json') || p.includes('http')) return 'http_get_live';
        if (p.includes('temp') || p.includes('temperature')) return 'chip_temp_read';
        if (p.includes('wifi') && (p.includes('connect') || p.includes('ssid') || p.includes('pass'))) return 'wifi_connect_sta';
        if (p.includes('wifi') || p.includes('ip') || p.includes('scan')) {
          if (p.includes('i2c')) return 'i2c_bus_scan';
          return 'wifi_status_scan';
        }
        if (p.includes('i2c')) return 'i2c_bus_scan';
        if (p.includes('tone') || p.includes('square')) return 'buzzer_square';
        if (p.includes('pulse') || p.includes('alarm') || p.includes('relay') || p.includes('buzzer')) return 'gpio_pulse_pattern';
        if (p.includes('pwm') || p.includes('dim') || p.includes('servo')) return 'pwm_servo_led';
        if (p.includes('bar')) return 'oled_bar';
        if (p.includes('adc') || p.includes('analog') || p.includes('pot')) return 'adc_analog_read';
        if (p.includes('seq') || p.includes('pattern') || p.includes('sweep')) return 'fpga_seq_sweep';
        if (p.includes('mask') || p.includes('bit') || p.includes('set_bits') || p.includes('clear_bits')) return 'fpga_bitmask';
        if (p.includes('fpga') || p.includes('poke') || p.includes('reg')) return 'fpga_poke_reg';
        if (p.includes('oled') || p.includes('display')) return 'oled_telemetry';
        return 'gpio_blink';
      };

      const splitChainedSteps = (rawPrompt) => {
        const cleaned = String(rawPrompt || '').trim();
        if (!cleaned) return [];
        return cleaned
          .split(/\s*(?:\band\s+then\b|\bthen\b|->|;)\s*/i)
          .map((s) => s.trim())
          .filter(Boolean);
      };

      const renderSingleStepLines = (stepIntent, stepText, ctx) => {
        const { pin, inPin, auxPin, sda, scl, reg, val, cnt } = ctx;
        const lines = ['# --- Step (' + stepIntent + '): ' + stepText + ' ---'];

        const ssidMatch = String(stepText || '').match(/\bssid\s+([A-Za-z0-9_.-]+)\b/i);
        const passMatch = String(stepText || '').match(/\bpass(?:word)?\s+([^\s]+)\b/i);
        const urlMatch  = String(stepText || '').match(/\b(http:\/\/[^\s"']+)\b/i);
        const ssidVal = ssidMatch ? ssidMatch[1] : 'YOUR_WIFI_SSID';
        const passVal = passMatch ? passMatch[1] : 'YOUR_WIFI_PASS';
        const defaultGetUrl  = urlMatch ? urlMatch[1] : 'http://httpbin.org/get';
        const defaultPostUrl = urlMatch ? urlMatch[1] : 'http://httpbin.org/post';

        switch (stepIntent) {
          case 'gpio_blink':
            lines.push(
              'for _b in range(' + cnt + '):',
              '    gpio.write(' + pin + ', 1)',
              '    time.sleep_ms(140)',
              '    gpio.write(' + pin + ', 0)',
              '    time.sleep_ms(140)',
              'print("Blinked OUT ' + pin + ' x' + cnt + '")'
            );
            break;

          case 'gpio_pulse_pattern':
            lines.push(
              'for _p in range(' + cnt + '):',
              '    gpio.write(' + pin + ', 1)',
              '    time.sleep_ms(120)',
              '    gpio.write(' + pin + ', 0)',
              '    time.sleep_ms(180)',
              'print("Pulsed actuator pin ' + pin + ' x' + cnt + '")'
            );
            break;

          case 'pwm_servo_led':
            lines.push(
              'pwm.write(' + pin + ', ' + val + ', 1000)',
              'print("PWM OUT ' + pin + ' duty=' + val + '")',
              'time.sleep_ms(400)'
            );
            break;

          case 'buzzer_square':
            lines.push(
              'for _c in range(' + cnt + '):',
              '    gpio.write(' + pin + ', 1)',
              '    time.sleep_ms(2)',
              '    gpio.write(' + pin + ', 0)',
              '    time.sleep_ms(2)',
              'print("Played tone on pin ' + pin + '")'
            );
            break;

          case 'ultrasonic_ping':
            lines.push(
              'for _u in range(' + cnt + '):',
              '    gpio.write(' + auxPin + ', 0)',
              '    time.sleep_ms(2)',
              '    gpio.write(' + auxPin + ', 1)',
              '    time.sleep_ms(5)',
              '    gpio.write(' + auxPin + ', 0)',
              '    _t0 = time.ticks_ms()',
              '    _echo = gpio.read(' + inPin + ', 0)',
              '    _dt = time.ticks_ms() - _t0',
              '    print(f"US sample {_u}: trig=' + auxPin + ' echo=' + inPin + ' state={_echo} dt_ms={_dt}")',
              '    time.sleep_ms(120)'
            );
            break;

          case 'ir_obstacle':
            lines.push(
              'for _i in range(' + cnt + '):',
              '    _ir = gpio.read(' + inPin + ', 1)',
              '    print(f"IR pin ' + inPin + ' reading={_ir}")',
              '    time.sleep_ms(150)'
            );
            break;

          case 'pir_motion':
            lines.push(
              'for _m in range(' + cnt + '):',
              '    _mot = gpio.read(' + inPin + ', 0)',
              '    print(f"PIR pin ' + inPin + ' motion={_mot}")',
              '    time.sleep_ms(200)'
            );
            break;

          case 'adc_analog_read':
            lines.push(
              'for _a in range(' + cnt + '):',
              '    _raw = adc.read(' + inPin + ')',
              '    print(f"ADC pin ' + inPin + ' raw={_raw}")',
              '    time.sleep_ms(140)'
            );
            break;

          case 'chip_temp_read':
            lines.push(
              '_tc = sensor.temp_c()',
              'print("ESP32-S3 temp C:", _tc)'
            );
            break;

          case 'oled_telemetry':
            lines.push(
              'oled.init(0x3C, ' + sda + ', ' + scl + ')',
              'oled.clear()',
              'oled.rect(0, 0, 128, 64, 1)',
              'oled.text("SHRIKE-FI MAKER", 8, 8)',
              'oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 8, 24)',
              'oled.text(f"REG' + reg + ': {hex(fpga.peek(' + reg + '))}", 8, 40)',
              'oled.show()',
              'print("OLED updated (SDA=' + sda + ', SCL=' + scl + ')")'
            );
            break;

          case 'oled_bar':
            lines.push(
              'oled.init(0x3C, ' + sda + ', ' + scl + ')',
              '_raw = adc.read(' + inPin + ')',
              '_w = (_raw * 112) // 4095',
              'oled.clear()',
              'oled.text(f"ADC ' + inPin + ': {_raw}", 4, 6)',
              'oled.rect(4, 22, 120, 18, 1)',
              'for _x in range(_w):',
              '    for _y in range(25, 37):',
              '        oled.pixel(8 + _x, _y, 1)',
              'oled.show()',
              'print("OLED bar updated from ADC ' + inPin + ':", _raw)'
            );
            break;

          case 'i2c_bus_scan':
            lines.push(
              '_devs = i2c.scan(' + sda + ', ' + scl + ')',
              'print("I2C (' + sda + ',' + scl + ') devices:", _devs)'
            );
            break;

          case 'ext_pin_trigger':
            lines.push(
              'for _s in range(' + cnt + '):',
              '    gpio.write(' + pin + ', 1)',
              '    time.sleep_ms(80)',
              '    gpio.write(' + pin + ', 0)',
              '    print(f"Trigger pulse {_s + 1} on pin ' + pin + '")',
              '    time.sleep_ms(220)'
            );
            break;

          case 'fpga_poke_reg':
            lines.push(
              '_rb = fpga.poke(' + reg + ', ' + val + ')',
              'print(f"FPGA poke reg ' + reg + ' val ' + val + ' -> {hex(_rb)} ({bin(_rb)})")'
            );
            break;

          case 'fpga_bitmask':
            lines.push(
              '_m1 = fpga.set_bits(' + reg + ', ' + val + ')',
              'print("FPGA set_bits ->", hex(_m1), bin(_m1))',
              'time.sleep_ms(200)',
              '_m2 = fpga.clear_bits(' + reg + ', ' + val + ')',
              'print("FPGA clear_bits ->", hex(_m2), bin(_m2))'
            );
            break;

          case 'fpga_seq_sweep':
            lines.push(
              'for _b in [0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80]:',
              '    _sr = fpga.poke(' + reg + ', _b)',
              '    print(f"Seq reg ' + reg + ': {hex(_sr)} ({bin(_sr)})")',
              '    time.sleep_ms(140)'
            );
            break;

          case 'wifi_status_scan':
            lines.push(
              'print("AP IP:", wifi.ip(), "STA IP:", wifi.sta_ip(), "Clients:", wifi.clients())',
              '_ssids = wifi.scan()',
              'print("Wi-Fi SSIDs:", _ssids)'
            );
            break;

          case 'wifi_connect_sta':
            lines.push(
              '_ok = wifi.connect("' + ssidVal + '", "' + passVal + '")',
              'print("STA connected:", _ok, "STA IP:", wifi.sta_ip(), "AP IP:", wifi.ip())'
            );
            break;
          case 'http_get_live':
            lines.push(
              '_get_url = "' + defaultGetUrl + '?temp=" + str(round(sensor.temp_c(), 1)) + "&reg' + reg + '=" + str(fpga.peek(' + reg + '))',
              '_res = http.get(_get_url)',
              'print("GET bytes:", len(_res), "Origin:", json.get(_res, "origin"))'
            );
            break;

          case 'http_post_live':
            lines.push(
              '_post_body = "ip=" + wifi.sta_ip() + "&temp_c=" + str(round(sensor.temp_c(), 1)) + "&reg' + reg + '=" + str(fpga.peek(' + reg + '))',
              '_pres = http.post("' + defaultPostUrl + '", _post_body)',
              'print("POST bytes:", len(_pres), "Form:", json.get(_pres, "form"))'
            );
            break;
            
          case 'ir_atomberg_fan_cmd':
            lines.push(
              '_fan_frame = 0xE31C0013',
              'print("IR Atomberg fan frame", hex(_fan_frame), "on pin ' + pin + '")',
              'for _f in range(3):',
              '    pwm.write(' + pin + ', 128, 38000)',
              '    time.sleep_ms(12)',
              '    pwm.write(' + pin + ', 0, 38000)',
              '    time.sleep_ms(18)',
              'gpio.write(' + pin + ', 0)',
              'print("Atomberg IR command sent")'
            );
            break;

          case 'ir_ac_cmd':
            lines.push(
              '_ac_cmd_byte = 0x98',
              'print("IR AC frame", hex(_ac_cmd_byte), "on pin ' + pin + '")',
              'for _a in range(3):',
              '    pwm.write(' + pin + ', 128, 38000)',
              '    time.sleep_ms(14)',
              '    pwm.write(' + pin + ', 0, 38000)',
              '    time.sleep_ms(22)',
              'gpio.write(' + pin + ', 0)',
              'fpga.poke(' + reg + ', _ac_cmd_byte)',
              'print("AC IR command sent & logged to FPGA reg ' + reg + '")'
            );
            break;

          default:
            return renderSingleStepLines('gpio_blink', stepText, ctx);
        }
        return lines;
      };

      const buildSketchFromPrompt = (rawPrompt) => {
        parsePromptOverrides(rawPrompt);
        const ctx = {
          pin: slotPinEl.value.trim() || '21',
          inPin: slotInPinEl.value.trim() || '4',
          auxPin: slotAuxPinEl.value.trim() || '5',
          sda: slotSdaEl.value.trim() || '7',
          scl: slotSclEl.value.trim() || '6',
          reg: slotRegEl.value.trim() || '0',
          val: slotValEl.value.trim() || '0xA5',
          cnt: slotCntEl.value.trim() || '4'
        };

        const header = [
          '# Maker Edge Agent Sketch',
          '# Prompt: ' + (rawPrompt || lastSelectedIntent || 'blink led on out pin 21 4 times'),
          'out_pin = ' + ctx.pin + '         # CHANGE THIS to output GPIO (LED/buzzer/relay/IR)',
          'in_pin = ' + ctx.inPin + '           # CHANGE THIS to input GPIO (button/IR/PIR/ADC/echo)',
          'aux_pin = ' + ctx.auxPin + '          # CHANGE THIS to auxiliary GPIO (ultrasonic trig)',
          'sda_pin = ' + ctx.sda + '          # CHANGE THIS to I2C/OLED SDA GPIO',
          'scl_pin = ' + ctx.scl + '          # CHANGE THIS to I2C/OLED SCL GPIO',
          'fpga_reg = ' + ctx.reg + '         # CHANGE THIS to FPGA register (0..7)',
          'val_byte = ' + ctx.val + '       # CHANGE THIS to byte value/mask/PWM duty',
          'loops = ' + ctx.cnt + '           # CHANGE THIS to loop/sample count'
        ];

        const steps = splitChainedSteps(rawPrompt);
        if (steps.length === 0) {
          const fallbackIntent = lastSelectedIntent || 'gpio_blink';
          return header.concat(renderSingleStepLines(fallbackIntent, INTENT_TRAINING_PROMPTS[fallbackIntent] || fallbackIntent, ctx)).join('\n');
        }

        let body = [];
        steps.forEach((st, idx) => {
          const stIntent = (idx === 0 && lastSelectedIntent && steps.length === 1)
            ? lastSelectedIntent
            : detectStepIntent(st);
          body = body.concat(renderSingleStepLines(stIntent, st, ctx));
        });

        return header.concat(body).join('\n');
      };

      const applyAgentSketch = (andRun) => {
        const promptText = agentPromptEl.value.trim();
        const generated = buildSketchFromPrompt(promptText);
        const stepCount = Math.max(1, splitChainedSteps(promptText).length);
        agentStatusEl.textContent = 'Populated (' + stepCount + (stepCount > 1 ? ' chained steps)' : ' step)');
        codeEl.value = generated;
        renderEditor();
        if (andRun) runPy();
      };

      catSelectIds.forEach((selId) => {
        const sel = document.getElementById(selId);
        sel.addEventListener('change', () => {
          const chosen = sel.value;
          if (!chosen) return;
          catSelectIds.forEach((otherId) => {
            if (otherId !== selId) document.getElementById(otherId).value = '';
          });
          lastSelectedIntent = chosen;
          const trainingPrompt = INTENT_TRAINING_PROMPTS[chosen] || '';
          if (trainingPrompt) {
            agentPromptEl.value = trainingPrompt;
            parsePromptOverrides(trainingPrompt);
          }
          applyAgentSketch(false);
        });
      });

      document.getElementById('btn-agent-build').addEventListener('click', () => applyAgentSketch(false));
      document.getElementById('btn-agent-run').addEventListener('click', () => applyAgentSketch(true));
      agentPromptEl.addEventListener('keydown', (e) => {
        if (e.key === 'Enter' || e.keyCode === 13) {
          e.preventDefault();
          applyAgentSketch(false);
        }
      });

      const escHtml = (s) => String(s)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;');

      const tokenRegex = /(#[^\n]*)|(f?"(?:\\.|[^"\\])*"|f?'(?:\\.|[^'\\])*')|\b(def|return|if|elif|else|for|while|in|not|and|or|break|continue|pass|True|False|None)\b|\b(print|input|len|int|float|str|bool|list|dict|tuple|set|abs|round|sum|hex|bin|min|max|range)\b|\b(oled\.init|oled\.clear|oled\.text|oled\.pixel|oled\.rect|oled\.show|i2c\.scan|sensor\.temp_c|adc\.read|pwm\.write|fpga\.poke|fpga\.peek|fpga\.set_bits|fpga\.clear_bits|fpga\.write_regs|fpga\.sweep|gpio\.read|gpio\.write|wifi\.ip|wifi\.sta_ip|wifi\.clients|wifi\.connect|wifi\.scan|http\.get|http\.post|json\.get|time\.sleep|time\.sleep_ms|time\.ticks_ms)\b|\b(0x[0-9a-fA-F]+|0b[01]+|\d+(?:\.\d+)?)\b/g;

      const highlightLine = (line) => {
        let out = '';
        let last = 0;
        let m;
        tokenRegex.lastIndex = 0;
        while ((m = tokenRegex.exec(line)) !== null) {
          out += escHtml(line.slice(last, m.index));
          const tok = escHtml(m[0]);
          if (m[1])      out += '<span class="tok-com">' + tok + '</span>';
          else if (m[2]) out += '<span class="tok-str">' + tok + '</span>';
          else if (m[3]) out += '<span class="tok-kw">'  + tok + '</span>';
          else if (m[4]) out += '<span class="tok-bi">'  + tok + '</span>';
          else if (m[5]) out += '<span class="tok-hw">'  + tok + '</span>';
          else if (m[6]) out += '<span class="tok-num">' + tok + '</span>';
          last = tokenRegex.lastIndex;
        }
        out += escHtml(line.slice(last));
        return out || ' ';
      };

      const stripLineCommentQuoteSafe = (raw) => {
        let quote = '';
        let esc = false;
        for (let i = 0; i < raw.length; i++) {
          const ch = raw[i];
          if (esc) { esc = false; continue; }
          if (ch === '\\') { esc = true; continue; }
          if (quote) {
            if (ch === quote) quote = '';
            continue;
          }
          if (ch === '"' || ch === "'") {
            quote = ch;
          } else if (ch === '#') {
            return raw.slice(0, i);
          }
        }
        return raw;
      };

      const runLint = (text) => {
        const issues = [];
        const badLines = new Set();
        const lines = text.split('\n');
        let paren = 0, bracket = 0, brace = 0;
        let expectIndent = false;
        let prevIndent = 0;

        for (let i = 0; i < lines.length; i++) {
          const lnNo = i + 1;
          const raw = lines[i].replace(/\r$/, '');
          if (raw.indexOf('\t') >= 0) {
            issues.push('Ln ' + lnNo + ': Tab character found (use 4 spaces)');
            badLines.add(lnNo);
          }
          const stripped = stripLineCommentQuoteSafe(raw);
          const trimmed = stripped.trim();
          if (!trimmed) continue;

          const leadingSpaces = stripped.match(/^ */)[0].length;
          if (leadingSpaces % 4 !== 0) {
            issues.push('Ln ' + lnNo + ': Indentation is ' + leadingSpaces + ' spaces (expected multiple of 4)');
            badLines.add(lnNo);
          }
          if (expectIndent && leadingSpaces <= prevIndent) {
            issues.push('Ln ' + lnNo + ': Expected indented block after ":"');
            badLines.add(lnNo);
          }
          expectIndent = false;

          let inS = '', esc = false;
          for (let j = 0; j < stripped.length; j++) {
            const ch = stripped[j];
            if (esc) { esc = false; continue; }
            if (ch === '\\') { esc = true; continue; }
            if (inS) { if (ch === inS) inS = ''; continue; }
            if (ch === '"' || ch === "'") inS = ch;
            else if (ch === '(') paren++; else if (ch === ')') paren--;
            else if (ch === '[') bracket++; else if (ch === ']') bracket--;
            else if (ch === '{') brace++; else if (ch === '}') brace--;
          }
          if (inS) {
            issues.push('Ln ' + lnNo + ': Unterminated string literal');
            badLines.add(lnNo);
          }

          const colonIdx = trimmed.indexOf(':');
          if (/^(def |if |elif |else\b|for |while )/.test(trimmed)) {
            if (colonIdx < 0) {
              issues.push('Ln ' + lnNo + ': Missing ":" at end of block header');
              badLines.add(lnNo);
            } else {
              const afterColon = trimmed.slice(colonIdx + 1).trim();
              if (afterColon.length === 0) {
                expectIndent = true;
                prevIndent = leadingSpaces;
              }
            }
          }
        }

        if (paren !== 0) issues.push('Unbalanced parentheses "()"');
        if (bracket !== 0) issues.push('Unbalanced brackets "[]"');
        if (brace !== 0) issues.push('Unbalanced braces "{}"');

        lintLines = badLines;
        if (issues.length === 0) {
          lintEl.className = '';
          lintEl.textContent = 'Lint: OK (0 issues)';
        } else {
          lintEl.className = 'has-issues';
          lintEl.textContent = 'Lint (' + issues.length + '): ' + issues.slice(0, 3).join(' | ');
        }
      };

      const renderTabs = () => {
        tabbarEl.innerHTML = '';
        Object.keys(tabs).forEach((name) => {
          const btn = document.createElement('button');
          btn.type = 'button';
          btn.className = 'tab' + (name === activeTab ? ' active' : '');
          btn.textContent = name;
          if (Object.keys(tabs).length > 1) {
            const x = document.createElement('span');
            x.className = 'tab-x';
            x.textContent = ' ×';
            x.addEventListener('click', (ev) => {
              ev.stopPropagation();
              delete tabs[name];
              if (activeTab === name) activeTab = Object.keys(tabs)[0];
              codeEl.value = tabs[activeTab];
              activeLbl.textContent = activeTab;
              renderTabs();
              renderEditor();
            });
            btn.appendChild(x);
          }
          btn.addEventListener('click', () => {
            tabs[activeTab] = codeEl.value;
            activeTab = name;
            codeEl.value = tabs[activeTab];
            activeLbl.textContent = activeTab;
            errorLine = 0;
            renderTabs();
            renderEditor();
          });
          tabbarEl.appendChild(btn);
        });

        const addBtn = document.createElement('button');
        addBtn.type = 'button';
        addBtn.className = 'sym-btn';
        addBtn.style.marginBottom = '4px';
        addBtn.textContent = '+ Sketch';
        addBtn.addEventListener('click', () => {
          const n = prompt('New Python sketch filename:', 'sketch' + (Object.keys(tabs).length + 1) + '.py');
          if (!n) return;
          const clean = n.trim().replace(/[^a-zA-Z0-9_.-]/g, '_') || 'sketch.py';
          tabs[activeTab] = codeEl.value;
          if (!(clean in tabs)) tabs[clean] = '# ' + clean + '\n';
          activeTab = clean;
          codeEl.value = tabs[activeTab];
          activeLbl.textContent = activeTab;
          renderTabs();
          renderEditor();
        });
        tabbarEl.appendChild(addBtn);
      };

      const getCurrentLineNumber = () => codeEl.value.slice(0, codeEl.selectionStart).split('\n').length;

      const updateCursor = () => {
        const before = codeEl.value.slice(0, codeEl.selectionStart);
        const parts = before.split('\n');
        cursorEl.textContent = 'Ln ' + parts.length + ', Col ' + (parts[parts.length - 1].length + 1);
      };

      const renderEditor = () => {
        tabs[activeTab] = codeEl.value;
        runLint(codeEl.value);
        const lines = codeEl.value.split('\n');
        const curLn = getCurrentLineNumber();
        let g = '', h = '';
        for (let i = 0; i < lines.length; i++) {
          const ln = i + 1;
          g += ln + '\n';
          let cls = 'line-box';
          if (ln === errorLine) cls += ' err-line';
          else if (lintLines.has(ln)) cls += ' lint-line';
          else if (ln === curLn) cls += ' cur-line';
          h += '<span class="' + cls + '">' + highlightLine(lines[i]) + '</span>\n';
        }
        gutterEl.textContent = g;
        hlEl.innerHTML = h;
        updateCursor();
      };

      const syncScroll = () => {
        hlEl.scrollTop = codeEl.scrollTop;
        hlEl.scrollLeft = codeEl.scrollLeft;
        gutterEl.scrollTop = codeEl.scrollTop;
      };

      const insertAtCursor = (txt) => {
        const s = codeEl.selectionStart, e = codeEl.selectionEnd;
        codeEl.value = codeEl.value.slice(0, s) + txt + codeEl.value.slice(e);
        codeEl.selectionStart = codeEl.selectionEnd = s + txt.length;
        renderEditor();
        codeEl.focus();
      };

      const outdentCurrentLine = () => {
        const s = codeEl.selectionStart;
        const before = codeEl.value.slice(0, s);
        const lineStart = before.lastIndexOf('\n') + 1;
        const curLine = codeEl.value.slice(lineStart);
        const match = curLine.match(/^( {1,4}|\t)/);
        if (!match) return;
        const rem = match[0].length;
        codeEl.value = codeEl.value.slice(0, lineStart) + codeEl.value.slice(lineStart + rem);
        codeEl.selectionStart = codeEl.selectionEnd = Math.max(lineStart, s - rem);
        renderEditor();
        codeEl.focus();
      };

      const appendOut = (txt) => {
        const str = String(txt);
        for (let i = 0; i < str.length; i++) if (str[i] === '\n') outLineCount++;
        outEl.appendChild(document.createTextNode(str));
        outEl.scrollTop = outEl.scrollHeight;
      };

      const appendErr = (txt) => {
        const str = String(txt);
        const m = str.match(/Line\s+(\d+):/);
        errorLine = m ? parseInt(m[1], 10) : 0;
        renderEditor();
        const span = document.createElement('span');
        span.style.color = '#f85149';
        span.style.fontWeight = '700';
        span.textContent = str;
        outEl.appendChild(span);
        if (errorLine > 0) {
          const ln = errorLine;
          const go = document.createElement('button');
          go.type = 'button';
          go.className = 'btn err-goto';
          go.textContent = 'Show line ' + ln + ' in editor';
          go.addEventListener('click', () => {
            switchTab('build');
            const lines = codeEl.value.split('\n');
            let pos = 0;
            for (let i = 0; i < ln - 1 && i < lines.length; i++) pos += lines[i].length + 1;
            codeEl.focus();
            codeEl.setSelectionRange(pos, pos);
            codeEl.scrollTop = Math.max(0, (ln - 4) * 20.8);
            syncScroll();
          });
          outEl.appendChild(document.createTextNode('\n'));
          outEl.appendChild(go);
          outEl.appendChild(document.createTextNode('\n'));
        }
        outEl.scrollTop = outEl.scrollHeight;
      };

      const renderVars = (raw) => {
        const trimmed = String(raw || '').trim();
        varsEl.textContent = trimmed ? trimmed : '(no top-level variables)';
      };

      
      const regVals = [null, null, null, null, null, null, null, null];
      let selReg = 0;
      const fpgaTipEl = document.getElementById('fpga-tip');
      const pokePrevEl = document.getElementById('poke-preview');
      const liveEl = document.getElementById('fpga-live');
      const liveTxtEl = document.getElementById('fpga-live-txt');

      const parseNum = (t) => {
        t = String(t || '').trim().toLowerCase();
        if (/^0b[01]+$/.test(t)) return parseInt(t.slice(2), 2);
        if (/^0x[0-9a-f]+$/.test(t)) return parseInt(t, 16);
        if (/^[0-9]+$/.test(t)) return parseInt(t, 10);
        return NaN;
      };
      const hex2 = (v) => '0x' + v.toString(16).toUpperCase().padStart(2, '0');
      const bin8 = (v) => v.toString(2).padStart(8, '0');

      const setTip = (html, warn) => {
        fpgaTipEl.className = warn ? 'warn' : '';
        fpgaTipEl.innerHTML = '<svg class="ic" aria-hidden="true"><use href="#i-info"/></svg><span>' + html + '</span>';
      };
      const regTip = (i) => {
        const v = regVals[i];
        if (v === null) return '<b>REG ' + i + '</b>: no reading yet. Press <b>Read FPGA</b> or <b>Auto Poll</b> to fetch it.';
        const on = [];
        for (let b = 7; b >= 0; b--) if ((v >> b) & 1) on.push(b);
        return '<b>REG ' + i + '</b> holds <code>' + hex2(v) + '</code> = ' + v + ' in decimal = <code>' + bin8(v) + '</code> in binary. Bits that are ON: ' + (on.length ? on.join(', ') : 'none') + '. Click a bit to flip it, or click the card to select it for editing.';
      };
      const bitTip = (i, b) => {
        const v = regVals[i];
        if (v === null) return '<b>REG ' + i + ' bit ' + b + '</b>: no reading yet. Press <b>Read FPGA</b> first.';
        const on = (v >> b) & 1;
        return '<b>REG ' + i + ', bit ' + b + '</b> is <b>' + (on ? 'ON (1)' : 'OFF (0)') + '</b> and is worth ' + (1 << b) + '. Click to turn it ' + (on ? 'OFF' : 'ON') + ': this writes <code>' + hex2((v ^ (1 << b)) & 255) + '</code> to the FPGA.';
      };

      const updatePokePreview = () => {
        const v = parseNum(pokeValEl.value);
        if (!Number.isNaN(v) && v >= 0 && v <= 255) {
          pokePrevEl.className = '';
          pokePrevEl.textContent = '= ' + v + ' = ' + bin8(v);
        } else {
          pokePrevEl.className = 'bad';
          pokePrevEl.textContent = 'use 0..255 (0xA5, 165, 0b1010)';
        }
      };

      const updateRegCard = (i, changed) => {
        const card = fpgaRegsEl.children[i];
        if (!card) return;
        const v = regVals[i];
        card.querySelector('[data-f="hex"]').textContent = (v === null) ? '--' : hex2(v);
        card.querySelector('[data-f="dec"]').textContent = (v === null) ? '-- dec' : (v + ' dec');
        card.querySelectorAll('.bit').forEach((btn) => {
          const b = parseInt(btn.getAttribute('data-bit'), 10);
          const on = (v !== null) && (((v >> b) & 1) === 1);
          btn.classList.toggle('on', on);
          btn.querySelector('.bd').textContent = (v === null) ? '-' : (on ? '1' : '0');
          btn.title = (v === null) ? ('REG ' + i + ' bit ' + b) : ('REG ' + i + ' bit ' + b + ' = ' + (on ? '1' : '0') + ' (click to flip)');
        });
        if (changed) { card.classList.remove('flash'); void card.offsetWidth; card.classList.add('flash'); }
      };

      const selectReg = (i, fill) => {
        selReg = i;
        Array.prototype.forEach.call(fpgaRegsEl.children, (c, k) => c.classList.toggle('selected', k === i));
        pokeRegEl.value = String(i);
        if (fill && regVals[i] !== null) pokeValEl.value = hex2(regVals[i]);
        updatePokePreview();
      };

      const buildRegCards = () => {
        let html = '';
        for (let i = 0; i < 8; i++) {
          html += '<div class="reg-card" data-reg="' + i + '" tabindex="0">' +
            '<div class="reg-top"><span class="reg-name">REG ' + i + '</span><span class="reg-hex" data-f="hex">--</span></div>' +
            '<div class="reg-bits">';
          for (let b = 7; b >= 0; b--) {
            html += '<button type="button" class="bit" data-bit="' + b + '" aria-label="REG ' + i + ' bit ' + b + '"><span class="bd">-</span><span class="bi">' + b + '</span></button>';
          }
          html += '</div><div class="reg-foot"><span data-f="dec">-- dec</span><span class="reg-sel">SELECTED</span></div></div>';
        }
        fpgaRegsEl.innerHTML = html;
        selectReg(0, false);
        setTip('<b>Tip:</b> hover a register or a bit to see what it means. Click a bit to flip it on the FPGA, or click a card to select it for editing below.');
      };

      const writeReg = (reg, val) => {
        if (Number.isNaN(reg) || reg < 0 || reg > 7) { setTip('Pick a register between 0 and 7.', true); return false; }
        if (Number.isNaN(val) || val < 0 || val > 255) { setTip('A register holds one byte, so the value must be between 0 and 255 (0x00 to 0xFF).', true); return false; }
        if (!ws || ws.readyState !== WebSocket.OPEN) { setTip('Not connected to the board. Check the LINK indicator at the top right.', true); return false; }
        ws.send('POKE::' + reg + '::' + val);
        regVals[reg] = val;
        updateRegCard(reg, true);
        setTip('Wrote <code>' + hex2(val) + '</code> (<code>' + bin8(val) + '</code>) to <b>REG ' + reg + '</b>. The board now reads it back; if the card changes again, the FPGA design is overriding that register.');
        return true;
      };

      const renderFpgaRegs = (csv) => {
        const parts = String(csv || '').split(',');
        for (let i = 0; i < 8; i++) {
          const n = parseInt((parts[i] || '').trim(), 16);
          if (Number.isNaN(n)) continue;
          const nv = n & 255;
          const changed = (regVals[i] !== null) && (regVals[i] !== nv);
          regVals[i] = nv;
          updateRegCard(i, changed);
        }
      };

      const setLive = (on) => {
        liveEl.classList.toggle('on', on);
        document.getElementById('mtab-fpga').classList.toggle('live', on);
        liveTxtEl.textContent = on ? 'LIVE · 600 ms' : 'MANUAL';
      };

      const renderNetStatus = (payload) => {
        const parts = String(payload || '').split('|');
        const ip = parts[0] || '--';
        const sta = parts.find((p) => p.indexOf('STA:') === 0) || '';
        const cli = parts.find((p) => p.indexOf('CLI:') === 0) || 'CLI:0';
        netEl.textContent = 'IP:' + ip + (sta ? ' ' + sta : '') + ' (' + cli + ')';
      };

      const setReadyState = () => {
        document.getElementById('mtab-build').classList.remove('running');
        inRow.style.display = 'none';
        stateEl.textContent = 'READY (' + outLineCount + ' lines)';
        stateEl.style.color = '#3fb950';
        if (runStartMs > 0) {
          statsEl.textContent = (Date.now() - runStartMs) + 'ms';
          runStartMs = 0;
        }
      };

      const setRunningState = () => {
        document.getElementById('mtab-build').classList.add('running');
        outLineCount = 0;
        errorLine = 0;
        runStartMs = Date.now();
        stateEl.textContent = 'RUNNING';
        stateEl.style.color = '#d29922';
      };

      const clearOut = () => {
        outEl.textContent = '';
        errorLine = 0;
        renderEditor();
      };

      const runPy = () => {
        clearOut();
        switchTab('build');
        inRow.style.display = 'none';
        if (!ws || ws.readyState !== WebSocket.OPEN) {
          setReadyState();
          appendErr('Not connected to Shrike-Fi WebSocket (192.168.4.1).\n');
          return;
        }
        setRunningState();
        ws.send('RUN::' + codeEl.value);
      };

      const stopPy = () => {
        inRow.style.display = 'none';
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STOP::');
        setTimeout(() => { if (stateEl.textContent.indexOf('RUNNING') === 0) setReadyState(); }, 400);
      };

      const saveToFs = () => {
        tabs[activeTab] = codeEl.value;
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('SAVE::' + activeTab + '::' + codeEl.value);
          toast('Saved ' + activeTab + ' to the board');
        } else {
          toast('Not connected: could not save', true);
        }
      };

      const listFs = () => {
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('LIST::');
      };

      const exportPy = () => {
        const blob = new Blob([codeEl.value], { type: 'text/x-python;charset=utf-8' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a');
        a.href = url;
        a.download = activeTab;
        document.body.appendChild(a);
        a.click();
        setTimeout(() => { URL.revokeObjectURL(url); a.remove(); }, 200);
      };

      const sendStdin = () => {
        const v = stdinEl.value;
        stdinEl.value = '';
        inRow.style.display = 'none';
        appendOut(v + '\n');
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STDIN::' + v);
      };

      document.getElementById('btn-run').addEventListener('click', runPy);
      document.getElementById('btn-stop').addEventListener('click', stopPy);
      document.getElementById('btn-save').addEventListener('click', saveToFs);
      document.getElementById('btn-load').addEventListener('click', listFs);
      document.getElementById('btn-export').addEventListener('click', exportPy);
      document.getElementById('btn-clear').addEventListener('click', clearOut);
      document.getElementById('btn-send').addEventListener('click', sendStdin);
      document.getElementById('btn-modal-close').addEventListener('click', () => { modalBg.style.display = 'none'; });
      modalBg.addEventListener('click', (ev) => { if (ev.target === modalBg) modalBg.style.display = 'none'; });
      document.getElementById('btn-fpga-read').addEventListener('click', () => {
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('FPGA::');
          ws.send('NET::');
          setTip('Reading all 8 registers from the FPGA over SPI...');
        } else {
          setTip('Not connected to the board. Check the LINK indicator at the top right.', true);
        }
      });
      document.getElementById('btn-fpga-poke').addEventListener('click', () => {
        const v = parseNum(pokeValEl.value);
        if (Number.isNaN(v)) { setTip('Could not read that value. Use hex (0xA5), decimal (165) or binary (0b10100101).', true); return; }
        const r = parseNum(pokeRegEl.value);
        selectReg(Number.isNaN(r) ? selReg : r, false);
        writeReg(r, v);
      });
      pollBtnEl.addEventListener('click', () => {
        if (pollTimer) {
          clearInterval(pollTimer);
          pollTimer = null;
          pollBtnEl.classList.remove('active-tog');
          setLive(false);
        } else {
          pollTimer = setInterval(() => {
            if (ws && ws.readyState === WebSocket.OPEN) {
              ws.send('FPGA::');
              ws.send('NET::');
            }
          }, 600);
          pollBtnEl.classList.add('active-tog');
          setLive(true);
        }
      });
      document.getElementById('btn-fpga-help').addEventListener('click', () => switchTab('help', 'help-fpga'));
      document.getElementById('btn-agent-collapse').addEventListener('click', () => {
        document.getElementById('agent-bar').classList.toggle('collapsed');
      });
      pokeRegEl.addEventListener('change', () => {
        const r = parseNum(pokeRegEl.value);
        if (!Number.isNaN(r)) { selectReg(r, true); setTip(regTip(r)); }
      });
      pokeValEl.addEventListener('input', updatePokePreview);
      pokeValEl.addEventListener('keydown', (e) => {
        if (e.key === 'Enter') { e.preventDefault(); document.getElementById('btn-fpga-poke').click(); }
      });
      document.getElementById('reg-quick').addEventListener('click', (e) => {
        const btn = e.target.closest('.chip-btn');
        if (!btn) return;
        const q = btn.getAttribute('data-q');
        const cur = regVals[selReg];
        let v;
        if (q === 'inv' || q === 'shl' || q === 'shr') {
          if (cur === null) { setTip('Read the registers first (Read FPGA), then use Invert or Shift.', true); return; }
          v = (q === 'inv') ? ((~cur) & 255) : (q === 'shl' ? ((cur << 1) & 255) : (cur >> 1));
        } else {
          v = parseNum(q);
        }
        pokeValEl.value = hex2(v);
        updatePokePreview();
        writeReg(selReg, v);
      });
      fpgaRegsEl.addEventListener('click', (e) => {
        const card = e.target.closest('.reg-card');
        if (!card) return;
        const i = parseInt(card.getAttribute('data-reg'), 10);
        const bitBtn = e.target.closest('.bit');
        if (bitBtn) {
          const b = parseInt(bitBtn.getAttribute('data-bit'), 10);
          const cur = regVals[i];
          selectReg(i, false);
          if (cur === null) { setTip('Press <b>Read FPGA</b> first, then click a bit to flip it.', true); return; }
          const nv = (cur ^ (1 << b)) & 255;
          pokeValEl.value = hex2(nv);
          updatePokePreview();
          writeReg(i, nv);
          return;
        }
        selectReg(i, true);
        setTip(regTip(i));
      });
      fpgaRegsEl.addEventListener('keydown', (e) => {
        if (e.key !== 'Enter' && e.key !== ' ') return;
        const card = e.target.closest('.reg-card');
        if (!card || e.target.closest('.bit')) return;
        e.preventDefault();
        const i = parseInt(card.getAttribute('data-reg'), 10);
        selectReg(i, true);
        setTip(regTip(i));
      });
      fpgaRegsEl.addEventListener('mouseover', (e) => {
        const card = e.target.closest('.reg-card');
        if (!card) return;
        const i = parseInt(card.getAttribute('data-reg'), 10);
        const bitBtn = e.target.closest('.bit');
        setTip(bitBtn ? bitTip(i, parseInt(bitBtn.getAttribute('data-bit'), 10)) : regTip(i));
      });
      fpgaRegsEl.addEventListener('mouseleave', () => { setTip(regTip(selReg)); });

      document.getElementById('btn-outdent').addEventListener('click', outdentCurrentLine);
      document.querySelectorAll('.sym-btn[data-ins]').forEach((b) => {
        b.addEventListener('click', () => insertAtCursor(b.getAttribute('data-ins')));
      });

      sampleSel.addEventListener('change', () => {
        const key = sampleSel.value;
        if (key && SAMPLES[key]) {
          switchTab('build');
          codeEl.value = SAMPLES[key];
          renderEditor();
        }
        sampleSel.value = '';
      });

      codeEl.addEventListener('input', renderEditor);
      codeEl.addEventListener('click', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('keyup', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('scroll', syncScroll);

      const pairs = { '(': ')', '[': ']', '{': '}', '"': '"', "'": "'" };
      codeEl.addEventListener('keydown', (e) => {
        if ((e.ctrlKey || e.metaKey) && (e.key === 'Enter' || e.keyCode === 13)) {
          e.preventDefault(); runPy(); return;
        }
        if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 's') {
          e.preventDefault(); saveToFs(); return;
        }
        if (e.key === 'Tab') {
          e.preventDefault();
          if (e.shiftKey) { outdentCurrentLine(); return; }
          insertAtCursor('    ');
        } else if (e.key === 'Enter' || e.keyCode === 13) {
          e.preventDefault();
          const s = codeEl.selectionStart;
          const before = codeEl.value.slice(0, s);
          const lineStart = before.lastIndexOf('\n') + 1;
          const curLine = before.slice(lineStart);
          const indentMatch = curLine.match(/^\s*/);
          let indent = indentMatch ? indentMatch[0] : '';
          if (curLine.trimEnd().endsWith(':')) indent += '    ';
          insertAtCursor('\n' + indent);
        } else if (pairs[e.key]) {
          e.preventDefault();
          insertAtCursor(e.key + pairs[e.key]);
          codeEl.selectionStart = codeEl.selectionEnd = codeEl.selectionStart - 1;
          renderEditor();
        }
      });

      stdinEl.addEventListener('keydown', (e) => {
        if (e.key === 'Enter' || e.keyCode === 13) { e.preventDefault(); sendStdin(); }
      });

      const connectWS = () => {
        if (reconnectTimer) { clearTimeout(reconnectTimer); reconnectTimer = null; }
        try { ws = new WebSocket('ws://' + location.host + '/ws'); }
        catch (err) { reconnectTimer = setTimeout(connectWS, 1500); return; }

        ws.onopen = () => {
          linkEl.textContent = 'LINK: UP';
          linkEl.style.color = '#3fb950';
          ws.send('FPGA::');
          ws.send('NET::');
        };
        ws.onclose = () => {
          linkEl.textContent = 'LINK: DOWN';
          linkEl.style.color = '#f85149';
          setReadyState();
          reconnectTimer = setTimeout(connectWS, 1500);
        };
        ws.onerror = () => {
          linkEl.textContent = 'LINK: DOWN';
          linkEl.style.color = '#f85149';
        };
        ws.onmessage = (e) => {
          const m = String(e.data || '');
          if (m.indexOf('OUT:') === 0) { appendOut(m.slice(4)); return; }
          if (m.indexOf('ERR:') === 0) { appendErr(m.slice(4)); return; }
          if (m.indexOf('VARS:') === 0) { renderVars(m.slice(5)); return; }
          if (m.indexOf('FPGA:') === 0) { renderFpgaRegs(m.slice(5)); return; }
          if (m.indexOf('NET:') === 0) { renderNetStatus(m.slice(4)); return; }
          if (m.indexOf('FILES:') === 0) {
            const list = m.slice(6).split('|').filter(Boolean);
            modalTitle.textContent = 'LittleFS Saved Sketches';
            modalContent.innerHTML = list.length ? '' : 'No .py sketches saved on LittleFS yet.';
            list.forEach((fn) => {
              const b = document.createElement('button');
              b.type = 'button';
              b.className = 'btn';
              b.style.cssText = 'display:flex;width:100%;text-align:left;margin:4px 0;';
              b.innerHTML = '<svg class="ic" aria-hidden="true"><use href="#i-file"/></svg>';
              b.appendChild(document.createTextNode('Load ' + fn));
              b.addEventListener('click', () => { ws.send('LOAD::' + fn); modalBg.style.display = 'none'; });
              modalContent.appendChild(b);
            });
            modalBg.style.display = 'flex';
            return;
          }
          if (m.indexOf('LOADED::') === 0) {
            const sep = m.indexOf('::', 8);
            if (sep > 8) {
              const fn = m.slice(8, sep), body = m.slice(sep + 2);
              switchTab('build');
              activeTab = fn; tabs[activeTab] = body; codeEl.value = body; activeLbl.textContent = activeTab;
              renderTabs(); renderEditor();
            }
            return;
          }
          if (m.indexOf('INPUT:') === 0) {
            switchTab('build');
            promptTxt.textContent = m.slice(6) || '>';
            inRow.style.display = 'flex';
            stdinEl.focus();
            return;
          }
          if (m === 'DONE') {
            setReadyState();
            if (ws && ws.readyState === WebSocket.OPEN) {
              ws.send('FPGA::');
              ws.send('NET::');
            }
          }
        };
      };

      document.querySelectorAll('.mtab').forEach((b) => {
        b.addEventListener('click', () => switchTab(b.getAttribute('data-tab')));
        b.addEventListener('keydown', (e) => {
          if (e.key !== 'ArrowRight' && e.key !== 'ArrowLeft') return;
          e.preventDefault();
          const i = TAB_NAMES.indexOf(b.getAttribute('data-tab'));
          const n = TAB_NAMES[(i + (e.key === 'ArrowRight' ? 1 : TAB_NAMES.length - 1)) % TAB_NAMES.length];
          switchTab(n);
          document.getElementById('mtab-' + n).focus();
        });
      });
      document.querySelectorAll('[data-jump]').forEach((a) => {
        a.addEventListener('click', () => {
          document.getElementById('build-help').open = true;
          const t = document.getElementById(a.getAttribute('data-jump'));
          if (t) t.scrollIntoView({ block: 'start', behavior: 'smooth' });
        });
      });
      document.querySelectorAll('[data-tab-go]').forEach((a) => {
        a.addEventListener('click', () => switchTab(a.getAttribute('data-tab-go')));
      });
      buildRegCards();
      codeEl.value = tabs[activeTab];
      renderTabs();
      renderEditor();
      connectWS();
    })();
  </script>
</body>
</html>
)rawliteral";

inline void uiAttach(AsyncWebServer& s) {
  s.on("/", HTTP_GET, [](AsyncWebServerRequest* r) {
    AsyncWebServerResponse* resp = r->beginResponse_P(
        200, "text/html", (const uint8_t*)index_html, strlen_P(index_html));
    resp->addHeader("Cache-Control", "no-store");
    r->send(resp);
  });
}
