from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import LogLocator, NullLocator, StrMethodFormatter


ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "data"
FIGURES_DIR = ROOT / "figures"

METHODS = (
    ("integration_error_rect.txt", "Средние прямоугольники", "o"),
    ("integration_error_trap.txt", "Трапеции", "s"),
    ("integration_error_simp.txt", "Симпсон", "^"),
    ("integration_error_gauss.txt", "Гаусс — Лежандр", "D"),
)


def draw(series):
    fig, ax = plt.subplots(figsize=(10, 5))

    for label, marker, n, errors in series:
        ax.semilogy(n, errors, marker=marker, linestyle="-", markersize=5,
                    markerfacecolor="none", markevery=0.05, label=label)

    ax.set_xscale("log")
    ax.xaxis.set_major_locator(LogLocator(subs=(1, 2, 5)))
    ax.xaxis.set_major_formatter(StrMethodFormatter("{x:.0f}"))
    ax.xaxis.set_minor_locator(NullLocator())
    ax.set_xlabel("Количество узлов n (логарифмическая шкала)")

    ax.set_ylabel(r"Абсолютная погрешность $|I_n - I|$")
    ax.yaxis.set_major_locator(LogLocator(numticks=15))
    ax.set_title("Погрешность методов численного интегрирования")
    ax.grid(True, linestyle="--", alpha=0.5)
    ax.legend()

    fig.tight_layout()
    fig.savefig(FIGURES_DIR / "integration_errors_all.png", dpi=150)
    plt.close(fig)


def main():
    series = []
    for filename, label, marker in METHODS:
        path = DATA_DIR / filename
        if not path.is_file():
            raise SystemExit(f"Нет файла {path}. Сначала запустите приложение лабораторной №3.")

        n, errors = np.loadtxt(path, skiprows=1, ndmin=2, unpack=True)
        series.append((label, marker, n.astype(int), errors))

    FIGURES_DIR.mkdir(exist_ok=True)
    draw(series)


if __name__ == "__main__":
    main()
