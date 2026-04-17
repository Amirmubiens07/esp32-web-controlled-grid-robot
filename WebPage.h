#ifndef WEBPAGE_H
#define WEBPAGE_H
#include <Arduino.h>

// HTML WEBSITE (tetap sama)
const char WEBSITE[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Robot Mobil Controller with Map</title>
<style>
* {
  margin: 0;
  padding: 0;
  box-sizing: border-box;
}
body {
  font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
  background: linear-gradient(135deg, #1a2a6c 0%, #b21f1f 100%);
  min-height: 100vh;
  padding: 12px;
}
.main-container {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
  max-width: 1340px;
  margin: 0 auto;
}
@media (max-width: 1024px) {
  .main-container {
    grid-template-columns: 1fr;
  }
}
.panel {
  background: rgba(255, 255, 255, 0.95);
  border-radius: 15px;
  padding: 12px;
  box-shadow: 0 10px 30px rgba(0, 0, 0, 0.3);
}
h1 {
  text-align: center;
  color: #333;
  margin-bottom: 8px;
  font-size: 18px;
}
.map-container {
  background: white;
  border: 2px solid #333;
  border-radius: 10px;
  padding: 8px;
  margin-bottom: 10px;
  position: relative;
}
.map-wrapper {
  display: grid;
  grid-template-columns: 30px 1fr;
  grid-template-rows: 30px 1fr;
  max-width: 310px;
  margin: 0 auto;
}
.x-axis {
  grid-column: 2;
  grid-row: 1;
  display: flex;
  justify-content: space-around;
  align-items: center;
  padding: 0 5px;
}
.y-axis {
  grid-column: 1;
  grid-row: 2;
  display: flex;
  flex-direction: column;
  justify-content: space-around;
  align-items: center;
  padding: 5px 0;
}
.axis-label {
  font-size: 11px;
  font-weight: bold;
  color: #000;
  font-family: Arial, sans-serif;
}
.map-grid-container {
  grid-column: 2;
  grid-row: 2;
}
.map-grid {
  display: grid;
  grid-template-columns: repeat(5, 1fr);
  grid-template-rows: repeat(5, 1fr);
  gap: 5px;
  aspect-ratio: 1;
  width: 100%;
}
.map-cell {
  border: 2px solid #ddd;
  border-radius: 6px;
  display: flex;
  justify-content: center;
  align-items: center;
  font-size: 24px;
  position: relative;
  overflow: hidden;
}
.map-cell.robot {
  border-color: #FFA500;
  box-shadow: 0 0 15px rgba(255, 215, 0, 0.6);
}
.map-cell.finish {
  background: linear-gradient(135deg, #00FF00 0%, #00AA00 100%);
  border: 2px dashed #006400;
}
.map-cell.finish::after {
  content: '🏁';
  font-size: 20px;
  position: absolute;
}
.map-cell.finish-reached {
  background: linear-gradient(135deg, #FFD700 0%, #00FF00 100%);
  border: 2px solid #FFD700;
}
.map-cell.obstacle {
  border: 2px solid #dc3545;
}
.map-cell.obstacle::after {
  content: '⛔';
  font-size: 20px;
  position: absolute;
}
.cell-blue { background: #87CEEB; }
.cell-pink { background: #FFB6C1; }
.cell-coral { background: #FFA07A; }
.cell-yellow { background: #FFE87C; }
.cell-green { background: #C8E6C9; }
.cell-white { background: #F5F5F5; }
.cell-red { background: #FF6B6B; }
.cell-sun::before { content: '☀️'; }
.cell-cloud::before { content: '☁️'; }
.cell-mountain::before { content: '⛰️'; }
.cell-tree::before { content: '🌳'; }
.cell-circle-white::before { content: '⚪'; }
.robot-icon {
  display: flex;
  justify-content: center;
  align-items: center;
  width: 100%;
  height: 100%;
  position: relative;
}
.robot-icon .ball {
  width: 75%;
  height: 75%;
  background: #000;
  border-radius: 50%;
  position: relative;
  display: flex;
  justify-content: center;
  align-items: flex-start;
  padding-top: 18%;
}
.robot-icon .eyes {
  display: flex;
  gap: 8px;
  position: relative;
}
.robot-icon .eye {
  width: 12px;
  height: 12px;
  background: #fff;
  border-radius: 50%;
}
.robot-icon.dir-0 { transform: rotate(0deg); }
.robot-icon.dir-1 { transform: rotate(90deg); }
.robot-icon.dir-2 { transform: rotate(180deg); }
.robot-icon.dir-3 { transform: rotate(270deg); }
.start-tile {
  background: #FFD700 !important;
  position: relative;
}
.start-tile::after {
  content: 'START';
  position: absolute;
  bottom: 2px;
  left: 50%;
  transform: translateX(-50%);
  font-size: 9px;
  font-weight: bold;
  color: #000;
  font-family: Arial, sans-serif;
  z-index: 1;
}
.map-cell.robot {
  background: transparent !important;
}
.joystick-container {
  background: linear-gradient(135deg, #333333 0%, #1a1a1a 100%);
  border-radius: 12px;
  padding: 15px;
  display: flex;
  justify-content: center;
  align-items: center;
  margin-bottom: 10px;
  box-shadow: inset 0 3px 8px rgba(0, 0, 0, 0.3);
}
.joystick {
  position: relative;
  width: 180px;
  height: 180px;
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  grid-template-rows: repeat(3, 1fr);
  gap: 6px;
}
.btn {
  width: 100%;
  height: 100%;
  border: none;
  border-radius: 10px;
  font-size: 24px;
  cursor: pointer;
  background: linear-gradient(135deg, #444444 0%, #222222 100%);
  color: #FFD700;
  box-shadow: 0 3px 10px rgba(0, 0, 0, 0.3);
  display: flex;
  justify-content: center;
  align-items: center;
  user-select: none;
  border: 2px solid #555;
}
.btn:hover {
  background: linear-gradient(135deg, #555555 0%, #333333 100%);
  border-color: #FFD700;
}
.btn.active {
  background: linear-gradient(135deg, #FF4500 0%, #B22222 100%);
  border-color: #FFD700;
}
.btn-up { grid-column: 2; grid-row: 1; }
.btn-left { grid-column: 1; grid-row: 2; }
.btn-stop {
  grid-column: 2;
  grid-row: 2;
  background: linear-gradient(135deg, #dc3545 0%, #c82333 100%);
  font-size: 20px;
  border-color: #ff0000;
}
.btn-stop:hover {
  background: linear-gradient(135deg, #e4606d 0%, #dc3545 100%);
}
.btn-stop.active {
  background: linear-gradient(135deg, #FFD700 0%, #FFA500 100%);
  border-color: #FFD700;
}
.btn-right { grid-column: 3; grid-row: 2; }
.btn-down { grid-column: 2; grid-row: 3; }
.info {
  background: #f8f9fa;
  border-radius: 10px;
  padding: 8px;
  margin-bottom: 8px;
}
.info-item {
  display: flex;
  justify-content: space-between;
  padding: 4px 0;
  border-bottom: 1px solid #dee2e6;
  font-size: 11px;
}
.info-item:last-child {
  border-bottom: none;
}
.info-label {
  font-weight: bold;
  color: #495057;
}
.info-value {
  color: #1a2a6c;
  font-weight: bold;
}
.speed-control {
  margin-bottom: 10px;
}
.speed-label {
  display: flex;
  justify-content: space-between;
  margin-bottom: 5px;
  font-weight: bold;
  color: #495057;
  font-size: 12px;
}
.speed-slider {
  width: 100%;
  height: 5px;
  border-radius: 5px;
  background: #dee2e6;
  outline: none;
  -webkit-appearance: none;
}
.speed-slider::-webkit-slider-thumb {
  -webkit-appearance: none;
  appearance: none;
  width: 16px;
  height: 16px;
  border-radius: 50%;
  background: #FF4500;
  cursor: pointer;
}
.position-display {
  text-align: center;
  font-size: 14px;
  font-weight: bold;
  color: #1a2a6c;
  padding: 8px;
  background: #f8f9fa;
  border-radius: 8px;
  margin-bottom: 8px;
  border: 2px solid #FF4500;
}
.finish-status {
  text-align: center;
  padding: 8px;
  border-radius: 8px;
  margin-bottom: 8px;
  font-weight: bold;
  font-size: 12px;
}
.finish-status.active {
  background: #fff3cd;
  color: #856404;
  border: 2px solid #ffc107;
}
.finish-status.reached {
  background: #d4edda;
  color: #155724;
  border: 2px solid #28a745;
}
.finish-controls {
  display: flex;
  gap: 8px;
  margin-bottom: 8px;
}
.finish-btn {
  flex: 1;
  padding: 8px;
  border: none;
  border-radius: 6px;
  font-weight: bold;
  cursor: pointer;
  font-size: 11px;
}
.finish-btn.reset {
  background: #dc3545;
  color: white;
}
.finish-btn.reset:hover {
  background: #c82333;
}
.emergency-btn {
  background: linear-gradient(135deg, #dc3545 0%, #c82333 100%);
  color: white;
  padding: 10px;
  border: none;
  border-radius: 10px;
  font-weight: bold;
  font-size: 14px;
  cursor: pointer;
  margin-top: 8px;
  box-shadow: 0 4px 12px rgba(220, 53, 69, 0.4);
  border: 2px solid #ff0000;
}
.emergency-btn:hover {
  background: linear-gradient(135deg, #e4606d 0%, #dc3545 100%);
}
.servo-controls {
  display: flex;
  gap: 8px;
  margin-top: 8px;
}
.servo-btn {
  flex: 1;
  padding: 8px;
  border: none;
  border-radius: 6px;
  font-weight: bold;
  cursor: pointer;
  font-size: 11px;
  display: flex;
  justify-content: center;
  align-items: center;
  gap: 4px;
}
.servo-btn.open {
  background: #17a2b8;
  color: white;
}
.servo-btn.close {
  background: #fd7e14;
  color: white;
}
.servo-btn:hover {
  opacity: 0.9;
}
</style>
</head>
<body>
<div class="main-container">
<div class="panel">
  <h1>🚗 Robot Mobil Controller</h1>
  <div class="speed-control">
    <div class="speed-label">
      <span>Kecepatan:</span>
      <span id="speedValue">255</span>
    </div>
    <input type="range" class="speed-slider" id="speedSlider"
           min="0" max="255" value="255"
           oninput="updateSpeed(this.value)">
  </div>
  <div class="joystick-container">
    <div class="joystick">
      <button class="btn btn-up" id="btnUp">↑</button>
      <button class="btn btn-left" id="btnLeft">←</button>
      <button class="btn btn-stop" id="btnStop">■</button>
      <button class="btn btn-right" id="btnRight">→</button>
      <button class="btn btn-down" id="btnDown">↓</button>
    </div>
  </div>
  <button class="emergency-btn" onclick="emergencyStop()">
    🚨 HENTIKAN SEMUA
  </button>
  <div class="servo-controls">
    <button class="servo-btn open" onclick="servoOpen()">
      🖐️ BUKA CAPIT
    </button>
    <button class="servo-btn close" onclick="servoClose()">
      ✊ TUTUP CAPIT
    </button>
  </div>
  <div class="info">
    <div class="info-item">
      <span class="info-label">Mode:</span>
      <span class="info-value">Single Click</span>
    </div>
    <div class="info-item">
      <span class="info-label">Perintah Terakhir:</span>
      <span class="info-value" id="lastCommand">-</span>
    </div>
  </div>
</div>
<div class="panel">
  <h1>🗺️ Peta Jalur Mobil</h1>
  <div class="position-display">
    Posisi Mobil: <span id="posDisplay">(4, 4)</span>
  </div>
  <div class="finish-status active" id="finishStatus">
    🏁 Finish di (0, 0) - Belum Tercapai
  </div>
  <div class="finish-controls">
    <button class="finish-btn reset" onclick="resetFinish()">
      🔄 Reset
    </button>
  </div>
  <div class="map-container">
    <div class="map-wrapper">
      <div class="x-axis">
        <span class="axis-label">0</span>
        <span class="axis-label">1</span>
        <span class="axis-label">2</span>
        <span class="axis-label">3</span>
        <span class="axis-label">4</span>
      </div>
      <div class="y-axis">
        <span class="axis-label">0</span>
        <span class="axis-label">1</span>
        <span class="axis-label">2</span>
        <span class="axis-label">3</span>
        <span class="axis-label">4</span>
      </div>
      <div class="map-grid-container">
        <div class="map-grid" id="mapGrid">
        </div>
      </div>
    </div>
  </div>
  <div class="info">
    <div class="info-item">
      <span class="info-label">Posisi X:</span>
      <span class="info-value" id="posX">4</span>
    </div>
    <div class="info-item">
      <span class="info-label">Posisi Y:</span>
      <span class="info-value" id="posY">4</span>
    </div>
    <div class="info-item">
      <span class="info-label">Total Langkah:</span>
      <span class="info-value" id="totalSteps">0</span>
    </div>
    <div class="info-item">
      <span class="info-label">Finish:</span>
      <span class="info-value" id="finishPos">(0, 0)</span>
    </div>
    <div class="info-item">
      <span class="info-label">Hambatan:</span>
      <span class="info-value">☀️ Matahari & ⛰️ Gunung</span>
    </div>
  </div>
</div>
</div>
<script>
let currentSpeed = 255;
let activeButton = null;
let robotX = 4;
let robotY = 4;
let robotOrientation = 0;
let totalSteps = 0;
let finishX = 0;
let finishY = 0;
let finishReached = false;
const mapLayout = [
  ['cell-blue', 'cell-pink', 'cell-white cell-cloud', 'cell-blue', 'cell-coral'],
  ['cell-coral', 'cell-yellow', 'cell-white cell-mountain', 'cell-white', 'cell-white'],
  ['cell-white cell-sun', 'cell-yellow', 'cell-blue', 'cell-coral cell-mountain', 'cell-blue'],
  ['cell-pink', 'cell-white cell-circle-red', 'cell-blue cell-circle-white', 'cell-yellow', 'cell-pink'],
  ['cell-green', 'cell-yellow', 'cell-white', 'cell-green cell-tree', 'cell-red']
];
const obstacles = [
  {x: 2, y: 1, type: 'mountain'},
  {x: 0, y: 2, type: 'sun'},
  {x: 3, y: 2, type: 'mountain'}
];
function initMap() {
  const mapGrid = document.getElementById('mapGrid');
  mapGrid.innerHTML = '';
  for (let y = 0; y < 5; y++) {
    for (let x = 0; x < 5; x++) {
      const cell = document.createElement('div');
      cell.className = 'map-cell ' + mapLayout[y][x];
      cell.id = `cell-${x}-${y}`;

      // Mark START tile (4,4)
      if (x === 4 && y === 4) {
        cell.classList.add('start-tile');
      }

      if (x === finishX && y === finishY && !finishReached) {
        cell.classList.add('finish');
      }

      if (isObstacle(x, y)) {
        cell.classList.add('obstacle');
      }

      if (x === robotX && y === robotY) {
        cell.classList.add('robot');
        if (finishReached) {
          cell.classList.add('finish-reached');
        }
        cell.innerHTML = `<div class="robot-icon dir-${robotOrientation}">
          <div class="ball">
            <div class="eyes">
              <div class="eye"></div>
              <div class="eye"></div>
            </div>
          </div>
        </div>`;
      }

      mapGrid.appendChild(cell);
    }
  }
}
function isObstacle(x, y) {
  return obstacles.some(obs => obs.x === x && obs.y === y);
}
function checkFinish() {
  if (robotX === finishX && robotY === finishY && !finishReached) {
    finishReached = true;
    sendCommand('stop');
    if (activeButton) {
      activeButton.classList.remove('active');
      activeButton = null;
    }
    const status = document.getElementById('finishStatus');
    status.textContent = '🎉 FINISH TERCAPAI!';
    status.classList.remove('active');
    status.classList.add('reached');
    fetch('/finish-reached')
      .then(response => response.text())
      .then(data => console.log('Finish reached:', data));
    alert('🎉 FINISH TERCAPAI! 🎉\nMobil berhenti otomatis!');
    return true;
  }
  return false;
}
function checkObstacle() {
  if (isObstacle(robotX, robotY)) {
    resetToStartPosition();
    alert('⚠️ MOBIL MENABRAK HAMBATAN!\nPosisi telah direset ke titik awal.');
    return true;
  }
  return false;
}
function resetToStartPosition() {
  robotX = 4;
  robotY = 4;
  robotOrientation = 0;
  finishReached = false;
  document.getElementById('finishStatus').textContent = `🏁 Finish di (${finishX}, ${finishY}) - Belum Tercapai`;
  document.getElementById('finishStatus').classList.add('active');
  document.getElementById('finishStatus').classList.remove('reached');
  document.getElementById('posX').textContent = robotX;
  document.getElementById('posY').textContent = robotY;
  document.getElementById('posDisplay').textContent = `(${robotX}, ${robotY})`;
  fetch('/reset')
    .then(response => response.text())
    .then(data => {
      console.log('Reset to start position:', data);
      initMap();
    });
}
function resetFinish() {
  finishReached = false;
  totalSteps = 0;
  robotX = 4;
  robotY = 4;
  robotOrientation = 0;
  document.getElementById('finishStatus').textContent = `🏁 Finish di (${finishX}, ${finishY}) - Belum Tercapai`;
  document.getElementById('finishStatus').classList.add('active');
  document.getElementById('finishStatus').classList.remove('reached');
  document.getElementById('totalSteps').textContent = '0';
  document.getElementById('posX').textContent = robotX;
  document.getElementById('posY').textContent = robotY;
  document.getElementById('posDisplay').textContent = `(${robotX}, ${robotY})`;
  fetch('/reset')
    .then(response => response.text())
    .then(data => {
      console.log('Reset:', data);
      initMap();
    });
}
function updateRobotPosition(direction) {
  if (finishReached && direction !== 'stop') {
    alert('⚠️ Finish sudah tercapai! Klik RESET untuk mulai lagi.');
    return;
  }
  const oldCell = document.getElementById(`cell-${robotX}-${robotY}`);
  if (oldCell) {
    oldCell.classList.remove('robot');
    oldCell.classList.remove('finish-reached');
    oldCell.innerHTML = '';
  }
  if (direction === 'forward') {
    switch(robotOrientation) {
      case 0: if (robotY > 0) robotY--; break;
      case 1: if (robotX < 4) robotX++; break;
      case 2: if (robotY < 4) robotY++; break;
      case 3: if (robotX > 0) robotX--; break;
    }
    totalSteps++;
  } else if (direction === 'backward') {
    switch(robotOrientation) {
      case 0: if (robotY < 4) robotY++; break;
      case 1: if (robotX > 0) robotX--; break;
      case 2: if (robotY > 0) robotY--; break;
      case 3: if (robotX < 4) robotX++; break;
    }
    totalSteps++;
  } else if (direction === 'left') {
    robotOrientation = (robotOrientation + 3) % 4;
  } else if (direction === 'right') {
    robotOrientation = (robotOrientation + 1) % 4;
  }
  const newCell = document.getElementById(`cell-${robotX}-${robotY}`);
  if (newCell) {
    newCell.classList.add('robot');
    if (finishReached) {
      newCell.classList.add('finish-reached');
    }
    newCell.innerHTML = `<div class="robot-icon dir-${robotOrientation}">
      <div class="ball">
        <div class="eyes">
          <div class="eye"></div>
          <div class="eye"></div>
        </div>
      </div>
    </div>`;
  }
  document.getElementById('posX').textContent = robotX;
  document.getElementById('posY').textContent = robotY;
  document.getElementById('posDisplay').textContent = `(${robotX}, ${robotY})`;
  document.getElementById('totalSteps').textContent = totalSteps;
  if (checkObstacle()) {
    return;
  }
  checkFinish();
}
function fetchRobotPosition() {
  fetch('/position')
    .then(response => response.json())
    .then(data => {
      if (data.x !== robotX || data.y !== robotY || data.orientation !== robotOrientation) {
        robotX = data.x;
        robotY = data.y;
        robotOrientation = data.orientation;
        initMap();
        document.getElementById('posX').textContent = robotX;
        document.getElementById('posY').textContent = robotY;
        document.getElementById('posDisplay').textContent = `(${robotX}, ${robotY})`;
        if (data.obstacle) {
          checkObstacle();
        }
      }
    })
    .catch(error => console.error('Error fetching position:', error));
}
function emergencyStop() {
  sendCommand('stop');
  if (activeButton) {
    activeButton.classList.remove('active');
    activeButton = null;
  }
  alert('🚨 PERINTAH DARURAT DIJALANKAN!\nMobil telah dihentikan!');
}
function setupButtons() {
  const buttons = {
    'btnUp': 'forward',
    'btnDown': 'backward',
    'btnLeft': 'left',
    'btnRight': 'right',
    'btnStop': 'stop'
  };
  Object.keys(buttons).forEach(btnId => {
    const btn = document.getElementById(btnId);
    const command = buttons[btnId];
    const newBtn = btn.cloneNode(true);
    btn.parentNode.replaceChild(newBtn, btn);
    newBtn.addEventListener('click', function(e) {
      e.preventDefault();
      if (command === 'stop') {
        if (activeButton) {
          activeButton.classList.remove('active');
          activeButton = null;
        }
        sendCommand('stop');
        this.classList.add('active');
        setTimeout(() => this.classList.remove('active'), 200);
      } else {
        if (activeButton === this) {
          this.classList.remove('active');
          activeButton = null;
          sendCommand('stop');
        } else {
          if (activeButton) {
            activeButton.classList.remove('active');
          }
          this.classList.add('active');
          activeButton = this;
          sendCommand(command);
          updateRobotPosition(command);
        }
      }
    });
  });
}

function updateSpeed(value) {
  currentSpeed = value;
  document.getElementById('speedValue').textContent = value;
}
function sendCommand(command) {
  const commandText = {
    'forward': '↑ Maju',
    'backward': '↓ Mundur',
    'left': '← Kiri',
    'right': '→ Kanan',
    'stop': '■ Stop'
  };
  document.getElementById('lastCommand').textContent = commandText[command];
  fetch('/' + command + '?speed=' + currentSpeed)
    .then(response => response.text())
    .then(data => console.log('Command sent:', command))
    .catch(error => console.error('Error:', error));
}
function servoOpen() {
  fetch('/servo/open')
    .then(r => r.text())
    .then(d => console.log('Servo:', d))
    .catch(e => console.error('Servo error:', e));
}
function servoClose() {
  fetch('/servo/close')
    .then(r => r.text())
    .then(d => console.log('Servo:', d))
    .catch(e => console.error('Servo error:', e));
}
window.onload = function() {
  initMap();
  setupButtons();
  setInterval(fetchRobotPosition, 2000);
};
document.addEventListener('keydown', function(e) {
  if (e.repeat) return;
  let command = null;
  let btnId = null;
  switch(e.key) {
    case 'ArrowUp':
    case 'w':
    case 'W':
      command = 'forward';
      btnId = 'btnUp';
      break;
    case 'ArrowDown':
    case 's':
    case 'S':
      command = 'backward';
      btnId = 'btnDown';
      break;
    case 'ArrowLeft':
    case 'a':
    case 'A':
      command = 'left';
      btnId = 'btnLeft';
      break;
    case 'ArrowRight':
    case 'd':
    case 'D':
      command = 'right';
      btnId = 'btnRight';
      break;
    case ' ':
    case 'Escape':
      command = 'stop';
      btnId = 'btnStop';
      break;
    case 'r':
    case 'R':
      resetFinish();
      break;
    case 'e':
    case 'E':
      emergencyStop();
      break;
    case 'o':
    case 'O':
      servoOpen();
      break;
    case 'c':
    case 'C':
      servoClose();
      break;
  }
  if (command && btnId) {
    const btn = document.getElementById(btnId);
    btn.click();
  }
});
</script>
</body>
</html>
)=====";

#endif
