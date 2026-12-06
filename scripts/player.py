"""Comportamento do jogador executado pelo runtime Python embutido."""

SPEED = 230.0  # pixels por segundo

def update(x, y, delta_time, up, down, left, right, screen_width, screen_height):
    """Recebe a posição atual e as teclas; devolve a nova posição (x, y)."""
    dx = float(right) - float(left)
    dy = float(down) - float(up)

    # Normaliza movimento diagonal para não ser mais rápido que o movimento reto.
    if dx != 0 and dy != 0:
        dx *= 0.70710678
        dy *= 0.70710678

    x += dx * SPEED * delta_time
    y += dy * SPEED * delta_time
    return (x, y)
