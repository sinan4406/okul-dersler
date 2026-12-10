/* ORTAK SINAV MOTORU v2 (tüm dersler: BTT, NTP, Robotik, WEB). Kaynak: Okul Dersler\_Ortak\sinav\ ; derslere üretimle kopyalanır, elle düzenleme.
   Tipler: mc (tek seçim), multi (çoklu seçim), tf (doğru/yanlış), fill (boşluk doldurma), match (eşleştirme), order (sıralama).
   Kipler: mode "test" (süreli, sonda inceleme) | "mini" (her soruda "Kontrol et", eski sayfalar için korunur).
   Yapılandırma: window.SINAV = {title, subtitle, course:{name}, level:{n,name,desc}, minutes, passPercent, totalPoints, mode, topics, rules, questions}
   GİZLİ: bu motoru kullanan sayfalar cevapları içerir; siteye girmez. */
(function () {
  const C = window.SINAV;
  const Q = C.questions;
  const MINI = C.mode === "mini";
  const TP = C.totalPoints || 100;
  const $ = (id) => document.getElementById(id);
  const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
  const fmt = (s) => String(Math.floor(s / 60)).padStart(2, "0") + ":" + String(s % 60).padStart(2, "0");
  const num = (x) => String(Math.round(x * 10) / 10).replace(".", ",");
  const TYPE = { mc: "Tek seçim", multi: "Çoklu seçim", tf: "Doğru / Yanlış", fill: "Boşluk doldurma", match: "Eşleştirme", order: "Sıralama" };
  const TIP = {
    mc: "<strong>Tek seçim:</strong> doğru olduğunu düşündüğün seçeneğe tıkla.",
    multi: "<strong>Çoklu seçim:</strong> doğru olan <u>tüm</u> seçenekleri işaretle; eksik ya da fazla işaretleme yanlış sayılır.",
    tf: "<strong>Doğru / Yanlış:</strong> ifadenin doğru mu yanlış mı olduğunu seç.",
    fill: "<strong>Boşluk doldurma:</strong> kelimeyi sürükleyip boşluğa bırak. Dokunmatik ekranda ya da klavyede önce kelimeyi seç, sonra boşluğa dokun (Enter). Dolu boşluğa dokunursan kelime geri döner.",
    match: "<strong>Eşleştirme:</strong> kartı sürükleyip doğru kutuya bırak (ya da karta, sonra kutuya dokun / Enter). Bazı sorularda fazladan kart vardır. Doğru eşleşme oranı kadar puan alırsın.",
    order: "<strong>Sıralama:</strong> satırı tutamağından (⋮⋮) sürükle ya da ▲ ▼ düğmeleri / ↑ ↓ tuşlarıyla doğru sıraya koy. Doğru yerdeki satır oranı kadar puan alırsın.",
  };

  /* tekrarlanabilir karıştırma (soru numarasına bağlı) */
  function rng(seed) { let a = seed >>> 0; return () => { a |= 0; a = (a + 0x6d2b79f5) | 0; let t = Math.imul(a ^ (a >>> 15), 1 | a); t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t; return ((t ^ (t >>> 14)) >>> 0) / 4294967296; }; }
  function shuffled(n, seed, notIdentity) {
    const r = rng(seed * 7919 + 13); let a, tries = 0;
    do { a = [...Array(n).keys()]; for (let i = n - 1; i > 0; i--) { const j = Math.floor(r() * (i + 1)); [a[i], a[j]] = [a[j], a[i]]; } tries++; }
    while (notIdentity && a.every((v, i) => v === i) && tries < 30);
    return a;
  }
  const setup = Q.map((q, i) => {
    if (q.t === "match") { const cards = q.pairs.map((p) => p[1]).concat(q.extra || []); return { items: cards, order0: shuffled(cards.length, i + 1, true), n: q.pairs.length }; }
    if (q.t === "fill") { return { items: q.bank, order0: shuffled(q.bank.length, i + 1, false), n: q.ans.length }; }
    if (q.t === "order") { return { order0: shuffled(q.items.length, i + 1, true) }; }
    return null;
  });
  const state = { i: 0, ans: Q.map(() => null), flag: Q.map(() => false), locked: Q.map(() => false), left: (C.minutes || 0) * 60, timer: null, name: "", started: false, done: false };
  let held = null, drag = null, justDragged = false;

  /* ---------- yardımcılar ---------- */
  const isSlot = (q) => q.t === "fill" || q.t === "match";
  function correctSlots(q) { return q.t === "match" ? q.pairs.map((_, k) => k) : q.ans.map((x) => q.bank.indexOf(x)); }
  function correctSet(q) { return q.t === "mc" ? [q.ans] : q.t === "multi" ? q.ans : [q.ans ? 0 : 1]; }
  function answered(i) {
    const a = state.ans[i]; if (a === null) return false;
    if (Array.isArray(a)) return isSlot(Q[i]) ? a.some((v) => v !== null) : a.length > 0;
    return true;
  }
  function score(q, a) {
    if (a === null || a === undefined) return 0;
    if (q.t === "mc" || q.t === "tf") return correctSet(q)[0] === a ? 1 : 0;
    if (q.t === "multi") return [...a].sort().join() === [...q.ans].sort().join() ? 1 : 0;
    if (isSlot(q)) { const c = correctSlots(q); return c.filter((v, k) => a[k] === v).length / c.length; }
    if (q.t === "order") return a.filter((v, p) => v === p).length / a.length;
    return 0;
  }
  const placed = (i) => (state.ans[i] || new Array(setup[i].n).fill(null)).slice();
  function say(t) { const l = $("live"); if (l) { l.textContent = ""; setTimeout(() => (l.textContent = t), 30); } }
  const plain = (h) => String(h).replace(/<[^>]*>/g, "");
  function place(i, item, slot) { const p = placed(i); const old = p.indexOf(item); if (old >= 0) p[old] = null; p[slot] = item; state.ans[i] = p; render('[data-slot="' + slot + '"]'); say("Yerleştirildi: " + plain(setup[i].items[item])); }
  function clearSlot(i, k) { const p = placed(i); p[k] = null; state.ans[i] = p.some((v) => v !== null) ? p : null; render('[data-slot="' + k + '"]'); say("Kart geri alındı."); }
  function moveOrder(i, j, d) {
    const perm = (state.ans[i] || setup[i].order0).slice(); const p = perm.indexOf(j), t = p + d;
    if (t < 0 || t >= perm.length) return;
    [perm[p], perm[t]] = [perm[t], perm[p]]; state.ans[i] = perm; render('.oitem[data-o="' + j + '"]');
    say(plain(Q[i].items[j]) + ", " + (t + 1) + ". sıraya taşındı.");
  }

  /* ---------- giriş ve başlangıç ---------- */
  function init() {
    document.title = C.title;
    $("title").textContent = C.title;
    $("sub").textContent = C.subtitle;
    const types = [...new Set(Q.map((q) => q.t))];
    const cnt = (t) => Q.filter((q) => q.t === t).length;
    const chips = [];
    if (C.level) chips.push('<span class="chip lv lv' + C.level.n + '">' + esc(C.level.name) + "</span>");
    chips.push(Q.length + " soru", C.minutes ? C.minutes + " dakika" : "Süre sınırı yok", (C.totalPoints ? C.totalPoints + " puan" : ""), C.passPercent ? "Başarı sınırı: %" + C.passPercent : "", MINI ? "Anında geri bildirim" : "Sonunda puan ve inceleme");
    $("chips").innerHTML = chips.filter(Boolean).map((t) => (t.indexOf("<span") === 0 ? t : '<span class="chip">' + t + "</span>")).join("");
    $("types").innerHTML = types.map((t) => "<li>" + TIP[t] + " <span class='mute'>(" + cnt(t) + " soru)</span></li>").join("");
    $("rules").innerHTML = C.rules.map((r) => "<li>" + r + "</li>").join("");
    $("topics").innerHTML = C.topics.map((t) => "<li>" + t + "</li>").join("");
    if (C.level && C.level.desc && $("lvdesc")) $("lvdesc").textContent = C.level.desc;
    $("start").onclick = start;
    if (!C.minutes) $("timer").classList.add("hidden");
    if (!MINI) $("check").classList.add("hidden"); else $("flagBtn").classList.add("hidden");
    const live = document.createElement("div"); live.id = "live"; live.className = "sr-only"; live.setAttribute("role", "status"); live.setAttribute("aria-live", "polite"); document.body.appendChild(live);
  }
  function start() {
    state.name = $("name").value.trim(); state.started = true;
    $("intro").classList.add("hidden"); $("exam").classList.remove("hidden");
    if (C.minutes) { $("timer").textContent = fmt(state.left); state.timer = setInterval(tick, 1000); }
    render(); window.scrollTo(0, 0);
  }
  function tick() {
    state.left--; const t = $("timer"); t.textContent = fmt(Math.max(state.left, 0)); t.classList.toggle("low", state.left <= 300);
    if (state.left === 300) { $("notice").textContent = "Son 5 dakika."; say("Son beş dakika."); }
    if (state.left <= 0) finish(true);
  }
  window.addEventListener("beforeunload", (e) => { if (state.started && !state.done && Object.keys(state.ans).some((k) => state.ans[k] !== null)) { e.preventDefault(); e.returnValue = ""; } });

  /* ---------- soru çizimi ---------- */
  function bodyHTML(q, i, lk) {
    const a = state.ans[i];
    if (q.t === "mc" || q.t === "multi" || q.t === "tf") {
      const opts = q.t === "tf" ? ["Doğru", "Yanlış"] : q.opts, multi = q.t === "multi", cor = correctSet(q);
      let h = multi ? '<div class="hint">Birden fazla doğru cevap vardır; doğru olanların tümünü işaretle.</div>' : "";
      h += '<div role="' + (multi ? "group" : "radiogroup") + '" aria-labelledby="qtext">';
      opts.forEach((o, k) => {
        const sel = multi ? Array.isArray(a) && a.includes(k) : a === k;
        let cls = "opt" + (sel ? " sel" : ""); if (lk) { if (cor.includes(k)) cls += " right"; else if (sel) cls += " wrong"; }
        h += '<label class="' + cls + '"><input type="' + (multi ? "checkbox" : "radio") + '" name="o" value="' + k + '"' + (sel ? " checked" : "") + (lk ? " disabled" : "") + '><span class="ol">' + (q.t === "tf" ? "" : "<b>" + "ABCDE"[k] + "</b>") + "</span><span>" + o + "</span></label>";
      });
      return h + "</div>";
    }
    if (isSlot(q)) {
      const s = setup[i], p = a || new Array(s.n).fill(null), used = new Set(p.filter((v) => v !== null)), cor = correctSlots(q);
      const slotBtn = (k, ph) => {
        const v = p[k]; let cls = "slot" + (q.t === "fill" ? " gap" : "") + (v !== null ? " filled" : "");
        if (lk) cls += v !== null && v === cor[k] ? " right" : " wrong";
        return '<button type="button" class="' + cls + '" data-slot="' + k + '" data-drop="slot"' + (v !== null && !lk ? ' data-drag="slot:' + k + '"' : "") + (lk ? " disabled" : "") +
          ' aria-label="' + (q.t === "fill" ? "Boşluk " : "Kutu ") + (k + 1) + (v !== null ? ": " + esc(plain(s.items[v])) : ": boş") + '">' + (v !== null ? esc(s.items[v]) : ph) + "</button>";
      };
      let h = "";
      if (q.t === "fill") h += '<p class="filltext">' + q.text.replace(/\{(\d+)\}/g, (m, n) => slotBtn(n - 1, '<span class="ph">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</span>')) + "</p>";
      else h += '<div class="mrows">' + q.pairs.map((pr, k) => '<div class="mrow"><div class="mterm">' + pr[0] + "</div>" + slotBtn(k, '<span class="ph">Eşleşen kartı buraya bırak</span>') + "</div>").join("") + "</div>";
      if (!lk) h += '<p class="holdmsg" id="holdmsg"></p>';
      h += '<div class="pool' + (q.t === "fill" ? " bank" : "") + '" data-drop="pool" aria-label="Kartlar">' + s.order0.map((j) =>
        '<button type="button" class="dcard' + (used.has(j) ? " used" : "") + '" data-item="' + j + '" aria-pressed="false"' + (used.has(j) || lk ? " disabled" : ' data-drag="item:' + j + '"') + ">" + esc(s.items[j]) + "</button>").join("") + "</div>";
      return h;
    }
    if (q.t === "order") {
      const perm = a || setup[i].order0;
      return '<div class="hint">Tutamaktan (⋮⋮) sürükle, ▲ ▼ düğmelerini kullan ya da satıra odaklanıp ↑ ↓ tuşlarına bas.</div><ol class="olist">' + perm.map((j, pos) =>
        '<li class="oitem' + (lk ? (j === pos ? " right" : " wrong") : "") + '" data-o="' + j + '" tabindex="' + (lk ? -1 : 0) + '"' + (lk ? "" : ' data-odrag="1"') + ' aria-label="' + (pos + 1) + ". sıra: " + esc(plain(q.items[j])) + '"><span class="ohandle" aria-hidden="true">⋮⋮</span><span class="onum">' + (pos + 1) + '</span><span class="otxt">' + q.items[j] + '</span><span class="obtns">' +
        '<button type="button" class="mv" data-mv="-1" aria-label="Yukarı taşı"' + (pos === 0 || lk ? " disabled" : "") + '>▲</button><button type="button" class="mv" data-mv="1" aria-label="Aşağı taşı"' + (pos === perm.length - 1 || lk ? " disabled" : "") + ">▼</button></span></li>").join("") + "</ol>";
    }
    return "";
  }
  function render(focusSel) {
    held = null;
    const i = state.i, q = Q[i], lk = state.locked[i];
    let h = '<div class="qno">Soru ' + (i + 1) + " / " + Q.length + " · " + q.topic + ' <span class="tag t">' + TYPE[q.t] + "</span>" + (q.z ? ' <span class="chip lv lv' + q.z + '">' + ["", "Kolay", "Orta", "Zor"][q.z] + "</span>" : "") + "</div>";
    if (q.case) h += '<div class="case">' + q.case + "</div>";
    h += '<p class="qtext" id="qtext">' + q.q + "</p>";
    if (q.code) h += '<pre class="code">' + esc(q.code) + "</pre>";
    h += bodyHTML(q, i, lk);
    if (lk) h += reviewHTML(q, i);
    $("question").innerHTML = h; $("question").classList.remove("holding");
    $("question").querySelectorAll("input").forEach((inp) => {
      inp.onchange = () => {
        if (state.locked[i]) return; const k = +inp.value;
        if (q.t === "multi") { const cur = Array.isArray(state.ans[i]) ? state.ans[i].slice() : []; const at = cur.indexOf(k); at >= 0 ? cur.splice(at, 1) : cur.push(k); state.ans[i] = cur.length ? cur : null; }
        else state.ans[i] = k;
        render('input[value="' + k + '"]');
      };
    });
    paint();
    if (focusSel) { const el = $("question").querySelector(focusSel); if (el) el.focus({ preventScroll: true }); }
  }
  function paint() {
    const n = Q.filter((_, i) => answered(i)).length, i = state.i;
    $("prog").style.width = (n / Q.length) * 100 + "%";
    $("count").textContent = n + " / " + Q.length + " cevaplandı";
    $("prev").disabled = i === 0; $("next").disabled = i === Q.length - 1;
    $("flagBtn").textContent = state.flag[i] ? "⚑ İşareti kaldır" : "⚐ Sonra bak";
    $("check").disabled = state.locked[i]; $("check").textContent = state.locked[i] ? "Kontrol edildi" : "Kontrol et";
    $("palette").innerHTML = Q.map((_, k) => '<button type="button" data-i="' + k + '" aria-label="Soru ' + (k + 1) + (answered(k) ? ", cevaplandı" : ", boş") + (state.flag[k] ? ", işaretli" : "") + '"' + (k === i ? ' aria-current="true"' : "") + ' class="' + [answered(k) ? "done" : "", k === i ? "cur" : "", state.flag[k] ? "flag" : "", state.locked[k] ? "chk" : ""].join(" ") + '">' + (k + 1) + "</button>").join("");
    $("palette").querySelectorAll("button").forEach((b) => (b.onclick = () => go(+b.dataset.i)));
    if (state.left > 300 || !C.minutes) $("notice").textContent = "";
  }
  function go(k) { state.i = k; render(); $("question").scrollIntoView({ block: "start" }); }

  /* ---------- tıklama / klavye ---------- */
  function setHeld(j) {
    held = j;
    $("question").querySelectorAll("[data-item]").forEach((c) => { const on = +c.dataset.item === held; c.classList.toggle("held", on); c.setAttribute("aria-pressed", String(on)); });
    $("question").classList.toggle("holding", held !== null);
    const m = $("holdmsg"); if (m) { const q = Q[state.i]; m.textContent = held !== null ? "Seçili kart: “" + plain(setup[state.i].items[held]) + "”. Şimdi bir " + (q.t === "fill" ? "boşluğa" : "kutuya") + " dokun (iptal: Esc ya da karta tekrar dokun)." : ""; }
  }
  $("question").addEventListener("click", (e) => {
    if (justDragged) return;
    const i = state.i; if (state.locked[i]) return;
    const mv = e.target.closest("[data-mv]");
    if (mv && !mv.disabled) { moveOrder(i, +mv.closest(".oitem").dataset.o, +mv.dataset.mv); return; }
    const chip = e.target.closest("[data-item]");
    if (chip && !chip.disabled) { const j = +chip.dataset.item; setHeld(held === j ? null : j); return; }
    const slot = e.target.closest("[data-slot]");
    if (slot) { const k = +slot.dataset.slot; if (held !== null) place(i, held, k); else if (placed(i)[k] !== null) clearSlot(i, k); }
  });
  $("question").addEventListener("keydown", (e) => {
    if (e.key === "Escape" && held !== null) { setHeld(null); return; }
    const li = e.target.closest && e.target.closest(".oitem");
    if (li && e.target === li && (e.key === "ArrowUp" || e.key === "ArrowDown") && !state.locked[state.i]) { e.preventDefault(); moveOrder(state.i, +li.dataset.o, e.key === "ArrowUp" ? -1 : 1); }
  });

  /* ---------- sürükle-bırak (pointer events: fare, dokunmatik, kalem) ---------- */
  $("question").addEventListener("pointerdown", (e) => {
    if (e.pointerType === "mouse" && e.button !== 0) return;
    if (state.locked[state.i] || e.target.closest("[data-mv]")) return;
    const el = e.target.closest("[data-drag],[data-odrag]"); if (!el || el.disabled) return;
    const order = el.hasAttribute("data-odrag");
    if (order && e.pointerType !== "mouse" && !e.target.closest(".ohandle")) return; /* dokunmatikte satırın geri kalanı sayfayı kaydırır */
    drag = { el, pid: e.pointerId, x: e.clientX, y: e.clientY, on: false, ghost: null, kind: order ? "order" : "slot" };
  });
  function edgeScroll(y) { const m = 70; if (y < m) window.scrollBy(0, -14); else if (y > window.innerHeight - m) window.scrollBy(0, 14); }
  document.addEventListener("pointermove", (e) => {
    if (!drag || e.pointerId !== drag.pid) return;
    if (!drag.on) {
      if (Math.hypot(e.clientX - drag.x, e.clientY - drag.y) < 6) return;
      drag.on = true; drag.el.classList.add("dragging");
      if (drag.kind === "slot") { const g = drag.el.cloneNode(true); g.classList.add("ghost"); g.removeAttribute("data-drag"); g.removeAttribute("data-drop"); g.style.width = drag.el.offsetWidth + "px"; document.body.appendChild(g); drag.ghost = g; $("question").classList.add("holding"); }
    }
    e.preventDefault(); edgeScroll(e.clientY);
    if (drag.kind === "slot") {
      drag.ghost.style.left = e.clientX - drag.ghost.offsetWidth / 2 + "px"; drag.ghost.style.top = e.clientY - drag.ghost.offsetHeight / 2 + "px";
      document.querySelectorAll(".over").forEach((x) => x.classList.remove("over"));
      const t = document.elementFromPoint(e.clientX, e.clientY), d = t && t.closest("[data-drop]"); if (d) d.classList.add("over");
    } else {
      const list = drag.el.parentElement, sib = [...list.children].filter((c) => c !== drag.el);
      const before = sib.find((c) => { const r = c.getBoundingClientRect(); return e.clientY < r.top + r.height / 2; });
      list.insertBefore(drag.el, before || null);
      [...list.children].forEach((c, k) => (c.querySelector(".onum").textContent = k + 1));
    }
  }, { passive: false });
  function endDrag(e, cancel) {
    if (!drag || (e && e.pointerId !== drag.pid)) return;
    const d = drag; drag = null;
    document.querySelectorAll(".over").forEach((x) => x.classList.remove("over"));
    if (!d.on) return;
    justDragged = true; setTimeout(() => (justDragged = false), 60);
    d.el.classList.remove("dragging"); if (d.ghost) d.ghost.remove();
    const i = state.i;
    if (cancel) { render(); return; }
    if (d.kind === "order") { const o = +d.el.dataset.o; state.ans[i] = [...d.el.parentElement.children].map((c) => +c.dataset.o); render('.oitem[data-o="' + o + '"]'); say("Sıra güncellendi."); return; }
    const t = document.elementFromPoint(e.clientX, e.clientY), dz = t && t.closest("[data-drop]");
    const [kind, idx] = d.el.dataset.drag.split(":"), n = +idx;
    const item = kind === "item" ? n : placed(i)[n];
    if (dz && dz.dataset.drop === "slot") place(i, item, +dz.dataset.slot);
    else if (dz && dz.dataset.drop === "pool" && kind === "slot") clearSlot(i, n);
    else render();
  }
  document.addEventListener("pointerup", (e) => endDrag(e, false));
  document.addEventListener("pointercancel", (e) => endDrag(e, true));

  /* ---------- inceleme metinleri ---------- */
  function optsOf(q) { return q.t === "tf" ? ["Doğru", "Yanlış"] : q.opts; }
  function correctText(q) {
    if (q.t === "mc" || q.t === "multi" || q.t === "tf") return correctSet(q).map((k) => optsOf(q)[k]).join(" · ");
    if (q.t === "fill") return q.text.replace(/\{(\d+)\}/g, (m, n) => "<u>" + esc(q.ans[n - 1]) + "</u>");
    if (q.t === "match") return "<ul>" + q.pairs.map((p) => "<li>" + p[0] + " → <strong>" + esc(p[1]) + "</strong></li>").join("") + "</ul>";
    return "<ol>" + q.items.map((x) => "<li>" + x + "</li>").join("") + "</ol>";
  }
  function givenText(q, a, i) {
    if (q.t === "mc" || q.t === "tf") return optsOf(q)[a];
    if (q.t === "multi") return a.map((k) => optsOf(q)[k]).join(" · ");
    const s = setup[i];
    if (q.t === "fill") { const c = correctSlots(q); return q.text.replace(/\{(\d+)\}/g, (m, n) => { const v = a[n - 1]; return v === null ? "<u>(boş)</u>" : "<u class='" + (v === c[n - 1] ? "g" : "b") + "'>" + esc(s.items[v]) + "</u>"; }); }
    if (q.t === "match") return "<ul>" + q.pairs.map((p, k) => "<li>" + p[0] + " → " + (a[k] === null ? "<em>boş</em>" : "<span class='" + (a[k] === k ? "g" : "b") + "'>" + esc(s.items[a[k]]) + "</span>") + "</li>").join("") + "</ul>";
    return "<ol>" + a.map((j, p) => "<li class='" + (j === p ? "g" : "b") + "'>" + q.items[j] + "</li>").join("") + "</ol>";
  }
  function reviewHTML(q, i) {
    const a = state.ans[i], sc = score(q, a), has = answered(i);
    let h = '<div class="fb ' + (sc === 1 ? "ok" : sc > 0 ? "part" : "bad") + '"><strong>' + (sc === 1 ? "Doğru" : sc > 0 ? "Kısmen doğru (%" + Math.round(sc * 100) + ")" : has ? "Yanlış" : "Boş bırakıldı") + "</strong>";
    if (has && sc < 1) h += "<div><strong>Cevabın:</strong> " + givenText(q, a, i) + "</div>";
    if (sc < 1) h += "<div><strong>Doğru cevap:</strong> " + correctText(q) + "</div>";
    h += '<div class="exp">' + q.exp + "</div>";
    if (q.ref) h += '<div class="ref">Sunuda: ' + q.ref + "</div>";
    return h + "</div>";
  }

  /* ---------- bitiş ---------- */
  function finish(auto) {
    clearInterval(state.timer); state.done = true;
    const modal = document.querySelector(".modal"); if (modal) modal.remove();
    $("exam").classList.add("hidden"); $("result").classList.remove("hidden"); window.scrollTo(0, 0);
    let sum = 0, full = 0, part = 0, bad = 0, empty = 0; const per = {}, pt = {};
    Q.forEach((q, i) => {
      const s = score(q, state.ans[i]); sum += s;
      if (!answered(i)) empty++; else if (s === 1) full++; else if (s > 0) part++; else bad++;
      per[q.topic] = per[q.topic] || { s: 0, n: 0 }; per[q.topic].s += s; per[q.topic].n++;
      pt[q.t] = pt[q.t] || { s: 0, n: 0 }; pt[q.t].s += s; pt[q.t].n++;
    });
    const pct = Math.round((sum / Q.length) * 100), passed = pct >= (C.passPercent || 60), used = C.minutes ? C.minutes * 60 - Math.max(state.left, 0) : 0;
    const points = (sum / Q.length) * TP;
    let h = '<div class="card"><h1>' + (C.resultTitle || (MINI ? "Mini quiz sonucu" : "Sınav sonucu")) + (C.level ? " · " + esc(C.level.name) : "") + "</h1>";
    h += '<p class="sub">' + esc(C.title) + (state.name ? " · " + esc(state.name) : "") + " · " + new Date().toLocaleString("tr-TR") + "</p>";
    if (auto) h += '<p class="exp">Süre dolduğu için sınav otomatik olarak bitirildi.</p>';
    h += '<p class="score ' + (passed ? "pass" : "fail") + '" id="scoreOut">%' + pct + "</p>";
    h += '<p class="pts" id="ptsOut">' + num(points) + " / " + TP + " puan</p>";
    h += "<p><strong>" + (passed ? "Başarılı" : "Tekrar çalışman önerilir") + "</strong> — " + full + " tam doğru, " + part + " kısmen doğru, " + bad + " yanlış, " + empty + " boş" + (C.minutes ? " · Geçen süre: " + fmt(used) : "") + "</p>";
    h += "<h2>Konu bazında sonuç</h2><table><tr><th>Konu</th><th>Doğru</th><th>Oran</th></tr>";
    Object.keys(per).forEach((t) => { h += "<tr><td>" + t + "</td><td>" + num(per[t].s) + " / " + per[t].n + "</td><td>%" + Math.round((per[t].s / per[t].n) * 100) + "</td></tr>"; });
    h += "</table><h2>Soru türüne göre</h2><table><tr><th>Tür</th><th>Doğru</th><th>Oran</th></tr>";
    Object.keys(pt).forEach((t) => { h += "<tr><td>" + TYPE[t] + "</td><td>" + num(pt[t].s) + " / " + pt[t].n + "</td><td>%" + Math.round((pt[t].s / pt[t].n) * 100) + "</td></tr>"; });
    h += '</table><div class="nav"><div class="grp"><button class="primary" onclick="location.reload()">Yeniden başlat</button><button type="button" id="onlyBad" aria-pressed="false">Yalnızca yanlış ve boşlar</button></div><button onclick="window.print()">Yazdır</button></div></div><h2>Soru soru inceleme</h2><div id="revs">';
    Q.forEach((q, i) => {
      const s = score(q, state.ans[i]);
      h += '<div class="card rev ' + (s === 1 ? "ok" : s > 0 ? "part" : "bad") + '"><div class="qno">Soru ' + (i + 1) + " · " + q.topic + ' <span class="tag t">' + TYPE[q.t] + "</span>" + (q.z ? ' <span class="chip lv lv' + q.z + '">' + ["", "Kolay", "Orta", "Zor"][q.z] + "</span>" : "") + "</div>";
      if (q.case) h += '<div class="case">' + q.case + "</div>";
      h += '<p class="qtext">' + q.q + "</p>";
      const has = answered(i);
      h += "<div><strong>Cevabın:</strong> " + (has ? givenText(q, state.ans[i], i) : "<em>Boş bırakıldı</em>") + "</div>";
      if (s < 1) h += "<div><strong>Doğru cevap:</strong> " + correctText(q) + "</div>";
      h += '<div class="exp">' + q.exp + "</div></div>";
    });
    $("result").innerHTML = h + "</div>";
    $("onlyBad").onclick = () => { const on = $("revs").classList.toggle("onlybad"); $("onlyBad").setAttribute("aria-pressed", String(on)); $("onlyBad").classList.toggle("on", on); };
    say("Sınav bitti. Sonuç: yüzde " + pct + ".");
  }
  function confirmFinish() {
    const empty = Q.filter((_, i) => !answered(i)).length, flagged = state.flag.filter(Boolean).length;
    const m = document.createElement("div"); m.className = "modal";
    m.innerHTML = '<div class="box" role="dialog" aria-modal="true" aria-labelledby="mTitle"><h2 id="mTitle" style="margin-top:0">Bitirmek istiyor musun?</h2><p>' + (empty ? "<strong>" + empty + "</strong> soru boş. " : "Tüm sorular cevaplandı. ") + (flagged ? "<strong>" + flagged + "</strong> soru işaretli. " : "") + 'Bitirdikten sonra cevaplar değiştirilemez.</p><div class="btns"><button id="mNo" type="button">Geri dön</button><button class="primary" id="mYes" type="button">Bitir</button></div></div>';
    document.body.appendChild(m); $("mNo").onclick = () => m.remove(); $("mYes").onclick = () => finish(false); $("mYes").focus();
    m.addEventListener("keydown", (e) => { if (e.key === "Escape") m.remove(); });
  }

  document.addEventListener("DOMContentLoaded", () => {
    init();
    $("prev").onclick = () => go(state.i - 1);
    $("next").onclick = () => go(state.i + 1);
    $("flagBtn").onclick = () => { state.flag[state.i] = !state.flag[state.i]; paint(); };
    $("check").onclick = () => { if (!answered(state.i)) { $("notice").textContent = "Önce bir cevap ver, sonra kontrol et."; return; } state.locked[state.i] = true; render(); };
    $("finish").onclick = confirmFinish;
    document.querySelectorAll(".themebtn").forEach((b) => (b.onclick = () => {
      const r = document.documentElement, dark = r.dataset.theme ? r.dataset.theme === "dark" : matchMedia("(prefers-color-scheme:dark)").matches;
      r.dataset.theme = dark ? "light" : "dark";
    }));
    if (C.minutes) $("timer").textContent = fmt(state.left);
  });
  window.__sinav = { Q, state, setup, score };
})();
