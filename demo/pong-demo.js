(() => {
  const canvas = document.getElementById("pong-canvas");
  if (!canvas) return;
  const startBtn = document.getElementById("pong-start");
  const status = document.getElementById("pong-status");
  const codeView = document.getElementById("pong-code");
  const ctx = canvas.getContext("2d");
  let pong = null;
  let running = false;
  let last = 0;
  let keys = { up: false, down: false };
  let loaded = null;
  let active = false;

  function loadScript(src) {
    return new Promise((resolve, reject) => {
      const s = document.createElement("script");
      s.src = src;
      s.onload = resolve;
      s.onerror = () => reject(new Error("load failed"));
      document.head.appendChild(s);
    });
  }

  function draw() {
    const w = canvas.width;
    const h = canvas.height;
    ctx.fillStyle = "#050805";
    ctx.fillRect(0, 0, w, h);
    ctx.strokeStyle = "#2c362b";
    ctx.setLineDash([6, 8]);
    ctx.beginPath();
    ctx.moveTo(w / 2, 0);
    ctx.lineTo(w / 2, h);
    ctx.stroke();
    ctx.setLineDash([]);
    if (!pong) return;
    ctx.fillStyle = "#8cff1a";
    ctx.fillRect(16, pong._web_pong_player_y(), 10, 70);
    ctx.fillRect(w - 26, pong._web_pong_cpu_y(), 10, 70);
    ctx.fillRect(pong._web_pong_ball_x(), pong._web_pong_ball_y(), 10, 10);
    ctx.fillStyle = "#ffd21f";
    ctx.font = "28px monospace";
    ctx.textAlign = "center";
    ctx.fillText(String(pong._web_pong_player_score()), w / 2 - 40, 36);
    ctx.fillText(String(pong._web_pong_cpu_score()), w / 2 + 40, 36);
    if (pong._web_pong_game_over()) {
      ctx.fillStyle = "#d6ddd2";
      ctx.font = "22px monospace";
      const msg = pong._web_pong_player_score() > pong._web_pong_cpu_score() ? "You win" : "Computer wins";
      ctx.fillText(msg, w / 2, h / 2);
    }
  }

  let accumulator = 0;
  let frame = 0;
  function loop(t) {
    if (!running) return;
    let dt = last ? (t - last) / 1000 : 0;
    last = t;
    if (dt > 0.1) dt = 0.1;
    accumulator += dt;
    if (pong) {
      while (accumulator >= 1 / 60) {
        if (keys.up && !keys.down) pong._web_pong_set_dir(-1);
        else if (keys.down && !keys.up) pong._web_pong_set_dir(1);
        else pong._web_pong_set_dir(0);
        pong._web_pong_update();
        accumulator -= 1 / 60;
      }
    }
    draw();
    frame = requestAnimationFrame(loop);
  }

  async function start() {
    startBtn.disabled = true;
    status.textContent = "Loading...";
    try {
      if (!loaded) loaded = loadScript("demo/pong.js");
      await loaded;
      if (!pong) {
        pong = await createPong({ locateFile: (path) => "demo/" + path });
      }
      pong._web_pong_reset();
      cancelAnimationFrame(frame);
      accumulator = 0;
      running = true;
      active = true;
      last = 0;
      status.textContent = "First to 5. Use arrow keys, W/S, mouse, or touch.";
      startBtn.textContent = "Restart";
      startBtn.disabled = false;
      canvas.focus();
      requestAnimationFrame(loop);
    } catch (e) {
      status.textContent = "The game could not be loaded.";
      startBtn.disabled = false;
    }
  }

  function courtY(clientY) {
    const r = canvas.getBoundingClientRect();
    return (clientY - r.top) * (canvas.height / r.height);
  }

  canvas.addEventListener("mousemove", (e) => {
    if (!pong || !running) return;
    pong._web_pong_set_player_center(courtY(e.clientY));
  });
  canvas.addEventListener("touchmove", (e) => {
    if (!pong || !running) return;
    e.preventDefault();
    pong._web_pong_set_player_center(courtY(e.touches[0].clientY));
  }, { passive: false });
  canvas.addEventListener("touchstart", (e) => {
    if (!pong || !running) return;
    e.preventDefault();
    pong._web_pong_set_player_center(courtY(e.touches[0].clientY));
  }, { passive: false });

  function isMoveKey(e) {
    return e.key === "ArrowUp" || e.key === "ArrowDown" || e.key === "w" || e.key === "W" || e.key === "s" || e.key === "S";
  }
  window.addEventListener("keydown", (e) => {
    if (!active || !running) return;
    if (!isMoveKey(e)) return;
    const tag = e.target && e.target.tagName;
    if (tag === "INPUT" || tag === "TEXTAREA" || tag === "SELECT") return;
    e.preventDefault();
    if (e.key === "ArrowUp" || e.key === "w" || e.key === "W") keys.up = true;
    if (e.key === "ArrowDown" || e.key === "s" || e.key === "S") keys.down = true;
  });
  window.addEventListener("keyup", (e) => {
    if (e.key === "ArrowUp" || e.key === "w" || e.key === "W") keys.up = false;
    if (e.key === "ArrowDown" || e.key === "s" || e.key === "S") keys.down = false;
  });
  canvas.addEventListener("pointerdown", () => { active = true; canvas.focus(); });
  document.addEventListener("pointerdown", (e) => {
    if (!canvas.contains(e.target) && e.target !== startBtn) active = false;
  });

  startBtn.addEventListener("click", start);
  draw();

  const loadCode = () => {
    if (codeView.dataset.loaded) return;
    codeView.dataset.loaded = "1";
    fetch("demo/pong.cpp").then((r) => r.text()).then((t) => { codeView.textContent = t; }).catch(() => {
      codeView.textContent = "Could not load pong.cpp";
    });
  };
  if ("IntersectionObserver" in window) {
    const io = new IntersectionObserver((entries) => {
      if (entries.some((e) => e.isIntersecting)) { loadCode(); io.disconnect(); }
    });
    io.observe(document.getElementById("pong"));
  } else {
    loadCode();
  }
})();
