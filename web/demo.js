// demo.js – gestion du jeu et appels aux fonctions Wasm
Module.onRuntimeInitialized = function() {
  // États du jeu
  const STATE_MENU = 0, STATE_GAME = 1, STATE_HELP = 2;
  let state = STATE_MENU, prevState = STATE_MENU;
  let currentGame = 0;  // pointeur vers le jeu en Wasm

  // Récupération des éléments DOM
  const canvas = document.getElementById('gameCanvas');
  const ctx = canvas.getContext('2d');
  const statusEl = document.getElementById('status');
  const playBtn = document.getElementById('playBtn');
  const randomBtn = document.getElementById('randomBtn'); // bouton "Aléatoire"
  const solveBtn = document.getElementById('solveBtn');   // bouton "Résoudre"
  const helpBtn = document.getElementById('helpBtn');
  const quitBtn = document.getElementById('quitBtn');
  const closeHelpBtn = document.getElementById('closeHelpBtn');
  const helpOverlay = document.getElementById('helpOverlay');

  // Chargement des images des pièces
  const images = {};
  const shapeImage = {1: 'endpoint', 2: 'segment', 3: 'corner', 4: 'tee', 5: 'cross'};
  for (let s = 1; s <= 5; s++) {
    images[s] = new Image();
    images[s].src = `res/${shapeImage[s]}.png`;
  }
  // Image de fond
  const backgroundImage = new Image();
  backgroundImage.src = 'res/background.png';

  // Appels WASM (fonctions C compilées)
  const gameNewDefault = Module._new_default;
  const gameNewRandom  = Module._new_random;
  const gameDelete     = Module._delete_game;
  const gamePlayMove   = Module._play_move;
  const gameShuffle    = Module._shuffle_orientation;
  const gameWon        = Module._won;
  const gameGetShape   = Module._get_piece_shape;
  const gameGetOrient  = Module._get_piece_orientation;
  const gameNbRows     = Module._nb_rows;
  const gameNbCols     = Module._nb_cols;
  const gameSolve      = Module._solve;
  const gameNbSol      = Module._nb_solutions;
  const gameUndo       = Module._undo;
  const gameRedo       = Module._redo;

  // Fonction de dessin du jeu
  function drawGame() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    if (state === STATE_MENU || currentGame === 0) {
      // Écran menu
      ctx.fillStyle = '#333';
      ctx.font = '20px Arial';
      ctx.textAlign = 'center';
      ctx.fillText('Menu principal – cliquez sur "Jouer"', canvas.width/2, canvas.height/2);
      return;
    }

    // Dessiner le fond
    if (backgroundImage.complete) {
      ctx.drawImage(backgroundImage, 0, 0, canvas.width, canvas.height);
    }

    // Affichage du jeu courant
    const rows = gameNbRows(currentGame), cols = gameNbCols(currentGame);
    const gridSize = Math.min(canvas.width, canvas.height);
    const cellSize = Math.floor(gridSize / Math.max(rows, cols));
    const gridW = cellSize * cols, gridH = cellSize * rows;
    const ox = (canvas.width - gridW) / 2, oy = (canvas.height - gridH) / 2;

    // Dessiner la grille (lignes)
    ctx.strokeStyle = '#888';
    for (let i = 0; i <= rows; i++) {
      ctx.beginPath();
      ctx.moveTo(ox, oy + i * cellSize);
      ctx.lineTo(ox + gridW, oy + i * cellSize);
      ctx.stroke();
    }
    for (let j = 0; j <= cols; j++) {
      ctx.beginPath();
      ctx.moveTo(ox + j * cellSize, oy);
      ctx.lineTo(ox + j * cellSize, oy + gridH);
      ctx.stroke();
    }

    // Dessiner chaque pièce avec la bonne rotation
    for (let r = 0; r < rows; r++) {
      for (let c = 0; c < cols; c++) {
        const shape = gameGetShape(currentGame, r, c);
    if (shape === 0) continue;  // cellule vide : on ne dessine rien

    // Calcul des coordonnées de la cellule
    const x = ox + c * cellSize;
    const y = oy + r * cellSize;

    // Fond uni de la cellule (gris clair) si une pièce est présente
    ctx.fillStyle = '#ddd';
    ctx.fillRect(x, y, cellSize, cellSize);  

    // Récupération et dessin de l’image de la pièce avec rotation
    const orient = gameGetOrient(currentGame, r, c);
    const img = images[shape];
    const cx = x + cellSize/2;
    const cy = y + cellSize/2;

    ctx.save();                         
    ctx.translate(cx, cy);              
    ctx.rotate(orient * Math.PI/2);     
    ctx.drawImage(img, -cellSize/2, -cellSize/2, cellSize, cellSize);
    ctx.restore();  
      }
    }
  }

  // Bouton "Jouer" – nouveau jeu par défaut mélangé
  playBtn.onclick = () => {
    if (currentGame) gameDelete(currentGame);
    currentGame = gameNewDefault();
    if (!currentGame) {
      statusEl.textContent = "Erreur : impossible de créer le jeu.";
      return;
    }
    gameShuffle(currentGame);
    state = STATE_GAME;
    statusEl.textContent = "Jeu démarré !";
    drawGame();
  };

  // Bouton "Aléatoire" – nouveau jeu aux paramètres aléatoires
  randomBtn.onclick = () => {
    if (state !== STATE_GAME) return;
    if (currentGame) gameDelete(currentGame);
    const rows = 4 + Math.floor(Math.random() * 5);
    const cols = 4 + Math.floor(Math.random() * 5);
    currentGame = gameNewRandom(rows, cols, 0, 2, 3);
    if (!currentGame) {
      statusEl.textContent = "Erreur : impossible de générer un nouveau jeu.";
      return;
    }
    gameShuffle(currentGame);
    state = STATE_GAME;
    statusEl.textContent = "Nouveau jeu aléatoire généré !";
    drawGame();
  };

  // Bouton "Résoudre" – affiche la solution
  solveBtn.onclick = () => {
    if (state !== STATE_GAME || !currentGame) return;
    if (gameSolve(currentGame)) {
      statusEl.textContent = "Solution affichée !";
      drawGame();
    } else {
      statusEl.textContent = "Pas de solution !";
    }
  };

  // Bouton "Aide" – affiche l'aide contextuelle
  helpBtn.onclick = () => {
    prevState = state;
    state = STATE_HELP;
    helpOverlay.style.display = "block";
  };

  // Bouton "Quitter" – retour au menu
  quitBtn.onclick = () => {
    if (currentGame) {
      gameDelete(currentGame);
      currentGame = 0;
    }
    state = STATE_MENU;
    statusEl.textContent = "Retour au menu";
    drawGame();
  };

  // Bouton "Fermer" de l'aide – revient à l'état précédent
  closeHelpBtn.onclick = () => {
    helpOverlay.style.display = "none";
    state = prevState;
  };

  // Clic sur le canevas : rotation de pièce
  canvas.oncontextmenu = e => e.preventDefault();
  canvas.onmousedown = e => {
    if (state !== STATE_GAME || !currentGame) return;
    const rect = canvas.getBoundingClientRect();
    const clickX = e.clientX - rect.left, clickY = e.clientY - rect.top;
    const rows = gameNbRows(currentGame), cols = gameNbCols(currentGame);
    const gridSize = Math.min(canvas.width, canvas.height);
    const cellSize = Math.floor(gridSize / Math.max(rows, cols));
    const gridW = cellSize * cols, gridH = cellSize * rows;
    const ox = (canvas.width - gridW) / 2, oy = (canvas.height - gridH) / 2;
    if (clickX < ox || clickX > ox + gridW || clickY < oy || clickY > oy + gridH) return;
    const col = Math.floor((clickX - ox) / cellSize);
    const row = Math.floor((clickY - oy) / cellSize);
    const shape = gameGetShape(currentGame, row, col);
    if (shape === 0 || shape === 5) { // vide ou cross (pas tournable)
      statusEl.textContent = "Cette pièce ne peut pas tourner.";
      return;
    }
    const dir = (e.button === 0 ? 1 : -1);
    gamePlayMove(currentGame, row, col, dir);
    statusEl.textContent = gameWon(currentGame) ? "Bien joué ! Puzzle résolu." : "";
    drawGame();
  };

  // Raccourcis clavier
  document.addEventListener('keydown', e => {
    if (e.key === 'z' && e.ctrlKey && state === STATE_GAME) {
      gameUndo(currentGame);
      statusEl.textContent = "Undo effectué";
      drawGame();
    }
    if (e.key === 'y' && e.ctrlKey && state === STATE_GAME) {
      gameRedo(currentGame);
      statusEl.textContent = "Redo effectué";
      drawGame();
    }
    if ((e.key === 'h' || e.key === 'H') && state === STATE_GAME) {
      prevState = state;
      state = STATE_HELP;
      helpOverlay.style.display = "block";
    }
    if (e.key === 'Escape' && state === STATE_HELP) {
      helpOverlay.style.display = "none";
      state = prevState;
    }
    if ((e.key === 'm' || e.key === 'M') && state === STATE_GAME) {
      gameShuffle(currentGame);
      statusEl.textContent = "Grille mélangée !";
      drawGame();
    }
    if ((e.key === 's' || e.key === 'S') && state === STATE_GAME) {
      if (gameSolve(currentGame)) {
        statusEl.textContent = "Solution affichée !";
        drawGame();
      } else {
        statusEl.textContent = "Pas de solution !";
      }
    }
    if ((e.key === 'c' || e.key === 'C') && state === STATE_GAME) {
      const sol = gameNbSol(currentGame);
      statusEl.textContent = "Solutions : " + sol;
    }
    if ((e.key === 'n' || e.key === 'N') && state === STATE_GAME) {
      // Nouveau jeu aléatoire (dimensions aléatoires)
      gameDelete(currentGame);
      const rows = 4 + Math.floor(Math.random() * 5);
      const cols = 4 + Math.floor(Math.random() * 5);
      currentGame = gameNewRandom(rows, cols, 0, 2, 3);
      if (!currentGame) {
        statusEl.textContent = "Erreur : impossible de générer un nouveau jeu.";
        return;
      }
      gameShuffle(currentGame);
      statusEl.textContent = "Nouveau jeu généré !";
      drawGame();
    }
    if ((e.key === 'r' || e.key === 'R') && state === STATE_GAME) {
      // Retour au menu
      gameDelete(currentGame);
      currentGame = 0;
      state = STATE_MENU;
      statusEl.textContent = "Retour au menu";
      drawGame();
    }
  });

  // Dessin initial (écran menu)
  drawGame();
};
