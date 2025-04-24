Module.onRuntimeInitialized = function() {
    /*** 1) Initialisation du jeu et des constantes ***/
    const canvas   = document.getElementById('gameCanvas');
    const ctx      = canvas.getContext('2d');
    const statusEl = document.getElementById('status');
    // Récupération des boutons d'interface
    const shuffleBtn = document.getElementById('shuffleBtn');
    const solveBtn   = document.getElementById('solveBtn');
    const newGameBtn = document.getElementById('newGameBtn');
    const countBtn   = document.getElementById('countBtn');
    const helpBtn    = document.getElementById('helpBtn');
    const menuBtn    = document.getElementById('menuBtn');
    const closeHelpBtn = document.getElementById('closeHelpBtn');
  
    // Constantes pour les types de pièces (identiques à l’énumération C)
    const EMPTY = 0, ENDPOINT = 1, SEGMENT = 2, CORNER = 3, TEE = 4, CROSS = 5;
    // Constantes pour les orientations (identiques à l’énumération C)
    const NORTH = 0, EAST = 1, SOUTH = 2, WEST = 3;
  
    // Récupération des fonctions du module WASM via cwrap
    const gameDefault          = Module.cwrap('game_default', 'number', []);                      // crée un nouveau jeu par défaut
    const gameDelete           = Module.cwrap('game_delete', null, ['number']);                   // libère un jeu
    const gamePlayMove         = Module.cwrap('game_play_move', null, ['number','number','number','number']); // effectue un mouvement (rotation)
    const gameShuffleOrient    = Module.cwrap('game_shuffle_orientation', null, ['number']);      // mélange aléatoirement les orientations
    const gameWon              = Module.cwrap('game_won', 'boolean', ['number']);                 // indique si le puzzle est résolu
    const gameGetPieceShape    = Module.cwrap('game_get_piece_shape', 'number', ['number','number','number']);
    const gameGetPieceOrient   = Module.cwrap('game_get_piece_orientation', 'number', ['number','number','number']);
    const gameNbRows           = Module.cwrap('game_nb_rows', 'number', ['number']);
    const gameNbCols           = Module.cwrap('game_nb_cols', 'number', ['number']);
  
    // Variables globales d’état du jeu
    let currentGame = null;        // pointeur du jeu courant (objet Game en WebAssembly)
    let solutionShown = false;     // indicateur si la solution a été affichée (ici non utilisé car fonction non dispo)
  
    // Désactiver certains boutons en mode "Menu principal" (aucun jeu chargé)
    shuffleBtn.disabled = solveBtn.disabled = countBtn.disabled = true;
    menuBtn.disabled = true;
  
    /*** 2) Fonction de rendu du jeu sur le canevas ***/
    function drawGame() {
      ctx.clearRect(0, 0, canvas.width, canvas.height);  // effacer le canevas
  
      // Si aucun jeu en cours (mode menu principal), afficher l’écran d’accueil
      if (!currentGame) {
        ctx.fillStyle = "#222";
        ctx.font = "20px Arial";
        ctx.textAlign = "center";
        ctx.fillText("📋 Menu principal – Cliquez sur \"Nouveau\" pour commencer une partie", canvas.width/2, canvas.height/2);
        return;
      }
  
      // Récupérer les dimensions de la grille depuis le jeu
      const nbRows = gameNbRows(currentGame);
      const nbCols = gameNbCols(currentGame);
      // Calculer la taille de case pour que la grille tienne dans le canevas
      const gridSize = Math.min(canvas.width, canvas.height);
      const cellSize = Math.floor(gridSize / Math.max(nbRows, nbCols));
      const gridWidth  = cellSize * nbCols;
      const gridHeight = cellSize * nbRows;
      // Calculer les offsets pour centrer la grille dans le canevas
      const offsetX = (canvas.width - gridWidth) / 2;
      const offsetY = (canvas.height - gridHeight) / 2;
  
      // Dessiner un fond rectangulaire derrière la grille (contour)
      ctx.fillStyle = "rgba(0, 0, 0, 0.6)";  // fond noir semi-transparent
      ctx.fillRect(offsetX - 5, offsetY - 5, gridWidth + 10, gridHeight + 10);
  
      // Tracer les lignes de la grille (séparateurs entre cases)
      ctx.strokeStyle = "rgb(150,150,150)";
      for (let i = 0; i <= nbRows; i++) {
        ctx.beginPath();
        ctx.moveTo(offsetX, offsetY + i * cellSize);
        ctx.lineTo(offsetX + gridWidth, offsetY + i * cellSize);
        ctx.stroke();
      }
      for (let j = 0; j <= nbCols; j++) {
        ctx.beginPath();
        ctx.moveTo(offsetX + j * cellSize, offsetY);
        ctx.lineTo(offsetX + j * cellSize, offsetY + gridHeight);
        ctx.stroke();
      }
  
      // Définir les styles de dessin pour les pièces
      ctx.lineWidth = 4;
      ctx.lineCap = 'round';
      ctx.strokeStyle = 'black';
      ctx.fillStyle = 'black';
  
      // Parcourir chaque case de la grille et dessiner la pièce correspondante
      for (let i = 0; i < nbRows; i++) {
        for (let j = 0; j < nbCols; j++) {
          const shape = gameGetPieceShape(currentGame, i, j);
          if (shape === EMPTY) {
            // Pièce vide : ne rien dessiner
            continue;
          }
          const orient = gameGetPieceOrient(currentGame, i, j);
          drawPiece(shape, orient, i, j, cellSize, offsetX, offsetY);
        }
      }
    }
  
    /*** 3) Fonction utilitaire pour dessiner une pièce donnée sur le canevas ***/
    function drawPiece(shape, orient, row, col, size, offsetX, offsetY) {
      // Calculer la position en pixels de la case (colonne = x, ligne = y)
      const x = offsetX + col * size;
      const y = offsetY + row * size;
      const centerX = x + size / 2;
      const centerY = y + size / 2;
  
      if (shape === ENDPOINT) {
        // Endpoint : dessiner un cercle au centre de la case
        const radius = size * 0.2;  // rayon = 20% de la taille de la case
        ctx.beginPath();
        ctx.arc(centerX, centerY, radius, 0, 2 * Math.PI);
        ctx.fill();  // cercle plein
        return;
      }
  
      // Pour les autres formes (SEGMENT, CORNER, TEE, CROSS), on dessine des segments de ligne depuis le centre vers les bords requis
      let connections = [];
      if (shape === SEGMENT) {
        // Segment : ligne droite (verticale si orient%2==0, horizontale si orient%2==1)
        connections = (orient % 2 === 0) ? [NORTH, SOUTH] : [WEST, EAST];
      } else if (shape === CORNER) {
        // Corner : deux connexions adjacentes formant un angle
        if      (orient === 0) connections = [NORTH, EAST];
        else if (orient === 1) connections = [EAST, SOUTH];
        else if (orient === 2) connections = [SOUTH, WEST];
        else if (orient === 3) connections = [WEST, NORTH];
      } else if (shape === TEE) {
        // Té : trois connexions (toutes les directions sauf une)
        if      (orient === 0) connections = [NORTH, EAST, WEST];  // ouvert vers le haut (pas de connexion au sud)
        else if (orient === 1) connections = [NORTH, SOUTH, WEST]; // pas de connexion à l'est
        else if (orient === 2) connections = [EAST, SOUTH, WEST];  // pas de connexion au nord
        else if (orient === 3) connections = [NORTH, EAST, SOUTH]; // pas de connexion à l'ouest
      } else if (shape === CROSS) {
        // Croix : quatre connexions (une dans chaque direction)
        connections = [NORTH, EAST, SOUTH, WEST];
      }
  
      // Dessiner une ligne depuis le centre de la case vers chacun des côtés indiqués dans connections
      ctx.beginPath();
      for (const dir of connections) {
        switch (dir) {
          case NORTH:
            ctx.moveTo(centerX, centerY);
            ctx.lineTo(centerX, y);            // vers le bord haut de la case
            break;
          case SOUTH:
            ctx.moveTo(centerX, centerY);
            ctx.lineTo(centerX, y + size);     // vers le bord bas
            break;
          case WEST:
            ctx.moveTo(centerX, centerY);
            ctx.lineTo(x, centerY);            // vers le bord gauche
            break;
          case EAST:
            ctx.moveTo(centerX, centerY);
            ctx.lineTo(x + size, centerY);     // vers le bord droit
            break;
        }
      }
      ctx.stroke();
    }
  
    /*** 4) Gestion des événements des boutons ***/
    // Bouton "Nouveau" – démarre une nouvelle partie par défaut
    newGameBtn.onclick = function() {
      // Générer une nouvelle grille par défaut (toujours identique)
      if (currentGame) {
        // Libérer le jeu précédent de la mémoire
        gameDelete(currentGame);
      }
      currentGame = gameDefault();  // créer un nouveau jeu par défaut
      if (!currentGame) {
        // Échec de la création du jeu
        statusEl.textContent = "Erreur : impossible de créer une nouvelle grille.";
        return;
      }
      // Mélanger l'orientation de toutes les pièces pour démarrer le puzzle
      gameShuffleOrient(currentGame);
      // Réinitialiser l'état et afficher la nouvelle grille
      statusEl.textContent = "Nouveau jeu généré !";
      solutionShown = false;
      // Activer les boutons d'action maintenant qu'un jeu est chargé
      shuffleBtn.disabled = solveBtn.disabled = countBtn.disabled = false;
      menuBtn.disabled = false;
      // Dessiner la grille mélangée sur le canevas
      drawGame();
    };
  
    // Bouton "Mélanger" – mélange aléatoirement l'orientation de toutes les pièces
    shuffleBtn.onclick = function() {
      if (!currentGame) return;
      gameShuffleOrient(currentGame);
      statusEl.textContent = "Grille mélangée !";
      solutionShown = false;
      drawGame();
    };
  
    // Bouton "Solution" – affiche un message car la fonction de résolution n'est pas disponible
    solveBtn.onclick = function() {
      if (!currentGame) return;
      statusEl.textContent = "Fonction non disponible.";
    };
  
    // Bouton "Solutions" – affiche un message car le comptage des solutions n'est pas disponible
    countBtn.onclick = function() {
      if (!currentGame) return;
      statusEl.textContent = "Fonction non disponible.";
    };
  
    // Bouton "Aide" – affiche l'overlay d'aide
    helpBtn.onclick = function() {
      document.getElementById('helpOverlay').style.display = "block";
    };
    // Bouton "Fermer" de la fenêtre d'aide – la masque à nouveau
    closeHelpBtn.onclick = function() {
      document.getElementById('helpOverlay').style.display = "none";
    };
  
    // Bouton "Menu" – retour au menu principal (réinitialise l’affichage)
    menuBtn.onclick = function() {
      if (currentGame) {
        gameDelete(currentGame);  // libérer le jeu actuel de la mémoire
        currentGame = null;
      }
      // Désactiver les boutons de jeu en mode menu
      shuffleBtn.disabled = solveBtn.disabled = countBtn.disabled = true;
      menuBtn.disabled = true;
      statusEl.textContent = "Retour au menu";
      drawGame();  // effacer la grille et afficher l’écran de menu principal
    };
  
    /*** 5) Gestion des clics sur le canevas (rotation des pièces) ***/
    // Empêcher l’ouverture du menu contextuel sur un clic droit du canevas
    canvas.oncontextmenu = function(e) { e.preventDefault(); };
  
    // Détection du clic gauche/droit sur le canevas pour pivoter une pièce
    canvas.onmousedown = function(e) {
      if (!currentGame) return;  // pas de jeu en cours
      const rect = canvas.getBoundingClientRect();
      // Calculer la position du clic relative au canvas
      const clickX = e.clientX - rect.left;
      const clickY = e.clientY - rect.top;
      // Reprendre le calcul de la grille pour déduire la case cliquée
      const nbRows = gameNbRows(currentGame);
      const nbCols = gameNbCols(currentGame);
      const gridSize = Math.min(canvas.width, canvas.height);
      const cellSize = Math.floor(gridSize / Math.max(nbRows, nbCols));
      const gridWidth  = cellSize * nbCols;
      const gridHeight = cellSize * nbRows;
      const offsetX = (canvas.width - gridWidth) / 2;
      const offsetY = (canvas.height - gridHeight) / 2;
      // Vérifier que le clic est bien à l'intérieur de la grille de jeu
      if (clickX < offsetX || clickX > offsetX + gridWidth || clickY < offsetY || clickY > offsetY + gridHeight) {
        return;  // clic en dehors de la grille
      }
      // Calculer l'index de ligne et de colonne de la case cliquée
      const col = Math.floor((clickX - offsetX) / cellSize);
      const row = Math.floor((clickY - offsetY) / cellSize);
  
      // Vérifier la pièce cliquée et déterminer la rotation
      const shape = gameGetPieceShape(currentGame, row, col);
      if (shape === EMPTY || shape === CROSS) {
        // Ne pas tourner les pièces vides ou les croix (rotation sans effet)
        statusEl.textContent = "Erreur : cette pièce ne peut pas être tournée";
        return;
      }
      // Déterminer le sens de rotation (1 = horaire, -1 = anti-horaire)
      const quarterTurns = (e.button === 0) ? 1 : -1;
      // Effectuer le mouvement de rotation via game_play_move
      gamePlayMove(currentGame, row, col, quarterTurns);
      // Vérifier si le puzzle est résolu après ce mouvement
      if (gameWon(currentGame)) {
        statusEl.textContent = "Bien joué ! Puzzle résolu.";
      } else {
        // Effacer tout message de statut précédent (par ex. message de mélange)
        statusEl.textContent = "";
      }
      // Redessiner la grille avec la nouvelle orientation de la pièce
      drawGame();
    };
  
    /*** 6) Gestion des raccourcis clavier ***/
    document.addEventListener('keydown', function(e) {
      if (e.key === 'm' || e.key === 'M') {
        shuffleBtn.click();   // touche M pour Mélanger
      } else if (e.key === 's' || e.key === 'S') {
        solveBtn.click();     // touche S pour Solution
      } else if (e.key === 'n' || e.key === 'N') {
        newGameBtn.click();   // touche N pour Nouveau
      } else if (e.key === 'c' || e.key === 'C') {
        countBtn.click();     // touche C pour Solutions (compter)
      } else if (e.key === 'h' || e.key === 'H') {
        // touche H pour afficher/masquer l’aide
        const helpOverlay = document.getElementById('helpOverlay');
        helpOverlay.style.display = (helpOverlay.style.display === "block") ? "none" : "block";
      } else if (e.key === 'r' || e.key === 'R') {
        menuBtn.click();      // touche R pour revenir au menu principal
      }
      // (Note: Ctrl+Z / Ctrl+Y pour Undo/Redo ne sont pas implémentés ici)
    });
  
    // Dessiner l'écran de menu initial
    drawGame();
  };
  