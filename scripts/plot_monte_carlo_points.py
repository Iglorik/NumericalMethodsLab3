from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Rectangle


ROOT = Path(__file__).resolve().parent.parent
POINTS_PATH = ROOT / "data" / "monte_carlo_points.txt"
FUNCTION_PATH = ROOT / "data" / "monte_carlo_function.txt"
FIGURE_PATH = ROOT / "figures" / "monte_carlo_points.png"


def load_coordinates(path):
    if not path.is_file():
        raise SystemExit(f"Нет файла {path}. Соберите и запустите приложение лабораторной №3.")
    coordinates = np.loadtxt(path, skiprows=1, ndmin=2)
    if coordinates.size == 0:
        raise SystemExit(f"В файле {path} нет координат.")
    return coordinates.T


def main():
    points = load_coordinates(POINTS_PATH)
    x, y = points[:2]
    function_x, function_y = load_coordinates(FUNCTION_PATH)
    function_at_points = points[2] if len(points) == 3 else np.interp(x, function_x, function_y)
    hits = y <= function_at_points
    curve_color = "#222222"
    min_index, max_index = function_y.argmin(), function_y.argmax()
    y_min, y_max = function_y[[min_index, max_index]]
    a, b = function_x[0], function_x[-1]

    fig, ax = plt.subplots(figsize=(8, 7))
    ax.set_axisbelow(True)
    ax.grid(True, linestyle="--", alpha=0.4)
    ax.scatter(x[hits], y[hits], s=8, color="#19834b", alpha=0.65, linewidths=0,
               label="Под кривой или на ней")
    ax.scatter(x[~hits], y[~hits], s=8, color="#c7383e", alpha=0.65, linewidths=0,
               label="Над кривой")
    ax.add_patch(Rectangle(
        (a, y_min), b - a, y_max - y_min,
        fill=False, edgecolor="#385b85", linewidth=1.7, linestyle="--", zorder=2,
    ))
    ax.plot(function_x, function_y, color=curve_color, linewidth=2, zorder=3, label="$f(x)$")

    extrema = (
        (max_index, "Максимум", 15, "bottom"),
        (min_index, "Минимум", -15, "top"),
    )
    for index, label, offset, alignment in extrema:
        x_ext, y_ext = function_x[index], function_y[index]
        ax.scatter(x_ext, y_ext, s=42, color=curve_color, edgecolors="white", zorder=4)
        ax.annotate(
            f"{label} ≈ {y_ext:.4f}\n$x$ ≈ {x_ext:.4f}",
            xy=(x_ext, y_ext), xytext=(0, offset), textcoords="offset points",
            ha="center", va=alignment,
            arrowprops={"arrowstyle": "-", "color": curve_color},
        )

    ax.set(xlabel="$x$", ylabel="$y$", title=f"Метод Монте-Карло · {x.size} точек")
    ax.set_aspect("equal", adjustable="box")
    ax.margins(y=0.18)
    ax.legend(loc="upper right")

    FIGURE_PATH.parent.mkdir(exist_ok=True)
    fig.tight_layout()
    fig.savefig(FIGURE_PATH, dpi=150)
    plt.close(fig)


if __name__ == "__main__":
    main()
