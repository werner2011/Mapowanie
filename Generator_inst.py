import random
from pathlib import Path

def pozycje(segmenty):
    pos=[0]
    s=0
    for d in segmenty:
        s+=d
        pos.append(s)
    return pos 


def all_pairwise_distances(positions):
    # A = { positions[j] - positions[i] dla każdej pary i<j }
    A = []
    n = len(positions)
    for i in range(n):
        for j in range(i + 1, n):
            A.append(positions[j] - positions[i])
    return A


def expected_A_size(k):
    # |A| = C(k+2, 2)
    return (k + 2) * (k + 1) // 2

def random_segments(k, lo, hi):
    while True:
        seg = [random.randint(lo, hi) for _ in range(k + 1)]
        if len(set(seg)) > 1:
            return seg

def write_one_line(path, numbers):
    Path(path).write_text(" ".join(map(str, numbers)) + "\n", encoding="utf-8")

def write_truth(path, k, segments, positions):
    lines = [
        f"k (liczba cieć) = {k}",
        f"segments (k+1) = {segments}",
        f"positions (0..L) = {positions}",
        f"L = {positions[-1]}",
    ]
    Path(path).write_text("\n".join(lines) + "\n", encoding="utf-8")

def generate_instances(out_dir="instances_pdp", seed=2026):
    random.seed(seed)
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)


    settings = {
        5:  (2, 30),
        8:  (2, 25),
        11: (1, 35),
        14: (10, 80),  # większe, żeby L bywało duże jak w Inst6
    }

    for k in [5, 8, 11, 14]:
        lo, hi = settings[k]
        for inst in [1, 2]:
            segments = random_segments(k, lo, hi)
            positions = pozycje(segments)
            A = all_pairwise_distances(positions)

            # szybka kontrola poprawności instancji
            if len(A) != expected_A_size(k):
                raise RuntimeError(f"Zła liczebność A: k={k}, |A|={len(A)}")

            base = f"k{k:02d}_inst{inst}"

            # styl jak w Inst3/Inst6: jedna linia, liczby (tu rosnąco)
            write_one_line(out_dir / f"{base}.txt", sorted(A))

            # dodatkowe warianty do testów kolejności
            A_shuf = A[:]
            random.shuffle(A_shuf)
            write_one_line(out_dir / f"{base}.shuf.txt", A_shuf)
            write_one_line(out_dir / f"{base}.desc.txt", sorted(A, reverse=True))

            # mapa do późniejszej weryfikacji
            write_truth(out_dir / f"{base}.truth.txt", k, segments, positions)

    print("Gotowe:", out_dir.resolve())

if __name__ == "__main__":
    generate_instances()