// Základní hráč, kulky, canvas
const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");

const player = { x: 400, y: 300, radius: 20, speed: 3 };
const bullets = [];

// Vstup a střelba (zkráceno, předpokládám že máš)

function updateGame() {
  // pohyb hráče, střely atd.
  updateEnemies(player);
  checkBulletHits(bullets);

  bullets.forEach(b => { b.x += b.dx; b.y += b.dy; });

  // vykreslení
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  drawPlayer();
  drawBullets();
  drawEnemies(ctx);

  requestAnimationFrame(updateGame);
}

updateGame();
