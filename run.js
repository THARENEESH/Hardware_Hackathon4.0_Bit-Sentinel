const { spawn } = require("child_process");

console.log("Starting DrillGuard ML Backend & Dashboard...");
const py = spawn("python", ["bridge.py"], { stdio: "inherit", cwd: __dirname });

setTimeout(() => {
  console.log("Open http://localhost:8000 in your browser.");
  if (process.platform === "win32") {
    spawn("cmd", ["/c", "start", "http://localhost:8000"]);
  }
}, 1200);

py.on("close", (code) => process.exit(code));
