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
<title>Sketch Studio</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='%2358a6ff' stroke-width='2' stroke-linecap='round' stroke-linejoin='round'%3E%3Crect x='4' y='4' width='16' height='16' rx='3'/%3E%3Crect x='9' y='9' width='6' height='6'/%3E%3Cpath d='M9 1v3M15 1v3M9 20v3M15 20v3M20 9h3M20 14h3M1 9h3M1 14h3'/%3E%3C/svg%3E">
<style>:root{--bg:#0b0f14;--bg-elev:#0f141b;--panel:#141a22;--panel2:#1b222c;--panel3:#232c38;--border:#28313d;--border-strong:#3a4656;--fg:#e6edf3;--fg-dim:#b4bfcb;--muted:#8793a1;--accent:#58a6ff;--accent-strong:#388bfd;--accent2:#3fb950;--warn:#d29922;--danger:#f85149;--line-hl:rgba(88,166,255,0.07);--err-bg:rgba(248,81,73,0.22);--kw:#ff7b72;--bi:#79c0ff;--hw:#d2a8ff;--str:#a5d6ff;--num:#79c0ff;--com:#7d8896;--radius:8px;--radius-sm:6px;--shadow-1:0 1px 2px rgba(0,0,0,.35);--shadow-2:0 6px 18px rgba(0,0,0,.45);--ring:0 0 0 3px rgba(88,166,255,.28);--font-ui:Inter,"Inter var","SF Pro Text",-apple-system,BlinkMacSystemFont,"Segoe UI Variable","Segoe UI",system-ui,Roboto,"Helvetica Neue",Arial,"Noto Sans",sans-serif;--font-code:"JetBrains Mono","Cascadia Code","Cascadia Mono","SF Mono",ui-monospace,SFMono-Regular,Menlo,Monaco,Consolas,"Liberation Mono","DejaVu Sans Mono",monospace;}*{box-sizing:border-box;}html{color-scheme:dark;}body{margin:0;height:100dvh;background:radial-gradient(1200px 400px at 10% -10%,rgba(88,166,255,.07),transparent 60%),var(--bg);color:var(--fg);font-family:var(--font-ui);font-size:12.5px;line-height:1.4;-webkit-font-smoothing:antialiased;-moz-osx-font-smoothing:grayscale;text-rendering:optimizeLegibility;display:flex;flex-direction:column;overflow:hidden;}::selection{background:rgba(88,166,255,.35);}*{scrollbar-width:thin;scrollbar-color:var(--border-strong) transparent;}::-webkit-scrollbar{width:10px;height:10px;}::-webkit-scrollbar-thumb{background:var(--border-strong);border-radius:999px;border:2px solid transparent;background-clip:padding-box;}::-webkit-scrollbar-thumb:hover{background:#4b5a6e;background-clip:padding-box;border:2px solid transparent;}::-webkit-scrollbar-track{background:transparent;}::-webkit-scrollbar-corner{background:transparent;}.ic{width:14px;height:14px;flex:none;stroke:currentColor;fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round;vertical-align:-2px;}.ic-lg{width:18px;height:18px;}#toolbar{flex-shrink:0;background:linear-gradient(180deg,var(--panel) 0%,var(--bg-elev) 100%);border-bottom:1px solid var(--border);padding:8px 12px;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;box-shadow:var(--shadow-1);}.tb-left{display:flex;gap:6px;align-items:center;flex-wrap:wrap;}.tb-sep{width:1px;height:20px;background:var(--border);margin:0 4px;}.brand{display:flex;align-items:center;gap:8px;font-size:13.5px;font-weight:800;letter-spacing:0.08em;color:#f0f6fc;padding-right:4px;}.brand-logo{width:26px;height:26px;border-radius:7px;display:inline-flex;align-items:center;justify-content:center;color:#fff;background:linear-gradient(135deg,#388bfd 0%,#8957e5 100%);box-shadow:0 2px 8px rgba(56,139,253,.35),inset 0 1px 0 rgba(255,255,255,.25);}.badge{font-family:var(--font-code);font-size:9.5px;padding:2px 8px;border-radius:999px;background:rgba(88,166,255,.1);color:var(--accent);border:1px solid rgba(88,166,255,.35);font-weight:700;letter-spacing:.06em;}.btn{font-family:var(--font-ui);display:inline-flex;align-items:center;gap:6px;background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 10px;font-size:11.5px;font-weight:600;letter-spacing:0.01em;cursor:pointer;line-height:1.2;white-space:nowrap;transition:background .15s,border-color .15s,transform .05s,box-shadow .15s;box-shadow:var(--shadow-1);}.btn:hover{border-color:var(--border-strong);background:var(--panel3);}.btn:active{transform:translateY(1px);}.btn:focus-visible,select:focus-visible,input:focus-visible,textarea:focus-visible,.tab:focus-visible,.sym-btn:focus-visible{outline:none;box-shadow:var(--ring);border-color:var(--accent);}.btn.active-tog{border-color:var(--accent2);color:var(--accent2);background:rgba(63,185,80,.1);}.btn-run{background:linear-gradient(180deg,#2ea043,#238636);color:#fff;border-color:#2ea043;font-weight:700;}.btn-run:hover{background:linear-gradient(180deg,#3fb950,#2ea043);border-color:#3fb950;}.btn-agent{background:linear-gradient(180deg,#388bfd,#1f6feb);color:#fff;border-color:#388bfd;font-weight:700;}.btn-agent:hover{background:linear-gradient(180deg,#58a6ff,#388bfd);border-color:#58a6ff;}.btn-stop{background:linear-gradient(180deg,#e5484d,#da3633);color:#fff;border-color:#f85149;font-weight:700;}.btn-stop:hover{background:linear-gradient(180deg,#f85149,#e5484d);}.btn-danger{background:rgba(248,81,73,.14);color:#ff9b95;border-color:rgba(248,81,73,.45);font-weight:700;}.btn-danger:hover{background:rgba(248,81,73,.25);}select{font-family:var(--font-ui);background:var(--bg-elev);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 8px;font-size:11.5px;font-weight:600;max-width:290px;cursor:pointer;}select:hover{border-color:var(--border-strong);}.status-cluster{display:flex;align-items:center;gap:10px;flex-wrap:wrap;font-size:11px;color:var(--muted);font-weight:600;font-variant-numeric:tabular-nums;}.status-pill{display:inline-flex;align-items:center;gap:6px;padding:3px 9px;border-radius:999px;background:var(--bg-elev);border:1px solid var(--border);}.status-pill .ic{width:12px;height:12px;}#ws-status{font-weight:700;letter-spacing:.04em;}#tabbar{flex-shrink:0;background:var(--bg-elev);border-bottom:1px solid var(--border);padding:5px 12px 0;display:flex;align-items:flex-end;gap:3px;overflow-x:auto;}.tab{font-family:var(--font-code);background:transparent;color:var(--muted);border:1px solid transparent;border-bottom:none;border-radius:var(--radius-sm) var(--radius-sm) 0 0;padding:5px 12px;font-size:11px;font-weight:600;cursor:pointer;display:inline-flex;align-items:center;gap:6px;white-space:nowrap;transition:color .15s,background .15s;}.tab:hover{color:var(--fg);background:rgba(255,255,255,.03);}.tab.active{background:var(--bg);color:#f0f6fc;font-weight:700;border-color:var(--border);box-shadow:inset 0 2px 0 var(--accent);}.tab-x{color:var(--muted);font-weight:700;padding:0 2px;border-radius:4px;}.tab-x:hover{color:var(--danger);background:rgba(248,81,73,.12);}#agent-bar{flex-shrink:0;background:linear-gradient(180deg,#101722,#0e141d);border-bottom:1px solid var(--border);padding:8px 12px;display:flex;flex-direction:column;gap:7px;}.agent-top{display:flex;align-items:center;gap:7px;flex-wrap:wrap;}.agent-tag{display:inline-flex;align-items:center;gap:5px;font-family:var(--font-ui);font-size:10px;font-weight:800;letter-spacing:0.08em;padding:3px 8px;border-radius:5px;background:rgba(88,166,255,.12);color:var(--accent);border:1px solid rgba(88,166,255,.35);}.agent-tag .ic{width:12px;height:12px;}#agent-prompt{flex:1;min-width:220px;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:6px 10px;font-family:var(--font-ui);font-size:12px;font-weight:500;outline:none;transition:border-color .15s,box-shadow .15s;}#agent-prompt::placeholder{color:#5f6b7a;}#agent-prompt:focus{border-color:var(--accent);box-shadow:var(--ring);}.intent-cats-row{display:flex;align-items:center;gap:6px;flex-wrap:wrap;}.cat-select{background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:4px 7px;font-family:var(--font-ui);font-size:10.5px;font-weight:600;max-width:225px;}.cat-select:focus{border-color:var(--accent);outline:none;}.agent-slots{display:flex;align-items:center;gap:8px;flex-wrap:wrap;font-size:10px;color:var(--muted);font-weight:700;letter-spacing:.05em;}.slot-item{display:inline-flex;align-items:center;gap:4px;}.slot-item input{width:58px;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:5px;padding:3px 6px;font-family:var(--font-code);font-size:11px;font-weight:500;font-variant-numeric:tabular-nums;}#agent-status{font-family:var(--font-ui);font-size:10.5px;color:var(--accent);font-weight:600;}#editor-card{flex:0 0 54%;min-height:110px;max-height:78%;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-2);}#split-resizer{flex-shrink:0;height:10px;cursor:row-resize;display:flex;align-items:center;justify-content:center;background:transparent;touch-action:none;user-select:none;}#split-resizer::before{content:"";width:64px;height:3px;border-radius:999px;background:var(--border-strong);transition:background .15s,width .15s;}#split-resizer:hover::before,#split-resizer.dragging::before{background:var(--accent);width:90px;}#vsplit-resizer{flex-shrink:0;width:10px;cursor:col-resize;display:flex;align-items:center;justify-content:center;background:transparent;touch-action:none;user-select:none;}#vsplit-resizer::before{content:"";width:3px;height:48px;border-radius:999px;background:var(--border-strong);transition:background .15s,height .15s;}#vsplit-resizer:hover::before,#vsplit-resizer.dragging::before{background:var(--accent);height:72px;}#subbar{flex-shrink:0;background:var(--panel);border-bottom:1px solid var(--border);padding:5px 12px;font-size:11px;color:var(--muted);font-weight:600;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap;}#active-file-label{display:inline-flex;align-items:center;gap:6px;color:var(--fg-dim);font-family:var(--font-code);font-weight:600;}.subbar-right{display:flex;align-items:center;gap:10px;}#cursor-info{font-family:var(--font-code);font-variant-numeric:tabular-nums;font-size:10.5px;}#symbar{flex-shrink:0;background:var(--bg-elev);border-bottom:1px solid var(--border);padding:4px 10px;display:flex;gap:5px;overflow-x:auto;align-items:center;}.sym-btn{background:var(--panel2);color:var(--fg-dim);border:1px solid var(--border);border-radius:5px;padding:2px 8px;font-family:var(--font-code);font-size:11px;font-weight:600;cursor:pointer;transition:border-color .15s,color .15s,background .15s;white-space:nowrap;}.sym-btn:hover{border-color:var(--accent);color:#fff;background:var(--panel3);}#editor-pane{flex:1;min-height:0;display:flex;position:relative;overflow:hidden;}#gutter{width:50px;background:var(--bg-elev);color:#566273;border-right:1px solid var(--border);padding:10px 8px 10px 2px;text-align:right;font-family:var(--font-code);font-size:13px;font-weight:400;line-height:1.6;overflow:hidden;white-space:pre;user-select:none;font-variant-numeric:tabular-nums;}#code-stack{flex:1;position:relative;overflow:hidden;background:var(--bg);}#py-highlight,#py-code{position:absolute;inset:0;margin:0;padding:10px 14px;font-family:var(--font-code);font-size:13px;font-weight:400;line-height:1.6;letter-spacing:0;font-variant-ligatures:none;white-space:pre;overflow:auto;border:none;outline:none;tab-size:4;-webkit-font-smoothing:antialiased;-moz-osx-font-smoothing:grayscale;}#py-highlight{color:var(--fg);pointer-events:none;z-index:1;background:var(--bg);}#py-code{background:transparent;color:transparent;caret-color:var(--accent);resize:none;z-index:2;user-select:text;}.line-box{display:inline-block;width:100%;min-height:1.6em;}.cur-line{background:var(--line-hl);}.lint-line{background:rgba(210,153,34,0.14);box-shadow:inset 2px 0 0 var(--warn);}.err-line{background:var(--err-bg);box-shadow:inset 2px 0 0 var(--danger);}.tok-kw{color:var(--kw);}.tok-bi{color:var(--bi);}.tok-hw{color:var(--hw);}.tok-str{color:var(--str);}.tok-num{color:var(--num);}.tok-com{color:var(--com);font-style:italic;}#lint-bar{flex-shrink:0;background:var(--panel);border-top:1px solid var(--border);padding:4px 12px;font-family:var(--font-ui);font-size:11px;font-weight:600;color:var(--accent2);max-height:54px;overflow-y:auto;white-space:pre-wrap;}#lint-bar.has-issues{background:rgba(210,153,34,0.1);color:#e3b341;border-top-color:var(--warn);}#bottom-split{flex:1;min-height:95px;display:flex;gap:0;overflow:hidden;}#console-card{flex:1.5;min-width:140px;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-1);}#vars-card{flex:0 0 260px;min-width:140px;max-width:65%;display:flex;flex-direction:column;background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);overflow:hidden;box-shadow:var(--shadow-1);}.pane-hdr{flex-shrink:0;background:var(--panel);border-bottom:1px solid var(--border);padding:5px 12px;font-family:var(--font-ui);font-size:10.5px;font-weight:800;letter-spacing:0.1em;color:var(--fg-dim);display:flex;justify-content:space-between;align-items:center;gap:6px;}.pane-hdr>span:first-child{display:inline-flex;align-items:center;gap:6px;}.pane-hdr-actions{display:flex;align-items:center;gap:8px;}#run-state{font-weight:700;letter-spacing:.06em;font-variant-numeric:tabular-nums;}#py-out,#vars-body{flex:1;min-height:0;overflow-y:auto;padding:9px 12px;font-family:var(--font-code);font-size:12.5px;font-weight:400;line-height:1.55;white-space:pre-wrap;word-break:break-word;-webkit-font-smoothing:antialiased;}#vars-body{color:var(--fg-dim);font-size:12px;}#input-row{display:none;align-items:center;gap:6px;border-top:1px solid var(--border);padding:6px 10px;background:var(--panel);}#py-stdin{flex:1;background:var(--bg);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:5px 9px;font-family:var(--font-code);font-size:12px;font-weight:400;outline:none;}#py-stdin:focus{border-color:var(--accent);box-shadow:var(--ring);}#modal-bg{display:none;position:fixed;inset:0;background:rgba(5,8,12,0.72);-webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px);z-index:500;justify-content:center;align-items:center;padding:12px;}#modal-box{background:var(--panel);color:var(--fg);border:1px solid var(--border-strong);border-radius:12px;max-width:700px;width:100%;padding:16px;box-shadow:0 20px 50px rgba(0,0,0,0.65);max-height:85dvh;overflow-y:auto;font-family:var(--font-ui);}#modal-title{font-size:14px;font-weight:800;letter-spacing:.02em;display:inline-flex;align-items:center;gap:8px;}.help-sec{border:1px solid var(--border);border-radius:var(--radius);padding:11px 14px;margin-bottom:10px;background:var(--bg);}.help-sec h4{margin:0 0 6px 0;font-size:12px;color:var(--accent);font-weight:800;letter-spacing:.02em;}.help-sec ul{margin:4px 0 0 0;padding-left:18px;}.help-sec li{margin-bottom:4px;color:var(--fg-dim);line-height:1.5;}.api-table{width:100%;border-collapse:collapse;margin-top:6px;font-size:11px;}.api-table th,.api-table td{border:1px solid var(--border);padding:6px 8px;text-align:left;vertical-align:top;}.api-table th{background:var(--panel2);color:var(--accent);font-weight:800;}.api-table code{font-family:var(--font-code);color:var(--hw);font-weight:500;}#board-panel{flex:1;overflow-y:auto;background:var(--panel);border:1px solid var(--border);border-radius:var(--radius);padding:12px 14px 18px;display:flex;flex-direction:column;gap:14px;box-shadow:var(--shadow-1);}.board-head{display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap;}.board-title{display:inline-flex;align-items:center;gap:8px;color:var(--accent);font-weight:800;letter-spacing:.08em;font-size:11.5px;}.board-sub{color:var(--muted);font-weight:500;letter-spacing:0;font-size:11px;}.board-actions{display:flex;gap:6px;align-items:center;flex-wrap:wrap;}.guide-banner{background:rgba(88,166,255,.07);border:1px solid rgba(88,166,255,.22);border-radius:var(--radius);padding:9px 12px;font-size:11.5px;color:var(--fg-dim);line-height:1.55;}.guide-banner strong{color:#f0f6fc;}.live{display:inline-flex;align-items:center;gap:6px;font-size:10px;font-weight:700;letter-spacing:.06em;color:var(--muted);padding:3px 9px;border-radius:999px;border:1px solid var(--border);background:var(--bg);}.live i{width:7px;height:7px;border-radius:50%;background:#566273;}.live.on{color:var(--accent2);border-color:rgba(63,185,80,.4);}.live.on i{background:var(--accent2);animation:livepulse 1.4s infinite;}@keyframes livepulse{0%{box-shadow:0 0 0 0 rgba(63,185,80,.6);}70%{box-shadow:0 0 0 7px rgba(63,185,80,0);}100%{box-shadow:0 0 0 0 rgba(63,185,80,0);}}.stat-cards{display:grid;grid-template-columns:repeat(auto-fill,minmax(190px,1fr));gap:9px;}.stat-card{background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);padding:9px 11px;display:flex;flex-direction:column;gap:4px;transition:background .15s,border-color .15s;}.stat-card.bg-warn{background:rgba(210,153,34,0.16);border-color:rgba(210,153,34,0.65);}.stat-card.bg-crit{background:rgba(248,81,73,0.18);border-color:rgba(248,81,73,0.75);}.stat-lbl{font-size:10px;font-weight:800;letter-spacing:.08em;color:var(--muted);}.stat-card.bg-warn .stat-lbl{color:#e3b341;}.stat-card.bg-crit .stat-lbl{color:#ff9b95;}.stat-val{font-family:var(--font-code);font-size:14px;font-weight:700;color:#f0f6fc;font-variant-numeric:tabular-nums;word-break:break-word;}.stat-hint{font-size:11px;color:var(--fg-dim);line-height:1.4;}.mon-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:12px;}.mon-box{background:var(--bg);border:1px solid var(--border);border-radius:var(--radius);padding:11px 12px;display:flex;flex-direction:column;gap:8px;}.mon-top{display:flex;align-items:center;justify-content:space-between;gap:8px;flex-wrap:wrap;}.mon-label{font-size:11px;font-weight:800;letter-spacing:.06em;color:var(--fg);display:inline-flex;align-items:center;gap:6px;}.mon-help{font-size:11px;color:var(--muted);line-height:1.45;}.rv-explain{background:rgba(210,168,255,.07);border:1px solid rgba(210,168,255,.25);border-radius:var(--radius-sm);padding:7px 9px;font-size:11px;color:var(--fg-dim);line-height:1.45;}.rv-explain strong{color:var(--hw);}#rv-preset{background:var(--panel2);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:4px 8px;font-size:11px;font-weight:600;max-width:265px;}#rv-hex-input{width:100%;min-height:76px;background:var(--bg-elev);color:var(--fg);border:1px solid var(--border);border-radius:var(--radius-sm);padding:8px 10px;font-family:var(--font-code);font-size:12px;line-height:1.5;resize:vertical;}#rv-status,#fs-status{font-family:var(--font-code);font-size:11px;color:var(--accent2);min-height:16px;}#rv-status.err,#fs-status.err{color:var(--danger);}.upload-bar{display:flex;gap:6px;flex-wrap:wrap;align-items:center;background:var(--bg-elev);border:1px solid var(--border);border-radius:var(--radius-sm);padding:7px 8px;}.upload-bar input[type="file"]{font-size:11px;color:var(--fg-dim);max-width:100%;}.fs-list{display:flex;flex-direction:column;gap:6px;max-height:185px;overflow-y:auto;}.fs-item{display:flex;align-items:center;justify-content:space-between;gap:8px;background:var(--panel2);border:1px solid var(--border);border-radius:var(--radius-sm);padding:6px 9px;font-family:var(--font-code);font-size:11.5px;}.fs-meta{color:var(--muted);font-size:10.5px;}.core-tag{font-family:var(--font-ui);font-size:9.5px;font-weight:700;padding:2px 6px;border-radius:999px;background:rgba(88,166,255,.12);color:var(--accent);border:1px solid rgba(88,166,255,.3);}.fs-btns{display:flex;gap:5px;}#starter-row{display:flex;gap:6px;flex-wrap:wrap;align-items:center;}#main-tabs{flex-shrink:0;display:flex;gap:2px;padding:0 12px;background:var(--bg-elev);border-bottom:1px solid var(--border);overflow-x:auto;}.mtab{position:relative;display:inline-flex;align-items:center;gap:8px;padding:10px 18px 9px;background:transparent;border:none;border-bottom:2px solid transparent;color:var(--muted);font-family:var(--font-ui);font-size:11.5px;font-weight:800;letter-spacing:.1em;cursor:pointer;white-space:nowrap;transition:color .15s,background .15s,border-color .15s;}.mtab:hover{color:var(--fg);background:rgba(255,255,255,.03);}.mtab:focus-visible{outline:none;box-shadow:inset 0 0 0 2px rgba(88,166,255,.5);}.mtab.active{color:#f0f6fc;border-bottom-color:var(--accent);background:linear-gradient(180deg,transparent,rgba(88,166,255,.07));}.mtab.active .ic{color:var(--accent);}.mt-dot{display:none;width:7px;height:7px;border-radius:50%;}.mtab.running .mt-dot{display:inline-block;background:var(--warn);--dot-glow:rgba(210,153,34,.6);animation:dotpulse 1.2s infinite;}.mtab.live .mt-dot{display:inline-block;background:var(--accent2);--dot-glow:rgba(63,185,80,.6);animation:dotpulse 1.4s infinite;}@keyframes dotpulse{0%{box-shadow:0 0 0 0 var(--dot-glow);}70%{box-shadow:0 0 0 7px transparent;}100%{box-shadow:0 0 0 0 transparent;}}#panes{flex:1;min-height:0;display:flex;flex-direction:column;}.pane{display:none;flex:1;min-height:0;flex-direction:column;gap:0;padding:8px 10px 10px;animation:paneIn .18s ease-out;}.pane.active{display:flex;}@keyframes paneIn{from{opacity:0;transform:translateY(3px);}to{opacity:1;transform:none;}}#pane-build{gap:0;}#pane-build #agent-bar{border:1px solid var(--border);border-radius:var(--radius);margin-bottom:6px;flex-shrink:0;}#pane-build #tabbar{background:transparent;border-bottom:none;padding:0 4px;margin-bottom:4px;}#build-help{flex:0 0 auto;max-height:34%;overflow:auto;border:1px solid var(--border);border-radius:var(--radius);background:var(--panel);margin-top:6px;}#build-help summary{cursor:pointer;padding:7px 11px;color:var(--fg-dim);font-weight:800;letter-spacing:.06em;}#build-help[open]{flex:1 1 auto;min-height:0;}#build-help .help-wrap{padding:0 10px 12px;}#agent-bar.collapsed .intent-cats-row,#agent-bar.collapsed .agent-slots{display:none;}#agent-bar.collapsed .chev{transform:rotate(180deg);}.help-wrap{flex:1;min-height:0;overflow-y:auto;padding:0 6px 24px;scroll-behavior:smooth;}.help-inner{max-width:940px;margin:0 auto;}.tbl-scroll{overflow-x:auto;}#toast{position:fixed;left:50%;bottom:22px;transform:translate(-50%,14px);background:var(--panel3);color:var(--fg);border:1px solid var(--border-strong);border-radius:999px;padding:7px 16px;font-size:12px;font-weight:600;box-shadow:var(--shadow-2);opacity:0;pointer-events:none;transition:opacity .2s,transform .2s;z-index:600;}#toast.show{opacity:1;transform:translate(-50%,0);}#toast.bad{border-color:var(--danger);color:#ff9b95;}@media (max-width:720px){.btn span.lbl{display:none;}#bottom-split{flex-direction:column;}#vsplit-resizer{display:none;}#vars-card{max-width:none;min-width:0;flex:0.7;}}</style>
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
<symbol id="i-copy" viewBox="0 0 24 24"><rect width="14" height="14" x="8" y="8" rx="2"/><path d="M4 16c-1.1 0-2-.9-2-2V4c0-1.1.9-2 2-2h10c1.1 0 2 .9 2 2"/></symbol>
<symbol id="i-zap" viewBox="0 0 24 24"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></symbol>
<symbol id="i-refresh" viewBox="0 0 24 24"><path d="M3 12a9 9 0 0 1 9-9 9.75 9.75 0 0 1 6.74 2.74L21 8"/><path d="M21 3v5h-5"/><path d="M21 12a9 9 0 0 1-9 9 9.75 9.75 0 0 1-6.74-2.74L3 16"/><path d="M8 16H3v5"/></symbol>
<symbol id="i-activity" viewBox="0 0 24 24"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></symbol>
<symbol id="i-terminal" viewBox="0 0 24 24"><polyline points="4 17 10 11 4 5"/><line x1="12" x2="20" y1="19" y2="19"/></symbol>
<symbol id="i-wifi" viewBox="0 0 24 24"><path d="M5 12.55a11 11 0 0 1 14.08 0"/><path d="M1.42 9a16 16 0 0 1 21.16 0"/><path d="M8.53 16.11a6 6 0 0 1 6.95 0"/><line x1="12" x2="12.01" y1="20" y2="20"/></symbol>
<symbol id="i-send" viewBox="0 0 24 24"><line x1="22" x2="11" y1="2" y2="13"/><polygon points="22 2 15 22 11 13 2 9 22 2"/></symbol>
<symbol id="i-file" viewBox="0 0 24 24"><path d="M14.5 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V7.5L14.5 2z"/><polyline points="14 2 14 8 20 8"/></symbol>
<symbol id="i-variable" viewBox="0 0 24 24"><path d="M8 21s-4-3-4-9 4-9 4-9"/><path d="M16 3s4 3 4 9-4 9-4 9"/><line x1="15" x2="9" y1="9" y2="15"/><line x1="9" x2="15" y1="9" y2="15"/></symbol>
<symbol id="i-chevron" viewBox="0 0 24 24"><polyline points="6 9 12 15 18 9"/></symbol>
<symbol id="i-code" viewBox="0 0 24 24"><polyline points="16 18 22 12 16 6"/><polyline points="8 6 2 12 8 18"/></symbol>
</defs>
</svg>

<div id="toolbar">
<div class="tb-left">
<div class="brand">
<span class="brand-logo"><svg class="ic ic-lg" aria-hidden="true"><use href="#i-cpu"/></svg></span>
<span>SKETCH STUDIO</span>
<span class="badge">MCU + FPGA</span>
</div>
<span class="tb-sep"></span>
<button id="btn-run" class="btn btn-run" type="button" title="Run your Python sketch on the MCU (Ctrl+Enter)"><svg class="ic" aria-hidden="true"><use href="#i-play"/></svg><span class="lbl">Run Sketch</span></button>
<button id="btn-stop" class="btn btn-stop" type="button" title="Stop a running Python sketch immediately"><svg class="ic" aria-hidden="true"><use href="#i-square"/></svg><span class="lbl">Stop</span></button>
<span class="tb-sep"></span>
<button id="btn-save" class="btn" type="button" title="Save active sketch into flash storage (Ctrl+S)"><svg class="ic" aria-hidden="true"><use href="#i-save"/></svg><span class="lbl">Save</span></button>
<button id="btn-load" class="btn" type="button" title="Browse and load saved .py sketches from flash"><svg class="ic" aria-hidden="true"><use href="#i-folder"/></svg><span class="lbl">Load FS</span></button>
<button id="btn-export" class="btn" type="button" title="Download current sketch as a .py file"><svg class="ic" aria-hidden="true"><use href="#i-download"/></svg><span class="lbl">Export Sketch</span></button>
<button id="btn-clear" class="btn" type="button" title="Clear the console output area"><svg class="ic" aria-hidden="true"><use href="#i-trash"/></svg><span class="lbl">Clear</span></button>
<select id="samples" title="Pick a ready-made Python example sketch">
<option value="">-- Sketch Library --</option>
<optgroup label="Quick Starters (New Users)">
<option value="quick_health">Quick Board &amp; I2C Bus Check</option>
<option value="oled_hello">OLED Telemetry (SDA=7, SCL=6)</option>
<option value="temp_oled">Temp &amp; Pin Poll -&gt; OLED Sketch</option>
<option value="adc_i2c_probe">ADC Analog &amp; I2C Bus Scanner</option>
</optgroup>
<optgroup label="Wi-Fi, Real HTTP GET / POST &amp; JSON">
<option value="wifi_connect_sta">Wi-Fi STA Connect, IP &amp; SSID Scan</option>
<option value="wifi_http_get_live">Real HTTP GET (httpbin) + JSON Extract</option>
<option value="wifi_http_post_live">Real HTTP POST Telemetry + JSON Extract</option>
<option value="wifi_net_check">AP/STA Status, Clients &amp; Scan</option>
</optgroup>
<optgroup label="IR Blaster: Fan &amp; AC">
<option value="ir_atomberg_fan">IR Blaster: Fan (38kHz Frame)</option>
<option value="ir_ac_controller">IR Blaster: Split AC</option>
</optgroup>
<optgroup label="GPIO, PWM &amp; Actuators">
<option value="led_blink">LED Blink Sketch (Custom Pin)</option>
<option value="led_sos">Morse SOS Beacon Sketch</option>
<option value="pwm_led_dimmer">Hardware PWM LED / Motor Sketch</option>
<option value="buzzer_active">Active Buzzer Alert Sketch</option>
<option value="buzzer_tone">Passive Buzzer Tone Sketch</option>
<option value="led_bar_chaser">Multi-Pin LED Bar Chaser Sketch</option>
</optgroup>
<optgroup label="Sensors &amp; OLED">
<option value="sensor_alert">Sensor Trigger -&gt; LED &amp; Buzzer</option>
<option value="btn_oled">Pull-Up Button -&gt; OLED Status</option>
<option value="dual_button_counter">Two-Button Up/Down Counter</option>
<option value="oled_bar_graph">OLED Live Bar Graph (ADC / Pin)</option>
<option value="oled_radar_ping">OLED Sensor Sweep &amp; Pulse Logger</option>
</optgroup>
<optgroup label="Algorithms">
<option value="fib">Fibonacci Recursion Sketch</option>
<option value="fizz">FizzBuzz &amp; Lists Sketch</option>
<option value="dict">Dicts &amp; Strings Sketch</option>
</optgroup>
</select>
</div>
<div class="status-cluster">
<span class="status-pill" title="Wi-Fi addresses and connected devices"><svg class="ic" aria-hidden="true"><use href="#i-wifi"/></svg><span id="net-info">IP: --</span></span>
<span class="status-pill" title="How long the last sketch took to finish"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg><span id="run-stats">0ms</span></span>
<strong id="ws-status" style="color:#f85149;" title="Live connection between your browser and the board">LINK: DOWN</strong>
</div>
</div>

<nav id="main-tabs" role="tablist" aria-label="Studio sections">
<button id="mtab-build" class="mtab active" type="button" role="tab" aria-selected="true" aria-controls="pane-build" data-tab="build"><svg class="ic" aria-hidden="true"><use href="#i-code"/></svg>BUILD<i class="mt-dot"></i></button>
<button id="mtab-board" class="mtab" type="button" role="tab" aria-selected="false" aria-controls="pane-board" data-tab="board"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg>MONITOR<i class="mt-dot"></i></button>
</nav>

<main id="panes">
<section id="pane-build" class="pane active" role="tabpanel" aria-labelledby="mtab-build">
<div id="agent-bar">
<div class="agent-top">
<span class="agent-tag"><svg class="ic" aria-hidden="true"><use href="#i-zap"/></svg>MAKER AGENT</span>
<input id="agent-prompt" type="text" placeholder="Describe steps in plain English, e.g. 'scan i2c bus on sda 7 scl 6 then show temp on oled sda 7 scl 6'">
<button id="btn-agent-build" class="btn btn-agent" type="button" title="Generate Python code from your prompt or preset"><svg class="ic" aria-hidden="true"><use href="#i-zap"/></svg><span class="lbl">Build Sketch</span></button>
<button id="btn-agent-run" class="btn btn-run" type="button" title="Generate Python code and run it right away"><svg class="ic" aria-hidden="true"><use href="#i-play"/></svg><span class="lbl">Build &amp; Run</span></button>
<span id="agent-status">Mode: Real Hardware &amp; HTTP Agent</span>
<button id="btn-agent-collapse" class="btn" type="button" title="Show or hide preset menus and pin boxes"><svg class="ic chev" aria-hidden="true"><use href="#i-chevron"/></svg></button>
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
<option value="chip_temp_read">Read MCU Chip Temp</option>
</select>

<select id="cat-ext" class="cat-select" title="OLED display, I2C bus scan & external trigger pins">
<option value="">[3. OLED, I2C &amp; Trigger]</option>
<option value="oled_telemetry">OLED Status Card (Temp)</option>
<option value="oled_bar">OLED Bar Graph from ADC (IN PIN)</option>
<option value="i2c_bus_scan">Scan I2C Bus on SDA / SCL</option>
<option value="ext_pin_trigger">Pulse External Trigger Pin (OUT PIN)</option>
</select>

<select id="cat-net" class="cat-select" title="Wi-Fi STA connect, real HTTP GET/POST & json.get">
<option value="">[4. Wi-Fi &amp; Real HTTP]</option>
<option value="wifi_status_scan">Wi-Fi IP, Clients &amp; SSID Scan</option>
<option value="wifi_connect_sta">Wi-Fi STA Connect (SSID / Pass)</option>
<option value="http_get_live">Real HTTP GET + json.get</option>
<option value="http_post_live">Real HTTP POST Telemetry + json.get</option>
</select>

<select id="cat-ir" class="cat-select" title="IR blaster control for fans and ACs">
<option value="">[5. IR Blaster: Fan &amp; AC]</option>
<option value="ir_atomberg_fan_cmd">Fan IR Frame (OUT PIN)</option>
<option value="ir_ac_cmd">AC IR Frame (OUT PIN)</option>
</select>

<select id="cat-auto" class="cat-select" title="Chained real hardware & network workflows">
<option value="">[6. Automation Chains]</option>
<option value="chain_ir_alarm_oled">IR Sensor -&gt; Buzzer Pulse -&gt; OLED</option>
<option value="chain_us_oled">Ultrasonic Ping -&gt; Temp &amp; OLED</option>
<option value="chain_wifi_post_oled">Wi-Fi Connect -&gt; HTTP POST -&gt; OLED</option>
</select>
</div>

<div class="agent-slots">
<span class="slot-item" title="Output GPIO number for LED, buzzer, PWM, relay or IR LED">OUT<input id="slot-pin" type="text" value="21"></span>
<span class="slot-item" title="Input GPIO number for button, IR, PIR, ADC or echo pin">IN<input id="slot-inpin" type="text" value="4"></span>
<span class="slot-item" title="Auxiliary GPIO number (such as ultrasonic TRIG)">AUX<input id="slot-auxpin" type="text" value="5"></span>
<span class="slot-item" title="I2C data GPIO (SDA) for OLED or sensors">SDA<input id="slot-sda" type="text" value="7"></span>
<span class="slot-item" title="I2C clock GPIO (SCL) for OLED or sensors">SCL<input id="slot-scl" type="text" value="6"></span>
<span class="slot-item" title="PWM brightness/speed duty from 0 to 255">DUTY<input id="slot-val" type="text" value="160"></span>
<span class="slot-item" title="How many times to repeat loops or pulses">CNT<input id="slot-cnt" type="text" value="4"></span>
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
<div id="split-resizer" title="Drag up or down to resize the editor and lower panels"></div>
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
<div id="vsplit-resizer" title="Drag left or right to resize the console and variables panel"></div>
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
<div class="help-sec">
<h4>Quick start</h4>
<ul>
<li>Connect your phone or laptop to Wi-Fi <code>PYTHON-BOX</code> (password <code>12345678</code>) and open <code>http://192.168.4.1</code>.</li>
<li>Pick a starter from <b>Sketch Library</b> or <b>Maker Agent</b>, then click <b>Run Sketch</b> (<span class="kbd">Ctrl</span>+<span class="kbd">Enter</span>).</li>
<li>Drag the horizontal bar between the editor and console/variables, or the vertical bar between console and variables, to adjust panel sizes.</li>
</ul>
</div>
<div class="help-sec">
<h4>Board API quick reference</h4>
<div class="tbl-scroll"><table class="api-table">
<thead><tr><th>Call</th><th>What it does</th></tr></thead>
<tbody>
<tr><td><code>gpio.read(pin, pullup=0)</code> / <code>gpio.write(pin, val)</code></td><td>Read or write a digital GPIO pin (<code>0</code> or <code>1</code>).</td></tr>
<tr><td><code>pwm.write(pin, duty, freq=1000)</code></td><td>Hardware PWM output (duty <code>0..255</code>, frequency in Hz).</td></tr>
<tr><td><code>adc.read(pin)</code></td><td>Read analog voltage on an ADC pin (returns <code>0..4095</code>).</td></tr>
<tr><td><code>i2c.scan(sda, scl)</code></td><td>Find connected I2C devices on the bus (returns decimal addresses).</td></tr>
<tr><td><code>oled.init(addr, sda, scl)</code> / <code>oled.clear()</code> / <code>oled.text(...)</code> / <code>oled.show()</code></td><td>Draw text, pixels, or boxes on a 128x64 I2C OLED screen.</td></tr>
<tr><td><code>wifi.connect(ssid, pass, timeout_ms)</code> / <code>wifi.scan()</code> / <code>wifi.ip()</code> / <code>wifi.sta_ip()</code></td><td>Connect to a router, scan nearby Wi-Fi networks, and check IP addresses.</td></tr>
<tr><td><code>http.get(url)</code> / <code>http.post(url, body)</code> / <code>json.get(text, key)</code></td><td>Make plain <code>http://</code> web calls and read top-level JSON fields.</td></tr>
<tr><td><code>sensor.temp_c()</code> / <code>time.sleep(s)</code> / <code>time.sleep_ms(ms)</code> / <code>time.ticks_ms()</code></td><td>Read internal chip temperature and pause or measure elapsed time.</td></tr>
</tbody>
</table></div>
</div>
</div>
</div>
</section>

<section id="pane-board" class="pane" role="tabpanel" aria-labelledby="mtab-board">
<div id="board-panel">
<div class="board-head">
<span class="board-title"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg>BOARD MONITOR <span class="board-sub">Live MCU &amp; FPGA hardware telemetry, storage manager &amp; PicoRV32 SPI loader</span></span>
<div class="board-actions">
<span id="sys-live" class="live"><i></i><span id="sys-live-txt">MANUAL</span></span>
<button id="btn-sys-refresh" class="btn" type="button" title="Fetch fresh readings from the board right now"><svg class="ic" aria-hidden="true"><use href="#i-activity"/></svg>Refresh Now</button>
<button id="btn-sys-poll" class="btn" type="button" title="Automatically refresh board metrics every 1 second"><svg class="ic" aria-hidden="true"><use href="#i-refresh"/></svg>Auto Poll (1s)</button>
</div>
</div>

<div class="guide-banner">
<strong>New here?</strong> Cards shift to <strong>amber</strong> when a value is suboptimal and <strong>red</strong> when a value reaches a non-acceptable threshold. Hover or read the note under each card to see what the number means.
</div>

<div class="stat-cards">
<div class="stat-card" id="card-chip">
<span class="stat-lbl">MCU SILICON</span>
<span class="stat-val" id="stat-chip">--</span>
<span class="stat-hint" id="stat-cpu">CPU clock: --</span>
</div>
<div class="stat-card" id="card-heap">
<span class="stat-lbl">FREE HEAP</span>
<span class="stat-val" id="stat-heap">--</span>
<span class="stat-hint" id="stat-maxalloc">Warn &lt;60KB · Crit &lt;30KB</span>
</div>
<div class="stat-card" id="card-psram">
<span class="stat-lbl">EXTERNAL PSRAM</span>
<span class="stat-val" id="stat-psram">--</span>
<span class="stat-hint">Optional QSPI/OPI RAM; base boards without PSRAM show None.</span>
</div>
<div class="stat-card" id="card-temp">
<span class="stat-lbl">CHIP TEMP</span>
<span class="stat-val" id="stat-temp">--</span>
<span class="stat-hint">Warn ≥68°C · Crit ≥80°C (die sensor)</span>
</div>
<div class="stat-card" id="card-rst">
<span class="stat-lbl">LAST RESET &amp; SDK</span>
<span class="stat-val" id="stat-rst">--</span>
<span class="stat-hint" id="stat-sdk">SDK: -- · Brownout/WDT turns red</span>
</div>
<div class="stat-card" id="card-sketch">
<span class="stat-lbl">FIRMWARE PARTITION</span>
<span class="stat-val" id="stat-sketch">--</span>
<span class="stat-hint" id="stat-flash">Flash: --</span>
</div>
<div class="stat-card" id="card-fs">
<span class="stat-lbl">LITTLEFS STORAGE</span>
<span class="stat-val" id="stat-fs">--</span>
<span class="stat-hint" id="stat-fs-free">Warn &lt;128KB · Crit &lt;64KB free</span>
</div>
<div class="stat-card" id="card-up">
<span class="stat-lbl">UPTIME &amp; PYTHON VM</span>
<span class="stat-val" id="stat-up">--</span>
<span class="stat-hint" id="stat-run">VM: IDLE</span>
</div>
<div class="stat-card" id="card-wifi">
<span class="stat-lbl">WI-FI &amp; LINK</span>
<span class="stat-val" id="stat-wifi">--</span>
<span class="stat-hint" id="stat-ips">IPs: --</span>
</div>
<div class="stat-card" id="card-rssi">
<span class="stat-lbl">STA SIGNAL &amp; MAC</span>
<span class="stat-val" id="stat-rssi">--</span>
<span class="stat-hint" id="stat-mac">MAC: -- · Warn ≤-67 · Crit ≤-80dBm</span>
</div>
<div class="stat-card" id="card-fpga">
<span class="stat-lbl">RENESAS FORGEFPA</span>
<span class="stat-val" id="stat-bit">SLG47910V</span>
<span class="stat-hint" id="stat-fpga-detail">SPI CS=10 SCK=12 MOSI=11 MISO=13</span>
</div>
<div class="stat-card" id="card-oled">
<span class="stat-lbl">I2C DISPLAY BUS</span>
<span class="stat-val" id="stat-oled">--</span>
<span class="stat-hint">Default I2C pins: SDA=7, SCL=6, address 0x3C.</span>
</div>
</div>

<div class="mon-grid">
<div class="mon-box">
<div class="mon-top">
<span class="mon-label"><svg class="ic" aria-hidden="true"><use href="#i-terminal"/></svg>PICORV32 32-BIT HEX WORD LOADER (SPI)</span>
<select id="rv-preset" title="Pick a common 32-bit RISC-V instruction sequence">
<option value="">-- Common RV32I Sequences --</option>
<option value="nop_sled">1. NOP Sled &amp; Register Add</option>
<option value="counter_loop">2. Counter Init &amp; Compare</option>
<option value="bitmask_logic">3. Bitwise OR / AND / XOR</option>
<option value="branch_skip">4. Unconditional Jump (JAL)</option>
<option value="shift_pack">5. Bit Shifts (SLLI / SRLI)</option>
<option value="sub_compare">6. Subtraction &amp; Set-Less-Than</option>
<option value="lui_upper">7. Load Upper Immediate (LUI)</option>
<option value="fence_nop">8. Memory Fence &amp; NOP</option>
</select>
</div>
<div class="mon-help">
<strong>What this does:</strong> Streams 32-bit RV32I machine-code hex words (little-endian) over SPI (<code>CS=10, SCK=12, MOSI=11, MISO=13</code>) to the FPGA's PicoRV32 soft-core.
</div>
<div id="rv-explain" class="rv-explain">
<strong>Instruction guide:</strong> Choose a sequence above to see what each 32-bit instruction does in plain English before sending it over SPI.
</div>
<div id="starter-row">
<button id="btn-rv-send" class="btn btn-agent" type="button" title="Stream these 32-bit words over SPI right now"><svg class="ic" aria-hidden="true"><use href="#i-send"/></svg>Send 32-Bit Words</button>
</div>
<textarea id="rv-hex-input" spellcheck="false" placeholder="Enter 32-bit hex words, e.g. 0x00500093 0x00A00113 0x002081B3 0x00000013"></textarea>
<div id="rv-status">Ready to stream 32-bit words over SPI on CS=10.</div>
</div>

<div class="mon-box">
<div class="mon-top">
<span class="mon-label"><svg class="ic" aria-hidden="true"><use href="#i-folder"/></svg>LITTLEFS FILE MANAGER</span>
<button id="btn-fs-refresh" class="btn" type="button" title="Refresh the list of files stored on flash"><svg class="ic" aria-hidden="true"><use href="#i-refresh"/></svg>Refresh Files</button>
</div>
<div class="mon-help">
<strong>Protected core files:</strong> <code>main.py</code>, <code>bitstream.bin</code>, and <code>index.html</code> cannot be edited or deleted here. Upload small helper/data files (max 64 KB, keeping 64 KB free flash) and delete only your own uploaded files when done.
</div>
<div class="upload-bar">
<input id="fs-upload-file" type="file" title="Choose a small file to upload to LittleFS">
<button id="btn-fs-upload" class="btn btn-agent" type="button"><svg class="ic" aria-hidden="true"><use href="#i-download"/></svg>Upload File</button>
</div>
<div id="fs-status">Core files protected · Max upload 64 KB · 64 KB free headroom enforced.</div>
<div id="fs-file-list" class="fs-list">Loading file list...</div>
</div>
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

      const editorCardEl = document.getElementById('editor-card');
      const varsCardEl = document.getElementById('vars-card');
      const hResizerEl = document.getElementById('split-resizer');
      const vResizerEl = document.getElementById('vsplit-resizer');

      const agentPromptEl = document.getElementById('agent-prompt');
      const agentStatusEl = document.getElementById('agent-status');
      const slotPinEl = document.getElementById('slot-pin');
      const slotInPinEl = document.getElementById('slot-inpin');
      const slotAuxPinEl = document.getElementById('slot-auxpin');
      const slotSdaEl = document.getElementById('slot-sda');
      const slotSclEl = document.getElementById('slot-scl');
      const slotValEl = document.getElementById('slot-val');
      const slotCntEl = document.getElementById('slot-cnt');
      const catSelectIds = ['cat-gpio', 'cat-sensors', 'cat-ext', 'cat-net', 'cat-ir', 'cat-auto'];

      const sysPollBtnEl = document.getElementById('btn-sys-poll');
      const sysLiveEl = document.getElementById('sys-live');
      const sysLiveTxtEl = document.getElementById('sys-live-txt');
      const rvPresetEl = document.getElementById('rv-preset');
      const rvHexInputEl = document.getElementById('rv-hex-input');
      const rvExplainEl = document.getElementById('rv-explain');
      const rvStatusEl = document.getElementById('rv-status');
      const fsFileListEl = document.getElementById('fs-file-list');
      const fsUploadFileEl = document.getElementById('fs-upload-file');
      const fsStatusEl = document.getElementById('fs-status');

      const PROTECTED_FILES = new Set(['main.py', 'bitstream.bin', 'index.html']);
      const MAX_UPLOAD_BYTES = 65536;
      const FS_HEADROOM_BYTES = 65536;
      let latestFsFreeBytes = null;

      let ws = null;
      let reconnectTimer = null;
      let sysPollTimer = null;
      let runStartMs = 0;
      let outLineCount = 0;
      let errorLine = 0;
      let lintLines = new Set();
      let activeTab = 'main.py';
      let lastSelectedIntent = '';

      const isCoreFile = (fn) => PROTECTED_FILES.has(String(fn || '').replace(/^\/+/, '').toLowerCase());
      const setCardLevel = (cardId, level) => {
        const el = document.getElementById(cardId);
        if (!el) return;
        el.classList.remove('bg-warn', 'bg-crit');
        if (level === 'warn') el.classList.add('bg-warn');
        else if (level === 'crit') el.classList.add('bg-crit');
      };

      // Resizable horizontal split (editor vs bottom console+vars)
      (() => {
        const paneBuild = document.getElementById('pane-build');
        const getPointerY = (ev) => (ev.touches && ev.touches[0]) ? ev.touches[0].clientY : ev.clientY;
        const onStart = (ev) => {
          ev.preventDefault();
          hResizerEl.classList.add('dragging');
          const rect = paneBuild.getBoundingClientRect();
          const onMove = (mEv) => {
            const y = getPointerY(mEv);
            const rel = y - rect.top;
            const pct = Math.max(18, Math.min(78, (rel / Math.max(200, rect.height)) * 100));
            editorCardEl.style.flex = '0 0 ' + pct.toFixed(1) + '%';
          };
          const onEnd = () => {
            hResizerEl.classList.remove('dragging');
            window.removeEventListener('mousemove', onMove);
            window.removeEventListener('mouseup', onEnd);
            window.removeEventListener('touchmove', onMove);
            window.removeEventListener('touchend', onEnd);
          };
          window.addEventListener('mousemove', onMove);
          window.addEventListener('mouseup', onEnd);
          window.addEventListener('touchmove', onMove, { passive: false });
          window.addEventListener('touchend', onEnd);
        };
        hResizerEl.addEventListener('mousedown', onStart);
        hResizerEl.addEventListener('touchstart', onStart, { passive: false });
      })();

      // Resizable vertical split (console vs variables panel)
      (() => {
        const bottomSplit = document.getElementById('bottom-split');
        const getPointerX = (ev) => (ev.touches && ev.touches[0]) ? ev.touches[0].clientX : ev.clientX;
        const onStart = (ev) => {
          ev.preventDefault();
          vResizerEl.classList.add('dragging');
          const rect = bottomSplit.getBoundingClientRect();
          const onMove = (mEv) => {
            const x = getPointerX(mEv);
            const distFromRight = rect.right - x;
            const clamped = Math.max(140, Math.min(rect.width * 0.65, distFromRight));
            varsCardEl.style.flex = '0 0 ' + Math.round(clamped) + 'px';
          };
          const onEnd = () => {
            vResizerEl.classList.remove('dragging');
            window.removeEventListener('mousemove', onMove);
            window.removeEventListener('mouseup', onEnd);
            window.removeEventListener('touchmove', onMove);
            window.removeEventListener('touchend', onEnd);
          };
          window.addEventListener('mousemove', onMove);
          window.addEventListener('mouseup', onEnd);
          window.addEventListener('touchmove', onMove, { passive: false });
          window.addEventListener('touchend', onEnd);
        };
        vResizerEl.addEventListener('mousedown', onStart);
        vResizerEl.addEventListener('touchstart', onStart, { passive: false });
      })();

      const RV_PRESETS = {
        nop_sled: {
          words: '0x00500093 0x00A00113 0x002081B3 0x00000013',
          explain: '<strong>NOP Sled &amp; Register Add:</strong> Puts <code>5</code> into register <code>x1</code>, puts <code>10</code> into <code>x2</code>, adds them into <code>x3</code> (<code>15</code>), and finishes with a harmless <code>NOP</code> (do nothing). Great for checking basic SPI word streaming.'
        },
        counter_loop: {
          words: '0x00000293 0x00128293 0x00100313 0x0062E363 0x00000013',
          explain: '<strong>Counter Init &amp; Compare:</strong> Sets counter <code>x5 = 0</code>, increments <code>x5</code> by <code>1</code>, loads comparison target <code>1</code> into <code>x6</code>, uses a branch-if-less-than-unsigned (<code>BLTU</code>) check, and ends with <code>NOP</code>.'
        },
        bitmask_logic: {
          words: '0x0AA00393 0x05500413 0x0083E4B3 0x0083C533',
          explain: '<strong>Bitwise OR / AND / XOR:</strong> Loads alternating bit patterns <code>0xAA</code> into <code>x7</code> and <code>0x55</code> into <code>x8</code>, computes bitwise <code>OR</code> (<code>0xFF</code>) into <code>x9</code>, and bitwise <code>XOR</code> (<code>0xFF</code>) into <code>x10</code>.'
        },
        branch_skip: {
          words: '0x00100593 0x0080006F 0x00200593 0x00000013',
          explain: '<strong>Unconditional Jump (JAL):</strong> Sets <code>x11 = 1</code>, jumps forward over the next instruction using <code>JAL</code>, skips setting <code>x11 = 2</code>, and lands on <code>NOP</code>.'
        },
        shift_pack: {
          words: '0x00300613 0x00461613 0x00265693 0x00000013',
          explain: '<strong>Bit Shifts (SLLI / SRLI):</strong> Loads <code>3</code> into <code>x12</code>, shifts left by <code>4</code> bits (multiply by 16) into <code>x12</code>, shifts right by <code>2</code> bits into <code>x13</code>, and ends with <code>NOP</code>.'
        },
        sub_compare: {
          words: '0x01400713 0x00700793 0x40F70833 0x00F728B3',
          explain: '<strong>Subtraction &amp; Set-Less-Than:</strong> Loads <code>20</code> into <code>x14</code> and <code>7</code> into <code>x15</code>, subtracts <code>x14 - x15</code> (<code>13</code>) into <code>x16</code>, and sets <code>x17 = 1</code> if <code>x14 &lt; x15</code> else <code>0</code>.'
        },
        lui_upper: {
          words: '0x12345937 0x00090993 0x00000013',
          explain: '<strong>Load Upper Immediate (LUI):</strong> Places constant <code>0x12345000</code> into the upper 20 bits of <code>x18</code>, copies it into <code>x19</code>, and executes <code>NOP</code>.'
        },
        fence_nop: {
          words: '0x0330000F 0x00000013 0x00000013 0x00000013',
          explain: '<strong>Memory Fence &amp; NOP:</strong> Issues a RISC-V <code>FENCE</code> instruction to order memory/I/O accesses followed by three <code>NOP</code> padding words.'
        }
      };

      const TAB_NAMES = ['build', 'board'];
      const toastEl = document.getElementById('toast');
      let toastTimer = null;
      const toast = (msg, bad) => {
        toastEl.textContent = msg;
        toastEl.className = 'show' + (bad ? ' bad' : '');
        if (toastTimer) clearTimeout(toastTimer);
        toastTimer = setTimeout(() => { toastEl.className = ''; }, 2000);
      };

      const requestSysTelemetry = () => {
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('SYS::');
        }
      };

      const requestFsList = () => {
        if (ws && ws.readyState === WebSocket.OPEN) {
          ws.send('FS_LIST::');
        }
      };

      const switchTab = (name) => {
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
        if (name === 'board') { requestSysTelemetry(); requestFsList(); }
      };

      const copyTextToClipboard = (text, btn) => {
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
            ta.value = text; document.body.appendChild(ta); ta.select();
            try { document.execCommand('copy'); } catch (_) {}
            ta.remove(); markCopied();
          });
        } else {
          const ta = document.createElement('textarea');
          ta.value = text; document.body.appendChild(ta); ta.select();
          try { document.execCommand('copy'); } catch (_) {}
          ta.remove(); markCopied();
        }
      };

      copyCodeBtnEl.addEventListener('click', () => copyTextToClipboard(codeEl.value, copyCodeBtnEl));
      copyOutBtnEl.addEventListener('click', () => copyTextToClipboard(outEl.textContent || '', copyOutBtnEl));

      const tabs = {
        'main.py': [
          '# Quick Start Sketch (MCU + OLED + I2C)',
          'sda_pin = 7         # CHANGE THIS to your OLED/I2C SDA GPIO',
          'scl_pin = 6         # CHANGE THIS to your OLED/I2C SCL GPIO',
          'print("Chip temp C:", round(sensor.temp_c(), 1))',
          'print("AP IP:", wifi.ip(), "STA IP:", wifi.sta_ip())',
          'devs = i2c.scan(sda_pin, scl_pin)',
          'print("I2C devices found:", devs)',
          'ok = oled.init(0x3C, sda_pin, scl_pin)',
          'if ok:',
          '    oled.clear()',
          '    oled.rect(0, 0, 128, 64, 1)',
          '    oled.text("BOARD READY", 8, 10)',
          '    oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 8, 28)',
          '    oled.show()',
          '    print("OLED updated successfully")',
          'else:',
          '    print("No OLED at 0x3C (check wiring on SDA/SCL)")'
        ].join('\n'),
        'sensors_oled.py': [
          '# Poll chip temperature & digital input pin with live OLED output',
          'dig_pin = 4         # CHANGE THIS to your button/sensor GPIO',
          'use_pullup = 1      # 1 for internal pull-up, 0 for plain input',
          'poll_count = 5',
          'poll_ms = 500',
          'oled.init(0x3C, 7, 6)',
          'for i in range(poll_count):',
          '    t = round(sensor.temp_c(), 1)',
          '    pin_val = gpio.read(dig_pin, use_pullup)',
          '    oled.clear()',
          '    oled.text(f"SAMPLE #{i + 1}", 4, 6)',
          '    oled.text(f"TEMP: {t} C", 4, 22)',
          '    oled.text(f"PIN {dig_pin}: {pin_val}", 4, 38)',
          '    oled.show()',
          '    print("Sample", i + 1, "Temp C:", t, "Pin", dig_pin, ":", pin_val)',
          '    time.sleep_ms(poll_ms)'
        ].join('\n'),
        'algos.py': [
          '# Recursive Fibonacci sketch',
          'max_n = 10',
          'def fib(n):',
          '    if n <= 1:',
          '        return n',
          '    return fib(n - 1) + fib(n - 2)',
          'for i in range(max_n):',
          '    print(f"fib({i}) = {fib(i)}")'
        ].join('\n')
      };

      const SAMPLES = {
        quick_health: tabs['main.py'],
        oled_hello: tabs['main.py'],
        temp_oled: tabs['sensors_oled.py'],
        adc_i2c_probe: [
          '# Probe an ADC pin and scan I2C addresses on explicit SDA/SCL pins',
          'adc_pin = 1',
          'sda_pin = 7',
          'scl_pin = 6',
          'raw_adc = adc.read(adc_pin)',
          'found = i2c.scan(sda_pin, scl_pin)',
          'print(f"ADC pin {adc_pin} reading: {raw_adc}")',
          'print("I2C devices found (dec):", found)'
        ].join('\n'),
        wifi_connect_sta: [
          '# Connect STA to Wi-Fi AP, inspect IPs & scan nearby SSIDs',
          'ssid = "YOUR_WIFI_SSID"',
          'password = "YOUR_WIFI_PASS"',
          'ok = wifi.connect(ssid, password, 15000)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip(), "AP IP:", wifi.ip())',
          'print("Nearby Wi-Fi SSIDs:", wifi.scan())'
        ].join('\n'),
        wifi_http_get_live: [
          '# Connect STA to Wi-Fi, perform HTTP GET & extract JSON fields',
          'ssid = "YOUR_WIFI_SSID"',
          'password = "YOUR_WIFI_PASS"',
          'ok = wifi.connect(ssid, password, 15000)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip())',
          'if ok:',
          '    temp_val = round(sensor.temp_c(), 1)',
          '    body = http.get(f"http://httpbin.org/get?temp={temp_val}")',
          '    print("GET bytes:", len(body))',
          '    print("Origin IP:", json.get(body, "origin"))'
        ].join('\n'),
        wifi_http_post_live: [
          '# Connect STA to Wi-Fi, POST live telemetry over HTTP & inspect response',
          'ssid = "YOUR_WIFI_SSID"',
          'password = "YOUR_WIFI_PASS"',
          'ok = wifi.connect(ssid, password)',
          'print("STA connected:", ok, "STA IP:", wifi.sta_ip())',
          'if ok:',
          '    payload = "ip=" + wifi.sta_ip() + "&temp_c=" + str(round(sensor.temp_c(), 1))',
          '    resp = http.post("http://httpbin.org/post", payload)',
          '    print("POST bytes:", len(resp))',
          '    print("Data echoed:", json.get(resp, "data"))'
        ].join('\n'),
        wifi_net_check: [
          '# Print AP IP, STA IP, connected AP client count & scanned Wi-Fi networks',
          'print("AP IP:", wifi.ip(), "STA IP:", wifi.sta_ip(), "AP Clients:", wifi.clients())',
          'print("Scanned SSIDs:", wifi.scan())'
        ].join('\n'),
        ir_atomberg_fan: [
          '# IR Blaster for 38 kHz modulated bursts on ir_pin',
          'ir_pin = 21',
          'def burst_38k(pin, cycles):',
          '    pwm.write(pin, 128, 38000)',
          '    ms = cycles // 38',
          '    if ms < 1:',
          '        ms = 1',
          '    time.sleep_ms(ms)',
          '    pwm.write(pin, 0, 38000)',
          'for _ in range(2):',
          '    burst_38k(ir_pin, 340)',
          '    time.sleep_ms(4)',
          '    for bit_idx in range(32):',
          '        burst_38k(ir_pin, 22)',
          '        time.sleep_ms(2)',
          '    time.sleep_ms(80)',
          'gpio.write(ir_pin, 0)',
          'print("IR fan frame sent on pin", ir_pin)'
        ].join('\n'),
        ir_ac_controller: [
          '# IR Blaster 38 kHz pulse train on ir_pin',
          'ir_pin = 21',
          'pwm.write(ir_pin, 128, 38000)',
          'time.sleep_ms(9)',
          'pwm.write(ir_pin, 0, 38000)',
          'time.sleep_ms(4)',
          'pwm.write(ir_pin, 128, 38000)',
          'time.sleep_ms(2)',
          'pwm.write(ir_pin, 0, 38000)',
          'gpio.write(ir_pin, 0)',
          'print("AC IR burst sent on pin", ir_pin)'
        ].join('\n'),
        led_blink: [
          '# Blink an LED on any GPIO pin',
          'led_pin = 21',
          'for step in range(6):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(140)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(140)',
          '    print("Blink step:", step, "on pin", led_pin)'
        ].join('\n'),
        led_sos: [
          '# Morse SOS (... --- ...) on a configurable LED pin',
          'led_pin = 21',
          'def pulse(ms):',
          '    gpio.write(led_pin, 1)',
          '    time.sleep_ms(ms)',
          '    gpio.write(led_pin, 0)',
          '    time.sleep_ms(120)',
          'for _ in range(3): pulse(120)',
          'time.sleep_ms(240)',
          'for _ in range(3): pulse(360)',
          'time.sleep_ms(240)',
          'for _ in range(3): pulse(120)',
          'print("SOS sent on pin", led_pin)'
        ].join('\n'),
        pwm_led_dimmer: [
          '# Hardware PWM (LEDC) sweep on a configurable GPIO pin',
          'pwm_pin = 21',
          'for duty in [0, 64, 128, 192, 255, 64, 0]:',
          '    pwm.write(pwm_pin, duty, 1000)',
          '    print("Pin", pwm_pin, "PWM duty:", duty)',
          '    time.sleep_ms(80)',
          'pwm.write(pwm_pin, 0, 1000)'
        ].join('\n'),
        buzzer_active: [
          '# Active buzzer beep pattern on a configurable GPIO pin',
          'buzz_pin = 5',
          'for i in range(4):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(100)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(150)',
          '    print("Beep", i + 1)'
        ].join('\n'),
        buzzer_tone: [
          '# Passive buzzer square-wave tone on a configurable GPIO pin',
          'buzz_pin = 5',
          'for _ in range(80):',
          '    gpio.write(buzz_pin, 1)',
          '    time.sleep_ms(2)',
          '    gpio.write(buzz_pin, 0)',
          '    time.sleep_ms(2)',
          'print("Tone finished on pin", buzz_pin)'
        ].join('\n'),
        led_bar_chaser: [
          '# Chase across a list of custom LED pins',
          'led_pins = [21, 5, 4]',
          'for r in range(3):',
          '    for p in led_pins:',
          '        gpio.write(p, 1)',
          '        time.sleep_ms(160)',
          '        gpio.write(p, 0)',
          '    print("Round", r + 1, "complete")'
        ].join('\n'),
        sensor_alert: [
          '# Sensor input driving indicator LED and alarm output',
          'sensor_pin = 6',
          'alert_pin = 5',
          'for tick in range(10):',
          '    trig = gpio.read(sensor_pin, 0)',
          '    gpio.write(alert_pin, 1 if trig == 1 else 0)',
          '    print("Tick", tick, "sensor:", trig)',
          '    time.sleep_ms(180)',
          'gpio.write(alert_pin, 0)'
        ].join('\n'),
        btn_oled: [
          '# Button reader showing live state on OLED',
          'btn_pin = 4',
          'oled.init(0x3C, 7, 6)',
          'for step in range(15):',
          '    b = gpio.read(btn_pin, 1)',
          '    oled.clear()',
          '    oled.text(f"BTN PIN {btn_pin}", 4, 8)',
          '    oled.text("PRESSED" if b == 0 else "RELEASED", 4, 28)',
          '    oled.show()',
          '    time.sleep_ms(150)'
        ].join('\n'),
        dual_button_counter: [
          '# Two-button counter displayed on OLED',
          'up_pin = 4',
          'down_pin = 5',
          'oled.init(0x3C, 7, 6)',
          'count = 0',
          'for _ in range(20):',
          '    if gpio.read(up_pin, 1) == 0: count += 1',
          '    if gpio.read(down_pin, 1) == 0: count -= 1',
          '    oled.clear()',
          '    oled.text(f"COUNT: {count}", 4, 24)',
          '    oled.show()',
          '    time.sleep_ms(140)'
        ].join('\n'),
        oled_bar_graph: [
          '# Live OLED bar graph from ADC pin',
          'adc_pin = 1',
          'oled.init(0x3C, 7, 6)',
          'for step in range(12):',
          '    raw = adc.read(adc_pin)',
          '    w = (raw * 112) // 4095',
          '    oled.clear()',
          '    oled.text(f"ADC {adc_pin}: {raw}", 4, 6)',
          '    oled.rect(4, 24, 120, 16, 1)',
          '    for x in range(w):',
          '        for y in range(27, 37):',
          '            oled.pixel(8 + x, y, 1)',
          '    oled.show()',
          '    time.sleep_ms(150)'
        ].join('\n'),
        oled_radar_ping: [
          '# Ultrasonic pulse sweep & logger on OLED',
          'trig_pin = 5',
          'echo_pin = 4',
          'oled.init(0x3C, 7, 6)',
          'for s in range(8):',
          '    gpio.write(trig_pin, 1)',
          '    time.sleep_ms(5)',
          '    gpio.write(trig_pin, 0)',
          '    st = gpio.read(echo_pin, 0)',
          '    oled.clear()',
          '    oled.text(f"PING #{s + 1} ECHO:{st}", 4, 12)',
          '    oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 4, 30)',
          '    oled.show()',
          '    time.sleep_ms(160)'
        ].join('\n'),
        fib: tabs['algos.py'],
        fizz: [
          '# FizzBuzz & list mutation sketch',
          'nums = []',
          'for n in range(1, 21):',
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
        chip_temp_read: 'read chip temperature',
        oled_telemetry: 'show temp on oled sda 7 scl 6',
        oled_bar: 'draw adc bar on oled from in pin 1 sda 7 scl 6',
        i2c_bus_scan: 'scan i2c bus on sda 7 scl 6',
        ext_pin_trigger: 'pulse trigger pin 21 for 3 shots',
        wifi_status_scan: 'scan wifi ssids and print ip',
        wifi_connect_sta: 'connect ssid YOUR_WIFI_SSID pass YOUR_WIFI_PASS',
        http_get_live: 'http get http://httpbin.org/get',
        http_post_live: 'http post http://httpbin.org/post',
        ir_atomberg_fan_cmd: 'send ir fan frame on out pin 21',
        ir_ac_cmd: 'send ir ac cool 24c on out pin 21',
        chain_ir_alarm_oled: 'read ir obstacle sensor on in pin 4 then pulse actuator on out pin 5 then show temp on oled sda 7 scl 6',
        chain_us_oled: 'read ultrasonic trig pin 5 echo pin 4 then show temp on oled sda 7 scl 6',
        chain_wifi_post_oled: 'connect ssid YOUR_WIFI_SSID pass YOUR_WIFI_PASS then http post http://httpbin.org/post then show temp on oled sda 7 scl 6'
      };

      const parsePromptOverrides = (rawPrompt) => {
        const p = String(rawPrompt || '').toLowerCase();
        const trigM   = p.match(/\btrig(?:ger)?\s*pin\s+(\d+)\b/);
        const echoM   = p.match(/\becho\s*pin\s+(\d+)\b/);
        const outPinM = p.match(/\b(?:led|pwm|out|output|buzz|buzzer|relay|ir)?\s*pin\s+(\d+)\b/);
        const inPinM  = p.match(/\b(?:in|input|btn|button|sensor|adc|ir|pir)\s*pin\s+(\d+)\b/);
        const sdaM    = p.match(/\bsda\s+(\d+)\b/);
        const sclM    = p.match(/\bscl\s+(\d+)\b/);
        const valM    = p.match(/\b(?:val|value|duty|speed)\s+(\d+)\b/);
        const cntM    = p.match(/\b(\d+)\s*(?:times|blinks|steps|samples|loops|cycles|shots)\b/);

        if (trigM)   slotAuxPinEl.value = trigM[1];
        if (echoM)   slotInPinEl.value = echoM[1];
        if (outPinM) slotPinEl.value = outPinM[1];
        if (inPinM)  slotInPinEl.value = inPinM[1];
        if (sdaM)    slotSdaEl.value = sdaM[1];
        if (sclM)    slotSclEl.value = sclM[1];
        if (valM)    slotValEl.value = valM[1];
        if (cntM)    slotCntEl.value = cntM[1];
      };

      const detectStepIntent = (stepText) => {
        const p = String(stepText || '').toLowerCase();
        if (p.includes('fan') && p.includes('ir')) return 'ir_atomberg_fan_cmd';
        if (p.includes('ac') && (p.includes('ir') || p.includes('cool') || p.includes('24c'))) return 'ir_ac_cmd';
        if (p.includes('ultrasonic') || p.includes('echo') || p.includes('trig')) return 'ultrasonic_ping';
        if (p.includes('pir') || p.includes('motion')) return 'pir_motion';
        if (p.includes('ir') || p.includes('obstacle')) return 'ir_obstacle';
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
        if (p.includes('adc') || p.includes('analog')) return 'adc_analog_read';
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
        const { pin, inPin, auxPin, sda, scl, val, cnt } = ctx;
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
              'print("Pulsed pin ' + pin + ' x' + cnt + '")'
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
              '    gpio.write(' + auxPin + ', 1)',
              '    time.sleep_ms(5)',
              '    gpio.write(' + auxPin + ', 0)',
              '    _echo = gpio.read(' + inPin + ', 0)',
              '    print(f"US sample {_u}: trig=' + auxPin + ' echo=' + inPin + ' state={_echo}")',
              '    time.sleep_ms(120)'
            );
            break;
          case 'ir_obstacle':
            lines.push(
              'for _i in range(' + cnt + '):',
              '    print(f"IR pin ' + inPin + ' reading={gpio.read(' + inPin + ', 1)}")',
              '    time.sleep_ms(150)'
            );
            break;
          case 'pir_motion':
            lines.push(
              'for _m in range(' + cnt + '):',
              '    print(f"PIR pin ' + inPin + ' motion={gpio.read(' + inPin + ', 0)}")',
              '    time.sleep_ms(200)'
            );
            break;
          case 'adc_analog_read':
            lines.push(
              'for _a in range(' + cnt + '):',
              '    print(f"ADC pin ' + inPin + ' raw={adc.read(' + inPin + ')}")',
              '    time.sleep_ms(140)'
            );
            break;
          case 'chip_temp_read':
            lines.push('print("Chip temp C:", round(sensor.temp_c(), 1))');
            break;
          case 'oled_telemetry':
            lines.push(
              'oled.init(0x3C, ' + sda + ', ' + scl + ')',
              'oled.clear()',
              'oled.rect(0, 0, 128, 64, 1)',
              'oled.text("SKETCH STUDIO", 8, 8)',
              'oled.text(f"TEMP: {round(sensor.temp_c(), 1)} C", 8, 26)',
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
              'oled.show()'
            );
            break;
          case 'i2c_bus_scan':
            lines.push('print("I2C (' + sda + ',' + scl + ') devices:", i2c.scan(' + sda + ', ' + scl + '))');
            break;
          case 'ext_pin_trigger':
            lines.push(
              'for _s in range(' + cnt + '):',
              '    gpio.write(' + pin + ', 1)',
              '    time.sleep_ms(80)',
              '    gpio.write(' + pin + ', 0)',
              '    time.sleep_ms(220)'
            );
            break;
          case 'wifi_status_scan':
            lines.push(
              'print("AP IP:", wifi.ip(), "STA IP:", wifi.sta_ip(), "Clients:", wifi.clients())',
              'print("Wi-Fi SSIDs:", wifi.scan())'
            );
            break;
          case 'wifi_connect_sta':
            lines.push(
              '_ok = wifi.connect("' + ssidVal + '", "' + passVal + '")',
              'print("STA connected:", _ok, "STA IP:", wifi.sta_ip())'
            );
            break;
          case 'http_get_live':
            lines.push(
              '_res = http.get("' + defaultGetUrl + '?temp=" + str(round(sensor.temp_c(), 1)))',
              'print("GET bytes:", len(_res), "Origin:", json.get(_res, "origin"))'
            );
            break;
          case 'http_post_live':
            lines.push(
              '_pres = http.post("' + defaultPostUrl + '", "temp_c=" + str(round(sensor.temp_c(), 1)))',
              'print("POST bytes:", len(_pres), "Data:", json.get(_pres, "data"))'
            );
            break;
          case 'ir_atomberg_fan_cmd':
            lines.push(
              'for _f in range(3):',
              '    pwm.write(' + pin + ', 128, 38000)',
              '    time.sleep_ms(12)',
              '    pwm.write(' + pin + ', 0, 38000)',
              '    time.sleep_ms(18)',
              'gpio.write(' + pin + ', 0)',
              'print("IR fan frame sent on pin ' + pin + '")'
            );
            break;
          case 'ir_ac_cmd':
            lines.push(
              'pwm.write(' + pin + ', 128, 38000)',
              'time.sleep_ms(9)',
              'pwm.write(' + pin + ', 0, 38000)',
              'gpio.write(' + pin + ', 0)',
              'print("AC IR frame sent on pin ' + pin + '")'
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
          val: slotValEl.value.trim() || '160',
          cnt: slotCntEl.value.trim() || '4'
        };
        const header = [
          '# Maker Sketch',
          '# Prompt: ' + (rawPrompt || lastSelectedIntent || 'blink led on out pin 21 4 times')
        ];
        const steps = splitChainedSteps(rawPrompt);
        if (steps.length === 0) {
          const fallbackIntent = lastSelectedIntent || 'gpio_blink';
          return header.concat(renderSingleStepLines(fallbackIntent, INTENT_TRAINING_PROMPTS[fallbackIntent] || fallbackIntent, ctx)).join('\n');
        }
        let body = [];
        steps.forEach((st, idx) => {
          const stIntent = (idx === 0 && lastSelectedIntent && steps.length === 1) ? lastSelectedIntent : detectStepIntent(st);
          body = body.concat(renderSingleStepLines(stIntent, st, ctx));
        });
        return header.concat(body).join('\n');
      };

      const applyAgentSketch = (andRun) => {
        const promptText = agentPromptEl.value.trim();
        codeEl.value = buildSketchFromPrompt(promptText);
        const stepCount = Math.max(1, splitChainedSteps(promptText).length);
        agentStatusEl.textContent = 'Populated (' + stepCount + (stepCount > 1 ? ' chained steps)' : ' step)');
        renderEditor();
        if (andRun) runPy();
      };

      catSelectIds.forEach((selId) => {
        const sel = document.getElementById(selId);
        sel.addEventListener('change', () => {
          const chosen = sel.value;
          if (!chosen) return;
          catSelectIds.forEach((otherId) => { if (otherId !== selId) document.getElementById(otherId).value = ''; });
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
        if (e.key === 'Enter' || e.keyCode === 13) { e.preventDefault(); applyAgentSketch(false); }
      });

      const escHtml = (s) => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
      const tokenRegex = /(#[^\n]*)|(f?"(?:\\.|[^"\\])*"|f?'(?:\\.|[^'\\])*')|\b(def|return|if|elif|else|for|while|in|not|and|or|break|continue|pass|True|False|None)\b|\b(print|input|len|int|float|str|bool|list|dict|tuple|set|abs|round|sum|hex|bin|min|max|range)\b|\b(oled\.init|oled\.clear|oled\.text|oled\.pixel|oled\.rect|oled\.show|i2c\.scan|sensor\.temp_c|adc\.read|pwm\.write|gpio\.read|gpio\.write|wifi\.ip|wifi\.sta_ip|wifi\.clients|wifi\.connect|wifi\.scan|http\.get|http\.post|json\.get|time\.sleep|time\.sleep_ms|time\.ticks_ms)\b|\b(0x[0-9a-fA-F]+|0b[01]+|\d+(?:\.\d+)?)\b/g;

      const highlightLine = (line) => {
        let out = '', last = 0, m;
        tokenRegex.lastIndex = 0;
        while ((m = tokenRegex.exec(line)) !== null) {
          out += escHtml(line.slice(last, m.index));
          const tok = escHtml(m[0]);
          if (m[1]) out += '<span class="tok-com">' + tok + '</span>';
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
        let quote = '', esc = false;
        for (let i = 0; i < raw.length; i++) {
          const ch = raw[i];
          if (esc) { esc = false; continue; }
          if (ch === '\\') { esc = true; continue; }
          if (quote) { if (ch === quote) quote = ''; continue; }
          if (ch === '"' || ch === "'") quote = ch;
          else if (ch === '#') return raw.slice(0, i);
        }
        return raw;
      };

      const runLint = (text) => {
        const issues = [], badLines = new Set(), lines = text.split('\n');
        let paren = 0, bracket = 0, brace = 0, expectIndent = false, prevIndent = 0;
        for (let i = 0; i < lines.length; i++) {
          const lnNo = i + 1, raw = lines[i].replace(/\r$/, '');
          if (raw.indexOf('\t') >= 0) { issues.push('Ln ' + lnNo + ': Tab character found (use 4 spaces)'); badLines.add(lnNo); }
          const stripped = stripLineCommentQuoteSafe(raw), trimmed = stripped.trim();
          if (!trimmed) continue;
          const leadingSpaces = stripped.match(/^ */)[0].length;
          if (leadingSpaces % 4 !== 0) { issues.push('Ln ' + lnNo + ': Indentation is ' + leadingSpaces + ' spaces'); badLines.add(lnNo); }
          if (expectIndent && leadingSpaces <= prevIndent) { issues.push('Ln ' + lnNo + ': Expected indented block after ":"'); badLines.add(lnNo); }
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
          if (inS) { issues.push('Ln ' + lnNo + ': Unterminated string literal'); badLines.add(lnNo); }
          const colonIdx = trimmed.indexOf(':');
          if (/^(def |if |elif |else\b|for |while )/.test(trimmed)) {
            if (colonIdx < 0) { issues.push('Ln ' + lnNo + ': Missing ":" at end of block header'); badLines.add(lnNo); }
            else if (trimmed.slice(colonIdx + 1).trim().length === 0) { expectIndent = true; prevIndent = leadingSpaces; }
          }
        }
        if (paren !== 0) issues.push('Unbalanced "()"');
        if (bracket !== 0) issues.push('Unbalanced "[]"');
        if (brace !== 0) issues.push('Unbalanced "{}"');
        lintLines = badLines;
        if (issues.length === 0) { lintEl.className = ''; lintEl.textContent = 'Lint: OK (0 issues)'; }
        else { lintEl.className = 'has-issues'; lintEl.textContent = 'Lint (' + issues.length + '): ' + issues.slice(0, 3).join(' | '); }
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
              codeEl.value = tabs[activeTab]; activeLbl.textContent = activeTab;
              renderTabs(); renderEditor();
            });
            btn.appendChild(x);
          }
          btn.addEventListener('click', () => {
            tabs[activeTab] = codeEl.value; activeTab = name;
            codeEl.value = tabs[activeTab]; activeLbl.textContent = activeTab;
            errorLine = 0; renderTabs(); renderEditor();
          });
          tabbarEl.appendChild(btn);
        });
        const addBtn = document.createElement('button');
        addBtn.type = 'button'; addBtn.className = 'sym-btn'; addBtn.style.marginBottom = '4px'; addBtn.textContent = '+ Sketch';
        addBtn.addEventListener('click', () => {
          const n = prompt('New Python sketch filename:', 'sketch' + (Object.keys(tabs).length + 1) + '.py');
          if (!n) return;
          const clean = n.trim().replace(/[^a-zA-Z0-9_.-]/g, '_') || 'sketch.py';
          if (isCoreFile(clean)) { toast('Cannot name a new sketch after a protected system file', true); return; }
          tabs[activeTab] = codeEl.value;
          if (!(clean in tabs)) tabs[clean] = '# ' + clean + '\n';
          activeTab = clean; codeEl.value = tabs[activeTab]; activeLbl.textContent = activeTab;
          renderTabs(); renderEditor();
        });
        tabbarEl.appendChild(addBtn);
      };

      const getCurrentLineNumber = () => codeEl.value.slice(0, codeEl.selectionStart).split('\n').length;
      const updateCursor = () => {
        const parts = codeEl.value.slice(0, codeEl.selectionStart).split('\n');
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

      const syncScroll = () => { hlEl.scrollTop = codeEl.scrollTop; hlEl.scrollLeft = codeEl.scrollLeft; gutterEl.scrollTop = codeEl.scrollTop; };
      const insertAtCursor = (txt) => {
        const s = codeEl.selectionStart, e = codeEl.selectionEnd;
        codeEl.value = codeEl.value.slice(0, s) + txt + codeEl.value.slice(e);
        codeEl.selectionStart = codeEl.selectionEnd = s + txt.length;
        renderEditor(); codeEl.focus();
      };
      const outdentCurrentLine = () => {
        const s = codeEl.selectionStart, before = codeEl.value.slice(0, s), lineStart = before.lastIndexOf('\n') + 1;
        const match = codeEl.value.slice(lineStart).match(/^( {1,4}|\t)/);
        if (!match) return;
        const rem = match[0].length;
        codeEl.value = codeEl.value.slice(0, lineStart) + codeEl.value.slice(lineStart + rem);
        codeEl.selectionStart = codeEl.selectionEnd = Math.max(lineStart, s - rem);
        renderEditor(); codeEl.focus();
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
        span.style.color = '#f85149'; span.style.fontWeight = '700'; span.textContent = str;
        outEl.appendChild(span);
        outEl.scrollTop = outEl.scrollHeight;
      };

      const renderVars = (raw) => {
        const trimmed = String(raw || '').trim();
        varsEl.textContent = trimmed ? trimmed : '(no top-level variables)';
      };

      const renderSysTelemetry = (payload) => {
        const map = {};
        String(payload || '').split('|').forEach((kv) => {
          const idx = kv.indexOf(':');
          if (idx > 0) map[kv.slice(0, idx)] = kv.slice(idx + 1);
        });

        if (map.CHIP) document.getElementById('stat-chip').textContent = map.CHIP;
        if (map.CPU) document.getElementById('stat-cpu').textContent = 'CPU clock: ' + map.CPU;

        if (map.HEAP) {
          const hBytes = parseInt(map.HEAP, 10) || 0;
          const hKb = hBytes / 1024;
          document.getElementById('stat-heap').textContent = hKb.toFixed(1) + ' KB';
          setCardLevel('card-heap', hKb < 30 ? 'crit' : (hKb < 60 ? 'warn' : 'ok'));
        }
        if (map.MAX_ALLOC) {
          const mBytes = parseInt(map.MAX_ALLOC, 10) || 0;
          const mKb = mBytes / 1024;
          document.getElementById('stat-maxalloc').textContent = 'Largest block: ' + mKb.toFixed(1) + ' KB (W<32 C<16)';
          setCardLevel('card-heap', mKb < 16 ? 'crit' : (mKb < 32 ? 'warn' : undefined));
        }

        if (map.PSRAM) {
          const pBytes = parseInt(map.PSRAM, 10) || 0;
          document.getElementById('stat-psram').textContent = (pBytes > 0) ? ((pBytes / 1024).toFixed(0) + ' KB free') : 'None (base board)';
        }

        if (map.TEMP) {
          const tVal = parseFloat(map.TEMP) || 0;
          document.getElementById('stat-temp').textContent = map.TEMP + ' °C';
          setCardLevel('card-temp', tVal >= 80 ? 'crit' : (tVal >= 68 ? 'warn' : 'ok'));
        }

        if (map.RST) {
          document.getElementById('stat-rst').textContent = map.RST;
          const rLow = map.RST.toLowerCase();
          if (rLow.includes('brownout') || rLow.includes('wdt') || rLow.includes('panic')) setCardLevel('card-rst', 'crit');
          else if (rLow.includes('sw')) setCardLevel('card-rst', 'warn');
          else setCardLevel('card-rst', 'ok');
        }
        if (map.SDK) document.getElementById('stat-sdk').textContent = 'SDK: ' + map.SDK;

        if (map.SKETCH) document.getElementById('stat-sketch').textContent = map.SKETCH;
        if (map.FLASH) document.getElementById('stat-flash').textContent = 'Flash: ' + map.FLASH;

        if (map.FS && map.FS_FREE) {
          latestFsFreeBytes = parseInt(map.FS_FREE, 10) || 0;
          const fKb = latestFsFreeBytes / 1024;
          document.getElementById('stat-fs').textContent = fKb.toFixed(1) + ' KB free';
          document.getElementById('stat-fs-free').textContent = 'Used/Total: ' + map.FS + ' B';
          setCardLevel('card-fs', latestFsFreeBytes < FS_HEADROOM_BYTES ? 'crit' : (fKb < 128 ? 'warn' : 'ok'));
        }

        if (map.UP) document.getElementById('stat-up').textContent = map.UP;
        if (map.RUN) document.getElementById('stat-run').textContent = (map.RUN === '1') ? 'VM: RUNNING a Python sketch' : 'VM: IDLE (ready for Run)';

        if (map.WMODE) {
          document.getElementById('stat-wifi').textContent = map.WMODE + ' · WS:' + (map.WS_CLI || '0');
        }
        if (map.IPS) {
          document.getElementById('stat-ips').textContent = 'IPs: ' + map.IPS + ' · CH' + (map.AP_CH || '?');
        }

        if (map.RSSI && map.RSSI !== 'N/A') {
          const rssiNum = parseInt(map.RSSI, 10);
          document.getElementById('stat-rssi').textContent = rssiNum + ' dBm (' + (map.STA_SSID || 'STA') + ')';
          setCardLevel('card-rssi', rssiNum <= -80 ? 'crit' : (rssiNum <= -67 ? 'warn' : 'ok'));
        } else {
          document.getElementById('stat-rssi').textContent = map.STA_SSID || 'AP Only';
          setCardLevel('card-rssi', 'ok');
        }
        if (map.MAC) document.getElementById('stat-mac').textContent = 'MAC: ' + map.MAC;

        if (map.BIT) {
          document.getElementById('stat-bit').textContent = 'SLG47910V';
          document.getElementById('stat-fpga-detail').textContent = 'Bitstream: ' + map.BIT + ' · SPI CS=10 SCK=12 MOSI=11 MISO=13';
        }
        if (map.OLED) document.getElementById('stat-oled').textContent = map.OLED;
      };

      const renderFsList = (raw) => {
        const items = String(raw || '').split('|').filter(Boolean);
        if (!items.length) {
          fsFileListEl.innerHTML = '<div class="mon-help">No files found on LittleFS yet.</div>';
          return;
        }
        fsFileListEl.innerHTML = '';
        items.forEach((entry) => {
          const parts = entry.split(':');
          const fn = parts[0] || entry;
          const sz = parts[1] || '?';
          const core = (parts[2] === '1') || isCoreFile(fn);

          const row = document.createElement('div');
          row.className = 'fs-item';

          const info = document.createElement('div');
          info.innerHTML = '<strong>' + escHtml(fn) + '</strong> <span class="fs-meta">(' + escHtml(sz) + ' B)</span>' +
            (core ? ' <span class="core-tag">PROTECTED CORE</span>' : '');

          const btns = document.createElement('div');
          btns.className = 'fs-btns';

          if (!core) {
            const loadBtn = document.createElement('button');
            loadBtn.type = 'button';
            loadBtn.className = 'btn';
            loadBtn.textContent = 'Load';
            loadBtn.title = 'Open this file in the BUILD editor';
            loadBtn.addEventListener('click', () => {
              if (ws && ws.readyState === WebSocket.OPEN) ws.send('LOAD::' + fn);
            });

            const delBtn = document.createElement('button');
            delBtn.type = 'button';
            delBtn.className = 'btn btn-danger';
            delBtn.textContent = 'Delete';
            delBtn.title = 'Delete this user file from LittleFS flash';
            delBtn.addEventListener('click', () => {
              if (!confirm('Delete ' + fn + ' from LittleFS?')) return;
              if (ws && ws.readyState === WebSocket.OPEN) ws.send('DEL::' + fn);
            });

            btns.appendChild(loadBtn);
            btns.appendChild(delBtn);
          }

          row.appendChild(info);
          row.appendChild(btns);
          fsFileListEl.appendChild(row);
        });
      };

      const setSysLive = (on) => {
        sysLiveEl.classList.toggle('on', on);
        document.getElementById('mtab-board').classList.toggle('live', on);
        sysLiveTxtEl.textContent = on ? 'LIVE · 1s' : 'MANUAL';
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
        if (runStartMs > 0) { statsEl.textContent = (Date.now() - runStartMs) + 'ms'; runStartMs = 0; }
      };

      const setRunningState = () => {
        document.getElementById('mtab-build').classList.add('running');
        outLineCount = 0; errorLine = 0; runStartMs = Date.now();
        stateEl.textContent = 'RUNNING'; stateEl.style.color = '#d29922';
      };

      const clearOut = () => { outEl.textContent = ''; errorLine = 0; renderEditor(); };

      const runPy = () => {
        clearOut(); switchTab('build'); inRow.style.display = 'none';
        if (!ws || ws.readyState !== WebSocket.OPEN) { setReadyState(); appendErr('Not connected to WebSocket.\n'); return; }
        setRunningState();
        ws.send('RUN::' + codeEl.value);
      };

      const stopPy = () => {
        inRow.style.display = 'none';
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STOP::');
        setTimeout(() => { if (stateEl.textContent.indexOf('RUNNING') === 0) setReadyState(); }, 400);
      };

      const saveToFs = () => {
        if (isCoreFile(activeTab)) {
          toast(activeTab + ' is a protected core file; save as a new sketch name instead', true);
          return;
        }
        tabs[activeTab] = codeEl.value;
        if (ws && ws.readyState === WebSocket.OPEN) { ws.send('SAVE::' + activeTab + '::' + codeEl.value); }
        else toast('Not connected: could not save', true);
      };

      const listFs = () => { if (ws && ws.readyState === WebSocket.OPEN) ws.send('LIST::'); };

      const exportPy = () => {
        const blob = new Blob([codeEl.value], { type: 'text/x-python;charset=utf-8' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a'); a.href = url; a.download = activeTab;
        document.body.appendChild(a); a.click();
        setTimeout(() => { URL.revokeObjectURL(url); a.remove(); }, 200);
      };

      const sendStdin = () => {
        const v = stdinEl.value; stdinEl.value = ''; inRow.style.display = 'none';
        appendOut(v + '\n');
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('STDIN::' + v);
      };

      document.getElementById('btn-fs-upload').addEventListener('click', () => {
        const file = fsUploadFileEl.files && fsUploadFileEl.files[0];
        if (!file) {
          fsStatusEl.className = 'err';
          fsStatusEl.textContent = 'Select a file first.';
          return;
        }
        if (isCoreFile(file.name)) {
          fsStatusEl.className = 'err';
          fsStatusEl.textContent = file.name + ' is protected and cannot be overwritten.';
          return;
        }
        if (file.size > MAX_UPLOAD_BYTES) {
          fsStatusEl.className = 'err';
          fsStatusEl.textContent = 'File too large (' + file.size + ' B). Limit is ' + MAX_UPLOAD_BYTES + ' B.';
          return;
        }
        if (latestFsFreeBytes !== null && (latestFsFreeBytes - file.size) < FS_HEADROOM_BYTES) {
          fsStatusEl.className = 'err';
          fsStatusEl.textContent = 'Not enough free flash space (must keep at least 64 KB free). Delete an old user file first.';
          return;
        }
        if (!ws || ws.readyState !== WebSocket.OPEN) {
          fsStatusEl.className = 'err';
          fsStatusEl.textContent = 'WebSocket disconnected.';
          return;
        }
        const reader = new FileReader();
        reader.onload = () => {
          fsStatusEl.className = '';
          fsStatusEl.textContent = 'Uploading ' + file.name + ' (' + file.size + ' B)...';
          ws.send('UPLOAD::' + file.name + '::' + String(reader.result || ''));
          fsUploadFileEl.value = '';
        };
        reader.readAsText(file);
      });

      document.getElementById('btn-run').addEventListener('click', runPy);
      document.getElementById('btn-stop').addEventListener('click', stopPy);
      document.getElementById('btn-save').addEventListener('click', saveToFs);
      document.getElementById('btn-load').addEventListener('click', listFs);
      document.getElementById('btn-export').addEventListener('click', exportPy);
      document.getElementById('btn-clear').addEventListener('click', clearOut);
      document.getElementById('btn-send').addEventListener('click', sendStdin);
      document.getElementById('btn-modal-close').addEventListener('click', () => { modalBg.style.display = 'none'; });
      modalBg.addEventListener('click', (ev) => { if (ev.target === modalBg) modalBg.style.display = 'none'; });
      document.getElementById('btn-agent-collapse').addEventListener('click', () => document.getElementById('agent-bar').classList.toggle('collapsed'));

      document.getElementById('btn-sys-refresh').addEventListener('click', () => {
        requestSysTelemetry();
        requestFsList();
        if (ws && ws.readyState === WebSocket.OPEN) ws.send('NET::');
      });
      document.getElementById('btn-fs-refresh').addEventListener('click', requestFsList);
      sysPollBtnEl.addEventListener('click', () => {
        if (sysPollTimer) {
          clearInterval(sysPollTimer); sysPollTimer = null;
          sysPollBtnEl.classList.remove('active-tog'); setSysLive(false);
        } else {
          sysPollTimer = setInterval(requestSysTelemetry, 1000);
          sysPollBtnEl.classList.add('active-tog'); setSysLive(true);
          requestSysTelemetry();
        }
      });

      rvPresetEl.addEventListener('change', () => {
        const p = RV_PRESETS[rvPresetEl.value];
        if (!p) return;
        rvHexInputEl.value = p.words;
        rvExplainEl.innerHTML = p.explain;
        rvStatusEl.className = '';
        rvStatusEl.textContent = 'Preset loaded into hex box.';
        rvPresetEl.value = '';
      });

      document.getElementById('btn-rv-send').addEventListener('click', () => {
        if (!ws || ws.readyState !== WebSocket.OPEN) {
          rvStatusEl.className = 'err';
          rvStatusEl.textContent = 'WebSocket disconnected.';
          return;
        }
        const hexStr = rvHexInputEl.value.trim();
        if (!hexStr) {
          rvStatusEl.className = 'err';
          rvStatusEl.textContent = 'Enter or select at least one 32-bit hex word.';
          return;
        }
        ws.send('RV32::' + hexStr);
        rvStatusEl.className = '';
        rvStatusEl.textContent = 'Streaming 32-bit words over SPI...';
      });

      document.getElementById('btn-outdent').addEventListener('click', outdentCurrentLine);
      document.querySelectorAll('.sym-btn[data-ins]').forEach((b) => b.addEventListener('click', () => insertAtCursor(b.getAttribute('data-ins'))));

      sampleSel.addEventListener('change', () => {
        const key = sampleSel.value;
        if (key && SAMPLES[key]) { switchTab('build'); codeEl.value = SAMPLES[key]; renderEditor(); }
        sampleSel.value = '';
      });

      codeEl.addEventListener('input', renderEditor);
      codeEl.addEventListener('click', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('keyup', () => { updateCursor(); renderEditor(); });
      codeEl.addEventListener('scroll', syncScroll);

      const pairs = { '(': ')', '[': ']', '{': '}', '"': '"', "'": "'" };
      codeEl.addEventListener('keydown', (e) => {
        if ((e.ctrlKey || e.metaKey) && (e.key === 'Enter' || e.keyCode === 13)) { e.preventDefault(); runPy(); return; }
        if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 's') { e.preventDefault(); saveToFs(); return; }
        if (e.key === 'Tab') { e.preventDefault(); if (e.shiftKey) { outdentCurrentLine(); return; } insertAtCursor('    '); }
        else if (e.key === 'Enter' || e.keyCode === 13) {
          e.preventDefault();
          const s = codeEl.selectionStart, before = codeEl.value.slice(0, s), lineStart = before.lastIndexOf('\n') + 1;
          const curLine = before.slice(lineStart), indentMatch = curLine.match(/^\s*/);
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

      stdinEl.addEventListener('keydown', (e) => { if (e.key === 'Enter' || e.keyCode === 13) { e.preventDefault(); sendStdin(); } });

      const connectWS = () => {
        if (reconnectTimer) { clearTimeout(reconnectTimer); reconnectTimer = null; }
        try { ws = new WebSocket('ws://' + location.host + '/ws'); }
        catch (err) { reconnectTimer = setTimeout(connectWS, 1500); return; }

        ws.onopen = () => {
          linkEl.textContent = 'LINK: UP'; linkEl.style.color = '#3fb950';
          ws.send('NET::');
          ws.send('SYS::');
          ws.send('FS_LIST::');
        };
        ws.onclose = () => {
          linkEl.textContent = 'LINK: DOWN'; linkEl.style.color = '#f85149';
          setReadyState();
          reconnectTimer = setTimeout(connectWS, 1500);
        };
        ws.onerror = () => { linkEl.textContent = 'LINK: DOWN'; linkEl.style.color = '#f85149'; };
        ws.onmessage = (e) => {
          const m = String(e.data || '');
          if (m.indexOf('OUT:') === 0) { appendOut(m.slice(4)); return; }
          if (m.indexOf('ERR:') === 0) { appendErr(m.slice(4)); return; }
          if (m.indexOf('VARS:') === 0) { renderVars(m.slice(5)); return; }
          if (m.indexOf('SYS:') === 0) { renderSysTelemetry(m.slice(4)); return; }
          if (m.indexOf('FS_LIST:') === 0) { renderFsList(m.slice(8)); return; }
          if (m.indexOf('FS_OK:') === 0) {
            fsStatusEl.className = '';
            fsStatusEl.textContent = m.slice(6);
            toast(m.slice(6));
            return;
          }
          if (m.indexOf('ERR_FS:') === 0) {
            fsStatusEl.className = 'err';
            fsStatusEl.textContent = m.slice(7);
            toast(m.slice(7), true);
            return;
          }
          if (m.indexOf('RV_DONE:') === 0) {
            rvStatusEl.className = '';
            rvStatusEl.textContent = m.slice(8);
            toast(m.slice(8));
            return;
          }
          if (m.indexOf('NET:') === 0) { renderNetStatus(m.slice(4)); return; }
          if (m.indexOf('FILES:') === 0) {
            const list = m.slice(6).split('|').filter(Boolean);
            modalTitle.textContent = 'LittleFS Saved Sketches';
            modalContent.innerHTML = list.length ? '' : 'No .py sketches saved on LittleFS yet.';
            list.forEach((fn) => {
              const b = document.createElement('button');
              b.type = 'button'; b.className = 'btn'; b.style.cssText = 'display:flex;width:100%;text-align:left;margin:4px 0;';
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
              switchTab('build'); activeTab = fn; tabs[activeTab] = body; codeEl.value = body; activeLbl.textContent = activeTab;
              renderTabs(); renderEditor();
            }
            return;
          }
          if (m.indexOf('INPUT:') === 0) {
            switchTab('build'); promptTxt.textContent = m.slice(6) || '>'; inRow.style.display = 'flex'; stdinEl.focus();
            return;
          }
          if (m === 'DONE') { setReadyState(); requestSysTelemetry(); requestFsList(); }
        };
      };

      document.querySelectorAll('.mtab').forEach((b) => {
        b.addEventListener('click', () => switchTab(b.getAttribute('data-tab')));
        b.addEventListener('keydown', (e) => {
          if (e.key !== 'ArrowRight' && e.key !== 'ArrowLeft') return;
          e.preventDefault();
          const i = TAB_NAMES.indexOf(b.getAttribute('data-tab'));
          const n = TAB_NAMES[(i + (e.key === 'ArrowRight' ? 1 : TAB_NAMES.length - 1)) % TAB_NAMES.length];
          switchTab(n); document.getElementById('mtab-' + n).focus();
        });
      });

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
