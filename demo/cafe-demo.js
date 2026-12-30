(() => {
  const root = document.getElementById("cafe-demo");
  if (!root) return;
  const out = document.getElementById("cafe-out");
  const form = document.getElementById("cafe-form");
  const input = document.getElementById("cafe-in");
  const startBtn = document.getElementById("cafe-start");
  const filePick = document.getElementById("cafe-file");
  const codeView = document.getElementById("cafe-code");
  let moduleRef = null;
  let runId = 0;
  let loaded = null;

  function append(text) {
    out.textContent += text;
    out.scrollTop = out.scrollHeight;
  }

  function loadScript(src) {
    return new Promise((resolve, reject) => {
      const s = document.createElement("script");
      s.src = src;
      s.onload = resolve;
      s.onerror = () => reject(new Error("Could not load " + src));
      document.head.appendChild(s);
    });
  }

  async function start() {
    const id = ++runId;
    if (moduleRef) {
      moduleRef.demoClosed = true;
      if (moduleRef.demoNeedLine) {
        const done = moduleRef.demoNeedLine;
        moduleRef.demoNeedLine = null;
        done(null);
      }
    }
    out.textContent = "";
    input.value = "";
    input.disabled = false;
    startBtn.textContent = "Restart";
    append("Loading...\n");
    try {
      if (!loaded) loaded = loadScript("demo/cafe.js");
      await loaded;
    } catch (e) {
      if (id === runId) append("The demo could not be loaded.\n");
      return;
    }
    if (id !== runId) return;
    out.textContent = "";
    const mod = await createCafeDemo({
      demoLines: [],
      demoClosed: false,
      demoNeedLine: null,
      locateFile: (path) => "demo/" + path,
      print: (text) => { if (id === runId) append(text + "\n"); },
      printErr: (text) => { if (id === runId) append(text + "\n"); }
    });
    if (id !== runId) {
      mod.demoClosed = true;
      return;
    }
    mod.demoLines = mod.demoLines || [];
    mod.demoClosed = false;
    moduleRef = mod;
    input.focus();
  }

  startBtn.addEventListener("click", start);

  form.addEventListener("submit", (e) => {
    e.preventDefault();
    if (!moduleRef || moduleRef.demoClosed) return;
    const line = input.value;
    input.value = "";
    append(line + "\n");
    if (!moduleRef.demoLines) moduleRef.demoLines = [];
    moduleRef.demoLines.push(line);
    if (moduleRef.demoNeedLine) {
      const done = moduleRef.demoNeedLine;
      moduleRef.demoNeedLine = null;
      done(moduleRef.demoLines.shift());
    }
  });

  async function showFile() {
    const name = filePick.value;
    codeView.textContent = "Loading...";
    try {
      const res = await fetch("demo/src/" + name);
      if (!res.ok) throw new Error("bad status");
      codeView.textContent = await res.text();
    } catch (e) {
      codeView.textContent = "Could not load " + name;
    }
  }
  filePick.addEventListener("change", showFile);
  const details = document.getElementById("cafe-code-details");
  details.addEventListener("toggle", () => {
    if (details.open && !codeView.dataset.loaded) {
      codeView.dataset.loaded = "1";
      showFile();
    }
  });
})();
