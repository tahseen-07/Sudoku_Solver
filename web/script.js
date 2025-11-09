// Sudoku viewer script

async function fetchText(url) {
  try {
    const res = await fetch(url, { cache: 'no-store' });
    if (!res.ok) throw new Error(`${res.status}`);
    return await res.text();
  } catch (e) {
    console.error(`Failed to fetch ${url}:`, e);
    return null;
  }
}

function createBoard() {
  const board = document.getElementById('board');
  board.innerHTML = '';
  for (let r = 0; r < 9; r++) {
    const row = document.createElement('div');
    row.className = 'row';
    for (let c = 0; c < 9; c++) {
      const cell = document.createElement('div');
      cell.className = 'cell';
      cell.dataset.r = r; cell.dataset.c = c;
      cell.textContent = '';
      row.appendChild(cell);
    }
    board.appendChild(row);
  }
}

function fillBoardFromText(text) {
  if (!text) return false;
  const lines = text.trim().split('\n').filter(l => l.trim().length > 0);
  if (lines.length < 9) return false;
  for (let r = 0; r < 9; r++) {
    const parts = lines[r].trim().split(/\s+/);
    if (parts.length < 9) return false;
    for (let c = 0; c < 9; c++) {
      const val = parts[c];
      const cell = document.querySelector(`.cell[data-r='${r}'][data-c='${c}']`);
      cell.textContent = (val === '.' ? '' : val);
    }
  }
  return true;
}

async function loadOutput() {
  const text = await fetchText('../backend/output.txt');
  if (!text) {
    alert('Could not load backend/output.txt. Ensure you are running a local server and that the backend has written output.txt.');
    return;
  }
  const ok = fillBoardFromText(text);
  if (!ok) alert('Invalid output format. Expected 9 rows with 9 values each.');
}

window.addEventListener('DOMContentLoaded', () => {
  createBoard();
  document.getElementById('reload').addEventListener('click', loadOutput);

  document.getElementById('use-sample').addEventListener('click', () => {
    // Fill board with default sample (same as backend default)
    const sample = [
      '5 3 4 6 7 8 9 1 2',
      '6 7 2 1 9 5 3 4 8',
      '1 9 8 3 4 2 5 6 7',
      '8 5 9 7 6 1 4 2 3',
      '4 2 6 8 5 3 7 9 1',
      '7 1 3 9 2 4 8 5 6',
      '9 6 1 5 3 7 2 8 4',
      '2 8 7 4 1 9 6 3 5',
      '3 4 5 2 8 6 1 7 9'
    ].join('\n');
    fillBoardFromText(sample);
  });

  // Auto-load once
  loadOutput();
});
