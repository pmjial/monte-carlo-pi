from pathlib import Path
import matplotlib.pyplot as plt


THREAD_COUNTS = (2, 4, 8)
MEASUREMENTS = (
    (10_000_000, 0.085, (0.052, 0.030, 0.019)),
    (20_000_000, 0.16, (0.088, 0.056, 0.039 )),
    (40_000_000, 0.310, (0.163, 0.095, 0.068)),
    (100_000_000, 0.760, (0.400, 0.220, 0.155)),
)


def main() -> None:
    fig, ax = plt.subplots(figsize=(8, 5))

    for sample_count, sequential_time, parallel_times in MEASUREMENTS:
        speedups = [sequential_time / time for time in parallel_times]
        ax.plot(
            THREAD_COUNTS,
            speedups,
            marker="o",
            label=f"N = {sample_count:,}".replace(",", " "),
        )

    ax.set(
        title="Przyspieszenie S(N,p) w funkcji liczby wątków",
        xlabel="Liczba wątków p",
        ylabel="Przyspieszenie S(N,p)",
        xticks=THREAD_COUNTS,
        ylim=(0, 5),
    )
    ax.grid(True, alpha=0.3)
    ax.legend()
    fig.tight_layout()

    output = Path(__file__).parent / "img" / "sprawozdanie1_speedup.png"
    fig.savefig(output, dpi=160)
    plt.close(fig)
    print(f"Wygenerowano: {output}")


if __name__ == "__main__":
    main()
