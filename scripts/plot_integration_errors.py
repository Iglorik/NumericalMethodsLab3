from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import MaxNLocator


ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
FIGURES_DIR = ROOT / "figures"

METHODS = (
    ("rect", "Метод средних прямоугольников", 20),
    ("trap", "Метод трапеций", 20),
    ("simp", "Метод Симпсона", 20),
    ("gauss", "Метод Гаусса — Лежандра", 4),
)


def draw(n, errors, optimal_n, optimal_error, target_delta, *, title, filename):
    fig, ax = plt.subplots(figsize=(10, 5))
    ax.semilogy(n, errors, marker="o", linestyle="-", color="steelblue",
                markevery=max(1, len(n) // 50), label=r"$\delta_n$")

    if optimal_n > 0:
        ax.scatter(optimal_n, optimal_error, color="red", s=80, zorder=5,
                   label=rf"оптимум: $n = {optimal_n}$, $\delta_n = {optimal_error:.2e}$")
        ax.axvline(optimal_n, color="red", linestyle=":", alpha=0.5)

    ax.axhline(target_delta, color="red", linestyle="--", linewidth=1.5,
               label=rf"целевая погрешность $\delta = {target_delta:g}$")

    ax.set_xlabel("Количество узлов n")
    ax.set_ylabel(r"Абсолютная погрешность $\delta_n = |I_n - I|$")
    ax.set_title(title)
    ax.set_xlim(n[0] - 0.5, n[-1] + 0.5)
    ax.xaxis.set_major_locator(MaxNLocator(nbins=12, integer=True))
    ax.grid(True, which="both", linestyle="--", alpha=0.5)
    ax.legend()

    fig.tight_layout()
    fig.savefig(filename, dpi=150)
    plt.close(fig)


def main():
    FIGURES_DIR.mkdir(exist_ok=True)
    for method, name, zoom_radius in METHODS:
        errors_path = DATA_DIR / f"integration_error_{method}.txt"
        optimal_path = DATA_DIR / f"optimal_{method}_count_nodes.txt"
        for path in (errors_path, optimal_path):
            if not path.is_file():
                raise SystemExit(f"Нет файла {path}. Сначала запустите приложение лабораторной №3.")

        n, errors = np.loadtxt(errors_path, skiprows=1, ndmin=2, unpack=True)
        n = n.astype(int)
        optimal_n, optimal_error, target_delta = np.loadtxt(optimal_path, skiprows=1)
        optimal_n = int(optimal_n)

        draw(n, errors, optimal_n, optimal_error, target_delta,
             title=f"{name}. Зависимость погрешности от количества узлов",
             filename=FIGURES_DIR / f"integration_error_{method}.png")

        zoom_path = FIGURES_DIR / f"integration_error_{method}_zoom.png"
        if optimal_n > 0:
            zoom = (n >= optimal_n - zoom_radius) & (n <= optimal_n + zoom_radius)
            draw(n[zoom], errors[zoom], optimal_n, optimal_error, target_delta,
                 title=f"{name}. Погрешность вблизи минимального числа узлов",
                 filename=zoom_path)
        else:
            zoom_path.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
