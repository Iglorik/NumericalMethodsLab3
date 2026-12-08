from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import LogLocator, NullLocator, StrMethodFormatter


ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
FIGURES_DIR = ROOT / "figures"


def draw(n, mean_error, repetitions):
    fig, ax = plt.subplots(figsize=(10, 5))

    ax.semilogy(n, mean_error, marker="o", linestyle="-", color="steelblue",
                markersize=5, markerfacecolor="none",
                label=f"Монте-Карло, {repetitions} запусков для каждого n")

    ax.set_xscale("log")
    ax.xaxis.set_major_locator(LogLocator())
    ax.xaxis.set_major_formatter(StrMethodFormatter("{x:.0f}"))
    ax.xaxis.set_minor_locator(NullLocator())
    ax.set_xlabel("Количество случайных точек n (логарифмическая шкала)")
    ax.set_ylabel(r"Оценка $\mathbb{E}|I_n - I|$")
    ax.yaxis.set_major_locator(LogLocator(numticks=15))
    ax.set_title("Зависимость средней абсолютной погрешности от количества точек")
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend()

    fig.tight_layout()
    fig.savefig(FIGURES_DIR / "monte_carlo_mean_abs_error.png", dpi=150)
    plt.close(fig)


def main():
    path = DATA_DIR / "monte_carlo_mean_abs_error.txt"
    if not path.is_file():
        raise SystemExit(f"Нет файла {path}. Сначала запустите приложение лабораторной №3.")

    n, mean_error, repetitions = np.loadtxt(path, skiprows=1, ndmin=2, unpack=True)
    FIGURES_DIR.mkdir(exist_ok=True)
    draw(n.astype(int), mean_error, int(repetitions[0]))


if __name__ == "__main__":
    main()
