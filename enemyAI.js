// Nepřítel
const enemies = [{
  x: 100,
  y: 100,
  radius: 20,
  speed: 1.5,
  health: 3
}];

function updateEnemies(player) {
  for (let enemy of enemies) {
    const dx = player.x - enemy.x;
    const dy = player.y - enemy.y;
    const dist = Math.hypot(dx, dy);

    if (dist > 1) {
      enemy.x += (dx / dist) * enemy.speed;
      enemy.y += (dy / dist) * enemy.speed;
    }
  }
}

function drawEnemies(ctx) {
  for (let enemy of enemies) {
    ctx.fillStyle = "red";
    ctx.beginPath();
    ctx.arc(enemy.x, enemy.y, enemy.radius, 0, Math.PI * 2);
    ctx.fill();
  }
}

function checkBulletHits(bullets) {
  for (let bullet of bullets) {
    for (let i = enemies.length - 1; i >= 0; i--) {
      const enemy = enemies[i];
      const dx = bullet.x - enemy.x;
      const dy = bullet.y - enemy.y;
      const dist = Math.hypot(dx, dy);

      if (dist < enemy.radius + 5) {
        enemy.health -= 1;
        bullet.dead = true;

        if (enemy.health <= 0) {
          enemies.splice(i, 1);
        }
      }
    }
  }
}
